global hashmap G_MetaKeywordMap;
global hashmap G_MetaReplacementAttributeMap;
global hashmap G_MetaForLoopReplacementsMetadataMap;
global hashmap G_MetaForLoopFlagsMetadataMap;
global hashmap G_MetaPredicatesMap;
global hashmap G_MetaRoutinesMap;

function void Meta_Parser_Init_Globals(arena* Arena) {
	G_MetaKeywordMap = Hashmap_Init((allocator*)Arena, sizeof(meta_token_type), sizeof(string), Hash_String, Compare_String);
	G_MetaReplacementAttributeMap = Hashmap_Init((allocator*)Arena, sizeof(meta_token_flag), sizeof(string), Hash_String, Compare_String);
	G_MetaForLoopReplacementsMetadataMap = Hashmap_Init((allocator*)Arena, sizeof(meta_for_loop_replacement_metadata*), sizeof(string), Hash_String, Compare_String);
	G_MetaForLoopFlagsMetadataMap = Hashmap_Init((allocator*)Arena, sizeof(meta_for_loop_flags_metadata*), sizeof(string), Hash_String, Compare_String);
	G_MetaRoutinesMap = Hashmap_Init((allocator*)Arena, sizeof(meta_routine), sizeof(string), Hash_String, Compare_String);
	G_MetaPredicatesMap = Hashmap_Init((allocator*)Arena, sizeof(meta_predicate), sizeof(string), Hash_String, Compare_String);
    
	//Keywords
	string Keywords[] = {
		String_Lit("META_MACRO"),
		String_Lit("META_STRUCT"),
		String_Lit("META_VARIABLE"),
		String_Lit("META_FUNCTION"),
		String_Lit("META_EXPORT_FUNCTION"),
		String_Lit("META_INLINE_FUNCTION"),
		String_Lit("->"),
		String_Lit("META_FOR"),
		String_Lit("META_ENTRY_NAME"),
		String_Lit("META_ENTRY_TYPE"),
		String_Lit("META_GLOBALS"),
		String_Lit("META_IF"),
		String_Lit("META_ENUM"),
		String_Lit("META_ENUM_ENTRY"),
		String_Lit("META_ELSE"),
		String_Lit("META_ELIF"),
		String_Lit("META_INCLUDE")
	};
	meta_token_type KeywordsType[] = {
		META_TOKEN_TYPE_MACRO,
		META_TOKEN_TYPE_STRUCT,
		META_TOKEN_TYPE_VARIABLE_ENTRY,
		META_TOKEN_TYPE_FUNCTION,
		META_TOKEN_TYPE_EXPORT_FUNCTION,
		META_TOKEN_TYPE_INLINE_FUNCTION,
		META_TOKEN_TYPE_RETURN_ARROW,
		META_TOKEN_TYPE_FOR,
		META_TOKEN_TYPE_VARIABLE_ENTRY_NAME,
		META_TOKEN_TYPE_VARIABLE_ENTRY_TYPE,
		META_TOKEN_TYPE_GLOBAL,
		META_TOKEN_TYPE_IF,
		META_TOKEN_TYPE_ENUM,
		META_TOKEN_TYPE_ENUM_ENTRY,
		META_TOKEN_TYPE_ELSE,
		META_TOKEN_TYPE_ELIF,
		META_TOKEN_TYPE_INCLUDE
	};
	Static_Assert(Array_Count(Keywords) == Array_Count(KeywordsType));
	for (size_t i = 0; i < Array_Count(Keywords); i++) {
		Hashmap_Add(&G_MetaKeywordMap, &Keywords[i], &KeywordsType[i]);
	}
    
	//Replacement attributes
	string ReplacementAttributes[] = {
		String_Lit("pascal"),
		String_Lit("upper"),
		String_Lit("lower"),
		String_Lit("no_separator")
	};
	meta_token_flag ReplacementFlags[] = {
		META_TOKEN_FLAG_PASCAL,
		META_TOKEN_FLAG_UPPER,
		META_TOKEN_FLAG_LOWER,
		META_TOKEN_FLAG_NO_SEPARATOR
	};
	Static_Assert(Array_Count(ReplacementAttributes) == Array_Count(ReplacementFlags));
	for (size_t i = 0; i < Array_Count(ReplacementAttributes); i++) {
		Hashmap_Add(&G_MetaReplacementAttributeMap, &ReplacementAttributes[i], &ReplacementFlags[i]);
	}
    
	//For loop flags
	string ForLoopFlagsStr[] = {
		String_Lit("NoBraces"),
		String_Lit("NoParent"),
		String_Lit("NewLine")
	};
	meta_for_loop_flags_metadata ForLoopFlagsMetadata[] = {
		{ META_FOR_LOOP_NO_BRACE_FLAG, META_FOR_LOOP_SUPPORT_ALL },
		{ META_FOR_LOOP_NO_PARENT_FLAG, META_FOR_LOOP_SUPPORT_STRUCT },
		{ META_FOR_LOOP_NEW_LINE_FLAG, META_FOR_LOOP_SUPPORT_ALL }
	};
	Static_Assert(Array_Count(ForLoopFlagsMetadata) == Array_Count(ForLoopFlagsStr));
	for (size_t i = 0; i < Array_Count(ForLoopFlagsMetadata); i++) {
		meta_for_loop_flags_metadata* MetadataPtr = Arena_Push_Struct(Arena, meta_for_loop_flags_metadata);
		*MetadataPtr = ForLoopFlagsMetadata[i];
        
		Hashmap_Add(&G_MetaForLoopFlagsMetadataMap, &ForLoopFlagsStr[i], &MetadataPtr);
	}
    
	//For loop Replacement 
	string ForLoopReplacementsStr[] = {
		String_Lit("META_ENTRY_NAME"),
		String_Lit("META_ENTRY_TYPE"),
		String_Lit("META_ENTRY_SHORT_NAME"),
		String_Lit("META_ENTRY_SHORT_NAME_SUBSTR_CHAR"),
		String_Lit("META_GET_TAG_VALUE"),
		String_Lit("META_ENTRY_VARIABLE_TYPE"),
		String_Lit("META_ENTRY_TYPE_SUBSTR_CHAR"),
		String_Lit("META_ENTRY_TYPE_SUBSTR_LAST_CHAR"),
		String_Lit("META_ENTRY_TYPE_SUBSTR_AFTER_CHAR"),
		String_Lit("META_GET_TEMPLATE_TYPE"),
		String_Lit("META_GET_FUNCTION_RETURN_TYPE"),
		String_Lit("META_BASE_TYPE"),
		String_Lit("META_ENTRY_DEFAULT_VALUE"),
		String_Lit("META_COUNT"),
		String_Lit("META_MAX_TAG")
	};
	meta_for_loop_replacement_metadata ForLoopReplacementsMetadata[] = {
		{ META_FOR_LOOP_REPLACEMENT_ENTRY_NAME, META_FOR_LOOP_SUPPORT_ALL },
		{ META_FOR_LOOP_REPLACEMENT_ENTRY_TYPE, META_FOR_LOOP_SUPPORT_STRUCT },
		{ META_FOR_LOOP_REPLACEMENT_SHORT_ENTRY_NAME, META_FOR_LOOP_SUPPORT_ENUM },
		{ META_FOR_LOOP_REPLACEMENT_SHORT_NAME_SUBSTR_CHAR, META_FOR_LOOP_SUPPORT_ENUM },
		{ META_FOR_LOOP_REPLACEMENT_GET_TAG_VALUE, META_FOR_LOOP_SUPPORT_ALL },
		{ META_FOR_LOOP_REPLACEMENT_VARIABLE_TYPE, META_FOR_LOOP_SUPPORT_STRUCT },
		{ META_FOR_LOOP_REPLACEMENT_TYPE_SUBSTR_CHAR, META_FOR_LOOP_SUPPORT_STRUCT },
		{ META_FOR_LOOP_REPLACEMENT_TYPE_SUBSTR_LAST_CHAR, META_FOR_LOOP_SUPPORT_STRUCT },
		{ META_FOR_LOOP_REPLACEMENT_TYPE_SUBSTR_AFTER_CHAR, META_FOR_LOOP_SUPPORT_STRUCT },
		{ META_FOR_LOOP_REPLACEMENT_GET_TEMPLATE_TYPE, META_FOR_LOOP_SUPPORT_STRUCT },
		{ META_FOR_LOOP_REPLACEMENT_GET_FUNCTION_RETURN_TYPE, META_FOR_LOOP_SUPPORT_ALL },
		{ META_FOR_LOOP_REPLACEMENT_BASE_TYPE, META_FOR_LOOP_SUPPORT_ALL },
		{ META_FOR_LOOP_REPLACEMENT_ENTRY_DEFAULT_VALUE, META_FOR_LOOP_SUPPORT_ALL },
		/* Aggregates resolve a for-routine set; valid inside or outside META_FOR. */
		{ META_FOR_LOOP_REPLACEMENT_COUNT, META_FOR_LOOP_SUPPORT_ALL },
		{ META_FOR_LOOP_REPLACEMENT_MAX_TAG, META_FOR_LOOP_SUPPORT_ALL }
	};
	Static_Assert(Array_Count(ForLoopReplacementsMetadata) == Array_Count(ForLoopReplacementsStr));
	for (size_t i = 0; i < Array_Count(ForLoopReplacementsMetadata); i++) {
		meta_for_loop_replacement_metadata* MetadataPtr = Arena_Push_Struct(Arena, meta_for_loop_replacement_metadata);
		*MetadataPtr = ForLoopReplacementsMetadata[i];
		Hashmap_Add(&G_MetaForLoopReplacementsMetadataMap, &ForLoopReplacementsStr[i], &MetadataPtr);
	}
    
	//For loop routines
	string RoutinesStr[] = {
		String_Lit("META_GET_FUNCTIONS_WITH_TAG"),
		String_Lit("META_GET_STRUCTS_WITH_TAG"),
		String_Lit("META_GET_STRUCTS_WITH_PARENT"),
	};
	meta_routine Routines[] = {
		META_GET_FUNCTIONS_WITH_TAG,
		META_GET_STRUCTS_WITH_TAG,
		META_GET_STRUCTS_WITH_PARENT
	};
	Static_Assert(Array_Count(Routines) == Array_Count(RoutinesStr));
	Static_Assert(Array_Count(Routines) == META_ROUTINE_COUNT);
	for (size_t i = 0; i < Array_Count(Routines); i++) {
		Hashmap_Add(&G_MetaRoutinesMap, &RoutinesStr[i], &Routines[i]);
	}
    
	//If statement predicates
	string PredicatesStr[] = {
		String_Lit("META_CONTAINS_TAG"),
		String_Lit("META_NOT_CONTAINS_TAG"),
		String_Lit("META_IS_STRUCT"),
		String_Lit("META_IS_UNION"),
		String_Lit("META_IS_ENUM"),
		String_Lit("META_IS_ARRAY"),
		String_Lit("META_IS_TEMPLATE"),
		String_Lit("META_IS_TYPE"),
		String_Lit("META_IS_NOT_TYPE"),
		String_Lit("META_IS_NAME"),
		String_Lit("META_IS_NOT_NAME"),
		String_Lit("META_CONTAINS_TAG_VALUE"),
		String_Lit("META_NOT_CONTAINS_TAG_VALUE"),
		String_Lit("META_CONTAINS_ANY_TAG_VALUE"),
		String_Lit("META_IS_PARENT"),
		String_Lit("META_IS_NOT_PARENT"),
		String_Lit("META_IS_BASE"),
		String_Lit("META_IS_NOT_BASE"),
		String_Lit("META_TYPE_HAS_TAG_VALUE")
	};
	meta_predicate Predicates[] = {
		META_CONTAINS_TAG_PREDICATE,
		META_NOT_CONTAINS_TAG_PREDICATE,
		META_IS_STRUCT_PREDICATE,
		META_IS_UNION_PREDICATE,
		META_IS_ENUM_PREDICATE,
		META_IS_ARRAY_PREDICATE,
		META_IS_TEMPLATE_PREDICATE,
		META_IS_TYPE_PREDICATE,
		META_IS_NOT_TYPE_PREDICATE,
		META_IS_NAME_PREDICATE,
		META_IS_NOT_NAME_PREDICATE,
		META_CONTAINS_TAG_VALUE_PREDICATE,
		META_NOT_CONTAINS_TAG_VALUE_PREDICATE,
		META_CONTAINS_ANY_TAG_VALUE_PREDICATE,
		META_IS_PARENT_PREDICATE,
		META_IS_NOT_PARENT_PREDICATE,
		META_IS_BASE_PREDICATE,
		META_IS_NOT_BASE_PREDICATE,
		META_TYPE_HAS_TAG_VALUE_PREDICATE
	};
	Static_Assert(Array_Count(Predicates) == Array_Count(PredicatesStr));
	Static_Assert(Array_Count(Predicates) == META_PREDICATE_COUNT);
	for (size_t i = 0; i < Array_Count(Predicates); i++) {
		Hashmap_Add(&G_MetaPredicatesMap, &PredicatesStr[i], &Predicates[i]);
	}
}

function string Meta_Get_Enum_Value_Name(arena* Arena, meta_enum_type* Enum, meta_enum_entry* Entry) {
	if (Enum->IsTrueName) return Entry->Name;
    
	arena* Scratch = Scratch_Get();
	string EnumName = String_Upper_Case((allocator*)Scratch, Enum->Name);
	string Name = String_Upper_Case((allocator*)Scratch, Entry->Name);
	string Result = String_Format((allocator*)Arena, "%.*s_%.*s", EnumName.Size, EnumName.Ptr, Name.Size, Name.Ptr);
	Scratch_Release();
	return Result;
}

function inline b32 Meta_Parser_Is_Routine(string RoutineName, meta_routine* OutRoutine) {
	return Hashmap_Find(&G_MetaRoutinesMap, &RoutineName, OutRoutine);
}

function inline b32 Meta_Parser_Is_Struct(meta_parser* Parser, string StructName, meta_struct_type** OutStruct) {
	return Hashmap_Find(&Parser->StructMap, &StructName, OutStruct) ||
		Hashmap_Find(&Parser->ImportedStructMap, &StructName, OutStruct) ||
		Hashmap_Find(&Parser->StructInfoMap, &StructName, OutStruct);
}

function inline b32 Meta_Parser_Is_Union(meta_parser* Parser, string UnionName, meta_struct_type** OutUnion) {
	return Hashmap_Find(&Parser->UnionInfoMap, &UnionName, OutUnion);
}

function inline b32 Meta_Parser_Is_Global(meta_parser* Parser, string StructName, meta_struct_type** OutStruct) {
	return Hashmap_Find(&Parser->GlobalMap, &StructName, OutStruct) ||
		Hashmap_Find(&Parser->ImportedGlobalMap, &StructName, OutStruct);
}

function inline b32 Meta_Parser_Is_Enum(meta_parser* Parser, string EnumName, meta_enum_type** OutEnum) {
	return Hashmap_Find(&Parser->EnumMap, &EnumName, OutEnum) ||
		Hashmap_Find(&Parser->ImportedEnumMap, &EnumName, OutEnum) ||
		Hashmap_Find(&Parser->EnumInfoMap, &EnumName, OutEnum);
}

function size_t Meta_Parser_Collect_Function(hashmap* Map, string Name, meta_function_type** OutFunction, size_t Count) {
	for (size_t FunctionIndex = 0; FunctionIndex < Map->ItemCount; FunctionIndex++) {
		meta_function_type* Function = NULL;
		Hashmap_Get_Value(Map, FunctionIndex, &Function);
		if (!Function || !String_Equals(Function->Name, Name)) continue;
		if (Count == 0 && OutFunction) *OutFunction = Function;
		Count++;
	}
	return Count;
}

function size_t Meta_Parser_Count_Functions(meta_parser* Parser, string FunctionName, meta_function_type** OutFunction) {
	if (OutFunction) *OutFunction = NULL;
	size_t Count = 0;
	Count = Meta_Parser_Collect_Function(&Parser->FunctionMap, FunctionName, OutFunction, Count);
	Count = Meta_Parser_Collect_Function(&Parser->ImportedFunctionMap, FunctionName, OutFunction, Count);
	Count = Meta_Parser_Collect_Function(&Parser->FunctionInfoMap, FunctionName, OutFunction, Count);
	return Count;
}

function inline b32 Meta_Parser_Find_Macro(meta_parser* Parser, string MacroName, meta_macro** OutMacro) {
	return Hashmap_Find(&Parser->MacroMap, &MacroName, OutMacro) ||
		Hashmap_Find(&Parser->ImportedMacroMap, &MacroName, OutMacro);
}

function string Meta_Get_Enum_Value_Short_Name(arena* Arena, meta_enum_type* Enum, meta_enum_entry* Entry) {
	string Name = Entry->Name;
	if (Enum->IsTrueName) {
		size_t StartIndex = Enum->Name.Size;
		if (StartIndex < Entry->Name.Size && Entry->Name.Ptr[StartIndex] == '_') {
			StartIndex++;
		}
		Name = String_Substr(Entry->Name, StartIndex, Entry->Name.Size);
	}
	string Result = String_Pascal_Case((allocator*)Arena, Name);
	return Result;
}

function b32 Meta_Contains_Tag(meta_tag_list* Tags, string TagString) {
	for (meta_tag* Tag = Tags->First; Tag; Tag = Tag->Next) {
		if (String_Equals(TagString, Tag->Name)) {
			return true;
		}
	}
	return false;
}

function string Meta_Strip_One_Pointer(string Type);

function meta_for_loop_entry* Meta_Current_For_Entry(meta_for_loop_context_stack* Stack) {
	if (!Stack || !Stack->CurrentContext) return NULL;
	return Stack->CurrentContext->CurrentEntry;
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Tag_Predicate) {
	meta_for_loop_entry* Entry = Meta_Current_For_Entry(ForLoopStack);
	if (Parameters.Count == 0) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_CONTAINS_TAG expected 1 or 2 parameters, got 0");
		return false;
	}
	// Two arguments are a type and a tag on that struct or enum. attachment* checks attachment.
	if (Parameters.Count == 2) {
		string Base = Meta_Strip_One_Pointer(Parameters.First->String);
		string TagName = Parameters.First->Next->String;
		meta_struct_type* Struct = NULL;
		if (Meta_Parser_Is_Struct(Parser, Base, &Struct)) {
			return Meta_Contains_Tag(&Struct->Tags, TagName);
		}
		meta_enum_type* Enum = NULL;
		if (Meta_Parser_Is_Enum(Parser, Base, &Enum)) {
			return Meta_Contains_Tag(&Enum->Tags, TagName);
		}
		return false;
	}

	if (!Entry) return false;
	for (string_entry* Parameter = Parameters.First; Parameter; Parameter = Parameter->Next) {
		if (Meta_Contains_Tag(&Entry->Tags, Parameter->String)) {
			return true;
		}
	}
	return false;
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Not_Contains_Tag_Predicate) {
	if (Parameters.Count == 0) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_NOT_CONTAINS_TAG expected 1 or 2 parameters, got 0");
		return false;
	}
	return !Meta_Parser_Contains_Tag_Predicate(Parser, ForLoopStack, Parameters, LineNumber);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Struct_Predicate) {
	meta_struct_type* StructType;
	if(Parameters.Count != 1) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_STRUCT expected 1 parameter, got %d", (int)Parameters.Count);
		return false;
	}
	return Meta_Parser_Is_Struct(Parser, Parameters.First->String, &StructType);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Union_Predicate) {
	meta_struct_type* StructType;
	if(Parameters.Count != 1) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_UNION expected 1 parameter, got %d", (int)Parameters.Count);
		return false;
	}
	return Meta_Parser_Is_Union(Parser, Parameters.First->String, &StructType);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Enum_Predicate) {
	meta_enum_type* EnumType;
	if(Parameters.Count != 1) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_ENUM expected 1 parameter, got %d", (int)Parameters.Count);
		return false;
	}
	return Meta_Parser_Is_Enum(Parser, Parameters.First->String, &EnumType);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Array_Predicate) {
	if (Parameters.Count != 0) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_ARRAY expected 0 parameters, got %d", (int)Parameters.Count);
		return false;
	}
	meta_for_loop_entry* Entry = Meta_Current_For_Entry(ForLoopStack);
	return Entry && Entry->IsArray;
}

function b32 Meta_Type_Is_Template(string Type, string TemplateName) {
	if (!String_Starts_With(Type, TemplateName)) return false;
	if (Type.Size <= TemplateName.Size) return false;
	return Type.Ptr[TemplateName.Size] == '<';
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Template_Predicate) {
	if (Parameters.Count != 2) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_TEMPLATE expected 2 parameters, got %d", (int)Parameters.Count);
		return false;
	}

	string Type = Parameters.First->String;
	string TemplateName = Parameters.First->Next->String;
	return Meta_Type_Is_Template(Type, TemplateName);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Type_Predicate) {
	if (Parameters.Count != 2) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_TYPE expected 2 parameters, got %d", (int)Parameters.Count);
		return false;
	}
	return String_Equals(Parameters.First->String, Parameters.First->Next->String);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Not_Type_Predicate) {
	if (Parameters.Count != 2) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_NOT_TYPE expected 2 parameters, got %d", (int)Parameters.Count);
		return false;
	}
	return !String_Equals(Parameters.First->String, Parameters.First->Next->String);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Name_Predicate) {
	if (Parameters.Count != 2) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_NAME expected 2 parameters, got %d", (int)Parameters.Count);
		return false;
	}
	return String_Equals(Parameters.First->String, Parameters.First->Next->String);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Not_Name_Predicate) {
	if (Parameters.Count != 2) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_NOT_NAME expected 2 parameters, got %d", (int)Parameters.Count);
		return false;
	}
	return !String_Equals(Parameters.First->String, Parameters.First->Next->String);
}

function b32 Meta_Entry_Type_Matches(meta_for_loop_entry* Entry, string Type) {
	return Entry && String_Equals(Entry->Type, Type);
}

function b32 Meta_Tags_Have_Value(meta_tag_list* Tags, string TagName, string TagValue) {
	for (meta_tag* Tag = Tags->First; Tag; Tag = Tag->Next) {
		if (!String_Equals(TagName, Tag->Name)) continue;
		for (meta_tag_value* Value = Tag->Values.First; Value; Value = Value->Next) {
			if (String_Equals(TagValue, Value->Value)) return true;
		}
		return false;
	}
	return false;
}

function b32 Meta_Entry_Has_Tag_Value(meta_for_loop_entry* Entry, string Type, string TagName, string TagValue) {
	if (!Meta_Entry_Type_Matches(Entry, Type)) return false;
	return Meta_Tags_Have_Value(&Entry->Tags, TagName, TagValue);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Tag_Value_Predicate) {
	meta_for_loop_entry* Entry = Meta_Current_For_Entry(ForLoopStack);
	if (Parameters.Count == 2) {
		if (!Entry) return false;
		return Meta_Tags_Have_Value(&Entry->Tags, Parameters.First->String, Parameters.First->Next->String);
	}
	if (Parameters.Count != 3) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_CONTAINS_TAG_VALUE expected 2 or 3 parameters, got %d", (int)Parameters.Count);
		return false;
	}

	string Type = Parameters.First->String;
	string TagName = Parameters.First->Next->String;
	string TagValue = Parameters.First->Next->Next->String;
	return Meta_Entry_Has_Tag_Value(Entry, Type, TagName, TagValue);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Not_Tag_Value_Predicate) {
	meta_for_loop_entry* Entry = Meta_Current_For_Entry(ForLoopStack);
	if (Parameters.Count == 2) {
		if (!Entry) return true;
		return !Meta_Tags_Have_Value(&Entry->Tags, Parameters.First->String, Parameters.First->Next->String);
	}
	if (Parameters.Count != 3) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_NOT_CONTAINS_TAG_VALUE expected 2 or 3 parameters, got %d", (int)Parameters.Count);
		return false;
	}

	string Type = Parameters.First->String;
	string TagName = Parameters.First->Next->String;
	string TagValue = Parameters.First->Next->Next->String;
	return !Meta_Entry_Has_Tag_Value(Entry, Type, TagName, TagValue);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Any_Tag_Value_Predicate) {
	meta_for_loop_entry* Entry = Meta_Current_For_Entry(ForLoopStack);
	if (Parameters.Count != 2) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_CONTAINS_ANY_TAG_VALUE expected 2 parameters, got %d", (int)Parameters.Count);
		return false;
	}

	string Type = Parameters.First->String;
	string TagName = Parameters.First->Next->String;
	if (!Meta_Entry_Type_Matches(Entry, Type)) return false;

	for (meta_tag* Tag = Entry->Tags.First; Tag; Tag = Tag->Next) {
		if (String_Equals(TagName, Tag->Name) && Tag->Values.Count > 0) return true;
	}
	return false;
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Parent_Predicate) {
	if (Parameters.Count != 0) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_PARENT expected 0 parameters, got %d", (int)Parameters.Count);
		return false;
	}
	meta_for_loop_entry* Entry = Meta_Current_For_Entry(ForLoopStack);
	return Entry && Entry->IsFromParent;
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Not_Parent_Predicate) {
	if (Parameters.Count != 0) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_NOT_PARENT expected 0 parameters, got %d", (int)Parameters.Count);
		return false;
	}
	meta_for_loop_entry* Entry = Meta_Current_For_Entry(ForLoopStack);
	return Entry && !Entry->IsFromParent;
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Base_Predicate) {
	if (Parameters.Count != 0) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_BASE expected 0 parameters, got %d", (int)Parameters.Count);
		return false;
	}
	meta_for_loop_entry* Entry = Meta_Current_For_Entry(ForLoopStack);
	return Entry && Entry->IsFromBase;
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Contains_Is_Not_Base_Predicate) {
	if (Parameters.Count != 0) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_IS_NOT_BASE expected 0 parameters, got %d", (int)Parameters.Count);
		return false;
	}
	meta_for_loop_entry* Entry = Meta_Current_For_Entry(ForLoopStack);
	return Entry && !Entry->IsFromBase;
}

