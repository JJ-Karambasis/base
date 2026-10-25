function b32 Meta_Test_Parse(arena* Arena, string Content, meta_parser_process_info* Info, meta_parser* Parser) {
	Meta_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);
	Memory_Clear(Parser, sizeof(meta_parser));

	b32 Result = Meta_Parser_Parse(Parser, String_Lit("test.meta"), Content, Arena, Info);
	if (!Result) {
		string ErrorText = SStream_Writer_Join(&G_ErrorStream, (allocator*)Arena, String_Lit("\n"));
		printf("%.*s\n", (int)ErrorText.Size, ErrorText.Ptr);
		return false;
	}
	return true;
}

function meta_struct_type* Meta_Test_Find_Struct(meta_parser* Parser, string Name) {
	meta_struct_type* Struct = NULL;
	if (!Hashmap_Find(&Parser->StructMap, &Name, &Struct)) {
		return NULL;
	}
	return Struct;
}

UTEST(Meta_Parser, ForLoopCopiesPreviousStructMembers) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(point) {\n"
		"    META_VARIABLE(f32, X);\n"
		"    META_VARIABLE(f32, Y);\n"
		"}\n"
		"META_STRUCT(widget) {\n"
		"    META_FOR(point, flags: NoBraces) {\n"
		"        META_VARIABLE(${META_ENTRY_TYPE}, ${META_ENTRY_NAME});\n"
		"    }\n"
		"    META_VARIABLE(u32, Extra);\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_struct_type* Point = Meta_Test_Find_Struct(&Parser, String_Lit("point"));
	ASSERT_TRUE(Point != NULL);
	ASSERT_EQ(Point->EntryCount, (size_t)2);

	meta_struct_type* Widget = Meta_Test_Find_Struct(&Parser, String_Lit("widget"));
	ASSERT_TRUE(Widget != NULL);
	ASSERT_EQ(Widget->EntryCount, (size_t)3);

	meta_variable_entry* Entry = Widget->FirstEntry;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("f32")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("X")));

	Entry = Entry->Next;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("f32")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Y")));

	Entry = Entry->Next;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("u32")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Extra")));
	ASSERT_TRUE(Entry->Next == NULL);

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ForLoopCopiesSourceStructMembers) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	meta_variable_entry Height = { 0 };
	Height.Type = String_Lit("s32");
	Height.Name = String_Lit("Height");

	meta_variable_entry Width = { 0 };
	Width.Type = String_Lit("s32");
	Width.Name = String_Lit("Width");
	Width.Next = &Height;

	meta_struct_type Size = { 0 };
	Size.Name = String_Lit("size");
	Size.FirstEntry = &Width;
	Size.LastEntry = &Height;
	Size.EntryCount = 2;

	meta_struct_type* Structs[] = { &Size };
	meta_parser_process_info Info = { 0 };
	Info.Structs = Structs;
	Info.StructCount = 1;

	string Content = String_Lit(
		"META_STRUCT(copy) {\n"
		"    META_FOR(size, flags: NoBraces) {\n"
		"        META_VARIABLE(${META_ENTRY_TYPE}, ${META_ENTRY_NAME});\n"
		"    }\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, &Info, &Parser));

	meta_struct_type* Copy = Meta_Test_Find_Struct(&Parser, String_Lit("copy"));
	ASSERT_TRUE(Copy != NULL);
	ASSERT_EQ(Copy->EntryCount, (size_t)2);

	meta_variable_entry* Entry = Copy->FirstEntry;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("s32")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Width")));

	Entry = Entry->Next;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("s32")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Height")));
	ASSERT_TRUE(Entry->Next == NULL);

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, EntryDefaultValue) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	meta_variable_entry Position = { 0 };
	Position.Type = String_Lit("v3");
	Position.Name = String_Lit("Position");

	meta_variable_entry Rotation = { 0 };
	Rotation.Type = String_Lit("quat");
	Rotation.Name = String_Lit("Rotation");
	Rotation.DefaultValue = String_Lit("Quat_Identity()");
	Rotation.Next = &Position;

	meta_struct_type Widget = { 0 };
	Widget.Name = String_Lit("widget");
	Widget.FirstEntry = &Rotation;
	Widget.LastEntry = &Position;
	Widget.EntryCount = 2;

	meta_struct_type* Structs[] = { &Widget };
	meta_parser_process_info Info = { 0 };
	Info.Structs = Structs;
	Info.StructCount = 1;

	string Content = String_Lit(
		"META_STRUCT(copy) {\n"
		"    META_FOR(widget, flags: NoBraces) {\n"
		"        META_VARIABLE(${META_ENTRY_TYPE}, ${META_ENTRY_NAME}, ${META_ENTRY_DEFAULT_VALUE});\n"
		"    }\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, &Info, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Header, String_Lit("quat Rotation = Quat_Identity();")));
	ASSERT_TRUE(String_Contains(Source.Header, String_Lit("v3 Position = META_ZERO_INIT;")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ForLoopCopiesPreviousEnumEntries) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_ENUM(color) {\n"
		"    META_ENUM_ENTRY(Red);\n"
		"    META_ENUM_ENTRY(Green);\n"
		"}\n"
		"META_ENUM(copy) {\n"
		"    META_FOR(color, flags: NoBraces) {\n"
		"        META_ENUM_ENTRY(${META_ENTRY_SHORT_NAME});\n"
		"    }\n"
		"    META_ENUM_ENTRY(Blue);\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_enum_type* Copy = NULL;
	string CopyName = String_Lit("copy");
	ASSERT_TRUE(Hashmap_Find(&Parser.EnumMap, &CopyName, &Copy));
	ASSERT_EQ(Copy->EntryCount, (size_t)3);

	meta_enum_entry* Entry = Copy->FirstEntry;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Red")));

	Entry = Entry->Next;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Green")));

	Entry = Entry->Next;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Blue")));
	ASSERT_TRUE(Entry->Next == NULL);

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ForLoopCopiesSourceEnumEntries) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	meta_enum_entry Green = { 0 };
	Green.Name = String_Lit("Green");

	meta_enum_entry Red = { 0 };
	Red.Name = String_Lit("Red");
	Red.Next = &Green;

	meta_enum_type Color = { 0 };
	Color.Name = String_Lit("color");
	Color.Type = String_Lit("u32");
	Color.FirstEntry = &Red;
	Color.LastEntry = &Green;
	Color.EntryCount = 2;

	meta_enum_type* Enums[] = { &Color };
	meta_parser_process_info Info = { 0 };
	Info.Enums = Enums;
	Info.EnumCount = 1;

	string Content = String_Lit(
		"META_ENUM(copy) {\n"
		"    META_FOR(color, flags: NoBraces) {\n"
		"        META_ENUM_ENTRY(${META_ENTRY_SHORT_NAME});\n"
		"    }\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, &Info, &Parser));

	meta_enum_type* Copy = NULL;
	string CopyName = String_Lit("copy");
	ASSERT_TRUE(Hashmap_Find(&Parser.EnumMap, &CopyName, &Copy));
	ASSERT_EQ(Copy->EntryCount, (size_t)2);

	meta_enum_entry* Entry = Copy->FirstEntry;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Red")));

	Entry = Entry->Next;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Green")));
	ASSERT_TRUE(Entry->Next == NULL);

	Arena_Delete(Arena);
}

function meta_function_type* Meta_Test_Find_Function(meta_parser* Parser, string Name) {
	meta_function_type* Found = NULL;
	for (size_t FunctionIndex = 0; FunctionIndex < Parser->FunctionMap.ItemCount; FunctionIndex++) {
		meta_function_type* Function = NULL;
		Hashmap_Get_Value(&Parser->FunctionMap, FunctionIndex, &Function);
		if (!Function || !String_Equals(Function->Name, Name)) continue;
		if (Found) return NULL;
		Found = Function;
	}
	return Found;
}

UTEST(Meta_Parser, FunctionBodyPreservesWhitespace) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_FUNCTION(Add, s32 A, s32 B) -> s32 {\n"
		"\ts32 Result = A + B;\n"
		"\treturn Result;\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("s32 Result = A + B;")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("\treturn Result;")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, EmptyForIterationOmitsBraces) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, Keep) Tags(Emit);\n"
		"    META_VARIABLE(s32, Skip);\n"
		"    META_VARIABLE(s32, KeepTwo) Tags(Emit);\n"
		"}\n"
		"META_FUNCTION(Emit_Items) -> void {\n"
		"\tMETA_FOR(item) {\n"
		"\t\tMETA_IF(META_CONTAINS_TAG(Emit)) {\n"
		"\t\t\tUse_${META_ENTRY_NAME}();\n"
		"\t\t}\n"
		"\t}\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Use_Keep();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Use_KeepTwo();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Use_Skip();")));

	// Empty Skip iteration must not leave a bare {} block between the two emits
	size_t First = String_Find_First(Source.Source, String_Lit("Use_Keep();"));
	size_t Second = String_Find_First(Source.Source, String_Lit("Use_KeepTwo();"));
	ASSERT_TRUE(First != STRING_INVALID_INDEX);
	ASSERT_TRUE(Second != STRING_INVALID_INDEX);
	ASSERT_TRUE(Second > First);
	string Between = String_Substr(Source.Source, First, Second);
	ASSERT_FALSE(String_Contains(Between, String_Lit("{}")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, AllEmptyForIterationsRemoved) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"    META_VARIABLE(s32, B);\n"
		"}\n"
		"META_FUNCTION(Emit_None) -> void {\n"
		"\tint Marker = 1;\n"
		"\tMETA_FOR(item) {\n"
		"\t\tMETA_IF(META_CONTAINS_TAG(Never)) {\n"
		"\t\t\tUse_${META_ENTRY_NAME}();\n"
		"\t\t}\n"
		"\t}\n"
		"\tint After = 2;\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_function_type* Function = Meta_Test_Find_Function(&Parser, String_Lit("Emit_None"));
	ASSERT_TRUE(Function != NULL);

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("int Marker = 1;")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("int After = 2;")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Use_")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("{}")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, NoBracesFlagStillUnwrapsNonEmpty) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"    META_VARIABLE(s32, B);\n"
		"}\n"
		"META_FUNCTION(Emit_Unwrapped) -> void {\n"
		"\tMETA_FOR(item, flags: NoBraces) {\n"
		"\t\tUse_${META_ENTRY_NAME}();\n"
		"\t}\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Use_A();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Use_B();")));

	// With NoBraces, statements should not be wrapped in per-iteration braces.
	// Match a close-then-open brace pair between the two uses (would appear if wrapped).
	size_t First = String_Find_First(Source.Source, String_Lit("Use_A();"));
	size_t Second = String_Find_First(Source.Source, String_Lit("Use_B();"));
	ASSERT_TRUE(First != STRING_INVALID_INDEX);
	ASSERT_TRUE(Second != STRING_INVALID_INDEX);
	ASSERT_TRUE(Second > First);
	string Between = String_Substr(Source.Source, First, Second);
	ASSERT_FALSE(String_Contains(Between, String_Lit("}")));
	ASSERT_FALSE(String_Contains(Between, String_Lit("{")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, NoBracesNewLineEmitsArrayRows) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"    META_VARIABLE(s32, B);\n"
		"}\n"
		"META_FUNCTION(Emit_Rows) -> void {\n"
		"\tstatic const s32 Values[] = {\n"
		"\t\tMETA_FOR(item, flags: NoBraces|NewLine) {\n"
		"\t\t\t${META_ENTRY_NAME},\n"
		"\t\t}\n"
		"\t};\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("static const s32 Values[] = {")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("\t\tA,")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("\t\tB,")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("A,B")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, TemplateVariableTypes) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	meta_struct_type Attachment = { 0 };
	Attachment.Name = String_Lit("attachment");

	meta_struct_type AttachmentMesh = { 0 };
	AttachmentMesh.Name = String_Lit("attachment_mesh");
	AttachmentMesh.ParentStruct = &Attachment;

	meta_struct_type* Structs[] = { &Attachment, &AttachmentMesh };
	meta_parser_process_info Info = { 0 };
	Info.Structs = Structs;
	Info.StructCount = 2;

	string Content = String_Lit(
		"META_STRUCT(attachment_manager) {\n"
		"    META_FOR(META_GET_STRUCTS_WITH_PARENT(attachment), flags: NoBraces) {\n"
		"        META_VARIABLE(entity_pool<${META_ENTRY_TYPE}>, ${META_ENTRY_TYPE:pascal}Pool);\n"
		"    }\n"
		"    META_VARIABLE(hashmap<string, u32>, Map);\n"
		"    META_VARIABLE(entity_pool<hashmap<string, u32>>, NestedPool);\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, &Info, &Parser));

	meta_struct_type* Manager = Meta_Test_Find_Struct(&Parser, String_Lit("attachment_manager"));
	ASSERT_TRUE(Manager != NULL);
	ASSERT_EQ(Manager->EntryCount, (size_t)3);

	meta_variable_entry* Entry = Manager->FirstEntry;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("entity_pool<attachment_mesh>")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Attachment_MeshPool")));

	Entry = Entry->Next;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("hashmap<string,u32>")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Map")));

	Entry = Entry->Next;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("entity_pool<hashmap<string,u32>>")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("NestedPool")));
	ASSERT_TRUE(Entry->Next == NULL);

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, MacroTemplateTypeArgument) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_MACRO(MAKE_POOL, type, name) {\n"
		"    META_VARIABLE(${type}, ${name});\n"
		"}\n"
		"META_STRUCT(holder) {\n"
		"    MAKE_POOL(hashmap<string, u32>, Map);\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_struct_type* Holder = Meta_Test_Find_Struct(&Parser, String_Lit("holder"));
	ASSERT_TRUE(Holder != NULL);
	ASSERT_EQ(Holder->EntryCount, (size_t)1);

	meta_variable_entry* Entry = Holder->FirstEntry;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("hashmap<string,u32>")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Map")));

	Arena_Delete(Arena);
}

