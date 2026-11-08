#include "../base.h"
#include "meta_errors.c"
#include "source_parser.h"
#include "meta_parser.h"
#include "source_parser.c"
#include "meta_parser.c"
#include "meta_generator.h"
#include "meta_generator.c"

Dynamic_Array_Implement_Type(string, String);

Dynamic_Array_Define(source_struct_type*, source_struct_type);
Dynamic_Array_Implement(source_struct_type, source_struct_type*, Source_Struct_Type);

typedef struct {
	string Path;
	meta_parser Parser;
	u32* Deps;
	size_t DepCount;
	size_t DepCapacity;
	b32 Queued;
} meta_unit;

Dynamic_Array_Define(meta_unit, meta_unit);
Dynamic_Array_Implement(meta_unit, meta_unit, Meta_Unit);

Dynamic_Array_Implement_Type(u32, U32);

function SORT_CALLBACK_DEFINE(Meta_Sort_Paths) {
	string APath = *(const string*)A;
	string BPath = *(const string*)B;
	size_t MinSize = Min(APath.Size, BPath.Size);
	int Cmp = MinSize ? memcmp(APath.Ptr, BPath.Ptr, MinSize) : 0;
	if (Cmp != 0) return Cmp;
	if (APath.Size < BPath.Size) return -1;
	if (APath.Size > BPath.Size) return 1;
	return 0;
}

function void Meta_Unit_Add_Dependency(arena* Arena, meta_unit* Unit, u32 Dependency) {
	for (size_t DepIndex = 0; DepIndex < Unit->DepCount; DepIndex++) {
		if (Unit->Deps[DepIndex] == Dependency) return;
	}

	if (Unit->DepCount == Unit->DepCapacity) {
		size_t NewCapacity = Unit->DepCapacity ? Unit->DepCapacity * 2 : 4;
		u32* NewDeps = Arena_Push_Array(Arena, NewCapacity, u32);
		if (Unit->Deps) Memory_Copy(NewDeps, Unit->Deps, Unit->DepCount * sizeof(u32));
		Unit->Deps = NewDeps;
		Unit->DepCapacity = NewCapacity;
	}

	Unit->Deps[Unit->DepCount++] = Dependency;
}

function u32 Meta_Find_Or_Add_Unit(dynamic_meta_unit_array* Units, hashmap* PathToIndex, arena* Arena, string Path) {
	string Canonical = OS_Sanitize_Path((allocator*)Arena, Path);
	u32 Existing;
	if (Hashmap_Find(PathToIndex, &Canonical, &Existing)) return Existing;

	meta_unit Unit = { 0 };
	Unit.Path = Canonical;
	u32 Index = (u32)Units->Count;
	Dynamic_Meta_Unit_Array_Add(Units, Unit);
	Hashmap_Add(PathToIndex, &Units->Ptr[Index].Path, &Index);
	return Index;
}

function void Meta_Write_Generated_Files(string File, meta_parser* Parser) {
	arena* Scratch = Scratch_Get();
	meta_file_source SourceCode = Meta_Generate_Source(Scratch, Parser);

	string FileDirectory = String_Get_Directory_Path(File);
	string Filename = String_Get_Filename_Without_Ext(File);
	string FullPath = String_Directory_Concat((allocator*)Scratch, FileDirectory, String_Lit("meta"));

	if (!OS_Is_Directory_Path(FullPath)) {
		OS_Make_Directory(FullPath);
	}

	string HeaderFileName = String_Concat((allocator*)Scratch, Filename, String_Lit("_meta.h"));
	string SourceFileName = String_Concat((allocator*)Scratch, Filename, String_Lit("_meta.c"));

	string HeaderFilePath = String_Directory_Concat((allocator*)Scratch, FullPath, HeaderFileName);
	string SourceFilePath = String_Directory_Concat((allocator*)Scratch, FullPath, SourceFileName);

	if (!String_Is_Empty(SourceCode.Header)) {
		Write_Entire_File(HeaderFilePath, Buffer_From_String(SourceCode.Header));
	}

	if (!String_Is_Empty(SourceCode.Source)) {
		Write_Entire_File(SourceFilePath, Buffer_From_String(SourceCode.Source));
	}

	Debug_Log("Wrote %.*s", HeaderFilePath.Size, HeaderFilePath.Ptr);
	Debug_Log("Wrote %.*s", SourceFilePath.Size, SourceFilePath.Ptr);
	Scratch_Release();
}