function string Meta_Strip_One_Pointer(string Type) {
	Type = String_Trim_Whitespace(Type);
	if (Type.Size && Type.Ptr[Type.Size - 1] == '*') {
		Type.Size--;
		Type = String_Trim_Whitespace(Type);
	}
	return Type;
}

function meta_tag* Meta_Find_Tag(meta_tag_list* Tags, string Name) {
	for (meta_tag* Tag = Tags->First; Tag; Tag = Tag->Next) {
		if (String_Equals(Name, Tag->Name)) return Tag;
	}
	return NULL;
}

function string Meta_Parser_Get_Tag_Value(meta_tag_list Tags, string Name);

function b32 Meta_Try_Get_Struct_Tag_Value(meta_parser* Parser, string Type, string TagName, size_t LineNumber, string* OutValue) {
	string Base = Meta_Strip_One_Pointer(Type);
	if (String_Is_Empty(Base)) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_GET_TAG_VALUE expected a type");
		return false;
	}

	meta_struct_type* Struct = NULL;
	if (!Meta_Parser_Is_Struct(Parser, Base, &Struct)) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "Type '%.*s' is not a struct", (int)Base.Size, Base.Ptr);
		return false;
	}

	meta_tag* Tag = Meta_Find_Tag(&Struct->Tags, TagName);
	if (!Tag) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "Could not find tag '%.*s' on struct '%.*s'",
			(int)TagName.Size, TagName.Ptr, (int)Base.Size, Base.Ptr);
		return false;
	}
	if (!Tag->Values.First || String_Is_Empty(Tag->Values.First->Value)) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "Tag '%.*s' on struct '%.*s' has no value",
			(int)TagName.Size, TagName.Ptr, (int)Base.Size, Base.Ptr);
		return false;
	}

	*OutValue = Tag->Values.First->Value;
	return true;
}

function b32 Meta_Type_Has_Tag_Value(meta_parser* Parser, string Type, string TagName) {
	string Base = Meta_Strip_One_Pointer(Type);
	if (String_Is_Empty(Base)) return false;

	meta_struct_type* Struct = NULL;
	if (!Meta_Parser_Is_Struct(Parser, Base, &Struct)) return false;

	meta_tag* Tag = Meta_Find_Tag(&Struct->Tags, TagName);
	if (!Tag || !Tag->Values.First) return false;
	return !String_Is_Empty(Tag->Values.First->Value);
}

function META_PARSER_PREDICATE_DEFINE(Meta_Parser_Type_Has_Tag_Value_Predicate) {
	if (Parameters.Count != 2) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "META_TYPE_HAS_TAG_VALUE expected 2 parameters, got %d", (int)Parameters.Count);
		return false;
	}
	return Meta_Type_Has_Tag_Value(Parser, Parameters.First->String, Parameters.First->Next->String);
}

function meta_parser_predicate_func* Meta_Parser_Get_Predicate(string PredicateName) {
	meta_predicate Predicate = (meta_predicate)-1;
	if (!Hashmap_Find(&G_MetaPredicatesMap, &PredicateName, &Predicate)) {
		return NULL;
	}
    
	local meta_parser_predicate_func* MetaPredicates[] = {
		Meta_Parser_Contains_Tag_Predicate,
		Meta_Parser_Not_Contains_Tag_Predicate,
		Meta_Parser_Contains_Is_Struct_Predicate,
		Meta_Parser_Contains_Is_Union_Predicate,
		Meta_Parser_Contains_Is_Enum_Predicate,
		Meta_Parser_Contains_Is_Array_Predicate,
		Meta_Parser_Contains_Is_Template_Predicate,
		Meta_Parser_Contains_Is_Type_Predicate,
		Meta_Parser_Contains_Is_Not_Type_Predicate,
		Meta_Parser_Contains_Is_Name_Predicate,
		Meta_Parser_Contains_Is_Not_Name_Predicate,
		Meta_Parser_Contains_Tag_Value_Predicate,
		Meta_Parser_Contains_Not_Tag_Value_Predicate,
		Meta_Parser_Contains_Any_Tag_Value_Predicate,
		Meta_Parser_Contains_Is_Parent_Predicate,
		Meta_Parser_Contains_Is_Not_Parent_Predicate,
		Meta_Parser_Contains_Is_Base_Predicate,
		Meta_Parser_Contains_Is_Not_Base_Predicate,
		Meta_Parser_Type_Has_Tag_Value_Predicate
	};
	Static_Assert(Array_Count(MetaPredicates) == META_PREDICATE_COUNT);
	Assert(Predicate < META_PREDICATE_COUNT);
	return MetaPredicates[Predicate];
}

function meta_token* Meta_Allocate_Token(meta_tokenizer* Tokenizer, u32 Type) {
	meta_token* Token = Tokenizer->FreeTokens;
	if (Token) SLL_Pop_Front(Tokenizer->FreeTokens);
	else Token = Arena_Push_Struct_No_Clear(Tokenizer->Arena, meta_token);
	Memory_Clear(Token, sizeof(meta_token));
	
	Token->Type = (meta_token_type)Type;
	if (Type < 256) {
		Token->Identifier = String_Copy((allocator*)Tokenizer->Arena, Make_String((const char*)&Type, 1));
	}
	return Token;
}

function void Meta_Add_Token(meta_tokenizer* Tokenizer, meta_token_type Type, size_t c0, size_t c1, size_t LineNumber) {
	meta_token* Token = Meta_Allocate_Token(Tokenizer, Type);
	Token->Identifier = String_Copy((allocator*)Tokenizer->Arena, String_Substr(Tokenizer->Content, c0, c1));
	Token->LeadingWhitespace = Tokenizer->PendingLeadingWhitespace;
	Tokenizer->PendingLeadingWhitespace = String_Empty();
	Token->c0 = c0;
	Token->LineNumber = LineNumber;
	DLL_Push_Back(Tokenizer->Tokens.First, Tokenizer->Tokens.Last, Token);
	Tokenizer->Tokens.Count++;
}

function void Meta_Tokenizer_Capture_Whitespace(meta_tokenizer* Tokenizer) {
	sstream_reader* Stream = &Tokenizer->Stream;
	size_t StartIndex = SStream_Reader_Get_Index(Stream);
	SStream_Reader_Eat_Whitespace(Stream);
	size_t EndIndex = SStream_Reader_Get_Index(Stream);
	if (EndIndex > StartIndex) {
		string Captured = String_Copy((allocator*)Tokenizer->Arena, String_Substr(Tokenizer->Content, StartIndex, EndIndex));
		if (String_Is_Empty(Tokenizer->PendingLeadingWhitespace)) {
			Tokenizer->PendingLeadingWhitespace = Captured;
		} else {
			Tokenizer->PendingLeadingWhitespace = String_Concat((allocator*)Tokenizer->Arena, Tokenizer->PendingLeadingWhitespace, Captured);
		}
	}
}

function void Meta_Copy_Token_Fields(meta_token* Dst, meta_token* Src) {
	Dst->LineNumber = Src->LineNumber;
	Dst->Identifier = Src->Identifier;
	Dst->LeadingWhitespace = Src->LeadingWhitespace;
	Dst->Flags = Src->Flags;
	Dst->Parameters = Src->Parameters;
	Dst->StackUpwardOffset = Src->StackUpwardOffset;
	Dst->c0 = Src->c0;
}

function string Meta_Strip_Leading_Newlines(string Whitespace) {
	size_t Index = 0;
	while (Index < Whitespace.Size && (Whitespace.Ptr[Index] == '\n' || Whitespace.Ptr[Index] == '\r')) {
		Index++;
	}
	// Also drop indent that belonged to the stripped newline break; keep only
	// horizontal spacing that was meant for same-line layout (none after newlines).
	while (Index < Whitespace.Size && (Whitespace.Ptr[Index] == ' ' || Whitespace.Ptr[Index] == '\t')) {
		Index++;
	}
	return String_Substr(Whitespace, Index, Whitespace.Size);
}

function void Meta_Tokens_Append_List(meta_token_list* Dst, meta_token_list* Src) {
	if (!Src->Count) return;
	if (!Dst->Count) {
		Dst->First = Src->First;
		Dst->Last = Src->Last;
		Dst->Count = Src->Count;
		return;
	}
	Dst->Last->Next = Src->First;
	Src->First->Prev = Dst->Last;
	Dst->Last = Src->Last;
	Dst->Count += Src->Count;
}

function inline void Meta_Add_Token_Char(meta_tokenizer* Tokenizer, sstream_char Char) {
	Meta_Add_Token(Tokenizer, (meta_token_type)Char.Char, Char.Index, Char.Index + 1, Char.LineIndex);
}

function void Meta_Tokenizer_Begin_Identifier(meta_tokenizer* Tokenizer) {
	sstream_char Char = SStream_Reader_Consume_Char(&Tokenizer->Stream);
	if (!Tokenizer->BeginIdentifier) {
		Tokenizer->StartIdentifierChar = Char;
		Tokenizer->BeginIdentifier = true;
	}
}

function void Meta_Tokenizer_End_Identifier(meta_tokenizer* Tokenizer) {
	if (Tokenizer->BeginIdentifier) {
		size_t Index = SStream_Reader_Get_Index(&Tokenizer->Stream);
		Meta_Add_Token(Tokenizer, META_TOKEN_TYPE_IDENTIFIER, Tokenizer->StartIdentifierChar.Index, Index, Tokenizer->StartIdentifierChar.LineIndex);
		Tokenizer->BeginIdentifier = false;
	}
}

function void Meta_Tokens_Replace(meta_token_list* ReplaceList, meta_token_list* InsertLink) {
	InsertLink->First->Prev = ReplaceList->First->Prev;
	InsertLink->Last->Next = ReplaceList->Last->Next;
    
	if (ReplaceList->First->Prev) {
		ReplaceList->First->Prev->Next = InsertLink->First;
	}
    
	if (ReplaceList->Last->Next) {
		ReplaceList->Last->Next->Prev = InsertLink->Last;
	}
    
	ReplaceList->First->Prev = NULL;
	ReplaceList->First->Next = NULL;
}

function void Meta_Tokens_Free(meta_tokenizer* Tokenizer, meta_token_list* FreeList) {
	meta_token* TokenToFree = FreeList->First;
	
	while (TokenToFree) {
		meta_token* TokenToDelete = TokenToFree;
		TokenToFree = TokenToFree->Next;
        
		TokenToDelete->Next = NULL;
		TokenToDelete->Prev = NULL;
		SLL_Push_Front(Tokenizer->FreeTokens, TokenToDelete);
		if (FreeList->Last->Next == TokenToFree) {
			break;
		}
	}
}

function inline b32 Meta_Check_Token(meta_token* Token, u32 Type) {
	return Token && Token->Type == (meta_token_type)Type;
}

function meta_token* Meta_Add_Replacement_Token(meta_tokenizer* Tokenizer, meta_token* Token);

function void Meta_Unlink_Token(meta_token* Token) {
	if (Token->Prev) Token->Prev->Next = Token->Next;
	if (Token->Next) Token->Next->Prev = Token->Prev;
	Token->Next = NULL;
	Token->Prev = NULL;
}

function b32 Meta_Parse_Replacement_Arguments(meta_tokenizer* Tokenizer, meta_token** TokenIterInOut, meta_replacement_arg_list* Arguments) {
	meta_token* Token = *TokenIterInOut;
	Memory_Clear(Arguments, sizeof(meta_replacement_arg_list));

	while (Token && Token->Type != ')') {
		meta_replacement_arg* Arg = Arena_Push_Struct(Tokenizer->Arena, meta_replacement_arg);

		if (Token->Type == '$') {
			if (!Token->Next || Token->Next->Type != '{') {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "Expected '${' in replacement argument");
				return false;
			}

			meta_token* Nested = Meta_Add_Replacement_Token(Tokenizer, Token);
			if (!Nested) return false;

			meta_token* After = Nested->Next;
			Meta_Unlink_Token(Nested);
			Arg->Replacement = Nested;
			Token = After;
		} else if (Meta_Check_Token(Token, META_TOKEN_TYPE_IDENTIFIER)) {
			Arg->Value = String_Copy((allocator*)Tokenizer->Arena, Token->Identifier);
			Token = Token->Next;
		} else {
			Report_Error(Tokenizer->FilePath, Token->LineNumber, "Expected identifier or replacement in replacement argument");
			return false;
		}

		SLL_Push_Back(Arguments->First, Arguments->Last, Arg);
		Arguments->Count++;

		if (Meta_Check_Token(Token, ')')) {
			break;
		}

		if (!Meta_Check_Token(Token, ',')) {
			size_t LineNumber = Token ? Token->LineNumber : (*TokenIterInOut)->LineNumber;
			Report_Error(Tokenizer->FilePath, LineNumber, "Expected ',' after replacement argument");
			return false;
		}

		Token = Token->Next;
	}

	if (!Meta_Check_Token(Token, ')')) {
		size_t LineNumber = Token ? Token->LineNumber : (*TokenIterInOut)->LineNumber;
		Report_Error(Tokenizer->FilePath, LineNumber, "Expected ')' after replacement arguments");
		return false;
	}

	*TokenIterInOut = Token;
	return true;
}

function meta_token* Meta_Add_Replacement_Token(meta_tokenizer* Tokenizer, meta_token* Token) {
	Assert(Token->Type == '$' && Token->Next->Type == '{');
	meta_token* ReplacementToken = Meta_Allocate_Token(Tokenizer, META_TOKEN_TYPE_REPLACEMENT);
	ReplacementToken->LineNumber = Token->LineNumber;
	ReplacementToken->LeadingWhitespace = Token->LeadingWhitespace;
	
	//Check if the character before the replacement token is apart of the same 
	//string 
    
	size_t StartIndex = Token->c0;
	Assert(Token->c0 && Token->Prev);
	if (!Is_Whitespace(Tokenizer->Content.Ptr[StartIndex-1]) && Token->Prev->Type == META_TOKEN_TYPE_IDENTIFIER) {
		ReplacementToken->Flags |= META_TOKEN_FLAG_HAS_PREV_IDENTIFIER;
	}
	
	meta_token* StartReplacementToken = Token;
	meta_token* EndReplacementToken = NULL;
	meta_token* TokenIter = StartReplacementToken->Next->Next;
    
	b32 StartedIdentifier = false;
	b32 GotAttributes = false;
	b32 GotParameters = false;
	b32 GotStackUpwardOffset = false;
	while (!EndReplacementToken && TokenIter) {
		switch (TokenIter->Type) {
			case META_TOKEN_TYPE_IDENTIFIER: {
				if (StartedIdentifier) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Unexpected token '%.*s' in replacement", (int)TokenIter->Identifier.Size, TokenIter->Identifier.Ptr);
					return NULL;
				}
				ReplacementToken->Identifier = String_Copy((allocator*)Tokenizer->Arena, TokenIter->Identifier);
				StartedIdentifier = true;
			} break;
            
			case '(': {
				if (!StartedIdentifier) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement expected a name before '('");
					return NULL;
				}
				if (GotParameters) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement already has parameters");
					return NULL;
				}
				if (GotAttributes || GotStackUpwardOffset) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement parameters must come before attributes and the stack offset");
					return NULL;
				}
				TokenIter = TokenIter->Next;
				meta_replacement_arg_list Arguments = { 0 };
				if (!Meta_Parse_Replacement_Arguments(Tokenizer, &TokenIter, &Arguments)) {
					return NULL;
				}

				ReplacementToken->Parameters = Arguments;
				GotParameters = true;
			} break;
            
			case ':': {
				if (!StartedIdentifier) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement expected a name before ':'");
					return NULL;
				}
                
				if (!TokenIter->Next) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement expected an attribute after ':'");
					return NULL;
				}
                
				TokenIter = TokenIter->Next;
				if (TokenIter->Type != META_TOKEN_TYPE_IDENTIFIER) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement expected an attribute name after ':'");
					return NULL;
				}
                
				string AttributeTokenStr = TokenIter->Identifier;
                
				meta_token_flag AttributeFlag;
				if (Hashmap_Find(&G_MetaReplacementAttributeMap, &AttributeTokenStr, &AttributeFlag)) {
					ReplacementToken->Flags |= AttributeFlag;
					GotAttributes = true;
				} else {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Invalid replacement attribute '%.*s'", (int)AttributeTokenStr.Size, AttributeTokenStr.Ptr);
					return NULL;
				}
			} break;
            
			case '-': {
				if (!StartedIdentifier) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement expected a name before the stack offset");
					return NULL;
				}
				if (GotStackUpwardOffset) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement already has a stack offset");
					return NULL;
				}
				if (GotAttributes) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement stack offset must come before attributes");
					return NULL;
				}
                
				if (!TokenIter->Next) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement expected an integer stack offset after '-'");
					return NULL;
				}
                
				TokenIter = TokenIter->Next;
				if (TokenIter->Type != META_TOKEN_TYPE_IDENTIFIER) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement expected an integer stack offset after '-'");
					return NULL;
				}
                
				s64 StackUpwardOffset;
				if (!Try_Parse_S64(TokenIter->Identifier, &StackUpwardOffset) || StackUpwardOffset < 0) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement stack offset '%.*s' is not a non-negative integer", (int)TokenIter->Identifier.Size, TokenIter->Identifier.Ptr);
					return NULL;
				}
                
				ReplacementToken->StackUpwardOffset = (size_t)StackUpwardOffset;
				GotStackUpwardOffset = true;
			} break;
            
			case '}': {
				if (!StartedIdentifier) {
					Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Replacement expected a name");
					return NULL;
				}
                
				EndReplacementToken = TokenIter;
			} break;
            
			default: {
				Report_Error(Tokenizer->FilePath, TokenIter->LineNumber, "Unexpected token '%.*s' in replacement", (int)TokenIter->Identifier.Size, TokenIter->Identifier.Ptr);
				return NULL;
			} break;
		}
        
		TokenIter = TokenIter->Next;
	}
    
	if (!EndReplacementToken) {
		Report_Error(Tokenizer->FilePath, Token->LineNumber, "Missing '}' to end replacement");
		return NULL;
	}
	size_t EndIndex = EndReplacementToken->c0 + EndReplacementToken->Identifier.Size;
    
	//Check if the character after the replacement token is apart of the same 
	//string 
	if (EndReplacementToken->Next && EndReplacementToken->Next->Type == META_TOKEN_TYPE_IDENTIFIER &&
		!Is_Whitespace(Tokenizer->Content.Ptr[EndIndex])) {
		ReplacementToken->Flags |= META_TOKEN_FLAG_HAS_NEXT_IDENTIFIER;
	}
    
	meta_token_list InsertList = { ReplacementToken, ReplacementToken };
	meta_token_list ReplaceList = { StartReplacementToken, EndReplacementToken };
	Meta_Tokens_Replace(&ReplaceList, &InsertList);
	Meta_Tokens_Free(Tokenizer, &ReplaceList);
    
	return ReplacementToken;
}

function meta_token* Meta_Tokenizer_Glue_Operator(meta_tokenizer* Tokenizer, meta_token* Token, u32 RightType, meta_token_type GluedType, string Text) {
	if (!Token->Next || Token->Next->Type != (meta_token_type)RightType) return Token;
	if (!String_Is_Empty(Token->Next->LeadingWhitespace)) return Token;

	meta_token* Glued = Meta_Allocate_Token(Tokenizer, GluedType);
	Glued->Identifier = Text;
	Glued->LeadingWhitespace = Token->LeadingWhitespace;
	Glued->LineNumber = Token->LineNumber;
	Glued->c0 = Token->c0;

	if (Tokenizer->Tokens.First == Token) {
		Tokenizer->Tokens.First = Glued;
	}
	if (Tokenizer->Tokens.Last == Token->Next) {
		Tokenizer->Tokens.Last = Glued;
	}
	Tokenizer->Tokens.Count--;

	meta_token_list InsertList = { Glued, Glued };
	meta_token_list ReplaceList = { Token, Token->Next };
	Meta_Tokens_Replace(&ReplaceList, &InsertList);
	Meta_Tokens_Free(Tokenizer, &ReplaceList);
	return Glued;
}

function b32 Meta_Parser_Generate_Tokens(meta_tokenizer* Tokenizer, arena* Arena, string Content) {
	Tokenizer->Arena = Arena;
	Tokenizer->Content = Content;
	Tokenizer->Stream = SStream_Reader_Begin(Content);
    
	sstream_reader* Stream = &Tokenizer->Stream;
	while (SStream_Reader_Is_Valid(Stream)) {
		sstream_char Char = SStream_Reader_Peek_Char(Stream);
		switch (Char.Char) {
			case '(':
			case ')':
			case '{':
			case '}':
			case ',':
			case ':':
			case ';':
			case '$':
			case '=':
			case '-':
			case '<':
			case '>':
			case '|':
			case '&':
			case '!':
			{
				Meta_Tokenizer_End_Identifier(Tokenizer);
				Meta_Add_Token_Char(Tokenizer, SStream_Reader_Consume_Char(Stream));
			} break;
            
			case '/': {
				Meta_Tokenizer_End_Identifier(Tokenizer);
				SStream_Reader_Consume_Char(Stream);
                
				b32 IsComment = false;
				if (SStream_Reader_Is_Valid(Stream)) {
					sstream_char NextChar = SStream_Reader_Peek_Char(Stream);
					if (NextChar.Char == '/' && NextChar.LineIndex == Char.LineIndex) {
						//Single line comment. Drop whitespace that belonged to the
						//comment line and keep a newline for the following token.
						IsComment = true;
						Tokenizer->PendingLeadingWhitespace = String_Lit("\n");
						SStream_Reader_Skip_Line(Stream);
						Meta_Tokenizer_Capture_Whitespace(Tokenizer);
					}
                    
					if (NextChar.Char == '*') {
						//Multi line comment
                        
						IsComment = true;
						b32 FinishedComment = false;
						while (SStream_Reader_Is_Valid(Stream) && !FinishedComment) {
							sstream_char CommentChar = SStream_Reader_Consume_Char(Stream);
							if (CommentChar.Char == '*') {
								sstream_char EndChar = SStream_Reader_Peek_Char(Stream);
								if (EndChar.Char == '/') {
									SStream_Reader_Consume_Char(Stream);
									FinishedComment = true;
								}
							}
						}
                        
						if (!FinishedComment) {
							Report_Error(Tokenizer->FilePath, Char.LineIndex, "Unexpected end of multi line comment");
							return false;
						}

						Tokenizer->PendingLeadingWhitespace = String_Empty();
						Meta_Tokenizer_Capture_Whitespace(Tokenizer);
					}
				}
                
				if (!IsComment) {
					Meta_Add_Token_Char(Tokenizer, Char);
				}
                
			} break;
            
			default: {
				if (Is_Whitespace(Char.Char)) {
					Meta_Tokenizer_End_Identifier(Tokenizer);
					Meta_Tokenizer_Capture_Whitespace(Tokenizer);
				} else {
					Meta_Tokenizer_Begin_Identifier(Tokenizer);
				}
			} break;
		}
	}
	Meta_Tokenizer_End_Identifier(Tokenizer);
    
	for (meta_token* Token = Tokenizer->Tokens.First; Token; Token = Token->Next) {
		if (Token->Type == META_TOKEN_TYPE_IDENTIFIER) {
			meta_token_type Type;
			if (Hashmap_Find(&G_MetaKeywordMap, &Token->Identifier, &Type)) {
				Token->Type = Type;
			} else {
				if (Token->Identifier.Ptr[0] == '#') {
					Token->Type = META_TOKEN_TYPE_PREPROCESSOR;
				}
			}
		}
        
		if (Token->Type == '-') {
			if (Token->Next && Token->Next->Type == '>') {
				meta_token* ReplacementToken = Meta_Allocate_Token(Tokenizer, META_TOKEN_TYPE_RETURN_ARROW);
				ReplacementToken->Identifier = String_Lit("->");
				ReplacementToken->LeadingWhitespace = Token->LeadingWhitespace;
				ReplacementToken->LineNumber = Token->LineNumber;
				ReplacementToken->c0 = Token->c0;
                
				meta_token_list InsertList = { ReplacementToken, ReplacementToken };
				meta_token_list ReplaceList = { Token, Token->Next };
				Meta_Tokens_Replace(&ReplaceList, &InsertList);
				Meta_Tokens_Free(Tokenizer, &ReplaceList);
				Token = ReplacementToken;
			}
		}

		if (Token->Type == '|') {
			Token = Meta_Tokenizer_Glue_Operator(Tokenizer, Token, '|', META_TOKEN_TYPE_LOG_OR, String_Lit("||"));
		}

		if (Token->Type == '&') {
			Token = Meta_Tokenizer_Glue_Operator(Tokenizer, Token, '&', META_TOKEN_TYPE_LOG_AND, String_Lit("&&"));
		}
        
		if (Token->Type == '$') {
			if (Token->Next && Token->Next->Type == '{') {
				Token = Meta_Add_Replacement_Token(Tokenizer, Token);
				if (!Token) {
					return false;
				}
			}
		}
	}
    
	return true;
}