function b32 Source_Test_Parse(arena* Arena, string Content, source_parser* Parser) {
	Source_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);
	Memory_Clear(Parser, sizeof(source_parser));

	b32 Result = Source_Parser_Parse(Parser, String_Lit("test.h"), Content, Arena);
	if (!Result) {
		string ErrorText = SStream_Writer_Join(&G_ErrorStream, (allocator*)Arena, String_Lit("\n"));
		printf("%.*s\n", (int)ErrorText.Size, ErrorText.Ptr);
		return false;
	}
	return true;
}

function b32 Source_Test_Parse_Quiet(arena* Arena, string Content, source_parser* Parser) {
	Source_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);
	Memory_Clear(Parser, sizeof(source_parser));
	return Source_Parser_Parse(Parser, String_Lit("test.h"), Content, Arena);
}

function source_function_type* Source_Test_Find_Function(source_parser* Parser, string Name) {
	source_function_type* Found = NULL;
	for (size_t FunctionIndex = 0; FunctionIndex < Parser->FunctionMap.ItemCount; FunctionIndex++) {
		source_function_type* Function = NULL;
		Hashmap_Get_Value(&Parser->FunctionMap, FunctionIndex, &Function);
		if (!Function || !Function->Function) continue;
		if (!String_Equals(Function->Function->Name, Name)) continue;
		if (Found) return NULL;
		Found = Function;
	}
	return Found;
}

UTEST(Source_Parser, TemplateFieldTypes) {
	arena* Arena = Arena_Create(String_Lit("Source Test"));

	string Content = String_Lit(
		"Meta()\n"
		"struct template_fields {\n"
		"    array<material> Materials;\n"
		"    hashmap<string, u32> Map;\n"
		"    entity_pool<hashmap<string, u32>> NestedPool;\n"
		"};\n"
	);

	source_parser Parser = { 0 };
	ASSERT_TRUE(Source_Test_Parse(Arena, Content, &Parser));

	string StructName = String_Lit("template_fields");
	source_struct_type* Struct = NULL;
	ASSERT_TRUE(Hashmap_Find(&Parser.StructMap, &StructName, &Struct));
	ASSERT_TRUE(Struct != NULL);
	ASSERT_TRUE(Struct->Struct != NULL);
	ASSERT_EQ(Struct->Struct->EntryCount, (size_t)3);

	meta_variable_entry* Entry = Struct->Struct->FirstEntry;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("array<material>")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Materials")));

	Entry = Entry->Next;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("hashmap<string,u32>")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Map")));

	Entry = Entry->Next;
	ASSERT_TRUE(Entry != NULL);
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("entity_pool<hashmap<string,u32>>")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("NestedPool")));
	ASSERT_TRUE(Entry->Next == NULL);

	Arena_Delete(Arena);
}

UTEST(Source_Parser, FieldDefaultValues) {
	arena* Arena = Arena_Create(String_Lit("Source Test"));

	string Content = String_Lit(
		"Meta()\n"
		"struct defaults {\n"
		"    quat Rotation Tags(serialize) = Quat_Identity();\n"
		"    v3 Scale = V3_All(1.0f) Tags(serialize);\n"
		"    s32 Plain;\n"
		"    s32 Count = 0;\n"
		"    v3 Point = {1.0f, 2.0f, 3.0f};\n"
		"    s32 Values[4] = {1, 2};\n"
		"};\n"
	);

	source_parser Parser = { 0 };
	ASSERT_TRUE(Source_Test_Parse(Arena, Content, &Parser));

	string StructName = String_Lit("defaults");
	source_struct_type* Struct = NULL;
	ASSERT_TRUE(Hashmap_Find(&Parser.StructMap, &StructName, &Struct));
	ASSERT_TRUE(Struct != NULL);
	ASSERT_EQ(Struct->Struct->EntryCount, (size_t)6);

	meta_variable_entry* Entry = Struct->Struct->FirstEntry;
	ASSERT_TRUE(String_Equals(Entry->Type, String_Lit("quat")));
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Rotation")));
	ASSERT_TRUE(String_Equals(Entry->DefaultValue, String_Lit("Quat_Identity()")));
	ASSERT_EQ(Entry->Tags.Count, (size_t)1);
	ASSERT_TRUE(String_Equals(Entry->Tags.First->Name, String_Lit("serialize")));

	Entry = Entry->Next;
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Scale")));
	ASSERT_TRUE(String_Equals(Entry->DefaultValue, String_Lit("V3_All(1.0f)")));
	ASSERT_EQ(Entry->Tags.Count, (size_t)1);

	Entry = Entry->Next;
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Plain")));
	ASSERT_TRUE(String_Is_Empty(Entry->DefaultValue));

	Entry = Entry->Next;
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Count")));
	ASSERT_TRUE(String_Equals(Entry->DefaultValue, String_Lit("0")));

	Entry = Entry->Next;
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Point")));
	ASSERT_TRUE(String_Equals(Entry->DefaultValue, String_Lit("{1.0f,2.0f,3.0f}")));

	Entry = Entry->Next;
	ASSERT_TRUE(String_Equals(Entry->Name, String_Lit("Values")));
	ASSERT_TRUE(Entry->IsArray);
	ASSERT_TRUE(String_Equals(Entry->DefaultValue, String_Lit("{1,2}")));
	ASSERT_TRUE(Entry->Next == NULL);

	Arena_Delete(Arena);
}