int main(int ArgCount, const char** Args) {
	Base_Init();
	arena* Arena = Arena_Create(String_Lit("Main Storage"));
	Source_Parser_Init_Globals(Arena);
	Meta_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);
	
	//Hashmaps to check if directories or files are excluded
	hashmap DirectoriesToExclude = Hashmap_Init((allocator*)Arena, sizeof(b8), sizeof(string), Hash_String, Compare_String);
	hashmap FilesToExclude = Hashmap_Init((allocator*)Arena, sizeof(b8), sizeof(string), Hash_String, Compare_String);
	dynamic_string_array IncludeDirs = Dynamic_String_Array_Init((allocator*)Arena);
	for (int i = 1; i < ArgCount; i++) {
		string Arg = String_Null_Term(Args[i]);
		if (String_Equals(Arg, String_Lit("-D"))) {
			i++;
			while (i < ArgCount) {
				string Parameter = String_Null_Term(Args[i]);
				
				if (String_Starts_With_Char(Parameter, '-')) {
					i--;
					break;
				}
                
				if (!OS_Is_Directory_Path(Parameter)) {
					Debug_Log("Invalid parameter '-D %.*s'. Not a valid directory path", Parameter.Size, Parameter.Ptr);
					return 1;
				}
                
				b8 Value = true;

				arena* Scratch = Scratch_Get();
				string DirectoryPath = OS_Sanitize_Path((allocator*)Arena, 
					String_Directory_Concat((allocator*)Scratch, Parameter, String_Empty()));
				Scratch_Release();

				Hashmap_Add(&DirectoriesToExclude, &DirectoryPath, &Value);
				i++;
			}
		}
        
		if (String_Equals(Arg, String_Lit("-F"))) {
			i++;
			while (i < ArgCount) {
				string Parameter = String_Null_Term(Args[i]);
				
				if (String_Starts_With_Char(Parameter, '-')) {
					i--;
					break;
				}
                
				if (!OS_Is_File_Path(Parameter)) {
					Debug_Log("Invalid parameter '-F %.*s'. Not a valid file path", Parameter.Size, Parameter.Ptr);
					return 1;
				}
                
				b8 Value = true;
				Hashmap_Add(&FilesToExclude, &Parameter, &Value);
				i++;
			}
		}

		if (String_Equals(Arg, String_Lit("-I"))) {
			i++;
			while (i < ArgCount) {
				string Parameter = String_Null_Term(Args[i]);

				if (String_Starts_With_Char(Parameter, '-')) {
					i--;
					break;
				}

				if (!OS_Is_Directory_Path(Parameter)) {
					Debug_Log("Invalid parameter '-I %.*s'. Not a valid directory path", Parameter.Size, Parameter.Ptr);
					return 1;
				}

				arena* Scratch = Scratch_Get();
				string DirectoryPath = OS_Sanitize_Path((allocator*)Arena,
					String_Directory_Concat((allocator*)Scratch, Parameter, String_Empty()));
				Scratch_Release();

				Dynamic_String_Array_Add(&IncludeDirs, DirectoryPath);
				i++;
			}
		}
	}
    
	//Hashmap to prevent duplicate file entries
	hashmap FileMap = Hashmap_Init((allocator*)Arena, sizeof(b8), sizeof(string), Hash_String, Compare_String);
    
	for (int i = 1; i < ArgCount; i++) {
		string Arg = String_Null_Term(Args[i]);
		if (String_Equals(Arg, String_Lit("-d"))) {
			i++;
			while (i < ArgCount) {
				string Parameter = String_Null_Term(Args[i]);
				
				if (String_Starts_With_Char(Parameter, '-')) {
					i--;
					break;
				}
                
				if (!OS_Is_Directory_Path(Parameter)) {
					Debug_Log("Invalid parameter '-d %.*s'. Not a valid directory path", Parameter.Size, Parameter.Ptr);
					return 1;
				}
                
				arena* Scratch = Scratch_Get();
				string DirectoryPath = OS_Sanitize_Path((allocator*)Arena, 
					String_Directory_Concat((allocator*)Scratch, Parameter, String_Empty()));
				Scratch_Release();
                
				dynamic_string_array FileStack = Dynamic_String_Array_Init((allocator*)Arena);
				Dynamic_String_Array_Add(&FileStack, DirectoryPath);
                
				while (!Dynamic_String_Array_Is_Empty(&FileStack)) {
					string DirectoryOrFilePath = Dynamic_String_Array_Pop(&FileStack);
					/* Canonicalize before exclude lookup: Get_All_Files may return
					   trailing slashes via String_Directory_Concat, while -D entries
					   are OS_Sanitize_Path'd (no trailing slash). */
					string CanonicalPath = OS_Sanitize_Path((allocator*)Arena, DirectoryOrFilePath);
					if (OS_Is_Directory_Path(DirectoryOrFilePath)) {
						if (!Hashmap_Find_Ptr(&DirectoriesToExclude, &CanonicalPath)) {
							string_array Files = OS_Get_All_Files((allocator*)Arena, DirectoryOrFilePath, false);
							Dynamic_String_Array_Add_Range(&FileStack, Files.Ptr, Files.Count);
						}
					} else if (OS_Is_File_Path(DirectoryOrFilePath)) {
						if (!Hashmap_Find_Ptr(&FileMap, &CanonicalPath) && !Hashmap_Find_Ptr(&FilesToExclude, &CanonicalPath)) {
							b8 Value = true;
							Hashmap_Add(&FileMap, &CanonicalPath, &Value);
						}
					}
				}
                
				i++;
			}
		}
        
		if (String_Equals(Arg, String_Lit("-f"))) {
			i++;
			while (i < ArgCount) {
				string Parameter = String_Null_Term(Args[i]);
				
				if (String_Starts_With_Char(Parameter, '-')) {
					i--;
					break;
				}
                
				if (!OS_Is_File_Path(Parameter)) {
					Debug_Log("Invalid parameter '-f %.*s'. Not a valid file path", Parameter.Size, Parameter.Ptr);
					return 1;
				}
                
				if (!Hashmap_Find_Ptr(&FileMap, &Parameter) && !Hashmap_Find_Ptr(&FilesToExclude, &Parameter)) {
					b8 Value = true;
					Hashmap_Add(&FileMap, &Parameter, &Value);
				}
                
				i++;
			}
		}
	}
    
	dynamic_string_array MetaFiles = Dynamic_String_Array_Init((allocator*)Arena);
	dynamic_string_array SourceFiles = Dynamic_String_Array_Init((allocator*)Arena);
    
	for (size_t i = 0; i < FileMap.ItemCount; i++) {
		string File;
		if (Hashmap_Get_Key(&FileMap, i, &File)) {
			string Ext = String_Get_Filename_Ext(File);
			if (String_Equals(Ext, String_Lit("meta"))) {
				Dynamic_String_Array_Add(&MetaFiles, File);
			} else if (String_Equals(Ext, String_Lit("h")) || String_Equals(Ext, String_Lit("c")) || String_Equals(Ext, String_Lit("cpp"))) {
				Dynamic_String_Array_Add(&SourceFiles, File);
			} else {
				Debug_Log("Skipping file %.*s", File.Size, File.Ptr);
			}
		}
	}

	/* OS_Get_All_Files / readdir order differs by platform. Struct discovery
	   order feeds sum-type enums (entity_type, etc.), so sort paths before
	   parsing so meta output is deterministic across machines. */
	Array_Sort(MetaFiles.Ptr, MetaFiles.Count, sizeof(string), Meta_Sort_Paths, NULL);
	Array_Sort(SourceFiles.Ptr, SourceFiles.Count, sizeof(string), Meta_Sort_Paths, NULL);
    
	hashmap StructTypeMap = Hashmap_Init((allocator*)Arena, sizeof(meta_struct_type*), sizeof(string), Hash_String, Compare_String);
	hashmap EnumTypeMap = Hashmap_Init((allocator*)Arena, sizeof(meta_enum_type*), sizeof(string), Hash_String, Compare_String);
	hashmap UnionTypeMap = Hashmap_Init((allocator*)Arena, sizeof(meta_struct_type*), sizeof(string), Hash_String, Compare_String);
	hashmap FunctionTypeMap = Hashmap_Init((allocator*)Arena, sizeof(meta_function_type*), sizeof(string), Hash_String, Compare_String);
    
	dynamic_source_struct_type_array StructsWithParents = Dynamic_Source_Struct_Type_Array_Init((allocator*)Arena);

	for (size_t i = 0; i < SourceFiles.Count; i++) {
		arena* Scratch = Scratch_Get();
		string File = SourceFiles.Ptr[i];
		buffer Buffer = Read_Entire_File((allocator*)Scratch, File);
		if (!Buffer_Is_Empty(Buffer)) {
			string FileContent = String_From_Buffer(Buffer);
			
			source_parser Parser = { 0 };
			if (Source_Parser_Parse(&Parser, File, FileContent, Arena)) {
				b32 AddStructs = true;
				b32 AddEnums = true;
				b32 AddUnions = true;
                
				for (size_t i = 0; i < Parser.StructMap.ItemCount; i++) {
					string StructName;
					Hashmap_Get_Key(&Parser.StructMap, i, &StructName);

					meta_struct_type* Struct;
					if (Hashmap_Find(&StructTypeMap, &StructName, &Struct)) {
						source_struct_type* SourceStruct;
						Hashmap_Find(&Parser.StructMap, &StructName, &SourceStruct);
						Report_Error(File, SourceStruct->Token->LineNumber, "Duplicate struct '%.*s' for meta parser", Struct->Name.Size, Struct->Name.Ptr);
						AddStructs = false;
					}
				}
                
				for (size_t i = 0; i < Parser.UnionMap.ItemCount; i++) {
					string UnionName;
					Hashmap_Get_Key(&Parser.UnionMap, i, &UnionName);

					meta_struct_type* Union;
					if (Hashmap_Find(&UnionTypeMap, &UnionName, &Union)) {
						source_struct_type* SourceUnion;
						Hashmap_Find(&Parser.UnionMap, &UnionName, &SourceUnion);
						Report_Error(File, SourceUnion->Token->LineNumber, "Duplicate union '%.*s' for meta parser", Union->Name.Size, Union->Name.Ptr);
						AddUnions = false;
					}
				}
                
				for (size_t i = 0; i < Parser.EnumMap.ItemCount; i++) {
					string EnumName;
					Hashmap_Get_Key(&Parser.EnumMap, i, &EnumName);

					meta_enum_type* Enum;
					if (Hashmap_Find(&EnumTypeMap, &EnumName, &Enum)) {
						source_enum_type* SourceEnum;
						Hashmap_Find(&Parser.EnumMap, &EnumName, &SourceEnum);
						Report_Error(File, SourceEnum->Token->LineNumber, "Duplicate enum '%.*s' for meta parser", Enum->Name.Size, Enum->Name.Ptr);
						AddEnums = false;
					}
				}
                
				if (AddStructs) {
					for (size_t i = 0; i < Parser.StructMap.ItemCount; i++) {
						string StructName;
						source_struct_type* Struct;
						Hashmap_Get_Key_Value(&Parser.StructMap, i, &StructName, &Struct);
						Hashmap_Add(&StructTypeMap, &StructName, &Struct->Struct);
					
						if (!String_Is_Empty(Struct->ParentStructName)) {
							Dynamic_Source_Struct_Type_Array_Add(&StructsWithParents, Struct);
						}
					}
				}
                
				if (AddUnions) {
					for (size_t i = 0; i < Parser.UnionMap.ItemCount; i++) {
						string UnionName;
						source_struct_type* Union;
						Hashmap_Get_Key_Value(&Parser.UnionMap, i, &UnionName, &Union);
						Hashmap_Add(&UnionTypeMap, &UnionName, &Union->Struct);
					}
				}
                
				if (AddEnums) {
					for (size_t i = 0; i < Parser.EnumMap.ItemCount; i++) {
						string EnumName;
						source_enum_type* Enum;
						Hashmap_Get_Key_Value(&Parser.EnumMap, i, &EnumName, &Enum);
						Hashmap_Add(&EnumTypeMap, &EnumName, &Enum->Enum);
					}
				}

				b32 AddFunctions = true;
				for (size_t i = 0; i < Parser.FunctionMap.ItemCount; i++) {
					string Signature;
					Hashmap_Get_Key(&Parser.FunctionMap, i, &Signature);

					meta_function_type* Function = NULL;
					if (Hashmap_Find(&FunctionTypeMap, &Signature, &Function)) {
						source_function_type* SourceFunction = NULL;
						Hashmap_Find(&Parser.FunctionMap, &Signature, &SourceFunction);
						Report_Error(File, SourceFunction->Token->LineNumber, "Duplicate function '%.*s' for meta parser", Signature.Size, Signature.Ptr);
						AddFunctions = false;
					}
				}

				if (AddFunctions) {
					for (size_t i = 0; i < Parser.FunctionMap.ItemCount; i++) {
						string Signature;
						source_function_type* Function;
						Hashmap_Get_Key_Value(&Parser.FunctionMap, i, &Signature, &Function);
						Hashmap_Add(&FunctionTypeMap, &Signature, &Function->Function);
					}
				}
			}
		}
        
		Scratch_Release();
	}

	if(Has_Errors()) {
		Output_Errors();
		return 1;
	}
    
	//Now we need to add the parent structs to the structs that inherit from them
	for (size_t i = 0; i < StructsWithParents.Count; i++) {
		source_struct_type* SourceStruct = StructsWithParents.Ptr[i];
		meta_struct_type* ParentStruct = NULL;
		if (Hashmap_Find(&StructTypeMap, &SourceStruct->ParentStructName, &ParentStruct)) {
			meta_struct_type* Struct = SourceStruct->Struct;
			Struct->ParentStruct = ParentStruct;

			meta_variable_entry* FirstEntry = NULL;
			meta_variable_entry* LastEntry = NULL;

			for(meta_variable_entry* Variable = ParentStruct->FirstEntry; Variable; Variable = Variable->Next) {
				meta_variable_entry* NewVariable = Arena_Push_Struct(Arena, meta_variable_entry);
				NewVariable->Type = Variable->Type;
				NewVariable->Name = Variable->Name;
				NewVariable->DefaultValue = Variable->DefaultValue;
				NewVariable->IsPointer = Variable->IsPointer;
				NewVariable->IsArray = Variable->IsArray;
				NewVariable->Tags = Variable->Tags;
				NewVariable->IsFromParent = true;
				NewVariable->IsFromBase = Variable->IsFromBase;

				SLL_Push_Back(FirstEntry, LastEntry, NewVariable);
			}

			if(!Struct->FirstEntry) {
				Struct->FirstEntry = FirstEntry;
				Struct->LastEntry = LastEntry;
			} else {
				LastEntry->Next = Struct->FirstEntry;
				Struct->FirstEntry = FirstEntry;
			}
		} else {
			meta_struct_type* Struct = SourceStruct->Struct;
			size_t Line = SourceStruct->Token ? SourceStruct->Token->LineNumber : 0;
			Report_Error(SourceStruct->FilePath, Line, "Parent struct '%.*s' not found for '%.*s'",
				(int)SourceStruct->ParentStructName.Size, SourceStruct->ParentStructName.Ptr,
				(int)Struct->Name.Size, Struct->Name.Ptr);
		}
	}

	if (Has_Errors()) {
		Output_Errors();
		return 1;
	}

	meta_parser_process_info ProcessInfo = {
		.Structs = (meta_struct_type**)StructTypeMap.Values,
		.StructCount = StructTypeMap.ItemCount,
		.Unions = (meta_struct_type**)UnionTypeMap.Values,
		.UnionCount = UnionTypeMap.ItemCount,
		.Enums = (meta_enum_type**)EnumTypeMap.Values,
		.EnumCount = EnumTypeMap.ItemCount,
		.Functions = (meta_function_type**)FunctionTypeMap.Values,
		.FunctionCount = FunctionTypeMap.ItemCount
	};
    
	dynamic_meta_unit_array Units = Dynamic_Meta_Unit_Array_Init((allocator*)Arena);
	hashmap PathToIndex = Hashmap_Init((allocator*)Arena, sizeof(u32), sizeof(string), Hash_String, Compare_String);
	dynamic_u32_array Pending = Dynamic_U32_Array_Init((allocator*)Arena);

	for (size_t FileIndex = 0; FileIndex < MetaFiles.Count; FileIndex++) {
		u32 Index = Meta_Find_Or_Add_Unit(&Units, &PathToIndex, Arena, MetaFiles.Ptr[FileIndex]);
		if (!Units.Ptr[Index].Queued) {
			Units.Ptr[Index].Queued = true;
			Dynamic_U32_Array_Add(&Pending, Index);
		}
	}

	for (size_t PendingIndex = 0; PendingIndex < Pending.Count; PendingIndex++) {
		u32 Index = Pending.Ptr[PendingIndex];
		buffer Buffer = Read_Entire_File((allocator*)Arena, Units.Ptr[Index].Path);
		if (Buffer_Is_Empty(Buffer)) {
			Report_Error(Units.Ptr[Index].Path, 0, "Could not read meta file");
			Output_Errors();
			return 1;
		}

		string FileContent = String_From_Buffer(Buffer);
		if (!Meta_Parser_Begin(&Units.Ptr[Index].Parser, Units.Ptr[Index].Path, FileContent, Arena, &ProcessInfo)) {
			Output_Errors();
			return 1;
		}

		meta_include_path_array Includes = { 0 };
		if (!Meta_Parser_Collect_Includes(&Units.Ptr[Index].Parser, Arena, &Includes)) {
			Output_Errors();
			return 1;
		}

		for (size_t IncludeIndex = 0; IncludeIndex < Includes.Count; IncludeIndex++) {
			string Resolved;
			if (!Meta_Resolve_Include_Path(Arena, Units.Ptr[Index].Path, Includes.Ptr[IncludeIndex].LineNumber, Includes.Ptr[IncludeIndex].Path, IncludeDirs.Ptr, IncludeDirs.Count, &Resolved)) {
				Output_Errors();
				return 1;
			}

			u32 Dependency = Meta_Find_Or_Add_Unit(&Units, &PathToIndex, Arena, Resolved);
			Meta_Unit_Add_Dependency(Arena, &Units.Ptr[Index], Dependency);
			if (!Units.Ptr[Dependency].Queued) {
				Units.Ptr[Dependency].Queued = true;
				Dynamic_U32_Array_Add(&Pending, Dependency);
			}
		}
	}

	if (Has_Errors()) {
		Output_Errors();
		return 1;
	}

	meta_file_dependency* Dependencies = Arena_Push_Array(Arena, Units.Count, meta_file_dependency);
	for (size_t UnitIndex = 0; UnitIndex < Units.Count; UnitIndex++) {
		meta_unit* Unit = &Units.Ptr[UnitIndex];
		Dependencies[UnitIndex].Path = Unit->Path;
		Dependencies[UnitIndex].DependencyCount = Unit->DepCount;
		Dependencies[UnitIndex].Dependencies = Arena_Push_Array(Arena, Unit->DepCount, string);
		for (size_t DepIndex = 0; DepIndex < Unit->DepCount; DepIndex++) {
			Dependencies[UnitIndex].Dependencies[DepIndex] = Units.Ptr[Unit->Deps[DepIndex]].Path;
		}
	}

	u32* Order = Arena_Push_Array(Arena, Units.Count, u32);
	if (Units.Count && !Meta_Order_File_Dependencies(Arena, Dependencies, Units.Count, Order)) {
		Output_Errors();
		return 1;
	}

	for (size_t OrderIndex = 0; OrderIndex < Units.Count; OrderIndex++) {
		meta_unit* Unit = &Units.Ptr[Order[OrderIndex]];
		for (size_t DepIndex = 0; DepIndex < Unit->DepCount; DepIndex++) {
			if (!Meta_Parser_Import(&Unit->Parser, &Units.Ptr[Unit->Deps[DepIndex]].Parser)) {
				Output_Errors();
				return 1;
			}
		}

		if (Unit->Parser.Tokenizer && Unit->Parser.Tokenizer->Tokens.First) {
			if (!Meta_Parser_Evaluate(&Unit->Parser)) {
				Output_Errors();
				return 1;
			}
			Meta_Write_Generated_Files(Unit->Path, &Unit->Parser);
		}
	}

	Output_Errors();
	return Has_Errors() ? 1 : 0;
}