function meta_token_iter Meta_Begin_Simple_Token_Iter(meta_token* Token) {
	meta_token_iter Result = { 0 };
	Result.Token = Token;
	Result.PrevToken = (Token != NULL) ? Token->Prev : NULL;
	return Result;
}

function meta_token_iter Meta_Begin_Token_Iter(meta_token_list* List) {
	meta_token_iter Result = { 0 };
	Result.Token = List->First;
	Result.PrevToken = (List->First && List->First->Prev) ? List->First->Prev : NULL;
	Result.Count = List->Count;
	return Result;
}

function b32 Meta_Token_Iter_Move_Next(meta_token_iter* Iter) {
	if (!Iter->Token) return false;
    
	Iter->PrevToken = Iter->Token;
	Iter->Token = Iter->Token->Next;
	b32 Result = Iter->Index < Iter->Count;
	if (Result) {
		Iter->Index++;
	}
	return Result;
}

function b32 Meta_Token_Iter_Is_Valid(meta_token_iter* Iter) {
	if (!Iter->Token) return false;
	return Iter->Index < Iter->Count;
}


function b32 Meta_Token_Iter_Skip_To(meta_token_iter* Iter, meta_token* TargetToken) {
	while (Meta_Token_Iter_Is_Valid(Iter) && Iter->Token != TargetToken) {
		Meta_Token_Iter_Move_Next(Iter);
	}
	return Meta_Token_Iter_Is_Valid(Iter);
}

function meta_token* Meta_Parse_Code_Tokens(meta_parser* Parser, meta_token* Token, meta_token_list* CodeTokens, string Kind) {
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token);
	size_t OpenLine = Token ? Token->LineNumber : 0;
	
	if (!Meta_Check_Token(TokenIter.Token, '{')) {
		Report_Error(Tokenizer->FilePath, OpenLine, "Missing '{' after ')' in %.*s", (int)Kind.Size, Kind.Ptr);
		return NULL;
	}
    
	Memory_Clear(CodeTokens, sizeof(meta_token_list));
	Meta_Token_Iter_Move_Next(&TokenIter);
    
	size_t BracketStackIndex = 0;
	while (TokenIter.Token && (TokenIter.Token->Type != '}' || BracketStackIndex)) {
		if (TokenIter.Token->Type == '{') {
			BracketStackIndex++;
		}
        
		if (TokenIter.Token->Type == '}') {
			if (BracketStackIndex == 0) continue;
			BracketStackIndex--;
		}
        
		if (!CodeTokens->Count) {
			CodeTokens->First = TokenIter.Token;
		}
        
		CodeTokens->Count++;
        
		Meta_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Meta_Check_Token(TokenIter.Token, '}') || BracketStackIndex) {
		meta_token* At = TokenIter.Token ? TokenIter.Token : TokenIter.PrevToken;
		size_t Line = At ? At->LineNumber : OpenLine;
		string Near = At ? At->Identifier : String_Empty();
		Report_Error(Tokenizer->FilePath, Line, "Missing '}' to end %.*s after '%.*s'", (int)Kind.Size, Kind.Ptr, (int)Near.Size, Near.Ptr);
		return NULL;
	}
    
	if (CodeTokens->Count) {
		CodeTokens->Last = TokenIter.Token->Prev;
	}
    
	return TokenIter.Token;
}

function meta_token* Meta_Parse_Macro(meta_parser* Parser, meta_token* MacroToken) {
	Assert(MacroToken->Type == META_TOKEN_TYPE_MACRO);
    
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(MacroToken->Next);
    
	if (!Meta_Check_Token(TokenIter.Token, '(')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Macro must begin with an open parenthesis '('");
		return NULL;
	}
	
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Macro must start with a valid macro name.");
		return NULL;
	}
    
	meta_token* MacroNameToken = TokenIter.Token;
	string MacroName = MacroNameToken->Identifier;
	
	meta_macro* Macro = NULL;
	if (Meta_Parser_Find_Macro(Parser, MacroName, &Macro)) {
		Report_Error(Parser->Tokenizer->FilePath, MacroNameToken->LineNumber, "Duplicate macro names '%.*s'", MacroName.Size, MacroName.Ptr);
		return NULL;
	}
    
	Assert(!Macro);
	Macro = Arena_Push_Struct(Parser->Arena, meta_macro);
	Macro->Name = String_Copy((allocator*)Parser->Arena, MacroName);
	Hashmap_Add(&Parser->MacroMap, &Macro->Name, &Macro);
    
	Meta_Token_Iter_Move_Next(&TokenIter);
    
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		if (!Meta_Check_Token(TokenIter.Token, ',')) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ',' after macro name");
			return NULL;
		}
        
		Meta_Token_Iter_Move_Next(&TokenIter);
		while (TokenIter.Token && TokenIter.Token->Type != ')') {
			if (!Meta_Check_Token(TokenIter.Token , META_TOKEN_TYPE_IDENTIFIER)) {
				Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected identifier after ','");
				return NULL;
			}
            
			meta_parameter* Parameter = Arena_Push_Struct(Parser->Arena, meta_parameter);
			Parameter->Name = String_Copy((allocator*)Parser->Arena, TokenIter.Token->Identifier);
            
			SLL_Push_Back(Macro->FirstParameter, Macro->LastParameter, Parameter);
			Macro->ParameterCount++;
            
			Meta_Token_Iter_Move_Next(&TokenIter);
			if (Meta_Check_Token(TokenIter.Token, ')')) {
				continue;
			}
            
			if (!Meta_Check_Token(TokenIter.Token, ',')) {
				Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ',' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
				return NULL;
			}
            
			Meta_Token_Iter_Move_Next(&TokenIter);
		}
        
	}
    
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ')' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
    
	meta_token* BodyToken = TokenIter.Token ? TokenIter.Token : TokenIter.PrevToken;
	meta_token* EndToken = Meta_Parse_Code_Tokens(Parser, BodyToken, &Macro->CodeTokens, String_Lit("macro"));
	return EndToken;
}

function meta_token* Meta_Get_Macro_Parameter_Values(meta_parser* Parser, meta_macro* Macro, meta_token* Token) {
	if (!Meta_Check_Token(Token, '(')) {
		Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Macro expansion must begin with an open parenthesis '('");
		return NULL;
	}
	
	Hashmap_Clear(&Parser->MacroParamMap);
    
	meta_parameter* Parameter = Macro->FirstParameter;
	size_t ParameterCount = 0;
    
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token->Next);
	while (TokenIter.Token && TokenIter.Token->Type != ')') {
		if (Parameter == NULL) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Macro '%.*s' expected %d parameters, got more", (int)Macro->Name.Size, Macro->Name.Ptr, (int)Macro->ParameterCount);
			return NULL;
		}
        
		string MacroParameterName = Parameter->Name;
        
		//To parse the parameter values of the macro, we need to loop over all the tokens until we see a 
		//comma, or until we see a closing parenthesis that matches the first parenthesis.
		size_t ParenStack = 0;
		size_t BracketStackIndex = 0;
		size_t AngleStackIndex = 0;
        
		meta_token_list ValueTokens = { 0 };
        
		while (TokenIter.Token) {	
			if (TokenIter.Token->Type == '{') {
				BracketStackIndex++;
			}
            
			if (TokenIter.Token->Type == '}') {
				BracketStackIndex--;
			}
            
			if (TokenIter.Token->Type == '(') {
				ParenStack++;
			}
            
			if (TokenIter.Token->Type == ')') {
				if (ParenStack == 0) {
					break;
				}
				ParenStack--;
			}

			if (TokenIter.Token->Type == '<') {
				AngleStackIndex++;
			}

			if (TokenIter.Token->Type == '>') {
				if (AngleStackIndex == 0) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected '>' in macro parameter");
					return NULL;
				}
				AngleStackIndex--;
			}
            
			if (TokenIter.Token->Type == ',') {
				if (ParenStack == 0 && BracketStackIndex == 0 && AngleStackIndex == 0) {
					break;
				}
			}
            
			if (!ValueTokens.First) {
				ValueTokens.First = TokenIter.Token;
			}
            
			ValueTokens.Count++;
			Meta_Token_Iter_Move_Next(&TokenIter);
		}
        
		if (!TokenIter.Token || ParenStack) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected end of macro");
			return NULL;
		}
        
		//Remove the last entry so we don't add the comma or parenthesis
		ValueTokens.Last = TokenIter.PrevToken;
        
		Hashmap_Add(&Parser->MacroParamMap, &MacroParameterName, &ValueTokens);
		ParameterCount++;
        
		if (Meta_Check_Token(TokenIter.Token, ')')) {
			continue;
		}
        
		if (!Meta_Check_Token(TokenIter.Token, ',')) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ',' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
			return NULL;
		}
        
		Meta_Token_Iter_Move_Next(&TokenIter);
		Parameter = Parameter->Next;
	}
    
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected end of macro. Expected ')' to end the macro");
		return NULL;
	}
    
	if (ParameterCount != Macro->ParameterCount) {
		meta_token* ErrorToken = TokenIter.Token ? TokenIter.Token : TokenIter.PrevToken;
		Report_Error(Parser->Tokenizer->FilePath, ErrorToken->LineNumber, "Macro '%.*s' expected %d parameters, got %d", (int)Macro->Name.Size, Macro->Name.Ptr, (int)Macro->ParameterCount, (int)ParameterCount);
		return NULL;
	}
    
	return TokenIter.Token;
}

function string Meta_Get_Replacement_Identifier(arena* Arena, meta_token_flag Flags, string Identifier) {
	if (Flags & META_TOKEN_FLAG_PASCAL) {
		Identifier = String_Pascal_Case((allocator*)Arena, Identifier);
	}
    
	if (Flags & META_TOKEN_FLAG_NO_SEPARATOR) {
		Identifier = String_Replace((allocator*)Arena, Identifier, String_Lit("_"), String_Empty());
	}
    
	if (Flags & META_TOKEN_FLAG_UPPER) {
		Identifier = String_Upper_Case((allocator*)Arena, Identifier);
	}
    
	if (Flags & META_TOKEN_FLAG_LOWER) {
		Identifier = String_Lower_Case((allocator*)Arena, Identifier);
	}
    
	return Identifier;
}

function string Meta_Parser_Get_Tag_Name(meta_tag_list Tags, s64 Index) {
	s64 i = 0;
	for (meta_tag* Tag = Tags.First; Tag; Tag = Tag->Next) {
		if (i == Index) return Tag->Name;
		i++;
	}
	return String_Empty();
}

function string Meta_Parser_Get_Tag_Value(meta_tag_list Tags, string Name) {
	meta_tag* Tag = Meta_Find_Tag(&Tags, Name);
	if (!Tag || !Tag->Values.First) return String_Empty();
	return Tag->Values.First->Value;
}

function b32 Meta_Try_Get_Template_Argument(string Type, size_t Index, string* OutArgument) {
	size_t Open = String_Find_First_Char(Type, '<');
	if (Open == STRING_INVALID_INDEX || Open + 1 >= Type.Size) return false;

	size_t Depth = 1;
	size_t ArgStart = Open + 1;
	size_t ArgIndex = 0;
	for (size_t i = Open + 1; i < Type.Size; i++) {
		char Char = Type.Ptr[i];
		if (Char == '<') {
			Depth++;
		} else if (Char == '>') {
			if (Depth == 0) return false;
			Depth--;
			if (Depth == 0) {
				if (ArgIndex != Index) return false;
				string Argument = String_Trim_Whitespace(String_Substr(Type, ArgStart, i));
				if (String_Is_Empty(Argument)) return false;
				*OutArgument = Argument;
				return true;
			}
		} else if (Char == ',' && Depth == 1) {
			if (ArgIndex == Index) {
				string Argument = String_Trim_Whitespace(String_Substr(Type, ArgStart, i));
				if (String_Is_Empty(Argument)) return false;
				*OutArgument = Argument;
				return true;
			}
			ArgIndex++;
			ArgStart = i + 1;
		}
	}
	return false;
}

function string Meta_Parser_Get_Struct_Type(meta_struct_type* Struct, size_t Index) {
	string Result = String_Empty();
	if (Struct->EntryCount > Index) {
		meta_variable_entry* Entry = Struct->FirstEntry;
		for (size_t i = 0; i < Struct->EntryCount; i++) {
			if (i == Index) {
				Result = Entry->Type;
				break;
			}
			Entry = Entry->Next;
		}
	}
	return Result;
}

function b32 Meta_Get_Replacement_Value(meta_parser* Parser, meta_token* Token, meta_for_loop_replacement Replacement, meta_for_loop_context_stack* ForLoopStack, size_t ContextIndex, meta_for_loop_entry* Entry, string* OutResult);
function b32 Meta_Eval_Aggregate_Replacement(meta_parser* Parser, meta_token* Token, meta_for_loop_replacement Replacement,
											  meta_for_loop_context_stack* ForLoopStack, size_t ContextIndex, meta_for_loop_entry* Entry,
											  string* OutValue);

function b32 Meta_Read_Replacement_Argument(meta_parser* Parser, meta_replacement_arg* Argument, meta_for_loop_context_stack* ForLoopStack, size_t ContextIndex, meta_for_loop_entry* Entry, string* OutValue) {
	if (!Argument->Replacement) {
		*OutValue = Argument->Value;
		return true;
	}

	meta_token* Nested = Argument->Replacement;
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	meta_for_loop_replacement_metadata* ReplacementTypeMeta;
	if (!Hashmap_Find(&G_MetaForLoopReplacementsMetadataMap, &Nested->Identifier, &ReplacementTypeMeta)) {
		Report_Error(Tokenizer->FilePath, Nested->LineNumber, "Invalid replacement type '%.*s'", Nested->Identifier.Size, Nested->Identifier.Ptr);
		return false;
	}

	size_t Offset = Nested->StackUpwardOffset;
	if (Offset > ContextIndex) {
		Report_Error(Tokenizer->FilePath, Nested->LineNumber, "Replacement '%.*s' stack offset %d is too large. The enclosing META_FOR allows an offset up to %d",
			(int)Nested->Identifier.Size, Nested->Identifier.Ptr, (int)Offset, (int)ContextIndex);
		return false;
	}

	size_t NestedIndex = ContextIndex - Offset;
	meta_for_loop_context* Context = &ForLoopStack->Stack[NestedIndex];
	if (!(ReplacementTypeMeta->SupportFlag & Context->SupportFlag)) {
		Report_Error(Tokenizer->FilePath, Nested->LineNumber, "'%.*s' is not valid for %.*s entries",
			(int)Nested->Identifier.Size, Nested->Identifier.Ptr, (int)Context->TypeStr.Size, Context->TypeStr.Ptr);
		return false;
	}

	return Meta_Get_Replacement_Value(Parser, Nested, ReplacementTypeMeta->Replacement, ForLoopStack, NestedIndex, Context->CurrentEntry, OutValue);
}

function b32 Meta_Get_Replacement_Value(meta_parser* Parser, meta_token* Token, meta_for_loop_replacement Replacement, meta_for_loop_context_stack* ForLoopStack, size_t ContextIndex, meta_for_loop_entry* Entry, string* OutResult) {
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	string ReplacementValue = String_Empty();
	
	switch (Replacement) {
		case META_FOR_LOOP_REPLACEMENT_ENTRY_NAME: {
			if (!Entry || String_Is_Empty(Entry->Name)) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "The current META_FOR entry does not have a name");
				return false;
			}
            
			ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, Entry->Name);
		} break;
        
		case META_FOR_LOOP_REPLACEMENT_ENTRY_TYPE: {
			ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, Entry->Type);
		} break;
        
		case META_FOR_LOOP_REPLACEMENT_SHORT_ENTRY_NAME: {
			ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, Entry->ShortName);
		} break;
        
		case META_FOR_LOOP_REPLACEMENT_GET_TAG_VALUE: {
			if (Token->Parameters.Count != 1 && Token->Parameters.Count != 2) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected 1 or 2 parameters, got %d", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Token->Parameters.Count);
				return false;
			}
            
			string Parameter;
			if (!Meta_Read_Replacement_Argument(Parser, Token->Parameters.First, ForLoopStack, ContextIndex, Entry, &Parameter)) {
				return false;
			}

			if (Token->Parameters.Count == 1) {
				if (!Entry) {
					Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s is not on a META_FOR entry", (int)Token->Identifier.Size, Token->Identifier.Ptr);
					return false;
				}
				meta_tag* Tag = Meta_Find_Tag(&Entry->Tags, Parameter);
				if (!Tag) {
					Report_Error(Tokenizer->FilePath, Token->LineNumber, "Could not find tag '%.*s'", (int)Parameter.Size, Parameter.Ptr);
					return false;
				}
				if (!Tag->Values.First || String_Is_Empty(Tag->Values.First->Value)) {
					Report_Error(Tokenizer->FilePath, Token->LineNumber, "Tag '%.*s' has no value", (int)Parameter.Size, Parameter.Ptr);
					return false;
				}
				ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, Tag->Values.First->Value);
			} else {
				string TagName;
				if (!Meta_Read_Replacement_Argument(Parser, Token->Parameters.First->Next, ForLoopStack, ContextIndex, Entry, &TagName)) {
					return false;
				}

				string TagValue;
				if (!Meta_Try_Get_Struct_Tag_Value(Parser, Parameter, TagName, Token->LineNumber, &TagValue)) {
					return false;
				}
				ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, TagValue);
			}
		} break;
        
		case META_FOR_LOOP_REPLACEMENT_SHORT_NAME_SUBSTR_CHAR: {
			if (Token->Parameters.Count != 1) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected 1 parameter, got %d", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Token->Parameters.Count);
				return false;
			}
            
			string Parameter;
			if (!Meta_Read_Replacement_Argument(Parser, Token->Parameters.First, ForLoopStack, ContextIndex, Entry, &Parameter)) {
				return false;
			}
			if (Parameter.Size != 1) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected a single character, got '%.*s'", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Parameter.Size, Parameter.Ptr);
				return false;
			}
            
			if (!Entry) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s is not on a META_FOR entry", (int)Token->Identifier.Size, Token->Identifier.Ptr);
				return false;
			}
			string ShortName = Entry->ShortName;
			size_t CharEntry = String_Find_First_Char(ShortName, Parameter.Ptr[0]);
			if (CharEntry == STRING_INVALID_INDEX) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s could not find '%c' in '%.*s'", (int)Token->Identifier.Size, Token->Identifier.Ptr, Parameter.Ptr[0], (int)ShortName.Size, ShortName.Ptr);
				return false;
			}
            
			ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, 
										   String_Substr(Entry->ShortName, 0, CharEntry));
		} break;

		case META_FOR_LOOP_REPLACEMENT_TYPE_SUBSTR_CHAR: 
		case META_FOR_LOOP_REPLACEMENT_TYPE_SUBSTR_LAST_CHAR:
		case META_FOR_LOOP_REPLACEMENT_TYPE_SUBSTR_AFTER_CHAR: {
			if (Token->Parameters.Count != 1) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected 1 parameter, got %d", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Token->Parameters.Count);
				return false;
			}
            
			string Parameter;
			if (!Meta_Read_Replacement_Argument(Parser, Token->Parameters.First, ForLoopStack, ContextIndex, Entry, &Parameter)) {
				return false;
			}
			if (Parameter.Size != 1) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected a single character, got '%.*s'", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Parameter.Size, Parameter.Ptr);
				return false;
			}
            
			if (!Entry) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s is not on a META_FOR entry", (int)Token->Identifier.Size, Token->Identifier.Ptr);
				return false;
			}
			string Type = Entry->Type;
			size_t CharIndex = Replacement == META_FOR_LOOP_REPLACEMENT_TYPE_SUBSTR_LAST_CHAR ? 
				String_Find_Last_Char(Type, Parameter.Ptr[0]) : String_Find_First_Char(Type, Parameter.Ptr[0]);
			if (CharIndex == STRING_INVALID_INDEX) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s could not find '%c' in type '%.*s'", (int)Token->Identifier.Size, Token->Identifier.Ptr, Parameter.Ptr[0], (int)Type.Size, Type.Ptr);
				return false;
			}
            
			if(Replacement == META_FOR_LOOP_REPLACEMENT_TYPE_SUBSTR_AFTER_CHAR) {
				ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, 
											String_Substr(Type, CharIndex+1, Type.Size));
			} else {
				ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, 
										   String_Substr(Type, 0, CharIndex));
			}
		} break;

        
		case META_FOR_LOOP_REPLACEMENT_VARIABLE_TYPE: {
			if (Token->Parameters.Count != 1) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected 1 parameter, got %d", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Token->Parameters.Count);
				return false;
			}
            
			string Parameter;
			if (!Meta_Read_Replacement_Argument(Parser, Token->Parameters.First, ForLoopStack, ContextIndex, Entry, &Parameter)) {
				return false;
			}

			s64 Index;
			if (!Try_Parse_S64(Parameter, &Index) || Index < 0) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected a non-negative integer, got '%.*s'", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Parameter.Size, Parameter.Ptr);
				return false;
			}
            
			meta_struct_type* Struct;
			if (!Entry || !Meta_Parser_Is_Struct(Parser, Entry->Type, &Struct)) {
				string TypeName = Entry ? Entry->Type : String_Empty();
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "Type '%.*s' must be a struct for %.*s", (int)TypeName.Size, TypeName.Ptr, (int)Token->Identifier.Size, Token->Identifier.Ptr);
				return false;
			}
            
			string Type = Meta_Parser_Get_Struct_Type(Struct, (size_t)Index);
			if (String_Is_Empty(Type)) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "Struct '%.*s' does not have an entry at index %d", (int)Struct->Name.Size, Struct->Name.Ptr, (int)Index);
				return false;
			}
			
			ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, Type);
		} break;

		case META_FOR_LOOP_REPLACEMENT_GET_TEMPLATE_TYPE: {
			if (Token->Parameters.Count != 2) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected 2 parameters, got %d", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Token->Parameters.Count);
				return false;
			}

			string Type;
			if (!Meta_Read_Replacement_Argument(Parser, Token->Parameters.First, ForLoopStack, ContextIndex, Entry, &Type)) {
				return false;
			}

			string Parameter;
			if (!Meta_Read_Replacement_Argument(Parser, Token->Parameters.First->Next, ForLoopStack, ContextIndex, Entry, &Parameter)) {
				return false;
			}

			s64 Index;
			if (!Try_Parse_S64(Parameter, &Index) || Index < 0) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected a non-negative integer, got '%.*s'", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Parameter.Size, Parameter.Ptr);
				return false;
			}

			string TemplateType;
			if (!Meta_Try_Get_Template_Argument(Type, (size_t)Index, &TemplateType)) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "Type '%.*s' does not have template argument %d", Type.Size, Type.Ptr, (int)Index);
				return false;
			}

			ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, TemplateType);
		} break;

		case META_FOR_LOOP_REPLACEMENT_GET_FUNCTION_RETURN_TYPE: {
			if (Token->Parameters.Count != 1) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected 1 parameter, got %d", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Token->Parameters.Count);
				return false;
			}

			string FunctionName;
			if (!Meta_Read_Replacement_Argument(Parser, Token->Parameters.First, ForLoopStack, ContextIndex, Entry, &FunctionName)) {
				return false;
			}

			meta_function_type* Function = NULL;
			size_t FunctionCount = Meta_Parser_Count_Functions(Parser, FunctionName, &Function);
			if (FunctionCount == 0) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "Could not find function '%.*s'", FunctionName.Size, FunctionName.Ptr);
				return false;
			}
			if (FunctionCount != 1) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "Function '%.*s' has multiple overloads", FunctionName.Size, FunctionName.Ptr);
				return false;
			}

			ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, Function->ReturnType);
		} break;

		case META_FOR_LOOP_REPLACEMENT_BASE_TYPE: {
			if (Token->Parameters.Count != 1) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected 1 parameter, got %d", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Token->Parameters.Count);
				return false;
			}

			string Parameter;
			if (!Meta_Read_Replacement_Argument(Parser, Token->Parameters.First, ForLoopStack, ContextIndex, Entry, &Parameter)) {
				return false;
			}

			string Base = Meta_Strip_One_Pointer(Parameter);
			if (String_Is_Empty(Base)) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "META_BASE_TYPE expected a type");
				return false;
			}
			ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, Base);
		} break;

		case META_FOR_LOOP_REPLACEMENT_ENTRY_DEFAULT_VALUE: {
			if (Token->Parameters.Count != 0) {
				Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected 0 parameters, got %d", (int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Token->Parameters.Count);
				return false;
			}

			if (!String_Is_Empty(Entry->DefaultValue)) {
				ReplacementValue = String_Copy((allocator*)Tokenizer->Arena, Entry->DefaultValue);
			} else {
				ReplacementValue = String_Lit("META_ZERO_INIT");
			}
		} break;

		case META_FOR_LOOP_REPLACEMENT_COUNT:
		case META_FOR_LOOP_REPLACEMENT_MAX_TAG: {
			if (!Meta_Eval_Aggregate_Replacement(Parser, Token, Replacement, ForLoopStack, ContextIndex, Entry, &ReplacementValue)) {
				return false;
			}
		} break;
        
		Invalid_Default_Case;
	}
    
	*OutResult = Meta_Get_Replacement_Identifier(Tokenizer->Arena, Token->Flags, ReplacementValue);
    
	return true;
}