UTEST(Source_Parser, StructAndEnumTags) {
	arena* Arena = Arena_Create(String_Lit("Source Test"));

	string Content = String_Lit(
		"Meta()\n"
		"Tags(count: 5, tagName)\n"
		"struct tagged_struct {\n"
		"    s32 Value;\n"
		"};\n"
		"Meta()\n"
		"Tags(serialize, kind: mesh)\n"
		"enum tagged_enum {\n"
		"    TAGGED_ENUM_A,\n"
		"    TAGGED_ENUM_B,\n"
		"};\n"
	);

	source_parser Parser = { 0 };
	ASSERT_TRUE(Source_Test_Parse(Arena, Content, &Parser));

	string StructName = String_Lit("tagged_struct");
	source_struct_type* Struct = NULL;
	ASSERT_TRUE(Hashmap_Find(&Parser.StructMap, &StructName, &Struct));
	ASSERT_TRUE(Struct != NULL);
	ASSERT_TRUE(Struct->Struct != NULL);
	ASSERT_EQ(Struct->Struct->Tags.Count, (size_t)2);

	meta_tag* Tag = Struct->Struct->Tags.First;
	ASSERT_TRUE(Tag != NULL);
	ASSERT_TRUE(String_Equals(Tag->Name, String_Lit("count")));
	ASSERT_EQ(Tag->Values.Count, (size_t)1);
	ASSERT_TRUE(String_Equals(Tag->Values.First->Value, String_Lit("5")));

	Tag = Tag->Next;
	ASSERT_TRUE(Tag != NULL);
	ASSERT_TRUE(String_Equals(Tag->Name, String_Lit("tagName")));
	ASSERT_EQ(Tag->Values.Count, (size_t)0);
	ASSERT_TRUE(Tag->Next == NULL);

	string EnumName = String_Lit("tagged_enum");
	source_enum_type* Enum = NULL;
	ASSERT_TRUE(Hashmap_Find(&Parser.EnumMap, &EnumName, &Enum));
	ASSERT_TRUE(Enum != NULL);
	ASSERT_TRUE(Enum->Enum != NULL);
	ASSERT_EQ(Enum->Enum->Tags.Count, (size_t)2);

	Tag = Enum->Enum->Tags.First;
	ASSERT_TRUE(Tag != NULL);
	ASSERT_TRUE(String_Equals(Tag->Name, String_Lit("serialize")));
	ASSERT_EQ(Tag->Values.Count, (size_t)0);

	Tag = Tag->Next;
	ASSERT_TRUE(Tag != NULL);
	ASSERT_TRUE(String_Equals(Tag->Name, String_Lit("kind")));
	ASSERT_EQ(Tag->Values.Count, (size_t)1);
	ASSERT_TRUE(String_Equals(Tag->Values.First->Value, String_Lit("mesh")));
	ASSERT_TRUE(Tag->Next == NULL);

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, LogicalOperatorsStayInGeneratedCode) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_FUNCTION(Check) -> void {\n"
		"\tif (!Ready && A || B) {\n"
		"\t\tValue = A & B;\n"
		"\t}\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("if (!Ready && A || B)")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Value = A & B;")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, IfBooleanPrecedence) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, OnlyA) Tags(A);\n"
		"    META_VARIABLE(s32, OnlyB) Tags(B);\n"
		"    META_VARIABLE(s32, OnlyC) Tags(C);\n"
		"    META_VARIABLE(s32, OnlyD) Tags(D);\n"
		"    META_VARIABLE(s32, CD) Tags(C, D);\n"
		"    META_VARIABLE(s32, AC) Tags(A, C);\n"
		"    META_VARIABLE(s32, BC) Tags(B, C);\n"
		"    META_VARIABLE(s32, None);\n"
		"}\n"
		"META_FUNCTION(Emit_OrAnd) -> void {\n"
		"\tMETA_FOR(item) {\n"
		"\t\tMETA_IF(META_CONTAINS_TAG(A) || META_CONTAINS_TAG(B) || META_CONTAINS_TAG(C) && META_CONTAINS_TAG(D)) {\n"
		"\t\t\tOrAnd_${META_ENTRY_NAME}();\n"
		"\t\t}\n"
		"\t}\n"
		"}\n"
		"META_FUNCTION(Emit_Grouped) -> void {\n"
		"\tMETA_FOR(item) {\n"
		"\t\tMETA_IF((META_CONTAINS_TAG(A) || META_CONTAINS_TAG(B)) && META_CONTAINS_TAG(C)) {\n"
		"\t\t\tGrouped_${META_ENTRY_NAME}();\n"
		"\t\t}\n"
		"\t}\n"
		"}\n"
		"META_FUNCTION(Emit_Not) -> void {\n"
		"\tMETA_FOR(item) {\n"
		"\t\tMETA_IF(!(META_CONTAINS_TAG(A) || META_CONTAINS_TAG(B)) && META_CONTAINS_TAG(C)) {\n"
		"\t\t\tNot_${META_ENTRY_NAME}();\n"
		"\t\t}\n"
		"\t}\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);

	// A || B || (C && D)
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("OrAnd_OnlyA();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("OrAnd_OnlyB();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("OrAnd_CD();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("OrAnd_AC();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("OrAnd_BC();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("OrAnd_OnlyC();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("OrAnd_OnlyD();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("OrAnd_None();")));

	// (A || B) && C
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Grouped_AC();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Grouped_BC();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Grouped_OnlyA();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Grouped_OnlyB();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Grouped_OnlyC();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Grouped_CD();")));

	// !(A || B) && C
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Not_OnlyC();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Not_CD();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Not_OnlyA();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Not_AC();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Not_BC();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Not_None();")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ElifChain) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, First) Tags(A);\n"
		"    META_VARIABLE(s32, Second) Tags(B);\n"
		"    META_VARIABLE(s32, Third) Tags(C);\n"
		"    META_VARIABLE(s32, Both) Tags(A, B);\n"
		"    META_VARIABLE(s32, Nested) Tags(B, C);\n"
		"    META_VARIABLE(s32, None);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"\tMETA_FOR(item) {\n"
		"\t\tMETA_IF(META_CONTAINS_TAG(A)) {\n"
		"\t\t\tBranchA_${META_ENTRY_NAME}();\n"
		"\t\t} META_ELIF(META_CONTAINS_TAG(B)) {\n"
		"\t\t\tMETA_IF(META_CONTAINS_TAG(C)) {\n"
		"\t\t\t\tBranchBC_${META_ENTRY_NAME}();\n"
		"\t\t\t} META_ELSE {\n"
		"\t\t\t\tBranchB_${META_ENTRY_NAME}();\n"
		"\t\t\t}\n"
		"\t\t} META_ELIF(META_CONTAINS_TAG(C)) {\n"
		"\t\t\tBranchC_${META_ENTRY_NAME}();\n"
		"\t\t} META_ELSE {\n"
		"\t\t\tBranchElse_${META_ENTRY_NAME}();\n"
		"\t\t}\n"
		"\t}\n"
		"}\n"
		"META_FUNCTION(Emit_None) -> void {\n"
		"\tint Marker = 1;\n"
		"\tMETA_FOR(item) {\n"
		"\t\tMETA_IF(META_CONTAINS_TAG(Missing)) {\n"
		"\t\t\tHit_${META_ENTRY_NAME}();\n"
		"\t\t} META_ELIF(META_CONTAINS_TAG(AlsoMissing)) {\n"
		"\t\t\tHit2_${META_ENTRY_NAME}();\n"
		"\t\t} META_ELIF(META_CONTAINS_TAG(StillMissing)) {\n"
		"\t\t\tHit3_${META_ENTRY_NAME}();\n"
		"\t\t}\n"
		"\t}\n"
		"\tint After = 2;\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("BranchA_First();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("BranchB_Second();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("BranchC_Third();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("BranchA_Both();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("BranchBC_Nested();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("BranchElse_None();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("BranchB_Both();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("BranchB_Nested();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("BranchC_Nested();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("BranchElse_First();")));

	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("int Marker = 1;")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("int After = 2;")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Hit_")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Hit2_")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Hit3_")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, GetTemplateType) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	meta_struct_type Material = { 0 };
	Material.Name = String_Lit("material");
	meta_struct_type* Structs[] = { &Material };
	meta_parser_process_info Info = { 0 };
	Info.Structs = Structs;
	Info.StructCount = 1;

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(array<material>, Materials);\n"
		"    META_VARIABLE(static_array<s32>, Values);\n"
		"    META_VARIABLE(hashmap<string, u32>, Map);\n"
		"    META_VARIABLE(entity_pool<hashmap<string, u32>>, Nested);\n"
		"    META_VARIABLE(material, Direct);\n"
		"    META_VARIABLE(s32, Plain);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"\tMETA_FOR(item) {\n"
		"\t\tMETA_IF(META_IS_TEMPLATE(${META_ENTRY_TYPE}, array) || META_IS_TEMPLATE(${META_ENTRY_TYPE}, static_array)) {\n"
		"\t\t\tMETA_IF(META_IS_STRUCT(${META_GET_TEMPLATE_TYPE(${META_ENTRY_TYPE}, 0)})) {\n"
		"\t\t\t\tNested_${META_ENTRY_NAME}_${META_GET_TEMPLATE_TYPE(${META_ENTRY_TYPE}, 0)}();\n"
		"\t\t\t} META_ELSE {\n"
		"\t\t\t\tScalar_${META_ENTRY_NAME}_${META_GET_TEMPLATE_TYPE(${META_ENTRY_TYPE}, 0)}();\n"
		"\t\t\t}\n"
		"\t\t} META_ELIF(META_IS_TEMPLATE(${META_ENTRY_TYPE}, hashmap)) {\n"
		"\t\t\tPair_${META_GET_TEMPLATE_TYPE(${META_ENTRY_TYPE}, 0)}_${META_GET_TEMPLATE_TYPE(${META_ENTRY_TYPE}, 1)}();\n"
		"\t\t} META_ELIF(META_IS_TEMPLATE(${META_ENTRY_TYPE}, entity_pool)) {\n"
		"\t\t\tPool_${META_GET_TEMPLATE_TYPE(${META_ENTRY_TYPE}, 0)}();\n"
		"\t\t} META_ELIF(META_IS_STRUCT(${META_ENTRY_TYPE})) {\n"
		"\t\t\tStruct_${META_ENTRY_NAME}();\n"
		"\t\t} META_ELSE {\n"
		"\t\t\tPlain_${META_ENTRY_NAME}();\n"
		"\t\t}\n"
		"\t}\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, &Info, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Nested_Materials_material();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Scalar_Values_s32();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Pair_string_u32();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Pool_hashmap<string,u32>();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Struct_Direct();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Plain_Plain();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Scalar_Materials")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Nested_Values")));

	Arena_Delete(Arena);
}

function b32 Meta_Test_Parse_Quiet(arena* Arena, string Content, meta_parser* Parser) {
	Meta_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);
	Memory_Clear(Parser, sizeof(meta_parser));
	return Meta_Parser_Parse(Parser, String_Lit("test.meta"), Content, Arena, NULL);
}

function string Meta_Test_Last_Error(arena* Arena) {
	return SStream_Writer_Join(&G_ErrorStream, (allocator*)Arena, String_Lit("\n"));
}

#define Meta_Test_Expect_Error(arena, content, expected) do { \
	meta_parser ExpectParser = { 0 }; \
	EXPECT_FALSE(Meta_Test_Parse_Quiet((arena), (content), &ExpectParser)); \
	string ExpectError = Meta_Test_Last_Error(arena); \
	if (!String_Contains(ExpectError, (expected))) { \
		printf("error text:\n%.*s\nexpected to contain:\n%.*s\n", (int)ExpectError.Size, ExpectError.Ptr, (int)(expected).Size, (expected).Ptr); \
	} \
	EXPECT_TRUE(String_Contains(ExpectError, (expected))); \
} while (0)

UTEST(Meta_Parser, TemplateIndexRejectsMissingArgument) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(hashmap<string, u32>, Map);\n"
		"    META_VARIABLE(s32, Plain);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"\tMETA_FOR(item) {\n"
		"\t\tUse_${META_GET_TEMPLATE_TYPE(${META_ENTRY_TYPE}, 2)}();\n"
		"\t}\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_FALSE(Meta_Test_Parse_Quiet(Arena, Content, &Parser));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ElifCannotFollowElse) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"\tMETA_FOR(item) {\n"
		"\t\tMETA_IF(META_IS_TYPE(${META_ENTRY_TYPE}, s32)) {\n"
		"\t\t\tYes();\n"
		"\t\t} META_ELSE {\n"
		"\t\t\tNo();\n"
		"\t\t} META_ELIF(META_IS_TYPE(${META_ENTRY_TYPE}, u32)) {\n"
		"\t\t\tLater();\n"
		"\t\t}\n"
		"\t}\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_FALSE(Meta_Test_Parse_Quiet(Arena, Content, &Parser));

	Arena_Delete(Arena);
}

UTEST(Source_Parser, MetaFunctions) {
	arena* Arena = Arena_Create(String_Lit("Source Test"));

	string Content = String_Lit(
		"Meta()\n"
		"Tags(serialize)\n"
		"function mesh* Get_Mesh(mesh_id ID);\n"
		"\n"
		"Meta()\n"
		"// comment before the declaration\n"
		"function inline const v3& Get_Position(entity* Entity);\n"
		"\n"
		"Meta()\n"
		"export_function span<material> Get_Materials(mesh* Mesh);\n"
		"\n"
		"Meta()\n"
		"function const mesh* const Get_Const_Mesh(void);\n"
		"\n"
		"Meta()\n"
		"function mesh* Get_Mesh_Body(mesh_id ID) {\n"
		"    // brace in comment }\n"
		"    string Label = \"brace } in string\";\n"
		"    /* block comment } */\n"
		"    return 0;\n"
		"}\n"
		"\n"
		"Meta()\n"
		"struct after_function {\n"
		"    s32 Value;\n"
		"};\n"
	);

	source_parser Parser = { 0 };
	ASSERT_TRUE(Source_Test_Parse(Arena, Content, &Parser));

	source_function_type* GetMesh = Source_Test_Find_Function(&Parser, String_Lit("Get_Mesh"));
	ASSERT_TRUE(GetMesh != NULL);
	ASSERT_TRUE(String_Equals(GetMesh->Function->ReturnType, String_Lit("mesh*")));
	ASSERT_TRUE(String_Equals(GetMesh->Function->Signature, String_Lit("Get_Mesh(mesh_id)")));
	ASSERT_EQ(GetMesh->Function->Tags.Count, (size_t)1);
	ASSERT_TRUE(String_Equals(GetMesh->Function->Tags.First->Name, String_Lit("serialize")));

	source_function_type* GetPosition = Source_Test_Find_Function(&Parser, String_Lit("Get_Position"));
	ASSERT_TRUE(GetPosition != NULL);
	ASSERT_TRUE(String_Equals(GetPosition->Function->ReturnType, String_Lit("const v3&")));
	ASSERT_TRUE(String_Equals(GetPosition->Function->Signature, String_Lit("Get_Position(entity*)")));
	ASSERT_TRUE(GetPosition->Function->IsInline);

	source_function_type* GetMaterials = Source_Test_Find_Function(&Parser, String_Lit("Get_Materials"));
	ASSERT_TRUE(GetMaterials != NULL);
	ASSERT_TRUE(String_Equals(GetMaterials->Function->ReturnType, String_Lit("span<material>")));
	ASSERT_TRUE(String_Equals(GetMaterials->Function->Signature, String_Lit("Get_Materials(mesh*)")));
	ASSERT_TRUE(GetMaterials->Function->IsExport);

	source_function_type* GetConst = Source_Test_Find_Function(&Parser, String_Lit("Get_Const_Mesh"));
	ASSERT_TRUE(GetConst != NULL);
	ASSERT_TRUE(String_Equals(GetConst->Function->ReturnType, String_Lit("const mesh* const")));
	ASSERT_TRUE(String_Equals(GetConst->Function->Signature, String_Lit("Get_Const_Mesh()")));

	source_function_type* Body = Source_Test_Find_Function(&Parser, String_Lit("Get_Mesh_Body"));
	ASSERT_TRUE(Body != NULL);
	ASSERT_TRUE(String_Equals(Body->Function->ReturnType, String_Lit("mesh*")));
	ASSERT_TRUE(String_Equals(Body->Function->Signature, String_Lit("Get_Mesh_Body(mesh_id)")));

	string StructName = String_Lit("after_function");
	source_struct_type* Struct = NULL;
	ASSERT_TRUE(Hashmap_Find(&Parser.StructMap, &StructName, &Struct));
	ASSERT_TRUE(Struct != NULL);
	ASSERT_EQ(Struct->Struct->EntryCount, (size_t)1);

	Arena_Delete(Arena);
}

UTEST(Source_Parser, OverloadedFunctions) {
	arena* Arena = Arena_Create(String_Lit("Source Test"));

	string Content = String_Lit(
		"Meta()\n"
		"function s32 Add(s32 Value);\n"
		"\n"
		"Meta()\n"
		"function f32 Add(f32 Value);\n"
		"\n"
		"Meta()\n"
		"function void Use(const item& Value);\n"
	);

	source_parser Parser = { 0 };
	ASSERT_TRUE(Source_Test_Parse(Arena, Content, &Parser));
	ASSERT_EQ(Parser.FunctionMap.ItemCount, (size_t)3);

	source_function_type* IntAdd = NULL;
	source_function_type* FloatAdd = NULL;
	string IntSignature = String_Lit("Add(s32)");
	string FloatSignature = String_Lit("Add(f32)");
	ASSERT_TRUE(Hashmap_Find(&Parser.FunctionMap, &IntSignature, &IntAdd));
	ASSERT_TRUE(Hashmap_Find(&Parser.FunctionMap, &FloatSignature, &FloatAdd));
	ASSERT_TRUE(String_Equals(IntAdd->Function->ReturnType, String_Lit("s32")));
	ASSERT_TRUE(String_Equals(FloatAdd->Function->ReturnType, String_Lit("f32")));

	source_function_type* Use = Source_Test_Find_Function(&Parser, String_Lit("Use"));
	ASSERT_TRUE(Use != NULL);
	ASSERT_TRUE(String_Equals(Use->Function->Signature, String_Lit("Use(const item&)")));

	Arena_Delete(Arena);
}

UTEST(Source_Parser, RejectsDuplicateFunctionSignature) {
	arena* Arena = Arena_Create(String_Lit("Source Test"));

	string Content = String_Lit(
		"Meta()\n"
		"function s32 Add(s32 Value);\n"
		"Meta()\n"
		"function s32 Add(s32 Other);\n"
	);

	source_parser Parser = { 0 };
	ASSERT_FALSE(Source_Test_Parse_Quiet(Arena, Content, &Parser));

	Arena_Delete(Arena);
}

UTEST(Source_Parser, RejectsDuplicateFunctionAfterPointerSpacing) {
	arena* Arena = Arena_Create(String_Lit("Source Test"));

	string Content = String_Lit(
		"Meta()\n"
		"function void Use(entity* Value);\n"
		"Meta()\n"
		"function void Use(entity * Other);\n"
	);

	source_parser Parser = { 0 };
	ASSERT_FALSE(Source_Test_Parse_Quiet(Arena, Content, &Parser));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, FunctionReturnTypeFromNestedReplacement) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	meta_function_type GetMesh = { 0 };
	GetMesh.Name = String_Lit("Get_Mesh");
	GetMesh.ReturnType = String_Lit("mesh*");

	meta_function_type GetSkeleton = { 0 };
	GetSkeleton.Name = String_Lit("Get_Skeleton");
	GetSkeleton.ReturnType = String_Lit("skeleton*");

	meta_function_type* Functions[] = { &GetMesh, &GetSkeleton };
	meta_parser_process_info Info = { 0 };
	Info.Functions = Functions;
	Info.FunctionCount = 2;

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(mesh_id, Mesh) Tags(serialize: Get_Mesh);\n"
		"    META_VARIABLE(skeleton_id, Skeleton) Tags(serialize: Get_Skeleton);\n"
		"    META_VARIABLE(s32, Plain);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"\tMETA_FOR(item) {\n"
		"\t\tMETA_IF(META_CONTAINS_TAG(serialize)) {\n"
		"\t\t\tReturn_${META_GET_FUNCTION_RETURN_TYPE(${META_GET_TAG_VALUE(serialize)})}();\n"
		"\t\t}\n"
		"\t\tLiteral_${META_GET_FUNCTION_RETURN_TYPE(Get_Mesh)}();\n"
		"\t}\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, &Info, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Return_mesh*();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Return_skeleton*();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Literal_mesh*();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Return_s32")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, FunctionReturnTypeMissingFunction) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(mesh_id, Mesh) Tags(serialize: Missing);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"\tMETA_FOR(item) {\n"
		"\t\tUse_${META_GET_FUNCTION_RETURN_TYPE(${META_GET_TAG_VALUE(serialize)})}();\n"
		"\t}\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_FALSE(Meta_Test_Parse_Quiet(Arena, Content, &Parser));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, MacroArgumentMemberAccess) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_MACRO(USE_NAME, name) {\n"
		"    ${name}.Size;\n"
		"    Prefix_${name}Suffix;\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    USE_NAME(String_Lit(\"Field\"));\n"
		"    USE_NAME(Field);\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("String_Lit(\"Field\").Size;")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Prefix_String_Lit(\"Field\")Suffix;")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Field.Size;")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Prefix_FieldSuffix;")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, FunctionReferenceParameters) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_FUNCTION(Create_Compound_Shape_Entry, const compound_shape_create_entry& Entry) -> shape_id {\n"
		"    return {};\n"
		"}\n"
		"META_FUNCTION(Draw_Shape, shape_id ShapeID, const m4_affine& Transform, v3 Scale, v4 Color) -> void {\n"
		"    return;\n"
		"}\n"
		"META_FUNCTION(Take_Both, const item&& Item, item* Ptr) -> void {\n"
		"    return;\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("function shape_id Create_Compound_Shape_Entry(const compound_shape_create_entry& Entry)")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("function void Draw_Shape(shape_id ShapeID, const m4_affine& Transform, v3 Scale, v4 Color)")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("function void Take_Both(const item&& Item, item* Ptr)")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ExplicitPredicateSubject) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(holder) {\n"
		"    META_VARIABLE(static_array<s32>, Values);\n"
		"}\n"
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, Plain);\n"
		"}\n"
		"META_MACRO(CHECK, type) {\n"
		"    META_IF(META_IS_TEMPLATE(${type}, static_array)) {\n"
		"        Hit_${META_GET_TEMPLATE_TYPE(${type}, 0)}();\n"
		"    } META_ELSE {\n"
		"        Miss();\n"
		"    }\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(holder) {\n"
		"        META_IF(META_IS_TEMPLATE(s32, static_array)) {\n"
		"            BadTemplate();\n"
		"        }\n"
		"        META_IF(META_IS_TYPE(s32, s32)) {\n"
		"            TypeLit();\n"
		"        }\n"
		"        META_IF(META_IS_NOT_TYPE(${META_ENTRY_TYPE}, s32)) {\n"
		"            NotType();\n"
		"        }\n"
		"        META_IF(META_IS_NOT_TYPE(s32, s32)) {\n"
		"            BadNotType();\n"
		"        }\n"
		"        META_IF(META_IS_NAME(Other, Values)) {\n"
		"            BadName();\n"
		"        }\n"
		"        META_IF(META_IS_NAME(${META_ENTRY_NAME}, Values)) {\n"
		"            NameGood();\n"
		"        }\n"
		"        META_IF(META_IS_NOT_NAME(${META_ENTRY_NAME}, Other)) {\n"
		"            NotName();\n"
		"        }\n"
		"        META_IF(META_IS_NOT_NAME(Values, Values)) {\n"
		"            BadNotName();\n"
		"        }\n"
		"        META_FOR(item) {\n"
		"            CHECK(${META_ENTRY_TYPE-1});\n"
		"        }\n"
		"    }\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Hit_s32();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("TypeLit();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("NotType();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("NameGood();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("NotName();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Miss();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("BadTemplate();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("BadNotType();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("BadName();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("BadNotName();")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, TagValueMatchesSubjectType) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(v3, Position) Tags(serialize: To_S32);\n"
		"    META_VARIABLE(string, Name) Tags(serialize);\n"
		"    META_VARIABLE(string, Label) Tags(serialize: Get_Mesh_Name);\n"
		"    META_VARIABLE(mesh_id, Mesh) Tags(serialize: Get_Mesh_Name);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        META_IF(META_CONTAINS_TAG_VALUE(${META_ENTRY_TYPE}, serialize, To_S32)) {\n"
		"            Hit_${META_ENTRY_NAME}();\n"
		"        }\n"
		"        META_IF(META_CONTAINS_TAG_VALUE(string, serialize, To_S32)) {\n"
		"            Miss_${META_ENTRY_NAME}();\n"
		"        }\n"
		"        META_IF(META_CONTAINS_ANY_TAG_VALUE(${META_ENTRY_TYPE}, serialize)) {\n"
		"            Any_${META_ENTRY_NAME}();\n"
		"        }\n"
		"        META_IF(META_CONTAINS_ANY_TAG_VALUE(string, serialize)) {\n"
		"            AnyString_${META_ENTRY_NAME}();\n"
		"        }\n"
		"    }\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Hit_Position();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Any_Position();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Any_Mesh();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Hit_Name();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Hit_Mesh();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Miss_")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Any_Name();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("AnyString_Position();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("AnyString_Mesh();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("AnyString_Name();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("AnyString_Label();")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, SumTypeUsesDerivedStructs) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	meta_tag_value SumValue = { .Value = String_Lit("ID.Type") };
	meta_tag SumTag = { 0 };
	SumTag.Name = String_Lit("sum_type");
	SumTag.Values.First = &SumValue;
	SumTag.Values.Last = &SumValue;
	SumTag.Values.Count = 1;

	meta_tag_value StaticName = { .Value = String_Lit("static") };
	meta_tag StaticTag = { 0 };
	StaticTag.Name = String_Lit("name");
	StaticTag.Values.First = &StaticName;
	StaticTag.Values.Last = &StaticName;
	StaticTag.Values.Count = 1;

	meta_struct_type Entity = { 0 };
	Entity.Name = String_Lit("entity");
	Entity.Tags.First = &SumTag;
	Entity.Tags.Last = &SumTag;
	Entity.Tags.Count = 1;

	meta_struct_type Player = { 0 };
	Player.Name = String_Lit("player");
	Player.ParentStruct = &Entity;

	meta_struct_type StaticEntity = { 0 };
	StaticEntity.Name = String_Lit("static_entity");
	StaticEntity.ParentStruct = &Entity;
	StaticEntity.Tags.First = &StaticTag;
	StaticEntity.Tags.Last = &StaticTag;
	StaticEntity.Tags.Count = 1;

	meta_struct_type Attachment = { 0 };
	Attachment.Name = String_Lit("attachment");
	Attachment.Tags.First = &SumTag;
	Attachment.Tags.Last = &SumTag;
	Attachment.Tags.Count = 1;

	meta_struct_type AttachmentMesh = { 0 };
	AttachmentMesh.Name = String_Lit("attachment_mesh");
	AttachmentMesh.ParentStruct = &Attachment;

	meta_struct_type* Structs[] = { &Entity, &Player, &StaticEntity, &Attachment, &AttachmentMesh };
	meta_parser_process_info Info = { 0 };
	Info.Structs = Structs;
	Info.StructCount = Array_Count(Structs);

	string Content = String_Lit(
		"META_MACRO(SUM, type, value) {\n"
		"    switch(${value}.${META_GET_TAG_VALUE(${type}, sum_type)}) {\n"
		"        META_FOR(META_GET_STRUCTS_WITH_PARENT(${META_BASE_TYPE(${type})}), flags: NoBraces) {\n"
		"            META_IF(META_CONTAINS_TAG(${type}, sum_type)) {\n"
		"                META_IF(META_CONTAINS_TAG(name)) {\n"
		"                    case ${META_BASE_TYPE(${type}):upper}_TYPE_${META_GET_TAG_VALUE(name):upper}: {\n"
		"                        const ${META_ENTRY_TYPE}& ${META_GET_TAG_VALUE(name):pascal} = (const ${META_ENTRY_TYPE}&)${value};\n"
		"                    } break;\n"
		"                } META_ELIF(META_IS_TYPE(${META_BASE_TYPE(${type})}, attachment)) {\n"
		"                    case ${META_BASE_TYPE(${type}):upper}_TYPE_${META_ENTRY_TYPE_SUBSTR_AFTER_CHAR(_):upper}: {\n"
		"                        const ${META_ENTRY_TYPE}& ${META_ENTRY_TYPE_SUBSTR_AFTER_CHAR(_):pascal} = (const ${META_ENTRY_TYPE}&)${value};\n"
		"                    } break;\n"
		"                } META_ELSE {\n"
		"                    case ${META_BASE_TYPE(${type}):upper}_TYPE_${META_ENTRY_TYPE:upper}: {\n"
		"                        const ${META_ENTRY_TYPE}& ${META_ENTRY_TYPE:pascal} = (const ${META_ENTRY_TYPE}&)${value};\n"
		"                    } break;\n"
		"                }\n"
		"            }\n"
		"            META_IF(META_CONTAINS_TAG(player, sum_type)) { HasPlayerSum(); }\n"
		"        }\n"
		"    }\n"
		"}\n"
		"META_FUNCTION(Emit, entity* Entity, attachment* Value) -> void {\n"
		"    SUM(entity*, Entity);\n"
		"    SUM(attachment*, Value);\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, &Info, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Entity.ID.Type")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("case ENTITY_TYPE_PLAYER:")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("const player& Player = (const player&) Entity;")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("case ENTITY_TYPE_STATIC:")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("const static_entity& Static = (const static_entity&) Entity;")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Value.ID.Type")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("case ATTACHMENT_TYPE_MESH:")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("const attachment_mesh& Mesh = (const attachment_mesh&) Value;")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("HasPlayerSum")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("ENTITY_TYPE_STATIC_ENTITY")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("ATTACHMENT_TYPE_ATTACHMENT_MESH")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, TagLookupInUntakenBranchIsSkipped) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	meta_tag PlayerSerialize = { 0 };
	PlayerSerialize.Name = String_Lit("serialize");

	meta_tag EntitySerialize = { 0 };
	EntitySerialize.Name = String_Lit("serialize");

	meta_tag_value SumValue = { .Value = String_Lit("entity_type") };
	meta_tag SumTag = { 0 };
	SumTag.Name = String_Lit("sum_type");
	SumTag.Values.First = &SumValue;
	SumTag.Values.Last = &SumValue;
	SumTag.Values.Count = 1;
	EntitySerialize.Next = &SumTag;

	meta_struct_type Player = { 0 };
	Player.Name = String_Lit("player");
	Player.Tags.First = &PlayerSerialize;
	Player.Tags.Last = &PlayerSerialize;
	Player.Tags.Count = 1;

	meta_struct_type Entity = { 0 };
	Entity.Name = String_Lit("entity");
	Entity.Tags.First = &EntitySerialize;
	Entity.Tags.Last = &SumTag;
	Entity.Tags.Count = 2;

	meta_struct_type* Structs[] = { &Player, &Entity };
	meta_parser_process_info Info = { 0 };
	Info.Structs = Structs;
	Info.StructCount = Array_Count(Structs);

	string Content = String_Lit(
		"META_ENUM(entity_type) {\n"
		"    META_ENUM_ENTRY(PLAYER);\n"
		"}\n"
		"META_MACRO(WRITE, type) {\n"
		"    META_IF(META_CONTAINS_TAG(${type}, sum_type)) {\n"
		"        META_FOR(${META_GET_TAG_VALUE(${type}, sum_type)}, flags: NoBraces) {\n"
		"            Case_${META_ENTRY_NAME}();\n"
		"        }\n"
		"    } META_ELSE {\n"
		"        Plain_${type}();\n"
		"    }\n"
		"}\n"
		"META_FOR(META_GET_STRUCTS_WITH_TAG(serialize), flags: NoBraces) {\n"
		"    META_FUNCTION(Serialize_${META_ENTRY_TYPE}, const ${META_ENTRY_TYPE}& In) -> void {\n"
		"        WRITE(${META_ENTRY_TYPE});\n"
		"    }\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, &Info, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Plain_player();")));
	ASSERT_FALSE(String_Contains(Source.Source, String_Lit("Plain_entity();")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Case_ENTITY_TYPE_PLAYER();")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, GlobalForEmitsFunction) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	meta_tag SerializeTag = { 0 };
	SerializeTag.Name = String_Lit("serialize");

	meta_struct_type Item = { 0 };
	Item.Name = String_Lit("item");
	Item.Tags.First = &SerializeTag;
	Item.Tags.Last = &SerializeTag;
	Item.Tags.Count = 1;

	meta_struct_type* Structs[] = { &Item };
	meta_parser_process_info Info = { 0 };
	Info.Structs = Structs;
	Info.StructCount = Array_Count(Structs);

	string Content = String_Lit(
		"META_FOR(META_GET_STRUCTS_WITH_TAG(serialize), flags: NoBraces) {\n"
		"    META_FUNCTION(Serialize_${META_ENTRY_TYPE:pascal}, const ${META_ENTRY_TYPE}& Value) -> void {\n"
		"        Use_${META_ENTRY_TYPE:pascal}(Value);\n"
		"    }\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, &Info, &Parser));

	meta_function_type* Function = Meta_Test_Find_Function(&Parser, String_Lit("Serialize_Item"));
	ASSERT_TRUE(Function != NULL);

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("void Serialize_Item(const item& Value)")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Use_Item(Value);")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ForLoopOverloadsFunctionByParameterType) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	meta_tag SerializeTag = { 0 };
	SerializeTag.Name = String_Lit("serialize");

	meta_struct_type Item = { 0 };
	Item.Name = String_Lit("item");
	Item.Tags.First = &SerializeTag;
	Item.Tags.Last = &SerializeTag;
	Item.Tags.Count = 1;

	meta_struct_type Widget = { 0 };
	Widget.Name = String_Lit("widget");
	Widget.Tags.First = &SerializeTag;
	Widget.Tags.Last = &SerializeTag;
	Widget.Tags.Count = 1;

	meta_struct_type* Structs[] = { &Item, &Widget };
	meta_parser_process_info Info = { 0 };
	Info.Structs = Structs;
	Info.StructCount = Array_Count(Structs);

	string Content = String_Lit(
		"META_FOR(META_GET_STRUCTS_WITH_TAG(serialize), flags: NoBraces) {\n"
		"    META_FUNCTION(Serialize, const ${META_ENTRY_TYPE}& Value) -> void {\n"
		"        Use(Value);\n"
		"    }\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, &Info, &Parser));
	ASSERT_EQ(Parser.FunctionMap.ItemCount, (size_t)2);

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("void Serialize(const item& Value)")));
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("void Serialize(const widget& Value)")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, RejectsSameFunctionSignature) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string SameName = String_Lit(
		"META_FUNCTION(Add, s32 Value) -> s32 {\n"
		"    return Value;\n"
		"}\n"
		"META_FUNCTION(Add, s32 Other) -> s32 {\n"
		"    return Other;\n"
		"}\n"
	);
	meta_parser Parser = { 0 };
	ASSERT_FALSE(Meta_Test_Parse_Quiet(Arena, SameName, &Parser));

	string PointerSpacing = String_Lit(
		"META_FUNCTION(Use, entity* Value) -> void {\n"
		"    Use(Value);\n"
		"}\n"
		"META_FUNCTION(Use, entity * Other) -> void {\n"
		"    Use(Other);\n"
		"}\n"
	);
	ASSERT_FALSE(Meta_Test_Parse_Quiet(Arena, PointerSpacing, &Parser));

	string ReferenceSpacing = String_Lit(
		"META_FUNCTION(Use, const item& Value) -> void {\n"
		"    Use(Value);\n"
		"}\n"
		"META_FUNCTION(Use, const item & Other) -> void {\n"
		"    Use(Other);\n"
		"}\n"
	);
	ASSERT_FALSE(Meta_Test_Parse_Quiet(Arena, ReferenceSpacing, &Parser));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, OverloadedFunctionReturnTypeIsAmbiguous) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"}\n"
		"META_FUNCTION(Add, s32 Value) -> s32 {\n"
		"    return Value;\n"
		"}\n"
		"META_FUNCTION(Add, f32 Value) -> f32 {\n"
		"    return Value;\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        Use_${META_GET_FUNCTION_RETURN_TYPE(Add)}();\n"
		"    }\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_FALSE(Meta_Test_Parse_Quiet(Arena, Content, &Parser));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, FlattenedBaseTypeGluesToPreviousIdentifier) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	string Content = String_Lit(
		"META_MACRO(CALL, type, value) {\n"
		"    Serialize_${META_BASE_TYPE(${type}):pascal}(${value});\n"
		"}\n"
		"META_FUNCTION(Run, item* Value) -> void {\n"
		"    CALL(item*, Value);\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Parse(Arena, Content, NULL, &Parser));

	meta_file_source Source = Meta_Generate_Source(Arena, &Parser);
	ASSERT_TRUE(String_Contains(Source.Source, String_Lit("Serialize_Item(")));

	Arena_Delete(Arena);
}

function b32 Meta_Test_Begin(arena* Arena, string Content, meta_parser* Parser) {
	Memory_Clear(Parser, sizeof(meta_parser));
	b32 Result = Meta_Parser_Begin(Parser, String_Lit("test.meta"), Content, Arena, NULL);
	if (!Result) {
		string ErrorText = SStream_Writer_Join(&G_ErrorStream, (allocator*)Arena, String_Lit("\n"));
		printf("%.*s\n", (int)ErrorText.Size, ErrorText.Ptr);
	}
	return Result;
}

UTEST(Meta_Parser, ImportedEnumIsVisibleAndNotRegenerated) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));
	Meta_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);

	string SourceContent = String_Lit(
		"META_ENUM(entity_type) {\n"
		"    META_ENUM_ENTRY(PLAYER);\n"
		"    META_ENUM_ENTRY(COUNT);\n"
		"}\n"
	);
	string DestContent = String_Lit(
		"META_STRUCT(blob) {\n"
		"    META_FOR(entity_type, flags: NoBraces) {\n"
		"        META_VARIABLE(u32, ${META_ENTRY_SHORT_NAME});\n"
		"    }\n"
		"}\n"
	);

	meta_parser SourceParser = { 0 };
	meta_parser DestParser = { 0 };
	ASSERT_TRUE(Meta_Test_Begin(Arena, SourceContent, &SourceParser));
	ASSERT_TRUE(Meta_Parser_Evaluate(&SourceParser));
	ASSERT_TRUE(Meta_Test_Begin(Arena, DestContent, &DestParser));
	ASSERT_TRUE(Meta_Parser_Import(&DestParser, &SourceParser));
	ASSERT_TRUE(Meta_Parser_Evaluate(&DestParser));

	meta_struct_type* Blob = Meta_Test_Find_Struct(&DestParser, String_Lit("blob"));
	ASSERT_TRUE(Blob != NULL);
	ASSERT_EQ(Blob->EntryCount, (size_t)2);

	meta_file_source SourceOutput = Meta_Generate_Source(Arena, &SourceParser);
	meta_file_source DestOutput = Meta_Generate_Source(Arena, &DestParser);
	ASSERT_TRUE(String_Contains(SourceOutput.Header, String_Lit("entity_type")));
	ASSERT_TRUE(String_Contains(DestOutput.Header, String_Lit("u32 Player")));
	ASSERT_TRUE(String_Contains(DestOutput.Header, String_Lit("u32 Count")));
	ASSERT_FALSE(String_Contains(DestOutput.Header, String_Lit("entity_type")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ImportedEnumCannotBeRedefined) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));
	Meta_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);

	string SourceContent = String_Lit(
		"META_ENUM(entity_type) {\n"
		"    META_ENUM_ENTRY(PLAYER);\n"
		"}\n"
	);
	string DestContent = String_Lit(
		"META_ENUM(entity_type) {\n"
		"    META_ENUM_ENTRY(OTHER);\n"
		"}\n"
	);

	meta_parser SourceParser = { 0 };
	meta_parser DestParser = { 0 };
	ASSERT_TRUE(Meta_Test_Begin(Arena, SourceContent, &SourceParser));
	ASSERT_TRUE(Meta_Parser_Evaluate(&SourceParser));
	ASSERT_TRUE(Meta_Test_Begin(Arena, DestContent, &DestParser));
	ASSERT_TRUE(Meta_Parser_Import(&DestParser, &SourceParser));
	ASSERT_FALSE(Meta_Parser_Evaluate(&DestParser));

	string ErrorText = SStream_Writer_Join(&G_ErrorStream, (allocator*)Arena, String_Lit("\n"));
	ASSERT_TRUE(String_Contains(ErrorText, String_Lit("Duplicate enum")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ImportedFunctionReturnType) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));
	Meta_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);

	string SourceContent = String_Lit(
		"META_FUNCTION(Allocate_Entity, entity_type Type) -> entity_id {\n"
		"}\n"
	);
	string DestContent = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, Value);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        Use_${META_GET_FUNCTION_RETURN_TYPE(Allocate_Entity)}();\n"
		"    }\n"
		"}\n"
	);

	meta_parser SourceParser = { 0 };
	meta_parser DestParser = { 0 };
	ASSERT_TRUE(Meta_Test_Begin(Arena, SourceContent, &SourceParser));
	ASSERT_TRUE(Meta_Parser_Evaluate(&SourceParser));
	ASSERT_TRUE(Meta_Test_Begin(Arena, DestContent, &DestParser));
	ASSERT_TRUE(Meta_Parser_Import(&DestParser, &SourceParser));
	ASSERT_TRUE(Meta_Parser_Evaluate(&DestParser));

	meta_file_source DestOutput = Meta_Generate_Source(Arena, &DestParser);
	ASSERT_TRUE(String_Contains(DestOutput.Source, String_Lit("Use_entity_id();")));
	ASSERT_FALSE(String_Contains(DestOutput.Header, String_Lit("Allocate_Entity")));
	ASSERT_FALSE(String_Contains(DestOutput.Source, String_Lit("Allocate_Entity")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ImportedMacroExpands) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));
	Meta_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);

	string SourceContent = String_Lit(
		"META_MACRO(INNER, name) {\n"
		"    Use_${name}();\n"
		"}\n"
		"META_MACRO(OUTER, name) {\n"
		"    INNER(${name});\n"
		"}\n"
	);
	string DestContent = String_Lit(
		"META_FUNCTION(Emit) -> void {\n"
		"    OUTER(Entity);\n"
		"}\n"
	);

	meta_parser SourceParser = { 0 };
	meta_parser DestParser = { 0 };
	ASSERT_TRUE(Meta_Test_Begin(Arena, SourceContent, &SourceParser));
	ASSERT_TRUE(Meta_Parser_Evaluate(&SourceParser));
	ASSERT_TRUE(Meta_Test_Begin(Arena, DestContent, &DestParser));
	ASSERT_TRUE(Meta_Parser_Import(&DestParser, &SourceParser));
	ASSERT_TRUE(Meta_Parser_Evaluate(&DestParser));

	meta_file_source DestOutput = Meta_Generate_Source(Arena, &DestParser);
	ASSERT_TRUE(String_Contains(DestOutput.Source, String_Lit("Use_Entity();")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ImportedMacroCannotBeRedefined) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));
	Meta_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);

	string SourceContent = String_Lit(
		"META_MACRO(WRAP, name) {\n"
		"    Use_${name}();\n"
		"}\n"
	);
	string DestContent = String_Lit(
		"META_MACRO(WRAP, name) {\n"
		"    Other_${name}();\n"
		"}\n"
	);

	meta_parser SourceParser = { 0 };
	meta_parser DestParser = { 0 };
	ASSERT_TRUE(Meta_Test_Begin(Arena, SourceContent, &SourceParser));
	ASSERT_TRUE(Meta_Parser_Evaluate(&SourceParser));
	ASSERT_TRUE(Meta_Test_Begin(Arena, DestContent, &DestParser));
	ASSERT_TRUE(Meta_Parser_Import(&DestParser, &SourceParser));
	ASSERT_FALSE(Meta_Parser_Evaluate(&DestParser));

	string ErrorText = SStream_Writer_Join(&G_ErrorStream, (allocator*)Arena, String_Lit("\n"));
	ASSERT_TRUE(String_Contains(ErrorText, String_Lit("Duplicate macro")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, IncludeMustBeAtFileScope) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));
	Meta_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);

	string Content = String_Lit(
		"META_STRUCT(item) {\n"
		"    META_INCLUDE(\"other.meta\");\n"
		"}\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Begin(Arena, Content, &Parser));
	meta_include_path_array Includes = { 0 };
	ASSERT_FALSE(Meta_Parser_Collect_Includes(&Parser, Arena, &Includes));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, IncludePathKeepsSlashes) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));
	Meta_Parser_Init_Globals(Arena);
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);

	string Content = String_Lit(
		"META_INCLUDE(\"world/entity.meta\")\n"
		"META_INCLUDE(\"../collision/shape.meta\")\n"
	);

	meta_parser Parser = { 0 };
	ASSERT_TRUE(Meta_Test_Begin(Arena, Content, &Parser));
	meta_include_path_array Includes = { 0 };
	ASSERT_TRUE(Meta_Parser_Collect_Includes(&Parser, Arena, &Includes));
	ASSERT_EQ(Includes.Count, (size_t)2);
	ASSERT_TRUE(String_Equals(Includes.Ptr[0].Path, String_Lit("world/entity.meta")));
	ASSERT_TRUE(String_Equals(Includes.Ptr[1].Path, String_Lit("../collision/shape.meta")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, IncludeOrderDependenciesFirst) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);

	string DepsA[] = { String_Lit("b.meta") };
	meta_file_dependency Files[2] = { 0 };
	Files[0].Path = String_Lit("a.meta");
	Files[0].Dependencies = DepsA;
	Files[0].DependencyCount = 1;
	Files[1].Path = String_Lit("b.meta");

	u32 Order[2] = { 0 };
	ASSERT_TRUE(Meta_Order_File_Dependencies(Arena, Files, 2, Order));
	ASSERT_TRUE(Order[0] == 1);
	ASSERT_TRUE(Order[1] == 0);

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, IncludeOrderDetectsCycle) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);

	string DepsA[] = { String_Lit("b.meta") };
	string DepsB[] = { String_Lit("a.meta") };
	meta_file_dependency Files[2] = { 0 };
	Files[0].Path = String_Lit("a.meta");
	Files[0].Dependencies = DepsA;
	Files[0].DependencyCount = 1;
	Files[1].Path = String_Lit("b.meta");
	Files[1].Dependencies = DepsB;
	Files[1].DependencyCount = 1;

	u32 Order[2] = { 0 };
	ASSERT_FALSE(Meta_Order_File_Dependencies(Arena, Files, 2, Order));
	string ErrorText = SStream_Writer_Join(&G_ErrorStream, (allocator*)Arena, String_Lit("\n"));
	ASSERT_TRUE(String_Contains(ErrorText, String_Lit("Cycle")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, IncludePathResolution) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));
	G_ErrorStream = SStream_Writer_Begin((allocator*)Arena);

	string Root = String_Directory_Concat((allocator*)Arena, String_Get_Directory_Path(OS_Program_Path()), String_Lit("meta_include_test"));
	string User = String_Directory_Concat((allocator*)Arena, Root, String_Lit("user"));
	string Inc = String_Directory_Concat((allocator*)Arena, Root, String_Lit("inc"));
	string IncWorld = String_Directory_Concat((allocator*)Arena, Inc, String_Lit("world"));
	OS_Make_Directory(Root);
	OS_Make_Directory(User);
	OS_Make_Directory(Inc);
	OS_Make_Directory(IncWorld);

	string UserShape = String_Directory_Concat((allocator*)Arena, User, String_Lit("shape.meta"));
	string IncShape = String_Directory_Concat((allocator*)Arena, Inc, String_Lit("shape.meta"));
	string IncEntity = String_Directory_Concat((allocator*)Arena, IncWorld, String_Lit("entity.meta"));
	ASSERT_TRUE(Write_Entire_File(UserShape, Buffer_From_String(String_Lit("meta\n"))));
	ASSERT_TRUE(Write_Entire_File(IncShape, Buffer_From_String(String_Lit("meta\n"))));
	ASSERT_TRUE(Write_Entire_File(IncEntity, Buffer_From_String(String_Lit("meta\n"))));

	string Including = String_Directory_Concat((allocator*)Arena, User, String_Lit("serialize.meta"));
	string IncludeDirs[] = { Inc };
	string Resolved = { 0 };

	ASSERT_TRUE(Meta_Resolve_Include_Path(Arena, Including, 1, String_Lit("shape.meta"), IncludeDirs, 1, &Resolved));
	ASSERT_TRUE(String_Equals(Resolved, OS_Sanitize_Path((allocator*)Arena, UserShape)));

	ASSERT_TRUE(Meta_Resolve_Include_Path(Arena, Including, 1, String_Lit("world/entity.meta"), IncludeDirs, 1, &Resolved));
	ASSERT_TRUE(String_Equals(Resolved, OS_Sanitize_Path((allocator*)Arena, IncEntity)));

	string Nested = String_Directory_Concat((allocator*)Arena, User, String_Lit("nested/serialize.meta"));
	ASSERT_TRUE(Meta_Resolve_Include_Path(Arena, Nested, 1, String_Lit("../shape.meta"), IncludeDirs, 1, &Resolved));
	ASSERT_TRUE(String_Equals(Resolved, OS_Sanitize_Path((allocator*)Arena, UserShape)));

	string Absolute = OS_Sanitize_Path((allocator*)Arena, IncShape);
	ASSERT_TRUE(Meta_Resolve_Include_Path(Arena, Including, 1, Absolute, IncludeDirs, 1, &Resolved));
	ASSERT_TRUE(String_Equals(Resolved, Absolute));

	ASSERT_FALSE(Meta_Resolve_Include_Path(Arena, Including, 1, String_Lit("missing.meta"), IncludeDirs, 1, &Resolved));
	string ErrorText = SStream_Writer_Join(&G_ErrorStream, (allocator*)Arena, String_Lit("\n"));
	ASSERT_TRUE(String_Contains(ErrorText, String_Lit("missing.meta")));

	Arena_Delete(Arena);
}