function b32 Meta_Replace_Next_For_Token(meta_parser* Parser, meta_token_iter* TokenIter, meta_token_list* NewTokens, meta_for_loop_context_stack* ForLoopStack) {
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	if (TokenIter->Token->Type == META_TOKEN_TYPE_REPLACEMENT) {
		string ReplacementName = TokenIter->Token->Identifier;
        
		meta_for_loop_replacement_metadata* ReplacementTypeMeta;
		if (!Hashmap_Find(&G_MetaForLoopReplacementsMetadataMap, &ReplacementName, &ReplacementTypeMeta)) {
			Report_Error(Tokenizer->FilePath, TokenIter->Token->LineNumber, "Invalid replacement type '%.*s'", ReplacementName.Size, ReplacementName.Ptr);
			return false;
		}
        
		b32 IsAggregate = ReplacementTypeMeta->Replacement == META_FOR_LOOP_REPLACEMENT_COUNT ||
						  ReplacementTypeMeta->Replacement == META_FOR_LOOP_REPLACEMENT_MAX_TAG;

		if ((!ForLoopStack || ForLoopStack->Count == 0) && !IsAggregate) {
			Report_Error(Tokenizer->FilePath, TokenIter->Token->LineNumber, "Replacement '%.*s' is not inside a META_FOR", (int)ReplacementName.Size, ReplacementName.Ptr);
			return false;
		}

		size_t ContextIndex = 0;
		meta_for_loop_entry* CurrentEntry = NULL;
		if (ForLoopStack && ForLoopStack->Count) {
			ContextIndex = ForLoopStack->Count - 1;

			size_t StackUpwardOffset = TokenIter->Token->StackUpwardOffset;
			if (StackUpwardOffset > ContextIndex) {
				Report_Error(Tokenizer->FilePath, TokenIter->Token->LineNumber, "Replacement '%.*s' stack offset %d is too large. The enclosing META_FOR allows an offset up to %d",
					(int)ReplacementName.Size, ReplacementName.Ptr, (int)StackUpwardOffset, (int)ContextIndex);
				return false;
			}

			meta_for_loop_context* Context = &ForLoopStack->Stack[ContextIndex - StackUpwardOffset];
			if (!(ReplacementTypeMeta->SupportFlag & Context->SupportFlag)) {
				Report_Error(Tokenizer->FilePath, TokenIter->Token->LineNumber, "'%.*s' is not valid for %.*s entries",
					(int)ReplacementName.Size, ReplacementName.Ptr, (int)Context->TypeStr.Size, Context->TypeStr.Ptr);
				return false;
			}
			ContextIndex = ContextIndex - StackUpwardOffset;
			CurrentEntry = Context->CurrentEntry;
		}

		string ReplacementValue;
		if (!Meta_Get_Replacement_Value(Parser, TokenIter->Token, ReplacementTypeMeta->Replacement, ForLoopStack, ContextIndex, CurrentEntry, &ReplacementValue)) {
			return false;
		}
        
		if (TokenIter->Token->Flags & META_TOKEN_FLAG_HAS_PREV_IDENTIFIER) {
			meta_token* Last = NewTokens->Last;
			Assert(Last->Type == META_TOKEN_TYPE_IDENTIFIER);
			Last->Identifier = String_Concat((allocator*)Tokenizer->Arena, Last->Identifier, ReplacementValue);
		} else {
			meta_token* FirstNewToken = Meta_Allocate_Token(Tokenizer, META_TOKEN_TYPE_IDENTIFIER);
			FirstNewToken->LineNumber = TokenIter->Token->LineNumber;
			FirstNewToken->Identifier = ReplacementValue;
			FirstNewToken->LeadingWhitespace = TokenIter->Token->LeadingWhitespace;
			FirstNewToken->Flags = TokenIter->Token->Flags;
            
			DLL_Push_Back(NewTokens->First, NewTokens->Last, FirstNewToken);
			NewTokens->Count++;
		}
        
		if (TokenIter->Token->Flags & META_TOKEN_FLAG_HAS_NEXT_IDENTIFIER) {
			meta_token* LastToken = NewTokens->Last;
			Assert(LastToken->Type == META_TOKEN_TYPE_IDENTIFIER);
            
			meta_token* NextToken = TokenIter->Token->Next;
			Assert(NextToken->Type == META_TOKEN_TYPE_IDENTIFIER);
			LastToken->Identifier = String_Concat((allocator*)Tokenizer->Arena, LastToken->Identifier, NextToken->Identifier);
            
			//We want to skip the next token since we've concat it with the previous token
			Meta_Token_Iter_Move_Next(TokenIter);
		}
	} else {
		meta_token* NewToken = Meta_Allocate_Token(Tokenizer, TokenIter->Token->Type);
		Meta_Copy_Token_Fields(NewToken, TokenIter->Token);
        
		DLL_Push_Back(NewTokens->First, NewTokens->Last, NewToken);
		NewTokens->Count++;
	}
    
	return true;
}

function meta_token* Meta_Parse_For_Params(meta_parser* Parser, meta_token* Token, meta_for_loop_context_stack* Stack, meta_token_list* NewTokens) {
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	
	meta_token_list TypeTokens = { 0 };
    
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token);
    
	if (!Meta_Check_Token(TokenIter.Token, '(')) {
		Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing '(' after for loop declaration");
		return NULL;
	}
    
	TypeTokens.First = TokenIter.Token;
	TypeTokens.Count++;
    
	Meta_Token_Iter_Move_Next(&TokenIter);
    
	size_t ParamStackIndex = 0;
	while (TokenIter.Token && (TokenIter.Token->Type != ')' || ParamStackIndex)) {
		if (TokenIter.Token->Type == '(') {
			ParamStackIndex++;
		}
        
		if (TokenIter.Token->Type == ')') {
			ParamStackIndex--;
		}
        
		TypeTokens.Count++;
		Meta_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Meta_Check_Token(TokenIter.Token, ')') || ParamStackIndex) {
		Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected end of META_FOR parameters");
		return NULL;
	}
	TypeTokens.Last = TokenIter.Token;
	TypeTokens.Count++;
    
	meta_token_iter TypeTokenIter = Meta_Begin_Token_Iter(&TypeTokens);
	while (Meta_Token_Iter_Is_Valid(&TypeTokenIter)) {
		if (!Meta_Replace_Next_For_Token(Parser, &TypeTokenIter, NewTokens, Stack)) return NULL;
		Meta_Token_Iter_Move_Next(&TypeTokenIter);
	}
    
	if (!NewTokens->Count) {
		Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Invalid META_FOR parameters");
		return NULL;
	}
    
	return TokenIter.Token;
}

function b32 Meta_Copy_Replacement_Arguments(meta_parser* Parser, meta_replacement_arg_list* Src, meta_replacement_arg_list* Dst) {
	Memory_Clear(Dst, sizeof(meta_replacement_arg_list));

	for (meta_replacement_arg* Arg = Src->First; Arg; Arg = Arg->Next) {
		meta_replacement_arg* Copy = Arena_Push_Struct(Parser->Arena, meta_replacement_arg);

		if (Arg->Replacement) {
			meta_token_list ParamTokens = { 0 };
			if (Hashmap_Find(&Parser->MacroParamMap, &Arg->Replacement->Identifier, &ParamTokens)) {
				if (ParamTokens.Count != 1 || ParamTokens.First->Type != META_TOKEN_TYPE_IDENTIFIER) {
					Report_Error(Parser->Tokenizer->FilePath, Arg->Replacement->LineNumber, "Macro parameter '%.*s' must expand to one identifier when used as a replacement argument", Arg->Replacement->Identifier.Size, Arg->Replacement->Identifier.Ptr);
					return false;
				}
				Copy->Value = Meta_Get_Replacement_Identifier(Parser->Arena, Arg->Replacement->Flags, ParamTokens.First->Identifier);
			} else {
				meta_token* Nested = Meta_Allocate_Token(Parser->Tokenizer, Arg->Replacement->Type);
				Meta_Copy_Token_Fields(Nested, Arg->Replacement);
				if (Arg->Replacement->Parameters.Count) {
					if (!Meta_Copy_Replacement_Arguments(Parser, &Arg->Replacement->Parameters, &Nested->Parameters)) {
						return false;
					}
				}
				Copy->Replacement = Nested;
			}
		} else {
			Copy->Value = Arg->Value;
		}

		SLL_Push_Back(Dst->First, Dst->Last, Copy);
		Dst->Count++;
	}

	return true;
}

function b32 Meta_Replacement_Args_Are_Concrete(meta_replacement_arg_list* Arguments) {
	for (meta_replacement_arg* Arg = Arguments->First; Arg; Arg = Arg->Next) {
		if (Arg->Replacement) return false;
	}
	return true;
}

// Replacements inside a META_IF / META_ELIF / META_ELSE body are resolved only
// after that branch is selected. Flattening them during macro substitution
// evaluates dead branches, so a missing tag there is a hard error.
typedef struct meta_macro_branch_tracker {
	b32 PendingBody;
	size_t BraceDepth;
	size_t BodyCount;
	size_t CloseBraceDepth[32];
} meta_macro_branch_tracker;

function void Meta_Macro_Branch_Tracker_See(meta_macro_branch_tracker* Tracker, meta_token* Token) {
	if (Token->Type == META_TOKEN_TYPE_IF ||
		Token->Type == META_TOKEN_TYPE_ELIF ||
		Token->Type == META_TOKEN_TYPE_ELSE) {
		Tracker->PendingBody = true;
		return;
	}

	if (Token->Type == '{') {
		Tracker->BraceDepth++;
		if (Tracker->PendingBody) {
			Assert(Tracker->BodyCount < Array_Count(Tracker->CloseBraceDepth));
			Tracker->CloseBraceDepth[Tracker->BodyCount++] = Tracker->BraceDepth;
			Tracker->PendingBody = false;
		}
		return;
	}

	if (Token->Type == '}') {
		if (Tracker->BodyCount && Tracker->BraceDepth == Tracker->CloseBraceDepth[Tracker->BodyCount - 1]) {
			Tracker->BodyCount--;
		}
		if (Tracker->BraceDepth) Tracker->BraceDepth--;
	}
}

function b32 Meta_Flatten_Concrete_Replacement(meta_parser* Parser, meta_token* Token) {
	if (Token->Type != META_TOKEN_TYPE_REPLACEMENT) return true;
	if (!Meta_Replacement_Args_Are_Concrete(&Token->Parameters)) return true;

	meta_for_loop_replacement_metadata* ReplacementTypeMeta;
	if (!Hashmap_Find(&G_MetaForLoopReplacementsMetadataMap, &Token->Identifier, &ReplacementTypeMeta)) {
		return true;
	}

	// A following identifier, as in ${base:upper}_TYPE_, has to be joined by the for-loop expander.
	if (Token->Flags & META_TOKEN_FLAG_HAS_NEXT_IDENTIFIER) {
		return true;
	}

	string Value = String_Empty();
	if (ReplacementTypeMeta->Replacement == META_FOR_LOOP_REPLACEMENT_BASE_TYPE && Token->Parameters.Count == 1) {
		Value = Meta_Strip_One_Pointer(Token->Parameters.First->Value);
		if (String_Is_Empty(Value)) {
			Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "META_BASE_TYPE expected a type");
			return false;
		}
	} else if (ReplacementTypeMeta->Replacement == META_FOR_LOOP_REPLACEMENT_GET_TAG_VALUE && Token->Parameters.Count == 2) {
		string Type = Token->Parameters.First->Value;
		string TagName = Token->Parameters.First->Next->Value;
		if (!Meta_Try_Get_Struct_Tag_Value(Parser, Type, TagName, Token->LineNumber, &Value)) {
			return false;
		}
	} else if (ReplacementTypeMeta->Replacement == META_FOR_LOOP_REPLACEMENT_COUNT ||
			   ReplacementTypeMeta->Replacement == META_FOR_LOOP_REPLACEMENT_MAX_TAG) {
		if (!Meta_Eval_Aggregate_Replacement(Parser, Token, ReplacementTypeMeta->Replacement, NULL, 0, NULL, &Value)) {
			return false;
		}
	} else {
		return true;
	}

	Token->Type = META_TOKEN_TYPE_IDENTIFIER;
	Token->Identifier = Meta_Get_Replacement_Identifier(Parser->Tokenizer->Arena, Token->Flags, Value);
	Memory_Clear(&Token->Parameters, sizeof(meta_replacement_arg_list));
	return true;
}

function meta_token* Meta_Parse_And_Expand_Macro(meta_parser* Parser, meta_macro* Macro, meta_token* MacroToken, meta_token_list* NewTokens, meta_for_loop_context_stack* ForLoopStack) {
	Assert(MacroToken->Type == META_TOKEN_TYPE_IDENTIFIER && String_Equals(Macro->Name, MacroToken->Identifier));
    
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
    
	meta_token* Token = NULL;
	meta_token* CloseParen = NULL;
	if (ForLoopStack) {
		meta_token_list NewMacroTokens = { 0 };
		CloseParen = Meta_Parse_For_Params(Parser, MacroToken->Next, ForLoopStack, &NewMacroTokens);
		if (!CloseParen) return NULL;
		meta_token* EndToken = Meta_Get_Macro_Parameter_Values(Parser, Macro, NewMacroTokens.First);
		if (!EndToken) return NULL;
		Token = CloseParen->Next;
	} else {
		meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(MacroToken->Next);
		CloseParen = Meta_Get_Macro_Parameter_Values(Parser, Macro, TokenIter.Token);
		if (!CloseParen) { return NULL; }
		Token = CloseParen->Next;
	}
    
	if (!Meta_Check_Token(Token, ';')) {
		size_t Line = Token ? Token->LineNumber : CloseParen->LineNumber;
		if (Token) {
			Report_Error(Parser->Tokenizer->FilePath, Line, "Expected ';' after macro call, got '%.*s'", (int)Token->Identifier.Size, Token->Identifier.Ptr);
		} else {
			Report_Error(Parser->Tokenizer->FilePath, Line, "Expected ';' after macro call");
		}
		return NULL;
	}
    
	meta_token* EndMacroToken = Token;
    
	meta_token_list MacroTokenList = Macro->CodeTokens;
    
	//Iterative algorithm for replacing replacement tokens. Replacement token values can have replacement tokens within
	//themselves, so we need to iterate until we find no replacement tokens. Final replacement tokens are stored in
	//the NewToken list
	b32 FirstLoop = true;
	b32 FoundReplacements = false;
	do {
        
		FoundReplacements = false;
		meta_macro_branch_tracker BranchTracker = { 0 };
        
		meta_token_iter MacroTokenIter = Meta_Begin_Token_Iter(&MacroTokenList);
		while(Meta_Token_Iter_Is_Valid(&MacroTokenIter)) {
			Meta_Macro_Branch_Tracker_See(&BranchTracker, MacroTokenIter.Token);
            
			meta_token_list ReplacementTokens = { 0 };
			b32 ReplaceToken = ((MacroTokenIter.Token->Type == META_TOKEN_TYPE_REPLACEMENT) &&
                                Hashmap_Find(&Parser->MacroParamMap, &MacroTokenIter.Token->Identifier, &ReplacementTokens));
            
			if (ReplaceToken) {
				FoundReplacements = true;
                
				string FirstReplacementIdentifier = Meta_Get_Replacement_Identifier(Parser->Arena, MacroTokenIter.Token->Flags, ReplacementTokens.First->Identifier);
				if (MacroTokenIter.Token->Flags & META_TOKEN_FLAG_HAS_PREV_IDENTIFIER) {
					meta_token* Last = NewTokens->Last;
					Assert(Last->Type == META_TOKEN_TYPE_IDENTIFIER);
					Last->Identifier = String_Concat((allocator*)Parser->Arena, Last->Identifier, FirstReplacementIdentifier);
				} else {
					meta_token* FirstNewToken = Meta_Allocate_Token(Tokenizer, ReplacementTokens.First->Type);
					FirstNewToken->LineNumber = ReplacementTokens.First->LineNumber;
					FirstNewToken->Identifier = FirstReplacementIdentifier;
					FirstNewToken->LeadingWhitespace = MacroTokenIter.Token->LeadingWhitespace;
					if (String_Is_Empty(FirstNewToken->LeadingWhitespace)) {
						FirstNewToken->LeadingWhitespace = ReplacementTokens.First->LeadingWhitespace;
					}
					FirstNewToken->Flags = ReplacementTokens.First->Flags;
                    
					DLL_Push_Back(NewTokens->First, NewTokens->Last, FirstNewToken);
					NewTokens->Count++;
				}
                
				meta_token* SrcToken = ReplacementTokens.First;
				for (size_t j = 1; j < ReplacementTokens.Count; j++) {
					SrcToken = SrcToken->Next;
                    
					meta_token* DstToken = Meta_Allocate_Token(Tokenizer, SrcToken->Type);
					DstToken->LineNumber = SrcToken->LineNumber;
					DstToken->Identifier = Meta_Get_Replacement_Identifier(Parser->Arena, MacroTokenIter.Token->Flags, SrcToken->Identifier);
					DstToken->LeadingWhitespace = SrcToken->LeadingWhitespace;
					DstToken->Flags = SrcToken->Flags;
					DLL_Push_Back(NewTokens->First, NewTokens->Last, DstToken);
					NewTokens->Count++;
				}
				Assert(SrcToken == ReplacementTokens.Last);
                
				if (MacroTokenIter.Token->Flags & META_TOKEN_FLAG_HAS_NEXT_IDENTIFIER &&
					NewTokens->Last && NewTokens->Last->Type == META_TOKEN_TYPE_IDENTIFIER) {
					// Only glue when the argument ends on an identifier, as in ${type}Pool.
					// An argument like String_Lit("Name") ends on ')'; .Size stays its own token.
					Meta_Token_Iter_Move_Next(&MacroTokenIter);
					Assert(MacroTokenIter.Token);
					Assert(MacroTokenIter.Token->Type == META_TOKEN_TYPE_IDENTIFIER);
					Meta_Macro_Branch_Tracker_See(&BranchTracker, MacroTokenIter.Token);
					NewTokens->Last->Identifier = String_Concat((allocator*)Tokenizer->Arena, NewTokens->Last->Identifier, MacroTokenIter.Token->Identifier);
				}
                
			} else {
				meta_token* NewToken = Meta_Allocate_Token(Tokenizer, MacroTokenIter.Token->Type);
				Meta_Copy_Token_Fields(NewToken, MacroTokenIter.Token);
				if (NewToken->Type == META_TOKEN_TYPE_REPLACEMENT && NewToken->Parameters.Count) {
					meta_replacement_arg_list Resolved = { 0 };
					if (!Meta_Copy_Replacement_Arguments(Parser, &MacroTokenIter.Token->Parameters, &Resolved)) {
						return NULL;
					}
					NewToken->Parameters = Resolved;
					// Branch bodies stay as replacements until META_IF selects one.
					if (!BranchTracker.BodyCount) {
						if (!Meta_Flatten_Concrete_Replacement(Parser, NewToken)) {
							return NULL;
						}
					}
				}

				// ${META_BASE_TYPE(type):pascal} is flattened here, before the for expander
				// can join it. Glue it onto the previous identifier, as in Serialize_${type}.
				if ((NewToken->Flags & META_TOKEN_FLAG_HAS_PREV_IDENTIFIER) &&
					NewToken->Type == META_TOKEN_TYPE_IDENTIFIER &&
					NewTokens->Last && NewTokens->Last->Type == META_TOKEN_TYPE_IDENTIFIER) {
					NewTokens->Last->Identifier = String_Concat((allocator*)Tokenizer->Arena, NewTokens->Last->Identifier, NewToken->Identifier);
					SLL_Push_Front(Tokenizer->FreeTokens, NewToken);
				} else {
					DLL_Push_Back(NewTokens->First, NewTokens->Last, NewToken);
					NewTokens->Count++;
				}
			}
            
			Meta_Token_Iter_Move_Next(&MacroTokenIter);
		}
        
		if (FoundReplacements) {
			//Only free the tokens if the macro token list is not the original macro
			//code tokens. Those tokens can be reused if the code ever uses the 
			//macro again. This only happens on the first loop
			if (!FirstLoop) {
				meta_token* OldToken = MacroTokenList.First;
				for (size_t i = 0; i < MacroTokenList.Count; i++) {
					meta_token* TokenToDelete = OldToken;
					OldToken = OldToken->Next;
					SLL_Push_Front(Tokenizer->FreeTokens, TokenToDelete);
				}
			}
            
			MacroTokenList = *NewTokens;
			Memory_Clear(NewTokens, sizeof(meta_token_list));
		}
        
		FirstLoop = false;
	} while (FoundReplacements);
    
	return EndMacroToken;
}

function meta_token* Meta_Parse_And_Replace_Macro(meta_parser* Parser, meta_token* Token, meta_macro* Macro) {
	meta_token_list ReplaceTokens = { Token };
	meta_token_list NewTokens = { 0 };
    
	ReplaceTokens.Last = Meta_Parse_And_Expand_Macro(Parser, Macro, Token, &NewTokens, NULL);
	if (!ReplaceTokens.Last) return NULL;
    
	meta_token* NextToken = NULL;
	if (NewTokens.Count) {
		Meta_Tokens_Replace(&ReplaceTokens, &NewTokens);
		Meta_Tokens_Free(Parser->Tokenizer, &ReplaceTokens);
        
		//New iterator starts on the token right before the macro expansion since
		//we will be iterating at the end of the loop to retry parsing with the newly
		//expanded tokens
		NextToken = NewTokens.First->Prev;
	} else {
		NextToken = ReplaceTokens.Last;
	}
	return NextToken;
}

function meta_token* Meta_Parse_Tags(meta_parser* Parser, meta_token* Token, meta_tag_list* Tags, arena* Scratch) {
	if (Meta_Check_Token(Token, META_TOKEN_TYPE_IDENTIFIER) &&
		String_Equals(Token->Identifier, String_Lit("Tags"))) {
		
		meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token);
        
		Meta_Token_Iter_Move_Next(&TokenIter);
		if (!Meta_Check_Token(TokenIter.Token, '(')) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '(' after 'Tags'");
			return NULL;
		}
        
		Meta_Token_Iter_Move_Next(&TokenIter);
		while (TokenIter.Token && TokenIter.Token->Type != ')') {
			if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
				Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected tag identifier after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
				return NULL;
			}
            
			meta_tag* Tag = Arena_Push_Struct(Parser->Arena, meta_tag);
			Tag->Name = String_Copy((allocator*)Parser->Arena, TokenIter.Token->Identifier);
			SLL_Push_Back(Tags->First, Tags->Last, Tag);
			Tags->Count++;
            
			Meta_Token_Iter_Move_Next(&TokenIter);
            
			//Token has a value
			if (Meta_Check_Token(TokenIter.Token, ':')) {
				sstream_writer ValueWriter = SStream_Writer_Begin((allocator*)Scratch);
                
				size_t ParamStackIndex = 0;
				size_t AngleStackIndex = 0;
				meta_token* PrevValueToken = NULL;
				Meta_Token_Iter_Move_Next(&TokenIter);
                
				if (!TokenIter.Token || TokenIter.Token->Type != META_TOKEN_TYPE_IDENTIFIER) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected end of tag value");
					return NULL;
				}
                
				while (TokenIter.Token) {
					if (TokenIter.Token->Type == '(') {
						ParamStackIndex++;
					}
                    
					if (TokenIter.Token->Type == ')') {
						if (ParamStackIndex == 0 && AngleStackIndex == 0) {
							break;
						}
						if (ParamStackIndex == 0) {
							Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected ')' in tag value");
							return NULL;
						}
						ParamStackIndex--;
					}

					if (TokenIter.Token->Type == '<') {
						AngleStackIndex++;
					}

					if (TokenIter.Token->Type == '>') {
						if (AngleStackIndex == 0) {
							Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected '>' in tag value");
							return NULL;
						}
						AngleStackIndex--;
					}
                    
					if (TokenIter.Token->Type == ',') {
						if (ParamStackIndex == 0 && AngleStackIndex == 0) {
							break;
						}
					}

					if (PrevValueToken &&
						PrevValueToken->Type == META_TOKEN_TYPE_IDENTIFIER &&
						TokenIter.Token->Type == META_TOKEN_TYPE_IDENTIFIER) {
						SStream_Writer_Add(&ValueWriter, String_Lit(" "));
					}
					SStream_Writer_Add(&ValueWriter, TokenIter.Token->Identifier);
					PrevValueToken = TokenIter.Token;
					Meta_Token_Iter_Move_Next(&TokenIter);
				}

				meta_tag_value* Value = Arena_Push_Struct(Parser->Arena, meta_tag_value);
				Value->Value = SStream_Writer_Join(&ValueWriter, (allocator*)Parser->Arena, String_Empty());
				SLL_Push_Back(Tag->Values.First, Tag->Values.Last, Value);
				Tag->Values.Count++;                
			}
            
			if (Meta_Check_Token(TokenIter.Token, ')')) {
				continue;
			}
            
			if (!Meta_Check_Token(TokenIter.Token, ',')) {
				Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ',' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
				return NULL;
			}
            
			Meta_Token_Iter_Move_Next(&TokenIter);
		}
        
		if (!Meta_Check_Token(TokenIter.Token, ')')) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ')' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
			return NULL;
		}
        
		Meta_Token_Iter_Move_Next(&TokenIter);
		return TokenIter.Token;
	}
    
	return Token;
}

function meta_token* Meta_Parse_Enum_Entry(meta_parser* Parser, meta_enum_type* Enum, meta_token* Token, arena* Scratch) {
	Assert(Token->Type == META_TOKEN_TYPE_ENUM_ENTRY);
    
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token->Next);
	if (!Meta_Check_Token(TokenIter.Token, '(')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing '(' after enum entry declaration");
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing enum entry name after '('");
		return NULL;
	}
    
	meta_token* NameToken = TokenIter.Token;
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!TokenIter.Token) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected end of META_ENUM_ENTRY");
		return NULL;
	}
    
	string OptionalValue = String_Empty();
	meta_tag_list Tags = { 0 };
    
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		if (!Meta_Check_Token(TokenIter.Token, ',')) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ',' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
			return NULL;
		}
        
		Meta_Token_Iter_Move_Next(&TokenIter);
        
		sstream_writer ValueWriter = SStream_Writer_Begin((allocator*)Scratch);
        
		size_t ParenStackIndex = 0;
		while (TokenIter.Token && (TokenIter.Token->Type != ',' && (TokenIter.Token->Type != ')' || ParenStackIndex))) {
			if (TokenIter.Token->Type == META_TOKEN_TYPE_REPLACEMENT) {
				meta_for_loop_replacement_metadata* ReplacementTypeMeta;
				if (!Hashmap_Find(&G_MetaForLoopReplacementsMetadataMap, &TokenIter.Token->Identifier, &ReplacementTypeMeta)) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Invalid replacement type '%.*s'",
						(int)TokenIter.Token->Identifier.Size, TokenIter.Token->Identifier.Ptr);
					return NULL;
				}
				string ReplacementValue = {};
				if (!Meta_Get_Replacement_Value(Parser, TokenIter.Token, ReplacementTypeMeta->Replacement, NULL, 0, NULL, &ReplacementValue)) {
					return NULL;
				}
				SStream_Writer_Add(&ValueWriter, ReplacementValue);
			} else {
				SStream_Writer_Add(&ValueWriter, TokenIter.Token->Identifier);
			}

			if (TokenIter.Token->Type == '(') {
				ParenStackIndex++;
			}
            
			if (TokenIter.Token->Type == ')') {
				if (ParenStackIndex == 0) continue;
				ParenStackIndex--;
			}
            
			Meta_Token_Iter_Move_Next(&TokenIter);
		}
        
		/* Leave tiny arithmetic in the value (e.g. "3+1") for the C compiler. */
		OptionalValue = SStream_Writer_Join(&ValueWriter, (allocator*)Scratch, String_Empty());
	}
    
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ')' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, ';')) {
		if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected token after enum entry. Expected 'Tags()' or ';'");
			return NULL;
		}
        
		if (!String_Equals(TokenIter.Token->Identifier, String_Lit("Tags"))) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected identifier '%.*s' after enum entry. Expected 'Tags()' or ';'", (int)TokenIter.Token->Identifier.Size, TokenIter.Token->Identifier.Ptr);
			return NULL;
		}
        
		arena* Scratch2 = Scratch_Get();
		meta_token* NextToken = Meta_Parse_Tags(Parser, TokenIter.Token, &Tags, Scratch2);
		Scratch_Release();
        
		if (!NextToken) {
			return NULL;
		}
        
		TokenIter = Meta_Begin_Simple_Token_Iter(NextToken);
	}
    
	if (!Meta_Check_Token(TokenIter.Token, ';')) {
		size_t Line = TokenIter.PrevToken ? TokenIter.PrevToken->LineNumber : 0;
		Report_Error(Parser->Tokenizer->FilePath, Line, "Expected ';' after enum entry");
		return NULL;
	}
    
	meta_enum_entry* Entry = Arena_Push_Struct(Parser->Arena, meta_enum_entry);
	Entry->Name = String_Copy((allocator*)Parser->Arena, NameToken->Identifier);
	Entry->OptionalValue = String_Copy((allocator*)Parser->Arena, OptionalValue);
	Entry->Tags = Tags;
    
	SLL_Push_Back(Enum->FirstEntry, Enum->LastEntry, Entry);
	Enum->EntryCount++;
    
	return TokenIter.Token;
}

function meta_token* Meta_Parse_Variable_Entry(meta_parser* Parser, meta_struct_type* Struct, meta_token* Token) {
	Assert(Token->Type == META_TOKEN_TYPE_VARIABLE_ENTRY);
    
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token->Next);
	if (!Meta_Check_Token(TokenIter.Token, '(')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing '(' after variable declaration");
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!TokenIter.Token) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing variable type identifier after '('");
		return NULL;
	}

	arena* Scratch = Scratch_Get();
	sstream_writer TypeWriter = SStream_Writer_Begin((allocator*)Scratch);
	size_t AngleStackIndex = 0;
	size_t ParenStackIndex = 0;
	meta_token* PrevTypeToken = NULL;
	b32 GotTypeToken = false;

	while (TokenIter.Token) {
		if (TokenIter.Token->Type == ',' && AngleStackIndex == 0 && ParenStackIndex == 0) {
			break;
		}

		if (TokenIter.Token->Type == ')' && AngleStackIndex == 0 && ParenStackIndex == 0) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ',' after variable type");
			Scratch_Release();
			return NULL;
		}

		if (TokenIter.Token->Type == '<') {
			AngleStackIndex++;
		} else if (TokenIter.Token->Type == '>') {
			if (AngleStackIndex == 0) {
				Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected '>' in variable type");
				Scratch_Release();
				return NULL;
			}
			AngleStackIndex--;
		} else if (TokenIter.Token->Type == '(') {
			ParenStackIndex++;
		} else if (TokenIter.Token->Type == ')') {
			if (ParenStackIndex == 0) {
				Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected ')' in variable type");
				Scratch_Release();
				return NULL;
			}
			ParenStackIndex--;
		}

		if (PrevTypeToken &&
			PrevTypeToken->Type == META_TOKEN_TYPE_IDENTIFIER &&
			TokenIter.Token->Type == META_TOKEN_TYPE_IDENTIFIER) {
			SStream_Writer_Add(&TypeWriter, String_Lit(" "));
		}
		SStream_Writer_Add(&TypeWriter, TokenIter.Token->Identifier);
		PrevTypeToken = TokenIter.Token;
		GotTypeToken = true;
		Meta_Token_Iter_Move_Next(&TokenIter);
	}

	if (!GotTypeToken) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing variable type identifier after '('");
		Scratch_Release();
		return NULL;
	}

	if (AngleStackIndex || ParenStackIndex) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unmatched template or parenthesis in variable type");
		Scratch_Release();
		return NULL;
	}

	if (!Meta_Check_Token(TokenIter.Token, ',')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ',' after variable type");
		Scratch_Release();
		return NULL;
	}

	string Type = SStream_Writer_Join(&TypeWriter, (allocator*)Scratch, String_Empty());
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	meta_token* NameToken = TokenIter.Token;
	if (!Meta_Check_Token(NameToken, META_TOKEN_TYPE_IDENTIFIER)) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing variable name identifier after ','");
		Scratch_Release();
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);

	string DefaultValue = String_Empty();
	if (Meta_Check_Token(TokenIter.Token, ',')) {
		Meta_Token_Iter_Move_Next(&TokenIter);

		sstream_writer DefaultWriter = SStream_Writer_Begin((allocator*)Scratch);
		size_t ParenDepth = 0;
		size_t AngleDepth = 0;
		size_t BraceDepth = 0;
		size_t BracketDepth = 0;
		meta_token* PrevDefaultToken = NULL;
		b32 GotDefault = false;

		while (TokenIter.Token) {
			b32 DepthClear = !ParenDepth && !AngleDepth && !BraceDepth && !BracketDepth;
			if (DepthClear && (TokenIter.Token->Type == ')' || TokenIter.Token->Type == ',')) {
				break;
			}

			if (TokenIter.Token->Type == '(') {
				ParenDepth++;
			} else if (TokenIter.Token->Type == ')') {
				if (!ParenDepth) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected ')' in variable default");
					Scratch_Release();
					return NULL;
				}
				ParenDepth--;
			} else if (TokenIter.Token->Type == '<') {
				AngleDepth++;
			} else if (TokenIter.Token->Type == '>') {
				if (!AngleDepth) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected '>' in variable default");
					Scratch_Release();
					return NULL;
				}
				AngleDepth--;
			} else if (TokenIter.Token->Type == '{') {
				BraceDepth++;
			} else if (TokenIter.Token->Type == '}') {
				if (!BraceDepth) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected '}' in variable default");
					Scratch_Release();
					return NULL;
				}
				BraceDepth--;
			} else if (TokenIter.Token->Type == '[') {
				BracketDepth++;
			} else if (TokenIter.Token->Type == ']') {
				if (!BracketDepth) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected ']' in variable default");
					Scratch_Release();
					return NULL;
				}
				BracketDepth--;
			}

			if (PrevDefaultToken &&
				PrevDefaultToken->Type == META_TOKEN_TYPE_IDENTIFIER &&
				TokenIter.Token->Type == META_TOKEN_TYPE_IDENTIFIER) {
				SStream_Writer_Add(&DefaultWriter, String_Lit(" "));
			}
			SStream_Writer_Add(&DefaultWriter, TokenIter.Token->Identifier);
			PrevDefaultToken = TokenIter.Token;
			GotDefault = true;
			Meta_Token_Iter_Move_Next(&TokenIter);
		}

		if (!GotDefault || ParenDepth || AngleDepth || BraceDepth || BracketDepth) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected a default value after ','");
			Scratch_Release();
			return NULL;
		}

		DefaultValue = SStream_Writer_Join(&DefaultWriter, (allocator*)Parser->Arena, String_Empty());
	}
    
	meta_tag_list Tags = { 0 };
    
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ')' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		Scratch_Release();
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, ';')) {
		if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected token after variable entry. Expected 'Tags()' or ';'");
			Scratch_Release();
			return NULL;
		}
        
		if (!String_Equals(TokenIter.Token->Identifier, String_Lit("Tags"))) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected identifier '%.*s' after variable entry. Expected 'Tags()' or ';'", TokenIter.Token->Identifier.Size, TokenIter.Token->Identifier.Ptr);
			Scratch_Release();
			return NULL;
		}
        
		arena* Scratch2 = Scratch_Get();
		meta_token* NextToken = Meta_Parse_Tags(Parser, TokenIter.Token, &Tags, Scratch2);
		Scratch_Release();
        
		if (!NextToken) {
			Scratch_Release();
			return NULL;
		}
        
		TokenIter = Meta_Begin_Simple_Token_Iter(NextToken);
	}
    
	if (!Meta_Check_Token(TokenIter.Token, ';')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected end of variable declaration. Expected ';' after ')'");
		Scratch_Release();
		return NULL;
	}
    
	meta_variable_entry* Entry = Arena_Push_Struct(Parser->Arena, meta_variable_entry);
	Entry->Type = String_Copy((allocator*)Parser->Arena, Type);
	Entry->Name = String_Copy((allocator*)Parser->Arena, NameToken->Identifier);
	Entry->DefaultValue = DefaultValue;
	Entry->Tags = Tags;
	Scratch_Release();
    
	SLL_Push_Back(Struct->FirstEntry, Struct->LastEntry, Entry);
	Struct->EntryCount++;
    
	return TokenIter.Token;
}

function meta_token* Meta_Parse_And_Expand_For(meta_parser* Parser, meta_token* Token, meta_for_loop_context_stack* ForLoopStack, meta_token_list* NewTokens);

function meta_token* Meta_Parse_Enum(meta_parser* Parser, meta_token* Token) {
	Assert(Token->Type == META_TOKEN_TYPE_ENUM);
    
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token->Next);
	if (!Meta_Check_Token(TokenIter.Token, '(')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing '(' after enum declaration");
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Enum must start with a valid name");
		return NULL;
	}
    
	meta_token* NameToken = TokenIter.Token;
    
	string EnumName = TokenIter.Token->Identifier;
	string EnumType = String_Lit("u64");
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		if (!Meta_Check_Token(TokenIter.Token, ',')) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing ',' after enum name '%.*s' for optional parameters", NameToken->Identifier.Size, NameToken->Identifier.Ptr);
			return NULL;
		}
        
		Meta_Token_Iter_Move_Next(&TokenIter);
		if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected token. Expected an identifier for enum type");
			return NULL;
		}
        
		EnumType = TokenIter.Token->Identifier;
		
		Meta_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		meta_token* At = TokenIter.PrevToken ? TokenIter.PrevToken : Token;
		Report_Error(Parser->Tokenizer->FilePath, At->LineNumber, "Expected ')' after '%.*s'", (int)At->Identifier.Size, At->Identifier.Ptr);
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, '{')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '{' after ')'");
		return NULL;
	}
    
	hashmap* EnumMap = &Parser->EnumMap;
	meta_enum_type* Enum = NULL;
	if (Hashmap_Find(EnumMap, &EnumName, &Enum) || Hashmap_Find(&Parser->ImportedEnumMap, &EnumName, &Enum)) {
		Report_Error(Parser->Tokenizer->FilePath, NameToken->LineNumber, "Duplicate enum names '%.*s'", EnumName.Size, EnumName.Ptr);
		return NULL;
	}
    
	Assert(!Enum);
    
	Enum = Arena_Push_Struct(Parser->Arena, meta_enum_type);
	Enum->Name = String_Copy((allocator*)Parser->Arena, EnumName);
	Enum->Type = String_Copy((allocator*)Parser->Arena, EnumType);
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	
	size_t BracketStackIndex = 0;
	while (TokenIter.Token && (TokenIter.Token->Type != '}' || BracketStackIndex)) {
		switch (TokenIter.Token->Type) {
			case '{': { BracketStackIndex++; } break;
			case '}': { BracketStackIndex--; } break;
            
			case META_TOKEN_TYPE_IDENTIFIER: {
				//If we see an identifier in a struct, the only valid
				//code it can be is if its a macro expansion call. This
				//must be in the format of MACRO_NAME -> ( -> parameters -> )
				//with the amount of parameters matching whats in the macro
				//definition
                
				meta_macro* Macro;
				if (Meta_Parser_Find_Macro(Parser, TokenIter.Token->Identifier, &Macro)) {
					Token = Meta_Parse_And_Replace_Macro(Parser, TokenIter.Token, Macro);
					if (!Token) return NULL;
					TokenIter = Meta_Begin_Simple_Token_Iter(Token);
				} else {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected identifier '%.*s' in META_ENUM. Expected META_ENUM_ENTRY or a macro", (int)TokenIter.Token->Identifier.Size, TokenIter.Token->Identifier.Ptr);
					return NULL;
				}
			} break;
            
			case META_TOKEN_TYPE_ENUM_ENTRY: {
				arena* Scratch = Scratch_Get();
				meta_token* EnumToken = Meta_Parse_Enum_Entry(Parser, Enum, TokenIter.Token, Scratch);
				TokenIter = Meta_Begin_Simple_Token_Iter(EnumToken);
				Scratch_Release();
			} break;

			case META_TOKEN_TYPE_FOR: {
				meta_for_loop_context_stack ForLoopStack = { 0 };
				meta_token_list NewTokens = { 0 };
				meta_token_list ForEachTokens = { .First = TokenIter.Token };

				ForEachTokens.Last = Meta_Parse_And_Expand_For(Parser, TokenIter.Token, &ForLoopStack, &NewTokens);
				if (!ForEachTokens.Last) return NULL;

				if (NewTokens.Count) {
					Meta_Tokens_Replace(&ForEachTokens, &NewTokens);
					Meta_Tokens_Free(Parser->Tokenizer, &ForEachTokens);
					TokenIter = Meta_Begin_Simple_Token_Iter(NewTokens.First->Prev);
				} else {
					meta_token* PrevToken = ForEachTokens.First->Prev;
					meta_token* NextToken = ForEachTokens.Last->Next;

					PrevToken->Next = NextToken;
					NextToken->Prev = PrevToken;

					TokenIter = Meta_Begin_Simple_Token_Iter(PrevToken);
				}
			} break;
            
			default: {
				Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected token '%.*s' in META_ENUM", (int)TokenIter.Token->Identifier.Size, TokenIter.Token->Identifier.Ptr);
				return NULL;
			} break;
		}
        
		if (!TokenIter.Token) {
			return NULL;
		}
        
		Meta_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Meta_Check_Token(TokenIter.Token, '}') || BracketStackIndex) {
		size_t Line = TokenIter.PrevToken ? TokenIter.PrevToken->LineNumber : Token->LineNumber;
		Report_Error(Parser->Tokenizer->FilePath, Line, "Unexpected end of META_ENUM");
		return NULL;
	}
    
	Hashmap_Add(EnumMap, &Enum->Name, &Enum);
	return TokenIter.Token;
}

function meta_token* Meta_Parse_For_Loop_Flags(meta_parser* Parser, meta_for_loop_context* Context, meta_token* Token, meta_for_loop_flags* OutFlags) {
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token);
	while (!Meta_Check_Token(TokenIter.Token, ')')) {
		if (!Meta_Check_Token(TokenIter.Token, ',')) {
			Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing ',' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
			return NULL;
		}
        
		Meta_Token_Iter_Move_Next(&TokenIter);
		if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
			Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing identifier after ','");
			return NULL;
		}
        
		if (String_Equals(TokenIter.Token->Identifier, String_Lit("flags"))) {
            
			Meta_Token_Iter_Move_Next(&TokenIter);
			if (!Meta_Check_Token(TokenIter.Token, ':')) {
				Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ':' after 'flags'");
				return NULL;
			}
            
			Meta_Token_Iter_Move_Next(&TokenIter);
			while (!Meta_Check_Token(TokenIter.Token, ')')) {
				if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
					Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected identifier after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
					return NULL;
				}
                
				string FlagStr = TokenIter.Token->Identifier;
                
				meta_for_loop_flags_metadata* FlagMeta;
				if (!Hashmap_Find(&G_MetaForLoopFlagsMetadataMap, &FlagStr, &FlagMeta)) {
					Report_Error(Tokenizer->FilePath, TokenIter.Token->LineNumber, "Invalid META_FOR flag '%.*s'", (int)FlagStr.Size, FlagStr.Ptr);
					return NULL;
				}
                
				if (!(FlagMeta->SupportFlag & Context->SupportFlag)) {
					Report_Error(Tokenizer->FilePath, TokenIter.Token->LineNumber, "'%.*s' is not valid for %.*s META_FOR", (int)FlagStr.Size, FlagStr.Ptr, (int)Context->TypeStr.Size, Context->TypeStr.Ptr);
					return NULL;
				}
                
				*OutFlags |= FlagMeta->Flag;
                
				Meta_Token_Iter_Move_Next(&TokenIter);
				if (Meta_Check_Token(TokenIter.Token, ')')) {
					continue;
				}
                
				// Flags combine with '|' or ',' (e.g. NoBraces|NewLine)
				if (!Meta_Check_Token(TokenIter.Token, '|') && !Meta_Check_Token(TokenIter.Token, ',')) {
					Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '|' or ',' after '%.*s'", FlagStr.Size, FlagStr.Ptr);
					return NULL;
				}
                
				Meta_Token_Iter_Move_Next(&TokenIter);
			}
            
		}
	}
    
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing ')' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	return TokenIter.Token;
}

function meta_for_loop_entries Meta_Get_Struct_Entries(arena* Arena, meta_struct_type* Struct) {
	meta_for_loop_entries Result = { 0 };
	for(meta_variable_entry* StructEntry = Struct->FirstEntry; StructEntry; StructEntry = StructEntry->Next) {
		meta_for_loop_entry* Entry = Arena_Push_Struct(Arena, meta_for_loop_entry);
		Entry->Name = StructEntry->Name;
		Entry->Type = StructEntry->Type;
		Entry->DefaultValue = StructEntry->DefaultValue;
		Entry->Tags = StructEntry->Tags;
		Entry->IsArray = StructEntry->IsArray;
		Entry->IsFromParent = StructEntry->IsFromParent;
		Entry->IsFromBase = StructEntry->IsFromBase;
        
		SLL_Push_Back(Result.First, Result.Last, Entry);
	}
	return Result;
}

function meta_for_loop_entries Meta_Get_Enum_Entries(arena* Arena, meta_enum_type* Enum) {
	meta_for_loop_entries Result = { 0 };
	for(meta_enum_entry* EnumEntry = Enum->FirstEntry; EnumEntry; EnumEntry = EnumEntry->Next) {
		meta_for_loop_entry* Entry = Arena_Push_Struct(Arena, meta_for_loop_entry);
		Entry->Name = Meta_Get_Enum_Value_Name(Arena, Enum, EnumEntry);
		Entry->ShortName = Meta_Get_Enum_Value_Short_Name(Arena, Enum, EnumEntry);
		Entry->Tags = EnumEntry->Tags;
		SLL_Push_Back(Result.First, Result.Last, Entry);
	}
	return Result;
}