UTEST(Meta_Parser, ErrorMessagesNameTheRealProblem) {
	arena* Arena = Arena_Create(String_Lit("Meta Test"));

	Meta_Test_Expect_Error(Arena, String_Lit("META_STRUCT(item)\n"), String_Lit("test.meta(1): error: Expected '{' after ')'"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_ENUM(color) {\n"
		"    META_ENUM_ENTRY(Red);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(color) {\n"
		"        ${META_ENTRY_SHORT_NAME_SUBSTR_CHAR(X)}\n"
		"    }\n"
		"}\n"
	), String_Lit("test.meta(6): error: META_ENTRY_SHORT_NAME_SUBSTR_CHAR could not find 'X' in 'Red'"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        ${META_ENTRY_TYPE_SUBSTR_LAST_CHAR(Q)}\n"
		"    }\n"
		"}\n"
	), String_Lit("test.meta(6): error: META_ENTRY_TYPE_SUBSTR_LAST_CHAR could not find 'Q' in type 's32'"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(point) {\n"
		"    META_VARIABLE(f32, X);\n"
		"}\n"
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(point, P);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        ${META_ENTRY_VARIABLE_TYPE(nope)}\n"
		"    }\n"
		"}\n"
	), String_Lit("META_ENTRY_VARIABLE_TYPE expected a non-negative integer, got 'nope'"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(point) {\n"
		"    META_VARIABLE(f32, X);\n"
		"}\n"
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(point, P);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        ${META_ENTRY_VARIABLE_TYPE(1.5)}\n"
		"    }\n"
		"}\n"
	), String_Lit("META_ENTRY_VARIABLE_TYPE expected a non-negative integer, got '1.5'"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(point) {\n"
		"    META_VARIABLE(f32, X);\n"
		"}\n"
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(point, P);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        ${META_ENTRY_VARIABLE_TYPE(4)}\n"
		"    }\n"
		"}\n"
	), String_Lit("Struct 'point' does not have an entry at index 4"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_FOR(${META_ENTRY_NAME}) {\n"
		"}\n"
	), String_Lit("Replacement 'META_ENTRY_NAME' is not inside a META_FOR"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        ${META_ENTRY_NAME-1}\n"
		"    }\n"
		"}\n"
	), String_Lit("Replacement 'META_ENTRY_NAME' stack offset 1 is too large. The enclosing META_FOR allows an offset up to 0"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_ENUM(color) {\n"
		"    META_ENUM_ENTRY(Red);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(color) {\n"
		"        ${META_ENTRY_TYPE}\n"
		"    }\n"
		"}\n"
	), String_Lit("'META_ENTRY_TYPE' is not valid for enum entries"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_ENUM(color) {\n"
		"    META_ENUM_ENTRY(Red);\n"
		"}\n"
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(color) {\n"
		"        META_FOR(item) {\n"
		"            ${META_ENTRY_TYPE-1}\n"
		"        }\n"
		"    }\n"
		"}\n"
	), String_Lit("'META_ENTRY_TYPE' is not valid for enum entries"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_FOR(not_a_thing) {\n"
		"}\n"
	), String_Lit("Could not find 'not_a_thing' for META_FOR"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_FOR() {\n"
		"}\n"
	), String_Lit("Expected a struct, enum, global, or routine name in META_FOR"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_ENUM(color) {\n"
		"    Bogus;\n"
		"}\n"
	), String_Lit("Unexpected identifier 'Bogus' in META_ENUM"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_ENUM(color) {\n"
		"    META_ENUM_ENTRY(Red) Bogus;\n"
		"}\n"
	), String_Lit("Unexpected identifier 'Bogus' after enum entry"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_GLOBALS() {\n"
		"}\n"
	), String_Lit("Global must start with a valid name"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(item) {\n"
		"    ${META_ENTRY_NAME\n"
	), String_Lit("test.meta(2): error: Missing '}' to end replacement"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        ${META_ENTRY_NAME extra}\n"
		"    }\n"
		"}\n"
	), String_Lit("Unexpected token 'extra' in replacement"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_MACRO(FOO)\n"
		"    x;\n"
	), String_Lit("Missing '{' after ')' in macro"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_MACRO(FOO) {\n"
		"    x;\n"
	), String_Lit("Missing '}' to end macro"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        META_IF(META_IS_STRUCT()) {\n"
		"            x;\n"
		"        }\n"
		"    }\n"
		"}\n"
	), String_Lit("META_IS_STRUCT expected 1 parameter, got 0"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        ${META_GET_TAG_VALUE(s32, serialize)}\n"
		"    }\n"
		"}\n"
	), String_Lit("Type 's32' is not a struct"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(point) {\n"
		"    META_VARIABLE(f32, X);\n"
		"}\n"
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(point, P);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        ${META_GET_TAG_VALUE(${META_ENTRY_TYPE}, missing)}\n"
		"    }\n"
		"}\n"
	), String_Lit("Could not find tag 'missing' on struct 'point'"));

	Meta_Test_Expect_Error(Arena, String_Lit(
		"META_STRUCT(item) {\n"
		"    META_VARIABLE(s32, A) Tags(serialize);\n"
		"}\n"
		"META_FUNCTION(Emit) -> void {\n"
		"    META_FOR(item) {\n"
		"        ${META_GET_TAG_VALUE(serialize)}\n"
		"    }\n"
		"}\n"
	), String_Lit("Tag 'serialize' has no value"));

	{
		meta_parser Parser = { 0 };
		ASSERT_FALSE(Meta_Test_Parse_Quiet(Arena, String_Lit(
			"META_ENUM(color) {\n"
			"    Bogus;\n"
			"}\n"
		), &Parser));
		string Error = Meta_Test_Last_Error(Arena);
		ASSERT_FALSE(String_Contains(Error, String_Lit("Unexpected identifier 'META_ENUM'")));
		ASSERT_FALSE(String_Contains(Error, String_Lit("variable entry")));
	}

	Arena_Delete(Arena);
}

UTEST(Source_Parser, ErrorMessagesNameTheRealProblem) {
	arena* Arena = Arena_Create(String_Lit("Source Test"));

	source_parser Parser = { 0 };
	EXPECT_FALSE(Source_Test_Parse_Quiet(Arena, String_Lit(
		"Meta()\n"
		"enum color {\n"
		"    Red\n"
		"    Green\n"
		"};\n"
	), &Parser));
	string Error = SStream_Writer_Join(&G_ErrorStream, (allocator*)Arena, String_Lit("\n"));
	if (!String_Contains(Error, String_Lit("test.h(3): error: Expected ',' after 'Red'"))) {
		printf("error text:\n%.*s\n", (int)Error.Size, Error.Ptr);
	}
	EXPECT_TRUE(String_Contains(Error, String_Lit("test.h(3): error: Expected ',' after 'Red'")));

	EXPECT_FALSE(Source_Test_Parse_Quiet(Arena, String_Lit(
		"Meta()\n"
		"struct foo {\n"
		"    s32 Value Tags(name: bar{baz);\n"
		"};\n"
	), &Parser));
	Error = SStream_Writer_Join(&G_ErrorStream, (allocator*)Arena, String_Lit("\n"));
	if (!String_Contains(Error, String_Lit("Unexpected ')' in tag value 'name'"))) {
		printf("error text:\n%.*s\n", (int)Error.Size, Error.Ptr);
	}
	EXPECT_TRUE(String_Contains(Error, String_Lit("Unexpected ')' in tag value 'name'")));

	Arena_Delete(Arena);
}