function meta_for_loop_entries Meta_Get_Functions_With_Tag_Routine(arena* Arena, meta_function_type** Functions, size_t FunctionCount, string Tag) {
	meta_for_loop_entries Result = { 0 };
	for (size_t i = 0; i < FunctionCount; i++) {
		if (Meta_Contains_Tag(&Functions[i]->Tags, Tag)) {
			meta_for_loop_entry* Entry = Arena_Push_Struct(Arena, meta_for_loop_entry);
			Entry->Name = Functions[i]->Name;
			Entry->Tags = Functions[i]->Tags;
			SLL_Push_Back(Result.First, Result.Last, Entry);
		}
	}
	return Result;
}

function meta_for_loop_entries Meta_Get_Structs_With_Tag_Routine(arena* Arena, meta_struct_type** Structs, size_t StructCount, string Tag) {
	meta_for_loop_entries Result = { 0 };
	for (size_t i = 0; i < StructCount; i++) {
		if (Meta_Contains_Tag(&Structs[i]->Tags, Tag)) {
			meta_for_loop_entry* Entry = Arena_Push_Struct(Arena, meta_for_loop_entry);
			Entry->Name = Structs[i]->Name;
			Entry->Type = Structs[i]->Name;
			Entry->Tags = Structs[i]->Tags;
			SLL_Push_Back(Result.First, Result.Last, Entry);
		}
	}
	return Result;
}

function meta_for_loop_entries Meta_Get_Structs_With_Parent_Routine(arena* Arena, meta_struct_type** Structs, size_t StructCount, string Parent) {
	meta_for_loop_entries Result = { 0 };
	for (size_t i = 0; i < StructCount; i++) {
		if (Structs[i]->ParentStruct && String_Equals(Structs[i]->ParentStruct->Name, Parent)) {
			meta_for_loop_entry* Entry = Arena_Push_Struct(Arena, meta_for_loop_entry);
			Entry->Name = Structs[i]->Name;
			Entry->Type = Structs[i]->Name;
			Entry->Tags = Structs[i]->Tags;
			SLL_Push_Back(Result.First, Result.Last, Entry);
		}
	}
	return Result;
}

function meta_token* Meta_Parse_Parameters(meta_parser* Parser, meta_token* Token, string_list* Parameters, arena* Arena) {
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	Memory_Clear(Parameters, sizeof(string_list));
    
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token);
    
	if (!Meta_Check_Token(TokenIter.Token, '(')) {
		Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '(' after identifier '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	while (!Meta_Check_Token(TokenIter.Token, ')')) {
		if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
			Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected identifier after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
			return NULL;
		}
        
		string_entry* StrEntry = Arena_Push_Struct(Arena, string_entry);
		StrEntry->String = String_Copy((allocator*)Arena, TokenIter.Token->Identifier);
		SLL_Push_Back(Parameters->First, Parameters->Last, StrEntry);
		Parameters->Count++;
        
		Meta_Token_Iter_Move_Next(&TokenIter);
		if (Meta_Check_Token(TokenIter.Token, ')')) {
			continue;
		}
        
		if (!Meta_Check_Token(TokenIter.Token, ',')) {
			Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ',' after identifier '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
			return NULL;
		}
        
		Meta_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		size_t Line = TokenIter.PrevToken ? TokenIter.PrevToken->LineNumber : 0;
		Report_Error(Tokenizer->FilePath, Line, "Expected ')' to end the parameter list");
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
    
	return TokenIter.Token;
}

function size_t Meta_For_Loop_Entries_Count(meta_for_loop_entries Entries) {
	size_t Count = 0;
	for (meta_for_loop_entry* Entry = Entries.First; Entry; Entry = Entry->Next) {
		Count++;
	}
	return Count;
}

function b32 Meta_Resolve_For_Routine_Entries(meta_parser* Parser, string RoutineName, string_list* Parameters, size_t LineNumber,
											  meta_for_loop_entries* OutEntries, meta_for_loop_support_flags* OutSupport, string* OutTypeStr) {
	meta_routine Routine;
	if (!Hashmap_Find(&G_MetaRoutinesMap, &RoutineName, &Routine)) {
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "Unknown for-routine '%.*s'", (int)RoutineName.Size, RoutineName.Ptr);
		return false;
	}

	meta_for_loop_entries Entries = { 0 };
	meta_for_loop_support_flags Support = META_FOR_LOOP_SUPPORT_NONE;
	string TypeStr = String_Empty();

	switch (Routine) {
		case META_GET_FUNCTIONS_WITH_TAG: {
			if (Parameters->Count != 1) {
				Report_Error(Parser->Tokenizer->FilePath, LineNumber, "%.*s expected 1 parameter, got %d",
					(int)RoutineName.Size, RoutineName.Ptr, (int)Parameters->Count);
				return false;
			}
			Support = META_FOR_LOOP_SUPPORT_FUNCTION;
			TypeStr = String_Lit("function");
			Entries = Meta_Get_Functions_With_Tag_Routine(Parser->Arena, (meta_function_type**)Parser->FunctionMap.Values,
														 Parser->FunctionMap.ItemCount, Parameters->First->String);
			meta_for_loop_entries Imported = Meta_Get_Functions_With_Tag_Routine(Parser->Arena,
				(meta_function_type**)Parser->ImportedFunctionMap.Values, Parser->ImportedFunctionMap.ItemCount, Parameters->First->String);
			if (!Entries.First) {
				Entries = Imported;
			} else if (Imported.First) {
				Entries.Last->Next = Imported.First;
				Entries.Last = Imported.Last;
			}
		} break;

		case META_GET_STRUCTS_WITH_TAG: {
			if (Parameters->Count != 1) {
				Report_Error(Parser->Tokenizer->FilePath, LineNumber, "%.*s expected 1 parameter, got %d",
					(int)RoutineName.Size, RoutineName.Ptr, (int)Parameters->Count);
				return false;
			}
			Support = META_FOR_LOOP_SUPPORT_STRUCT;
			TypeStr = String_Lit("struct");
			Entries = Meta_Get_Structs_With_Tag_Routine(Parser->Arena, (meta_struct_type**)Parser->StructInfoMap.Values,
													   Parser->StructInfoMap.ItemCount, Parameters->First->String);
		} break;

		case META_GET_STRUCTS_WITH_PARENT: {
			if (Parameters->Count != 1) {
				Report_Error(Parser->Tokenizer->FilePath, LineNumber, "%.*s expected 1 parameter, got %d",
					(int)RoutineName.Size, RoutineName.Ptr, (int)Parameters->Count);
				return false;
			}
			Support = META_FOR_LOOP_SUPPORT_STRUCT;
			TypeStr = String_Lit("struct");
			Entries = Meta_Get_Structs_With_Parent_Routine(Parser->Arena, (meta_struct_type**)Parser->StructInfoMap.Values,
														  Parser->StructInfoMap.ItemCount, Parameters->First->String);
		} break;

		Invalid_Default_Case;
	}

	*OutEntries = Entries;
	if (OutSupport) *OutSupport = Support;
	if (OutTypeStr) *OutTypeStr = TypeStr;
	return true;
}

function b32 Meta_Eval_Aggregate_Replacement(meta_parser* Parser, meta_token* Token, meta_for_loop_replacement Replacement,
											  meta_for_loop_context_stack* ForLoopStack, size_t ContextIndex, meta_for_loop_entry* Entry,
											  string* OutValue) {
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	if (Token->Parameters.Count < 1) {
		Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected at least 1 parameter, got %d",
			(int)Token->Identifier.Size, Token->Identifier.Ptr, (int)Token->Parameters.Count);
		return false;
	}

	string RoutineName;
	if (!Meta_Read_Replacement_Argument(Parser, Token->Parameters.First, ForLoopStack, ContextIndex, Entry, &RoutineName)) {
		return false;
	}

	size_t RoutineArgCount = Token->Parameters.Count - 1;
	string TagName = String_Empty();
	if (Replacement == META_FOR_LOOP_REPLACEMENT_MAX_TAG) {
		if (Token->Parameters.Count < 2) {
			Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s expected routine args and a tag name",
				(int)Token->Identifier.Size, Token->Identifier.Ptr);
			return false;
		}
		RoutineArgCount = Token->Parameters.Count - 2;
		meta_replacement_arg* TagArg = Token->Parameters.First;
		for (size_t i = 0; i < Token->Parameters.Count - 1; i++) TagArg = TagArg->Next;
		if (!Meta_Read_Replacement_Argument(Parser, TagArg, ForLoopStack, ContextIndex, Entry, &TagName)) {
			return false;
		}
	}

	string_list RoutineParams = { 0 };
	meta_replacement_arg* Arg = Token->Parameters.First->Next;
	for (size_t i = 0; i < RoutineArgCount; i++) {
		string Param = {};
		if (!Meta_Read_Replacement_Argument(Parser, Arg, ForLoopStack, ContextIndex, Entry, &Param)) {
			return false;
		}
		string_entry* EntryStr = Arena_Push_Struct(Parser->Arena, string_entry);
		EntryStr->String = String_Copy((allocator*)Parser->Arena, Param);
		SLL_Push_Back(RoutineParams.First, RoutineParams.Last, EntryStr);
		RoutineParams.Count++;
		Arg = Arg->Next;
	}

	meta_for_loop_entries Entries = { 0 };
	if (!Meta_Resolve_For_Routine_Entries(Parser, RoutineName, &RoutineParams, Token->LineNumber, &Entries, NULL, NULL)) {
		return false;
	}

	if (Replacement == META_FOR_LOOP_REPLACEMENT_COUNT) {
		*OutValue = String_Format((allocator*)Tokenizer->Arena, "%zu", Meta_For_Loop_Entries_Count(Entries));
		return true;
	}

	b32 Found = false;
	s64 MaxValue = 0;
	for (meta_for_loop_entry* SetEntry = Entries.First; SetEntry; SetEntry = SetEntry->Next) {
		meta_tag* Tag = Meta_Find_Tag(&SetEntry->Tags, TagName);
		if (!Tag || !Tag->Values.First || String_Is_Empty(Tag->Values.First->Value)) {
			Report_Error(Tokenizer->FilePath, Token->LineNumber, "Could not find tag '%.*s' on '%.*s'",
				(int)TagName.Size, TagName.Ptr, (int)SetEntry->Name.Size, SetEntry->Name.Ptr);
			return false;
		}
		s64 Value = 0;
		if (!Try_Parse_S64(Tag->Values.First->Value, &Value)) {
			Report_Error(Tokenizer->FilePath, Token->LineNumber, "Tag '%.*s' on '%.*s' is not an integer ('%.*s')",
				(int)TagName.Size, TagName.Ptr, (int)SetEntry->Name.Size, SetEntry->Name.Ptr,
				(int)Tag->Values.First->Value.Size, Tag->Values.First->Value.Ptr);
			return false;
		}
		if (!Found || Value > MaxValue) {
			MaxValue = Value;
			Found = true;
		}
	}
	if (!Found) {
		Report_Error(Tokenizer->FilePath, Token->LineNumber, "%.*s set is empty", (int)Token->Identifier.Size, Token->Identifier.Ptr);
		return false;
	}
	*OutValue = String_Format((allocator*)Tokenizer->Arena, "%lld", (long long)MaxValue);
	return true;
}

function meta_token* Meta_Evaluate_Routine(meta_parser* Parser, meta_for_loop_context* Context, meta_routine Routine, meta_token* Token, arena* Scratch) {
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	size_t LineNumber = Token->LineNumber;
	string RoutineName = Token->Identifier;
    
	string_list Parameters;
	Token = Meta_Parse_Parameters(Parser, Token->Next, &Parameters, Scratch);
	if (!Token) return NULL;

	meta_for_loop_entries Entries = { 0 };
	meta_for_loop_support_flags Support = META_FOR_LOOP_SUPPORT_NONE;
	string TypeStr = String_Empty();
	if (!Meta_Resolve_For_Routine_Entries(Parser, RoutineName, &Parameters, LineNumber, &Entries, &Support, &TypeStr)) {
		return NULL;
	}
	Context->SupportFlag = Support;
	Context->TypeStr = TypeStr;
	Context->Entries = Entries;
	(void)Routine;
	return Token;
}

function b32 Meta_Parse_If_Or(meta_parser* Parser, meta_token_iter* Iter, meta_for_loop_context_stack* ForLoopStack, arena* Scratch, b32* OutValue);

function b32 Meta_Parse_If_Predicate(meta_parser* Parser, meta_token_iter* Iter, meta_for_loop_context_stack* ForLoopStack, arena* Scratch, b32* OutValue) {
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	if (!Meta_Check_Token(Iter->Token, META_TOKEN_TYPE_IDENTIFIER)) {
		size_t LineNumber = Iter->PrevToken ? Iter->PrevToken->LineNumber : 0;
		Report_Error(Tokenizer->FilePath, LineNumber, "Expected predicate in META_IF");
		return false;
	}

	string PredicateName = Iter->Token->Identifier;
	size_t LineNumber = Iter->Token->LineNumber;
	string_list Parameters = { 0 };
	meta_token* AfterCall = Meta_Parse_Parameters(Parser, Iter->Token->Next, &Parameters, Scratch);
	if (!AfterCall) return false;

	if (!Meta_Token_Iter_Skip_To(Iter, AfterCall)) {
		Report_Error(Tokenizer->FilePath, LineNumber, "Unexpected end of META_IF predicate '%.*s'", PredicateName.Size, PredicateName.Ptr);
		return false;
	}

	meta_parser_predicate_func* PredicateFunc = Meta_Parser_Get_Predicate(PredicateName);
	if (!PredicateFunc) {
		Report_Error(Tokenizer->FilePath, LineNumber, "Invalid META_IF predicate '%.*s'", PredicateName.Size, PredicateName.Ptr);
		return false;
	}

	size_t ErrorCount = G_ErrorStream.NodeCount;
	*OutValue = PredicateFunc(Parser, ForLoopStack, Parameters, LineNumber);
	if (G_ErrorStream.NodeCount != ErrorCount) return false;
	return true;
}

function b32 Meta_Parse_If_Primary(meta_parser* Parser, meta_token_iter* Iter, meta_for_loop_context_stack* ForLoopStack, arena* Scratch, b32* OutValue) {
	if (Meta_Check_Token(Iter->Token, '(')) {
		Meta_Token_Iter_Move_Next(Iter);
		if (!Meta_Parse_If_Or(Parser, Iter, ForLoopStack, Scratch, OutValue)) return false;
		if (!Meta_Check_Token(Iter->Token, ')')) {
			size_t LineNumber = Iter->Token ? Iter->Token->LineNumber : (Iter->PrevToken ? Iter->PrevToken->LineNumber : 0);
			Report_Error(Parser->Tokenizer->FilePath, LineNumber, "Expected ')' after predicate expression");
			return false;
		}
		Meta_Token_Iter_Move_Next(Iter);
		return true;
	}
	return Meta_Parse_If_Predicate(Parser, Iter, ForLoopStack, Scratch, OutValue);
}

function b32 Meta_Parse_If_Unary(meta_parser* Parser, meta_token_iter* Iter, meta_for_loop_context_stack* ForLoopStack, arena* Scratch, b32* OutValue) {
	if (Meta_Check_Token(Iter->Token, '!')) {
		Meta_Token_Iter_Move_Next(Iter);
		b32 Value;
		if (!Meta_Parse_If_Unary(Parser, Iter, ForLoopStack, Scratch, &Value)) return false;
		*OutValue = !Value;
		return true;
	}
	return Meta_Parse_If_Primary(Parser, Iter, ForLoopStack, Scratch, OutValue);
}

function b32 Meta_Parse_If_And(meta_parser* Parser, meta_token_iter* Iter, meta_for_loop_context_stack* ForLoopStack, arena* Scratch, b32* OutValue) {
	b32 Value;
	if (!Meta_Parse_If_Unary(Parser, Iter, ForLoopStack, Scratch, &Value)) return false;
	while (Meta_Check_Token(Iter->Token, META_TOKEN_TYPE_LOG_AND)) {
		Meta_Token_Iter_Move_Next(Iter);
		b32 Right;
		if (!Meta_Parse_If_Unary(Parser, Iter, ForLoopStack, Scratch, &Right)) return false;
		Value = (b32)(Value && Right);
	}
	*OutValue = Value;
	return true;
}

function b32 Meta_Parse_If_Or(meta_parser* Parser, meta_token_iter* Iter, meta_for_loop_context_stack* ForLoopStack, arena* Scratch, b32* OutValue) {
	b32 Value;
	if (!Meta_Parse_If_And(Parser, Iter, ForLoopStack, Scratch, &Value)) return false;
	while (Meta_Check_Token(Iter->Token, META_TOKEN_TYPE_LOG_OR)) {
		Meta_Token_Iter_Move_Next(Iter);
		b32 Right;
		if (!Meta_Parse_If_And(Parser, Iter, ForLoopStack, Scratch, &Right)) return false;
		Value = (b32)(Value || Right);
	}
	*OutValue = Value;
	return true;
}

function b32 Meta_Eval_Branch_Predicate(meta_parser* Parser, meta_token* KeywordToken, meta_for_loop_context_stack* ForLoopStack, arena* Scratch, b32* OutPassed, meta_token** OutCloseParen) {
	meta_token_list NewTokens = { 0 };
	meta_token* EndParamsToken = Meta_Parse_For_Params(Parser, KeywordToken->Next, ForLoopStack, &NewTokens);
	if (!EndParamsToken) return false;

	meta_token_iter TokenIter = Meta_Begin_Token_Iter(&NewTokens);
	Meta_Token_Iter_Move_Next(&TokenIter);

	if (!Meta_Parse_If_Or(Parser, &TokenIter, ForLoopStack, Scratch, OutPassed)) return false;
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		size_t LineNumber = TokenIter.Token ? TokenIter.Token->LineNumber : KeywordToken->LineNumber;
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "Expected ')' after predicate expression");
		return false;
	}

	*OutCloseParen = EndParamsToken;
	return true;
}

function b32 Meta_Scan_Branch_Body(meta_tokenizer* Tokenizer, meta_token_iter* Iter, meta_token** OutBodyEnd) {
	if (!Meta_Check_Token(Iter->Token, '{')) {
		size_t LineNumber = Iter->PrevToken ? Iter->PrevToken->LineNumber : 0;
		Report_Error(Tokenizer->FilePath, LineNumber, "Expected '{' after branch predicate");
		return false;
	}

	Meta_Token_Iter_Move_Next(Iter);
	size_t Depth = 0;
	while (Iter->Token && (Iter->Token->Type != '}' || Depth)) {
		if (Iter->Token->Type == '{') Depth++;
		if (Iter->Token->Type == '}') Depth--;
		Meta_Token_Iter_Move_Next(Iter);
	}

	if (!Meta_Check_Token(Iter->Token, '}') || Depth) {
		size_t LineNumber = Iter->PrevToken ? Iter->PrevToken->LineNumber : 0;
		Report_Error(Tokenizer->FilePath, LineNumber, "Unexpected end of if statement");
		return false;
	}

	*OutBodyEnd = Iter->Token;
	Meta_Token_Iter_Move_Next(Iter);
	return true;
}

function void Meta_If_Add_Branch(meta_parser* Parser, meta_if_state* State, b32 Passed, meta_token* BodyEnd) {
	meta_if_branch* Branch = Arena_Push_Struct(Parser->Arena, meta_if_branch);
	Branch->Passed = Passed;
	Branch->BodyEnd = BodyEnd;
	SLL_Push_Back(State->FirstBranch, State->LastBranch, Branch);
}

function meta_token* Meta_Parse_If(meta_parser* Parser, meta_token* Token, meta_for_loop_context_stack* ForLoopStack, meta_if_state* IfState, arena* Scratch) {
	Assert(Token->Type == META_TOKEN_TYPE_IF);
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	Memory_Clear(IfState, sizeof(meta_if_state));

	b32 Passed = false;
	meta_token* CloseParen = NULL;
	if (!Meta_Eval_Branch_Predicate(Parser, Token, ForLoopStack, Scratch, &Passed, &CloseParen)) return NULL;

	meta_token* FirstBodyOpen = CloseParen->Next;
	meta_token_iter BodyIter = Meta_Begin_Simple_Token_Iter(FirstBodyOpen);
	meta_token* BodyEnd = NULL;
	if (!Meta_Scan_Branch_Body(Tokenizer, &BodyIter, &BodyEnd)) return NULL;
	Meta_If_Add_Branch(Parser, IfState, Passed, BodyEnd);

	while (Meta_Check_Token(BodyIter.Token, META_TOKEN_TYPE_ELIF)) {
		meta_token* ElifToken = BodyIter.Token;
		if (!Meta_Eval_Branch_Predicate(Parser, ElifToken, ForLoopStack, Scratch, &Passed, &CloseParen)) return NULL;
		BodyIter = Meta_Begin_Simple_Token_Iter(CloseParen->Next);
		if (!Meta_Scan_Branch_Body(Tokenizer, &BodyIter, &BodyEnd)) return NULL;
		Meta_If_Add_Branch(Parser, IfState, Passed, BodyEnd);
	}

	if (Meta_Check_Token(BodyIter.Token, META_TOKEN_TYPE_ELSE)) {
		Meta_Token_Iter_Move_Next(&BodyIter);
		if (!Meta_Scan_Branch_Body(Tokenizer, &BodyIter, &BodyEnd)) return NULL;
		Meta_If_Add_Branch(Parser, IfState, true, BodyEnd);
	}

	if (Meta_Check_Token(BodyIter.Token, META_TOKEN_TYPE_ELIF) || Meta_Check_Token(BodyIter.Token, META_TOKEN_TYPE_ELSE)) {
		Report_Error(Tokenizer->FilePath, BodyIter.Token->LineNumber, "META_ELIF and META_ELSE must follow a branch, and META_ELIF cannot follow META_ELSE");
		return NULL;
	}

	IfState->CurrentBranch = IfState->FirstBranch;
	return FirstBodyOpen;
}

function void Meta_If_State_Stack_Push(meta_if_state_stack* Stack) {
	Stack->Index++;
	Assert(Stack->Index < Array_Count(Stack->States));
	Stack->CurrentState = Stack->States + Stack->Index;
	Memory_Clear(Stack->CurrentState, sizeof(meta_if_state));
}

function void Meta_If_State_Stack_Pop(meta_if_state_stack* Stack) {
	Assert(Stack->Index != (size_t)-1);
	Memory_Clear(&Stack->States[Stack->Index], sizeof(meta_if_state));
	Stack->Index--;
	Stack->CurrentState = (Stack->Index == (size_t)-1) ? NULL : Stack->States + Stack->Index;
}

function b32 Meta_If_Should_Enter(meta_if_state* State) {
	return State->CurrentBranch && State->CurrentBranch->Passed && !State->AnyPassed;
}

function void Meta_If_Finish_Branch(meta_if_state_stack* Stack) {
	meta_if_state* State = Stack->CurrentState;
	State->CurrentBranch = State->CurrentBranch->Next;
	if (!State->CurrentBranch) {
		Meta_If_State_Stack_Pop(Stack);
	}
}

function b32 Meta_Skip_Elif_Header(meta_tokenizer* Tokenizer, meta_token_iter* Iter) {
	Meta_Token_Iter_Move_Next(Iter);
	if (!Meta_Check_Token(Iter->Token, '(')) {
		size_t LineNumber = Iter->PrevToken ? Iter->PrevToken->LineNumber : 0;
		Report_Error(Tokenizer->FilePath, LineNumber, "Expected '(' after META_ELIF");
		return false;
	}

	size_t Depth = 0;
	while (Iter->Token) {
		if (Iter->Token->Type == '(') {
			Depth++;
		} else if (Iter->Token->Type == ')') {
			if (Depth == 0) {
				Report_Error(Tokenizer->FilePath, Iter->Token->LineNumber, "Unexpected ')' in META_ELIF");
				return false;
			}
			Depth--;
			if (Depth == 0) break;
		}
		Meta_Token_Iter_Move_Next(Iter);
	}

	if (!Meta_Check_Token(Iter->Token, ')')) {
		size_t LineNumber = Iter->PrevToken ? Iter->PrevToken->LineNumber : 0;
		Report_Error(Tokenizer->FilePath, LineNumber, "Unexpected end of META_ELIF");
		return false;
	}

	Meta_Token_Iter_Move_Next(Iter);
	if (!Meta_Check_Token(Iter->Token, '{')) {
		size_t LineNumber = Iter->PrevToken ? Iter->PrevToken->LineNumber : 0;
		Report_Error(Tokenizer->FilePath, LineNumber, "Expected '{' after META_ELIF");
		return false;
	}
	return true;
}

function void Meta_For_Loop_Stack_Push(meta_for_loop_context_stack* Stack) {
	Assert(Stack->Count < Array_Count(Stack->Stack));
	size_t ContextIndex = Stack->Count++;
	meta_for_loop_context* Context = &Stack->Stack[ContextIndex];
	Memory_Clear(Context, sizeof(meta_for_loop_context));
	Stack->CurrentContext = Context;
}

function void Meta_For_Loop_Stack_Pop(meta_for_loop_context_stack* Stack) {
	Assert(Stack->Count > 0);
	Stack->Count--;
	Stack->CurrentContext = Stack->Count ? Stack->Stack + (Stack->Count-1) : NULL;
}

function meta_token* Meta_Parse_And_Expand_For(meta_parser* Parser, meta_token* Token, meta_for_loop_context_stack* ForLoopStack, meta_token_list* NewTokens);
function b32 Meta_Replace_For_Tokens(meta_parser* Parser, meta_token_iter* TokenIter, meta_for_loop_context_stack* ForLoopStack, meta_if_state_stack* IfStateStack, meta_token_list* NewTokens) {
	while (Meta_Token_Iter_Is_Valid(TokenIter)) {
		switch (TokenIter->Token->Type) {
			case META_TOKEN_TYPE_IF: {
				Meta_If_State_Stack_Push(IfStateStack);
                
				arena* Scratch = Scratch_Get();
				meta_token* BodyOpen = Meta_Parse_If(Parser, TokenIter->Token, ForLoopStack, IfStateStack->CurrentState, Scratch);
				Scratch_Release();
                
				if (!BodyOpen) return false;
                
				Meta_Token_Iter_Skip_To(TokenIter, BodyOpen);

				meta_if_state* State = IfStateStack->CurrentState;
				if (Meta_If_Should_Enter(State)) {
					State->AnyPassed = true;
				} else {
					Meta_Token_Iter_Skip_To(TokenIter, State->CurrentBranch->BodyEnd);
					Meta_If_Finish_Branch(IfStateStack);
				}
			} break;

			case META_TOKEN_TYPE_ELIF: {
				meta_if_state* State = IfStateStack->CurrentState;
				if (!State || !State->CurrentBranch) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter->Token->LineNumber, "META_ELIF without a matching META_IF");
					return false;
				}

				if (Meta_If_Should_Enter(State)) {
					State->AnyPassed = true;
					if (!Meta_Skip_Elif_Header(Parser->Tokenizer, TokenIter)) return false;
				} else {
					Meta_Token_Iter_Skip_To(TokenIter, State->CurrentBranch->BodyEnd);
					Meta_If_Finish_Branch(IfStateStack);
				}
			} break;
            
			case META_TOKEN_TYPE_ELSE: {
				meta_if_state* State = IfStateStack->CurrentState;
				if (!State || !State->CurrentBranch) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter->Token->LineNumber, "META_ELSE without a matching META_IF");
					return false;
				}

				if (Meta_If_Should_Enter(State)) {
					State->AnyPassed = true;
					Meta_Token_Iter_Move_Next(TokenIter);
				} else {
					Meta_Token_Iter_Skip_To(TokenIter, State->CurrentBranch->BodyEnd);
					Meta_If_Finish_Branch(IfStateStack);
				}
			} break;
            
			case META_TOKEN_TYPE_FOR: {
				//For loops can have internal for loops. Recursive call to
				//build more NewTokens
				meta_token* Token = Meta_Parse_And_Expand_For(Parser, TokenIter->Token, ForLoopStack, NewTokens);
				if (!Token) return false;
				Meta_Token_Iter_Skip_To(TokenIter, Token);
			} break;
            
			case META_TOKEN_TYPE_REPLACEMENT: {
				if (!Meta_Replace_Next_For_Token(Parser, TokenIter, NewTokens, ForLoopStack)) {
					return false;
				}
			} break;
            
			default: {
				//Replace the token if we know we this isn't an if statement
				//terminating character
				meta_if_state* State = IfStateStack->CurrentState;
				b32 IsEndOfBranch = State && State->CurrentBranch && TokenIter->Token == State->CurrentBranch->BodyEnd;
				if (IsEndOfBranch) {
					Meta_If_Finish_Branch(IfStateStack);
				} else {
					meta_macro* Macro = NULL;
					if (TokenIter->Token->Type == META_TOKEN_TYPE_IDENTIFIER) {
						if (!Meta_Parser_Find_Macro(Parser, TokenIter->Token->Identifier, &Macro)) {
							Macro = NULL;
						}
					}
					
					if (!Macro) {
						Meta_Replace_Next_For_Token(Parser, TokenIter, NewTokens, ForLoopStack);
					} else {
						meta_token_list MacroTokens = { 0 };
                        
						meta_token* EndMacroToken = Meta_Parse_And_Expand_Macro(Parser, Macro, TokenIter->Token, &MacroTokens, ForLoopStack);
                        
						if (!EndMacroToken) return false;
                        
						meta_token_iter MacroTokenIter = Meta_Begin_Token_Iter(&MacroTokens);
						if (!Meta_Replace_For_Tokens(Parser, &MacroTokenIter, ForLoopStack, IfStateStack, NewTokens)) {
							return false;
						}
                        
						Meta_Token_Iter_Skip_To(TokenIter, EndMacroToken);
					}
				}
			} break;
		}
        
		Meta_Token_Iter_Move_Next(TokenIter);
	}
	return true;
}

function meta_token* Meta_Parse_And_Expand_For(meta_parser* Parser, meta_token* Token, meta_for_loop_context_stack* ForLoopStack, meta_token_list* NewTokens) {
	Assert(Token->Type == META_TOKEN_TYPE_FOR);
    
	meta_tokenizer* Tokenizer = Parser->Tokenizer;
	
	meta_token_list ParamsToken = { 0 };
	meta_token* EndParamsToken = Meta_Parse_For_Params(Parser, Token->Next, ForLoopStack, &ParamsToken);
	if (!EndParamsToken) return NULL;
    
	meta_token_iter TokenIter = Meta_Begin_Token_Iter(&ParamsToken);
	Meta_Token_Iter_Move_Next(&TokenIter);
    
	//Get the type we are looping on (struct, global, enum, functions, etc..)
	if (!TokenIter.Token || TokenIter.Token->Type != META_TOKEN_TYPE_IDENTIFIER) {
		size_t Line = TokenIter.Token ? TokenIter.Token->LineNumber : (TokenIter.PrevToken ? TokenIter.PrevToken->LineNumber : 0);
		Report_Error(Tokenizer->FilePath, Line, "Expected a struct, enum, global, or routine name in META_FOR");
		return NULL;
	}
	string TypeIdentifier = TokenIter.Token->Identifier;
    
	Meta_For_Loop_Stack_Push(ForLoopStack);
    
	meta_routine Routine;
	meta_struct_type* Struct;
	meta_enum_type* Enum;
    
	if (Meta_Parser_Is_Routine(TypeIdentifier, &Routine)) {
		arena* Scratch = Scratch_Get();
		Token = Meta_Evaluate_Routine(Parser, ForLoopStack->CurrentContext, Routine, TokenIter.Token, Scratch);
		Scratch_Release();
		if (!Token) return NULL;
		TokenIter = Meta_Begin_Simple_Token_Iter(Token);
	} else if (Meta_Parser_Is_Struct(Parser, TypeIdentifier, &Struct) || Meta_Parser_Is_Global(Parser, TypeIdentifier, &Struct) || Meta_Parser_Is_Union(Parser, TypeIdentifier, &Struct)) {
		ForLoopStack->CurrentContext->Entries = Meta_Get_Struct_Entries(Parser->Arena, Struct);
		ForLoopStack->CurrentContext->SupportFlag |= META_FOR_LOOP_SUPPORT_STRUCT;
		ForLoopStack->CurrentContext->TypeStr = String_Lit("struct");
		Meta_Token_Iter_Move_Next(&TokenIter);
	} else if (Meta_Parser_Is_Enum(Parser, TypeIdentifier, &Enum)) {
		ForLoopStack->CurrentContext->Entries = Meta_Get_Enum_Entries(Parser->Arena, Enum);
		ForLoopStack->CurrentContext->SupportFlag |= META_FOR_LOOP_SUPPORT_ENUM;
		ForLoopStack->CurrentContext->TypeStr = String_Lit("enum");
		Meta_Token_Iter_Move_Next(&TokenIter);
	} else {
		Report_Error(Tokenizer->FilePath, TokenIter.Token->LineNumber, "Could not find '%.*s' for META_FOR", (int)TokenIter.Token->Identifier.Size, TokenIter.Token->Identifier.Ptr);
		return NULL;
	}
    
	//Additional generation flags
	meta_for_loop_flags ForLoopFlags = META_FOR_LOOP_FLAG_NONE;
	Token = Meta_Parse_For_Loop_Flags(Parser, ForLoopStack->CurrentContext, TokenIter.Token, &ForLoopFlags);
	if (!Token) return NULL;
    
	//CodeTokens contains the body of the for loop to generate on every loop
	meta_token_list CodeTokens = { 0 };
	meta_token* BodyToken = EndParamsToken->Next ? EndParamsToken->Next : EndParamsToken;
	Token = Meta_Parse_Code_Tokens(Parser, BodyToken, &CodeTokens, String_Lit("META_FOR"));
	if (!Token) return NULL;
    
	meta_if_state_stack IfStateStack = { .Index = (size_t)-1 };
	for (meta_for_loop_entry* Entry = ForLoopStack->CurrentContext->Entries.First; Entry; Entry = Entry->Next) {
		if(ForLoopFlags & META_FOR_LOOP_NO_PARENT_FLAG && Entry->IsFromParent) continue;
		
		ForLoopStack->CurrentContext->CurrentEntry = Entry;
		TokenIter = Meta_Begin_Token_Iter(&CodeTokens);

		meta_token_list IterationTokens = { 0 };
		if (!Meta_Replace_For_Tokens(Parser, &TokenIter, ForLoopStack, &IfStateStack, &IterationTokens)) {
			return NULL;
		}

		// Skip empty iterations entirely (no synthetic braces either)
		if (!IterationTokens.Count) continue;

		if (ForLoopFlags & META_FOR_LOOP_NEW_LINE_FLAG) {
			// Generator owns indent; NewLine supplies the break between iterations.
			IterationTokens.First->LeadingWhitespace = Meta_Strip_Leading_Newlines(IterationTokens.First->LeadingWhitespace);
			meta_token* NewlineToken = Meta_Allocate_Token(Tokenizer, '\n');
			DLL_Push_Back(NewTokens->First, NewTokens->Last, NewlineToken);
			NewTokens->Count++;
		}

		if (!(ForLoopFlags & META_FOR_LOOP_NO_BRACE_FLAG)) {
			meta_token* OpenBrace = Meta_Allocate_Token(Tokenizer, '{');
			if (!(ForLoopFlags & META_FOR_LOOP_NEW_LINE_FLAG)) {
				OpenBrace->LeadingWhitespace = String_Lit("\n");
			}
			DLL_Push_Back(NewTokens->First, NewTokens->Last, OpenBrace);
			NewTokens->Count++;

			Meta_Tokens_Append_List(NewTokens, &IterationTokens);

			meta_token* CloseBrace = Meta_Allocate_Token(Tokenizer, '}');
			CloseBrace->LeadingWhitespace = String_Lit("\n");
			DLL_Push_Back(NewTokens->First, NewTokens->Last, CloseBrace);
			NewTokens->Count++;
		} else {
			Meta_Tokens_Append_List(NewTokens, &IterationTokens);
		}
	}
    
	Assert(IfStateStack.Index == (size_t)-1);
    
	Meta_For_Loop_Stack_Pop(ForLoopStack);
	return CodeTokens.Last->Next;
}

function meta_token* Meta_Parse_Function(meta_parser* Parser, meta_token* Token) {
	Assert(Token->Type == META_TOKEN_TYPE_FUNCTION ||
		   Token->Type == META_TOKEN_TYPE_EXPORT_FUNCTION ||
		   Token->Type == META_TOKEN_TYPE_INLINE_FUNCTION);
    
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token->Next);
	if (!Meta_Check_Token(TokenIter.Token, '(')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing '(' after function declaration");
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Function must start with a valid name");
		return NULL;
	}
    
	meta_token* FunctionNameToken = TokenIter.Token;
	string FunctionName = FunctionNameToken->Identifier;

	meta_function_type* Function = Arena_Push_Struct(Parser->Arena, meta_function_type);
	Function->Name = String_Copy((allocator*)Parser->Arena, FunctionName);
	Function->IsExport = Token->Type == META_TOKEN_TYPE_EXPORT_FUNCTION;
	Function->IsInline = Token->Type == META_TOKEN_TYPE_INLINE_FUNCTION;
	
	Meta_Token_Iter_Move_Next(&TokenIter);
    if(!Meta_Check_Token(TokenIter.Token, ')')) {
        if (!Meta_Check_Token(TokenIter.Token, ',')) {
            Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing ',' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
            return NULL;
        }
        
        Meta_Token_Iter_Move_Next(&TokenIter);
    }
    
	while (TokenIter.Token && TokenIter.Token->Type != ')') {
        size_t ParamTokenCount = 0;
        meta_token* FirstTokenForParam = NULL;
        
        while(TokenIter.Token && TokenIter.Token->Type != ')' && TokenIter.Token->Type != ',') {
            // '&' and '&&' are their own tokens. They belong to the type, as in 'const entry& Name'.
            b32 IsReference = TokenIter.Token->Type == '&' || TokenIter.Token->Type == META_TOKEN_TYPE_LOG_AND;
            if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER) && !IsReference) {
                Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected identifier after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
                return NULL;
            }
            
            ParamTokenCount++;
            if(!FirstTokenForParam) FirstTokenForParam = TokenIter.Token;
            Meta_Token_Iter_Move_Next(&TokenIter);
        }
        
        if(ParamTokenCount < 2) {
            Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Invalid function parameter declaration");
			return NULL;
        }
        
        meta_parameter* Parameter = Arena_Push_Struct(Parser->Arena, meta_parameter);
        meta_token* LastTokenForParam = TokenIter.PrevToken;
        if (!Meta_Check_Token(LastTokenForParam, META_TOKEN_TYPE_IDENTIFIER)) {
            Report_Error(Parser->Tokenizer->FilePath, LastTokenForParam->LineNumber, "Invalid function parameter declaration");
            return NULL;
        }
        Parameter->Name = String_Copy((allocator*)Parser->Arena, LastTokenForParam->Identifier);
        
        arena* Scratch = Scratch_Get();
        sstream_writer TypeWriter = SStream_Writer_Begin((allocator*)Scratch);
        
        meta_token* TypeToken = FirstTokenForParam;
        for(size_t i = 0; i < (ParamTokenCount-1); i++) {
            b32 IsReference = TypeToken->Type == '&' || TypeToken->Type == META_TOKEN_TYPE_LOG_AND;
            if (i > 0 && !IsReference) {
                SStream_Writer_Add(&TypeWriter, String_Lit(" "));
            }
            SStream_Writer_Add(&TypeWriter, TypeToken->Identifier);
            TypeToken = TypeToken->Next;
        }
        Parameter->Type = SStream_Writer_Join(&TypeWriter, (allocator*)Parser->Arena, String_Empty());
        Scratch_Release();
        
		SLL_Push_Back(Function->FirstParameter, Function->LastParameter, Parameter);
		Function->ParameterCount++;
        
        if(!Meta_Check_Token(TokenIter.Token, ')')) {
            if (!Meta_Check_Token(TokenIter.Token, ',')) {
                Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing ',' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
                return NULL;
            }
            
            Meta_Token_Iter_Move_Next(&TokenIter);
        }
	}
    
	
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ')' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}

	Function->Signature = Meta_Function_Signature((allocator*)Parser->Arena, Function->Name, Function->FirstParameter);
	meta_function_type* Existing = NULL;
	if (Hashmap_Find(&Parser->FunctionMap, &Function->Signature, &Existing) || Hashmap_Find(&Parser->ImportedFunctionMap, &Function->Signature, &Existing)) {
		Report_Error(Parser->Tokenizer->FilePath, FunctionNameToken->LineNumber, "Duplicate function '%.*s'", Function->Signature.Size, Function->Signature.Ptr);
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_RETURN_ARROW)) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '->' after ')'");
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected identifier after '->'");
		return NULL;
	}

	string ReturnType = TokenIter.Token->Identifier;

	Meta_Token_Iter_Move_Next(&TokenIter);
	if(Meta_Check_Token(TokenIter.Token, '>')) {
		Function->ReturnType = String_Concat((allocator*)Parser->Arena, ReturnType, String_Lit(">"));
		Meta_Token_Iter_Move_Next(&TokenIter);
	} else {
		Function->ReturnType = String_Copy((allocator*)Parser->Arena, ReturnType);
	}
        
	if (!Meta_Check_Token(TokenIter.Token, '{')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '{' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	meta_token_list CodeTokenList = { 0 };
    
	Meta_Token_Iter_Move_Next(&TokenIter);
    
	size_t BracketStackIndex = 0;
	while (TokenIter.Token && (TokenIter.Token->Type != '}' || BracketStackIndex)) {
		switch (TokenIter.Token->Type) {
			case '{': { BracketStackIndex++; } break;
			case '}': { BracketStackIndex--; } break;
            
			case META_TOKEN_TYPE_IDENTIFIER: {
				meta_macro* Macro;
				if (Meta_Parser_Find_Macro(Parser, TokenIter.Token->Identifier, &Macro)) {
					Token = Meta_Parse_And_Replace_Macro(Parser, TokenIter.Token, Macro);
					if (!Token) return NULL;
					TokenIter = Meta_Begin_Simple_Token_Iter(Token);
					Meta_Token_Iter_Move_Next(&TokenIter);
					continue;
				}
			} break;
            
			case META_TOKEN_TYPE_FOR: {
				meta_for_loop_context_stack ForLoopStack = { 0 };
				meta_token_list NewTokens = { 0 };
				meta_token_list ForEachTokens = { .First = TokenIter.Token };
                
				ForEachTokens.Last = Meta_Parse_And_Expand_For(Parser, TokenIter.Token, &ForLoopStack, &NewTokens);
				
				if (!ForEachTokens.Last) return NULL;
                
				if (NewTokens.Count) {
					Meta_Tokens_Replace(&ForEachTokens, &NewTokens);
					Meta_Tokens_Free(Parser->Tokenizer, &ForEachTokens);
					Token = NewTokens.First->Prev;
				} else {
					//Remove the for loop tokens
					meta_token* PrevToken = ForEachTokens.First->Prev;
					meta_token* NextToken = ForEachTokens.Last->Next;

					PrevToken->Next = NextToken;
					NextToken->Prev = PrevToken;

					//Meta_Tokens_Free(Parser->Tokenizer, &ForEachTokens);

					Token = PrevToken;
				}
                
				TokenIter = Meta_Begin_Simple_Token_Iter(Token);
				Meta_Token_Iter_Move_Next(&TokenIter);
				continue;
			} break;
		}
        
		if (!TokenIter.Token) {
			return NULL;
		}
        
		if (!CodeTokenList.Count) {
			CodeTokenList.First = TokenIter.Token;
		}
		CodeTokenList.Count++;
        
		Meta_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!TokenIter.Token || TokenIter.Token->Type != '}' || BracketStackIndex) {
		meta_token* At = TokenIter.Token ? TokenIter.Token : TokenIter.PrevToken;
		size_t Line = At ? At->LineNumber : 0;
		Report_Error(Parser->Tokenizer->FilePath, Line, "Unexpected end of function");
		return NULL;
	}
    
	CodeTokenList.Last = TokenIter.PrevToken;
	Function->CodeTokens = CodeTokenList;
    
	meta_token* Result = TokenIter.Token;
	if (TokenIter.Token->Next &&
		TokenIter.Token->Next->Type == META_TOKEN_TYPE_IDENTIFIER &&
		String_Equals(TokenIter.Token->Next->Identifier, String_Lit("Tags"))) {
		arena* Scratch2 = Scratch_Get();
		Result = Meta_Parse_Tags(Parser, TokenIter.Token->Next, &Function->Tags, Scratch2);
		Scratch_Release();
        
		if (!Result) return NULL;
		Result = Result->Prev;
	}
    
	Hashmap_Add(&Parser->FunctionMap, &Function->Signature, &Function);
	return Result;
}

function meta_token* Meta_Parse_Struct_Or_Global(meta_parser* Parser, meta_token* Token, arena* Scratch) {
	Assert(Token->Type == META_TOKEN_TYPE_STRUCT || Token->Type == META_TOKEN_TYPE_GLOBAL);
    
	meta_token_type StructType = Token->Type;
	string StructOrGlobal = StructType == META_TOKEN_TYPE_STRUCT ? String_Lit("struct") : String_Lit("global");
	string StructOrGlobalPascal = String_Pascal_Case((allocator*)Scratch, StructOrGlobal);
    
	meta_token_iter TokenIter = Meta_Begin_Simple_Token_Iter(Token->Next);
	if (!Meta_Check_Token(TokenIter.Token, '(')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing '(' after %.*s declaration", StructOrGlobal.Size, StructOrGlobal.Ptr);
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, META_TOKEN_TYPE_IDENTIFIER)) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "%.*s must start with a valid name", (int)StructOrGlobalPascal.Size, StructOrGlobalPascal.Ptr);
		return NULL;
	}
    
	meta_token* StructNameToken = TokenIter.Token;
	string StructName = TokenIter.Token->Identifier;
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, ')')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ')' after the %.*s name", StructOrGlobal.Size, StructOrGlobal.Ptr);
		return NULL;
	}
    
	Meta_Token_Iter_Move_Next(&TokenIter);
	if (!Meta_Check_Token(TokenIter.Token, '{')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '{' after ')'");
		return NULL;
	}
    
	hashmap* StructMap = StructType == META_TOKEN_TYPE_STRUCT ? &Parser->StructMap : &Parser->GlobalMap;
	hashmap* ImportedStructMap = StructType == META_TOKEN_TYPE_STRUCT ? &Parser->ImportedStructMap : &Parser->ImportedGlobalMap;
    
	meta_struct_type* Struct = NULL;
	if (Hashmap_Find(StructMap, &StructName, &Struct) || Hashmap_Find(ImportedStructMap, &StructName, &Struct)) {
		Report_Error(Parser->Tokenizer->FilePath, StructNameToken->LineNumber, "Duplicate %.*s names '%.*s'", StructOrGlobal.Size, StructOrGlobal.Ptr, StructName.Size, StructName.Ptr);
		return NULL;
	}
    
	Assert(!Struct);
    
	Struct = Arena_Push_Struct(Parser->Arena, meta_struct_type);
	Struct->Name = String_Copy((allocator*)Parser->Arena, StructName);
    
	Meta_Token_Iter_Move_Next(&TokenIter);
    
	size_t BracketStackIndex = 0;
	while (TokenIter.Token && (TokenIter.Token->Type != '}' || BracketStackIndex)) {
		switch (TokenIter.Token->Type) {
			case '{': { BracketStackIndex++; } break;
			case '}': { BracketStackIndex--; } break;
            
			case META_TOKEN_TYPE_IDENTIFIER: {
				//If we see an identifier in a struct, the only valid
				//code it can be is if its a macro expansion call. This
				//must be in the format of MACRO_NAME -> ( -> parameters -> )
				//with the amount of parameters matching whats in the macro
				//definition
                
				meta_macro* Macro;
				if (Meta_Parser_Find_Macro(Parser, TokenIter.Token->Identifier, &Macro)) {
					Token = Meta_Parse_And_Replace_Macro(Parser, TokenIter.Token, Macro);
					if (!Token) return NULL;
					TokenIter = Meta_Begin_Simple_Token_Iter(Token);
				} else {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected identifier '%.*s' in %.*s. Expected META_VARIABLE, META_FOR, or a macro", (int)TokenIter.Token->Identifier.Size, TokenIter.Token->Identifier.Ptr, (int)StructOrGlobal.Size, StructOrGlobal.Ptr);
					return NULL;
				}
			} break;
            
			case META_TOKEN_TYPE_VARIABLE_ENTRY: {
				meta_token* StructToken = Meta_Parse_Variable_Entry(Parser, Struct, TokenIter.Token);
				TokenIter = Meta_Begin_Simple_Token_Iter(StructToken);
			} break;

			case META_TOKEN_TYPE_FOR: {
				meta_for_loop_context_stack ForLoopStack = { 0 };
				meta_token_list NewTokens = { 0 };
				meta_token_list ForEachTokens = { .First = TokenIter.Token };

				ForEachTokens.Last = Meta_Parse_And_Expand_For(Parser, TokenIter.Token, &ForLoopStack, &NewTokens);
				if (!ForEachTokens.Last) return NULL;

				if (NewTokens.Count) {
					Meta_Tokens_Replace(&ForEachTokens, &NewTokens);
					Meta_Tokens_Free(Parser->Tokenizer, &ForEachTokens);
					TokenIter = Meta_Begin_Simple_Token_Iter(NewTokens.First->Prev);
				} else {
					meta_token* PrevToken = ForEachTokens.First->Prev;
					meta_token* NextToken = ForEachTokens.Last->Next;

					PrevToken->Next = NextToken;
					NextToken->Prev = PrevToken;

					TokenIter = Meta_Begin_Simple_Token_Iter(PrevToken);
				}
			} break;
            
			case META_TOKEN_TYPE_STRUCT: 
			case META_TOKEN_TYPE_GLOBAL: {
				arena* Scratch2 = Scratch_Get();
				meta_token* StructToken = Meta_Parse_Struct_Or_Global(Parser, TokenIter.Token, Scratch2);
				Scratch_Release();
				TokenIter = Meta_Begin_Simple_Token_Iter(StructToken);
			} break;
            
			case META_TOKEN_TYPE_ENUM: {
				meta_token* StructToken = Meta_Parse_Enum(Parser, TokenIter.Token);
				TokenIter = Meta_Begin_Simple_Token_Iter(StructToken);
			} break;
            
			case META_TOKEN_TYPE_FUNCTION: 
			case META_TOKEN_TYPE_EXPORT_FUNCTION:
			case META_TOKEN_TYPE_INLINE_FUNCTION: {
				meta_token* StructToken = Meta_Parse_Function(Parser, TokenIter.Token);
				TokenIter = Meta_Begin_Simple_Token_Iter(StructToken);
			} break;
            
			case META_TOKEN_TYPE_MACRO: {
				meta_token* StructToken = Meta_Parse_Macro(Parser, TokenIter.Token);
				TokenIter = Meta_Begin_Simple_Token_Iter(StructToken);
			} break;
            
			default: {
				Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected token '%.*s'", TokenIter.Token->Identifier.Size, TokenIter.Token->Identifier.Ptr);
				return NULL;
			} break;
		}
        
		if (!TokenIter.Token) {
			return NULL;
		}
        
		Meta_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Meta_Check_Token(TokenIter.Token, '}') || BracketStackIndex) {
		size_t Line = TokenIter.PrevToken ? TokenIter.PrevToken->LineNumber : 0;
		Report_Error(Parser->Tokenizer->FilePath, Line, "Unexpected end of %.*s", (int)StructOrGlobal.Size, StructOrGlobal.Ptr);
		return NULL;
	}
    
	Hashmap_Add(StructMap, &Struct->Name, &Struct);
	return TokenIter.Token;
}

function meta_token* Meta_Parse_Include(meta_parser* Parser, meta_token* Token, string* OutPath);

function b32 Meta_Parser_Evaluate(meta_parser* Parser) {
	meta_token_list* Tokens = &Parser->Tokenizer->Tokens;
    
	meta_token* Token = Tokens->First;
	while (Token) {
        
		switch (Token->Type) {
			case META_TOKEN_TYPE_MACRO: {
				Token = Meta_Parse_Macro(Parser, Token);
			} break;
            
			case META_TOKEN_TYPE_STRUCT: 
			case META_TOKEN_TYPE_GLOBAL: {
				arena* Scratch = Scratch_Get();
				Token = Meta_Parse_Struct_Or_Global(Parser, Token, Scratch);
				Scratch_Release();
			} break;
            
			case META_TOKEN_TYPE_ENUM: {
				Token = Meta_Parse_Enum(Parser, Token);
			} break;
            
			case META_TOKEN_TYPE_FUNCTION:
			case META_TOKEN_TYPE_EXPORT_FUNCTION:
			case META_TOKEN_TYPE_INLINE_FUNCTION: {
				Token = Meta_Parse_Function(Parser, Token);
			} break;

			case META_TOKEN_TYPE_INCLUDE: {
				Token = Meta_Parse_Include(Parser, Token, NULL);
			} break;
            
			case META_TOKEN_TYPE_IDENTIFIER: {
				meta_macro* Macro;
				if (Meta_Parser_Find_Macro(Parser, Token->Identifier, &Macro)) {
					Token = Meta_Parse_And_Replace_Macro(Parser, Token, Macro);
				} else {
					Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Unexpected identifier '%.*s'. Expected a declaration or macro call", (int)Token->Identifier.Size, Token->Identifier.Ptr);
					return false;
				}
			} break;

			case META_TOKEN_TYPE_FOR: {
				meta_for_loop_context_stack ForLoopStack = { 0 };
				meta_token_list NewTokens = { 0 };
				meta_token_list ForEachTokens = { .First = Token };

				ForEachTokens.Last = Meta_Parse_And_Expand_For(Parser, Token, &ForLoopStack, &NewTokens);
				if (!ForEachTokens.Last) return false;

				if (NewTokens.Count) {
					Meta_Tokens_Replace(&ForEachTokens, &NewTokens);
					Meta_Tokens_Free(Parser->Tokenizer, &ForEachTokens);
					if (!NewTokens.First->Prev) {
						Parser->Tokenizer->Tokens.First = NewTokens.First;
					}
					Token = NewTokens.First->Prev;
					if (!Token) {
						Token = NewTokens.First;
						continue;
					}
				} else {
					meta_token* PrevToken = ForEachTokens.First->Prev;
					meta_token* NextToken = ForEachTokens.Last->Next;
					if (PrevToken) PrevToken->Next = NextToken;
					if (NextToken) NextToken->Prev = PrevToken;
					if (!PrevToken) {
						Parser->Tokenizer->Tokens.First = NextToken;
					}
					if (PrevToken) {
						Token = PrevToken;
					} else if (NextToken) {
						Token = NextToken;
						continue;
					} else {
						return true;
					}
				}
			} break;

			default: {
				Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Unexpected token '%.*s'", Token->Identifier.Size, Token->Identifier.Ptr);
				return false;
			} break;
		}
        
		if (!Token) {
			return false;
		}
        
		Token = Token->Next;
	}
    
	return true;
}

function b32 Meta_Parser_Init_Maps(meta_parser* Parser, arena* ParserArena, meta_parser_process_info* ProcessInfo) {
	Parser->Arena = ParserArena;
	Parser->MacroMap      = Hashmap_Init((allocator*)ParserArena, sizeof(meta_macro*), sizeof(string), Hash_String, Compare_String);
	Parser->StructMap     = Hashmap_Init((allocator*)ParserArena, sizeof(meta_struct_type*), sizeof(string), Hash_String, Compare_String);
	Parser->GlobalMap     = Hashmap_Init((allocator*)ParserArena, sizeof(meta_struct_type*), sizeof(string), Hash_String, Compare_String);
	Parser->StructInfoMap = Hashmap_Init((allocator*)ParserArena, sizeof(meta_struct_type*), sizeof(string), Hash_String, Compare_String);
	Parser->UnionInfoMap  = Hashmap_Init((allocator*)ParserArena, sizeof(meta_struct_type*), sizeof(string), Hash_String, Compare_String);
	Parser->EnumMap 	  = Hashmap_Init((allocator*)ParserArena, sizeof(meta_enum_type*), sizeof(string), Hash_String, Compare_String);
	Parser->EnumInfoMap   = Hashmap_Init((allocator*)ParserArena, sizeof(meta_enum_type*), sizeof(string), Hash_String, Compare_String);
	Parser->FunctionMap   = Hashmap_Init((allocator*)ParserArena, sizeof(meta_function_type*), sizeof(string), Hash_String, Compare_String);
	Parser->FunctionInfoMap = Hashmap_Init((allocator*)ParserArena, sizeof(meta_function_type*), sizeof(string), Hash_String, Compare_String);
	Parser->MacroParamMap = Hashmap_Init((allocator*)ParserArena, sizeof(meta_token_list), sizeof(string), Hash_String, Compare_String);
	Parser->ImportedStructMap = Hashmap_Init((allocator*)ParserArena, sizeof(meta_struct_type*), sizeof(string), Hash_String, Compare_String);
	Parser->ImportedGlobalMap = Hashmap_Init((allocator*)ParserArena, sizeof(meta_struct_type*), sizeof(string), Hash_String, Compare_String);
	Parser->ImportedEnumMap = Hashmap_Init((allocator*)ParserArena, sizeof(meta_enum_type*), sizeof(string), Hash_String, Compare_String);
	Parser->ImportedFunctionMap = Hashmap_Init((allocator*)ParserArena, sizeof(meta_function_type*), sizeof(string), Hash_String, Compare_String);
	Parser->ImportedMacroMap = Hashmap_Init((allocator*)ParserArena, sizeof(meta_macro*), sizeof(string), Hash_String, Compare_String);

	if (ProcessInfo) {
		for (size_t i = 0; i < ProcessInfo->StructCount; i++) {
			Hashmap_Add(&Parser->StructInfoMap, &ProcessInfo->Structs[i]->Name, &ProcessInfo->Structs[i]);
		}

		for (size_t i = 0; i < ProcessInfo->UnionCount; i++) {
			Hashmap_Add(&Parser->UnionInfoMap, &ProcessInfo->Unions[i]->Name, &ProcessInfo->Unions[i]);
		}

		for (size_t i = 0; i < ProcessInfo->EnumCount; i++) {
			Hashmap_Add(&Parser->EnumInfoMap, &ProcessInfo->Enums[i]->Name, &ProcessInfo->Enums[i]);
		}

		for (size_t i = 0; i < ProcessInfo->FunctionCount; i++) {
			meta_function_type* Function = ProcessInfo->Functions[i];
			if (String_Is_Empty(Function->Signature)) {
				Function->Signature = Meta_Function_Signature((allocator*)ParserArena, Function->Name, Function->FirstParameter);
			}
			meta_function_type* Existing = NULL;
			if (Hashmap_Find(&Parser->FunctionInfoMap, &Function->Signature, &Existing)) {
				Report_Error(Parser->Tokenizer ? Parser->Tokenizer->FilePath : String_Empty(), 0, "Duplicate function '%.*s'", Function->Signature.Size, Function->Signature.Ptr);
				return false;
			}
			Hashmap_Add(&Parser->FunctionInfoMap, &Function->Signature, &Function);
		}
	}

	return true;
}

function b32 Meta_Parser_Begin(meta_parser* Parser, string FilePath, string Content, arena* ParserArena, meta_parser_process_info* ProcessInfo) {
	meta_tokenizer* Tokenizer = Arena_Push_Struct(ParserArena, meta_tokenizer);
	Tokenizer->FilePath = FilePath;

	if (!Meta_Parser_Generate_Tokens(Tokenizer, ParserArena, Content)) {
		return false;
	}

	Parser->Tokenizer = Tokenizer;
	if (!Meta_Parser_Init_Maps(Parser, ParserArena, ProcessInfo)) return false;
	return true;
}

function meta_token* Meta_Parse_Include(meta_parser* Parser, meta_token* Token, string* OutPath) {
	Assert(Token->Type == META_TOKEN_TYPE_INCLUDE);

	meta_token* Open = Token->Next;
	if (!Meta_Check_Token(Open, '(')) {
		Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Expected '(' after META_INCLUDE");
		return NULL;
	}

	meta_token* PathToken = Open->Next;
	if (!PathToken || PathToken->Type == ')') {
		size_t LineNumber = Open ? Open->LineNumber : Token->LineNumber;
		Report_Error(Parser->Tokenizer->FilePath, LineNumber, "Expected a quoted path after META_INCLUDE");
		return NULL;
	}

	// '/' is its own token, so a quoted path is several tokens. Join them
	// back together before stripping the quotes.
	arena* Scratch = Scratch_Get();
	sstream_writer PathWriter = SStream_Writer_Begin((allocator*)Scratch);
	meta_token* Cursor = PathToken;
	while (Cursor && Cursor->Type != ')') {
		SStream_Writer_Add(&PathWriter, Cursor->Identifier);
		Cursor = Cursor->Next;
	}

	if (!Meta_Check_Token(Cursor, ')')) {
		Report_Error(Parser->Tokenizer->FilePath, PathToken->LineNumber, "Expected ')' after META_INCLUDE path");
		Scratch_Release();
		return NULL;
	}

	string RawPath = SStream_Writer_Join(&PathWriter, (allocator*)Scratch, String_Empty());
	if (RawPath.Size < 2 || RawPath.Ptr[0] != '"' || RawPath.Ptr[RawPath.Size - 1] != '"') {
		Report_Error(Parser->Tokenizer->FilePath, PathToken->LineNumber, "META_INCLUDE path must be a quoted string");
		Scratch_Release();
		return NULL;
	}

	string Path = String_Substr(RawPath, 1, RawPath.Size - 1);
	if (String_Is_Empty(Path)) {
		Report_Error(Parser->Tokenizer->FilePath, PathToken->LineNumber, "META_INCLUDE path is empty");
		Scratch_Release();
		return NULL;
	}

	if (OutPath) *OutPath = String_Copy((allocator*)Parser->Arena, Path);
	Scratch_Release();
	return Cursor;
}

Dynamic_Array_Define(meta_include_path, meta_include_path);
Dynamic_Array_Implement(meta_include_path, meta_include_path, Meta_Include_Path);

function b32 Meta_Parser_Collect_Includes(meta_parser* Parser, arena* Arena, meta_include_path_array* OutIncludes) {
	Memory_Clear(OutIncludes, sizeof(meta_include_path_array));
	dynamic_meta_include_path_array Includes = Dynamic_Meta_Include_Path_Array_Init((allocator*)Arena);

	size_t Depth = 0;
	for (meta_token* Token = Parser->Tokenizer->Tokens.First; Token; Token = Token->Next) {
		if (Token->Type == '{') {
			Depth++;
			continue;
		}
		if (Token->Type == '}') {
			if (Depth == 0) {
				Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Unexpected '}'");
				return false;
			}
			Depth--;
			continue;
		}
		if (Token->Type != META_TOKEN_TYPE_INCLUDE) continue;

		if (Depth != 0) {
			Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "META_INCLUDE must be at file scope");
			return false;
		}

		string Path;
		meta_token* End = Meta_Parse_Include(Parser, Token, &Path);
		if (!End) return false;

		meta_include_path Ref = {
			.Path = String_Copy((allocator*)Arena, Path),
			.LineNumber = Token->LineNumber
		};
		Dynamic_Meta_Include_Path_Array_Add(&Includes, Ref);
		Token = End;
	}

	OutIncludes->Ptr = Includes.Ptr;
	OutIncludes->Count = Includes.Count;
	return true;
}

function b32 Meta_Parser_Import_Structs(meta_parser* Parser, hashmap* DstMap, hashmap* SrcMap, string SourceFile, string Kind) {
	string DstFile = Parser->Tokenizer ? Parser->Tokenizer->FilePath : String_Empty();
	for (size_t i = 0; i < SrcMap->ItemCount; i++) {
		string Name;
		meta_struct_type* Struct = NULL;
		Hashmap_Get_Key_Value(SrcMap, i, &Name, &Struct);

		meta_struct_type* Existing = NULL;
		if (Hashmap_Find(DstMap, &Name, &Existing)) {
			Report_Error(DstFile, 0, "Duplicate %.*s '%.*s' imported from '%.*s'", Kind.Size, Kind.Ptr, Name.Size, Name.Ptr, SourceFile.Size, SourceFile.Ptr);
			return false;
		}
		Hashmap_Add(DstMap, &Struct->Name, &Struct);
	}
	return true;
}

function b32 Meta_Parser_Import_Macros(meta_parser* Parser, hashmap* SrcMap, string SourceFile);

function b32 Meta_Parser_Import(meta_parser* Parser, meta_parser* Source) {
	string SourceFile = Source->Tokenizer ? Source->Tokenizer->FilePath : String_Empty();
	if (!Meta_Parser_Import_Structs(Parser, &Parser->ImportedStructMap, &Source->StructMap, SourceFile, String_Lit("struct"))) return false;
	if (!Meta_Parser_Import_Structs(Parser, &Parser->ImportedGlobalMap, &Source->GlobalMap, SourceFile, String_Lit("global"))) return false;

	string DstFile = Parser->Tokenizer ? Parser->Tokenizer->FilePath : String_Empty();

	for (size_t i = 0; i < Source->EnumMap.ItemCount; i++) {
		string Name;
		meta_enum_type* Enum = NULL;
		Hashmap_Get_Key_Value(&Source->EnumMap, i, &Name, &Enum);
		meta_enum_type* Existing = NULL;
		if (Hashmap_Find(&Parser->ImportedEnumMap, &Name, &Existing)) {
			Report_Error(DstFile, 0, "Duplicate enum '%.*s' imported from '%.*s'", Name.Size, Name.Ptr, SourceFile.Size, SourceFile.Ptr);
			return false;
		}
		Hashmap_Add(&Parser->ImportedEnumMap, &Enum->Name, &Enum);
	}

	for (size_t i = 0; i < Source->FunctionMap.ItemCount; i++) {
		meta_function_type* Function = NULL;
		Hashmap_Get_Value(&Source->FunctionMap, i, &Function);
		meta_function_type* Existing = NULL;
		if (Hashmap_Find(&Parser->ImportedFunctionMap, &Function->Signature, &Existing)) {
			Report_Error(DstFile, 0, "Duplicate function '%.*s' imported from '%.*s'", Function->Signature.Size, Function->Signature.Ptr, SourceFile.Size, SourceFile.Ptr);
			return false;
		}
		Hashmap_Add(&Parser->ImportedFunctionMap, &Function->Signature, &Function);
	}

	if (!Meta_Parser_Import_Macros(Parser, &Source->MacroMap, SourceFile)) return false;
	if (!Meta_Parser_Import_Macros(Parser, &Source->ImportedMacroMap, SourceFile)) return false;

	return true;
}

function b32 Meta_Parser_Import_Macros(meta_parser* Parser, hashmap* SrcMap, string SourceFile) {
	string DstFile = Parser->Tokenizer ? Parser->Tokenizer->FilePath : String_Empty();
	for (size_t i = 0; i < SrcMap->ItemCount; i++) {
		string Name;
		meta_macro* Macro = NULL;
		Hashmap_Get_Key_Value(SrcMap, i, &Name, &Macro);

		meta_macro* Existing = NULL;
		if (Hashmap_Find(&Parser->ImportedMacroMap, &Name, &Existing) || Hashmap_Find(&Parser->MacroMap, &Name, &Existing)) {
			if (Existing == Macro) continue;
			Report_Error(DstFile, 0, "Duplicate macro '%.*s' imported from '%.*s'", Name.Size, Name.Ptr, SourceFile.Size, SourceFile.Ptr);
			return false;
		}
		Hashmap_Add(&Parser->ImportedMacroMap, &Macro->Name, &Macro);
	}
	return true;
}

function b32 Meta_Path_Is_Absolute(string Path) {
	if (String_Is_Empty(Path)) return false;
	if (Path.Ptr[0] == '/' || Path.Ptr[0] == '\\') return true;
	if (Path.Size >= 2 && Path.Ptr[1] == ':') return true;
	return false;
}

function b32 Meta_Resolve_Include_Path(arena* Arena, string IncludingFile, size_t LineNumber, string IncludePath, string* IncludeDirs, size_t IncludeDirCount, string* OutPath) {
	arena* Scratch = Scratch_Get();
	sstream_writer Tried = SStream_Writer_Begin((allocator*)Scratch);
	SStream_Writer_Add_Format(&Tried, "Could not find meta include '%.*s'. Tried", IncludePath.Size, IncludePath.Ptr);

	if (Meta_Path_Is_Absolute(IncludePath)) {
		SStream_Writer_Add_Format(&Tried, "'%.*s'", IncludePath.Size, IncludePath.Ptr);
		if (OS_Is_File_Path(IncludePath)) {
			*OutPath = OS_Sanitize_Path((allocator*)Arena, IncludePath);
			Scratch_Release();
			return true;
		}
		string Message = SStream_Writer_Join(&Tried, (allocator*)Scratch, String_Lit(" "));
		Report_Error(IncludingFile, LineNumber, "%.*s", (int)Message.Size, Message.Ptr);
		Scratch_Release();
		return false;
	}

	string Directory = String_Get_Directory_Path(IncludingFile);
	string Relative = String_Directory_Concat((allocator*)Scratch, Directory, IncludePath);
	SStream_Writer_Add_Format(&Tried, "'%.*s'", Relative.Size, Relative.Ptr);
	if (OS_Is_File_Path(Relative)) {
		*OutPath = OS_Sanitize_Path((allocator*)Arena, Relative);
		Scratch_Release();
		return true;
	}

	for (size_t DirIndex = 0; DirIndex < IncludeDirCount; DirIndex++) {
		string Candidate = String_Directory_Concat((allocator*)Scratch, IncludeDirs[DirIndex], IncludePath);
		SStream_Writer_Add_Format(&Tried, "'%.*s'", Candidate.Size, Candidate.Ptr);
		if (OS_Is_File_Path(Candidate)) {
			*OutPath = OS_Sanitize_Path((allocator*)Arena, Candidate);
			Scratch_Release();
			return true;
		}
	}

	string Message = SStream_Writer_Join(&Tried, (allocator*)Scratch, String_Lit(" "));
	Report_Error(IncludingFile, LineNumber, "%.*s", (int)Message.Size, Message.Ptr);
	Scratch_Release();
	return false;
}

function b32 Meta_Order_Visit(meta_file_dependency* Files, size_t FileCount, hashmap* IndexByPath, u32* Color, u32* OutOrder, size_t* OrderCount, u32 Index) {
	if (Index >= FileCount) {
		Report_Error(String_Empty(), 0, "Meta include order index is out of range");
		return false;
	}
	if (Color[Index] == 1) {
		Report_Error(Files[Index].Path, 0, "Cycle in meta includes involving '%.*s'", Files[Index].Path.Size, Files[Index].Path.Ptr);
		return false;
	}
	if (Color[Index] == 2) return true;

	Color[Index] = 1;
	meta_file_dependency* File = &Files[Index];
	for (size_t DepIndex = 0; DepIndex < File->DependencyCount; DepIndex++) {
		u32 Dependency;
		if (!Hashmap_Find(IndexByPath, &File->Dependencies[DepIndex], &Dependency)) {
			Report_Error(File->Path, 0, "Meta include '%.*s' was not found in the file list", File->Dependencies[DepIndex].Size, File->Dependencies[DepIndex].Ptr);
			return false;
		}
		if (!Meta_Order_Visit(Files, FileCount, IndexByPath, Color, OutOrder, OrderCount, Dependency)) return false;
	}

	Color[Index] = 2;
	OutOrder[(*OrderCount)++] = Index;
	return true;
}

function b32 Meta_Order_File_Dependencies(arena* Arena, meta_file_dependency* Files, size_t FileCount, u32* OutOrder) {
	hashmap IndexByPath = Hashmap_Init((allocator*)Arena, sizeof(u32), sizeof(string), Hash_String, Compare_String);
	for (size_t FileIndex = 0; FileIndex < FileCount; FileIndex++) {
		u32 Existing;
		if (Hashmap_Find(&IndexByPath, &Files[FileIndex].Path, &Existing)) {
			Report_Error(Files[FileIndex].Path, 0, "Duplicate meta file '%.*s'", Files[FileIndex].Path.Size, Files[FileIndex].Path.Ptr);
			return false;
		}
		u32 Index = (u32)FileIndex;
		Hashmap_Add(&IndexByPath, &Files[FileIndex].Path, &Index);
	}

	u32* Color = Arena_Push_Array(Arena, FileCount, u32);
	size_t OrderCount = 0;
	for (size_t FileIndex = 0; FileIndex < FileCount; FileIndex++) {
		if (!Meta_Order_Visit(Files, FileCount, &IndexByPath, Color, OutOrder, &OrderCount, (u32)FileIndex)) return false;
	}
	if (OrderCount != FileCount) {
		Report_Error(String_Empty(), 0, "Meta include order did not visit every file");
		return false;
	}
	return true;
}

function b32 Meta_Parser_Parse(meta_parser* Parser, string FilePath, string Content, arena* ParserArena, meta_parser_process_info* ProcessInfo) {
	if (!Meta_Parser_Begin(Parser, FilePath, Content, ParserArena, ProcessInfo)) return false;
	if (!Parser->Tokenizer->Tokens.First) return false;
	return Meta_Parser_Evaluate(Parser);
}