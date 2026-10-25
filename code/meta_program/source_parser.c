global hashmap G_SourceKeywordMap;
global u32 G_GeneratedIndex;

function void Source_Parser_Init_Globals(arena* Arena) {
	string Keywords[] = {
		String_Lit("struct"),
		String_Lit("typedef"),
		String_Lit("Meta"),
		String_Lit("enum"),
		String_Lit("union"),
		String_Lit("//"),
		String_Lit("/*"),
		String_Lit("*/"),
	};
    
	source_token_type KeywordsType[] = {
		SOURCE_TOKEN_TYPE_STRUCT,
		SOURCE_TOKEN_TYPE_TYPEDEF,
		SOURCE_TOKEN_TYPE_META,
		SOURCE_TOKEN_TYPE_ENUM,
		SOURCE_TOKEN_TYPE_UNION,
		SOURCE_TOKEN_TYPE_SINGLE_LINE_COMMENT,
		SOURCE_TOKEN_TYPE_MULTI_LINE_COMMENT_START,
		SOURCE_TOKEN_TYPE_MULTI_LINE_COMMENT_END,
	};
	Static_Assert(Array_Count(Keywords) == Array_Count(KeywordsType));
    
	G_SourceKeywordMap = Hashmap_Init((allocator*)Arena, sizeof(source_token_type), sizeof(string), Hash_String, Compare_String);
	for (size_t i = 0; i < Array_Count(Keywords); i++) {
		Hashmap_Add(&G_SourceKeywordMap, &Keywords[i], &KeywordsType[i]);
	}
}

function source_token* Source_Allocate_Token(source_tokenizer* Tokenizer, source_token_type Type) {
	source_token* Token = Tokenizer->FreeTokens;
	if (Token) SLL_Pop_Front(Tokenizer->FreeTokens);
	else Token = Arena_Push_Struct_No_Clear(Tokenizer->Arena, source_token);
	Memory_Clear(Token, sizeof(source_token));
	
	Token->Type = Type;
	if (Type < 256) {
		Token->Identifier = String_Copy((allocator*)Tokenizer->Arena, Make_String((const char*)&Type, 1));
	}
	return Token;
}

function void Source_Add_Token(source_tokenizer* Tokenizer, source_token_type Type, size_t c0, size_t c1, size_t LineNumber) {
	source_token* Token = Source_Allocate_Token(Tokenizer, Type);
	Token->Identifier = String_Copy((allocator*)Tokenizer->Arena, String_Substr(Tokenizer->Content, c0, c1));
	Token->c0 = c0;
	Token->LineNumber = LineNumber;
	DLL_Push_Back(Tokenizer->Tokens.First, Tokenizer->Tokens.Last, Token);
	Tokenizer->Tokens.Count++;
}

function inline void Source_Add_Token_Char(source_tokenizer* Tokenizer, sstream_char Char) {
	Source_Add_Token(Tokenizer, (source_token_type)Char.Char, Char.Index, Char.Index + 1, Char.LineIndex);
}

function void Source_Tokenizer_Begin_Identifier(source_tokenizer* Tokenizer) {
	sstream_char Char = SStream_Reader_Consume_Char(&Tokenizer->Stream);
	if (!Tokenizer->BeginIdentifier) {
		Tokenizer->StartIdentifierChar = Char;
		Tokenizer->BeginIdentifier = true;
	}
}

function void Source_Tokenizer_End_Identifier(source_tokenizer* Tokenizer) {
	if (Tokenizer->BeginIdentifier) {
		size_t Index = SStream_Reader_Get_Index(&Tokenizer->Stream);
		Source_Add_Token(Tokenizer, SOURCE_TOKEN_TYPE_IDENTIFIER, Tokenizer->StartIdentifierChar.Index, Index, Tokenizer->StartIdentifierChar.LineIndex);
		Tokenizer->BeginIdentifier = false;
	}
}

function b32 Source_Parser_Generate_Tokens(source_tokenizer* Tokenizer, arena* Arena, string FilePath, string Content) {
	Tokenizer->Arena = Arena;
	Tokenizer->FilePath = FilePath;
	Tokenizer->Content = Content;
    
	Tokenizer->Stream = SStream_Reader_Begin(Tokenizer->Content);
    
	sstream_reader* Stream = &Tokenizer->Stream;
	while (SStream_Reader_Is_Valid(Stream)) {
		sstream_char Char = SStream_Reader_Peek_Char(Stream);
		switch (Char.Char) {
			case '(':
			case ')':
			case '{':
			case '}':
			case ',':
			case ';':
			case '*':
			case '=':
			case ':':
			case '[':
			case ']':
			case '<':
			case '>':
			{
				Source_Tokenizer_End_Identifier(Tokenizer);
				Source_Add_Token_Char(Tokenizer, SStream_Reader_Consume_Char(Stream));
			} break;
            
			default: {
				if (Is_Whitespace(Char.Char)) {
					Source_Tokenizer_End_Identifier(Tokenizer);
					SStream_Reader_Eat_Whitespace(Stream);
				} else {
					Source_Tokenizer_Begin_Identifier(Tokenizer);
				}
			} break;
		}
	}
	Source_Tokenizer_End_Identifier(Tokenizer);
    
	for (source_token* Token = Tokenizer->Tokens.First; Token; Token = Token->Next) {
		if (Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER) {
			source_token_type Type;
			if (Hashmap_Find(&G_SourceKeywordMap, &Token->Identifier, &Type)) {
				Token->Type = Type;
			}
		}
	}
    
	return true;
}

function inline b32 Source_Check_Token(source_token* Token, u32 Type) {
	return Token && Token->Type == (source_token_type)Type;
}

function source_token_iter Source_Begin_Token_Iter(source_token* Token) {
	source_token_iter Result = { 0 };
	Result.Token = Token;
	Result.PrevToken = (Token != NULL) ? Token->Prev : NULL;
	Result.NextToken = (Token != NULL) ? Token->Next : NULL;
	return Result;
}

function void Source_Token_Iter_Move_Next(source_token_iter* Iter) {
	if (!Iter->Token) return;
	Iter->PrevToken = Iter->Token;
	Iter->Token = Iter->Token->Next;
	Iter->NextToken = Iter->Token ? Iter->Token->Next : NULL;
}

function void Source_Token_Iter_Move_Prev(source_token_iter* Iter) {
	if (!Iter->Token) return;
	Iter->NextToken = Iter->Token;
	Iter->Token = Iter->Token->Prev;
	Iter->PrevToken = Iter->Token ? Iter->Token->Prev : NULL;
} 

function source_token* Source_Parse_Tags(source_parser* Parser, source_token* Token, meta_tag_list* Tags, arena* Scratch) {
	if (Source_Check_Token(Token, SOURCE_TOKEN_TYPE_IDENTIFIER) &&
		String_Equals(Token->Identifier, String_Lit("Tags"))) {
		
		source_token_iter TokenIter = Source_Begin_Token_Iter(Token);
        
		Source_Token_Iter_Move_Next(&TokenIter);
		if (!Source_Check_Token(TokenIter.Token, '(')) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '(' after 'Tags'");
			return NULL;
		}
        
		Source_Token_Iter_Move_Next(&TokenIter);
		while (TokenIter.Token && TokenIter.Token->Type != ')') {
			if (!Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER)) {
				Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected tag identifier after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
				return NULL;
			}
            
			meta_tag* Tag = Arena_Push_Struct(Parser->Arena, meta_tag);
			Tag->Name = String_Copy((allocator*)Parser->Arena, TokenIter.Token->Identifier);
			SLL_Push_Back(Tags->First, Tags->Last, Tag);
			Tags->Count++;
            
			Source_Token_Iter_Move_Next(&TokenIter);
            
			//Token has a value
			if (Source_Check_Token(TokenIter.Token, ':')) {                
				Source_Token_Iter_Move_Next(&TokenIter);
                
                b32 IsValidToken = (TokenIter.Token && 
                                    (TokenIter.Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER ||
                                     TokenIter.Token->Type == '(' ||
                                     TokenIter.Token->Type == '{' || 
									 TokenIter.Token->Type == '['));
                
				if (!IsValidToken) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Unexpected end of tag value");
					return NULL;
				}

				b32 IsArray = TokenIter.Token->Type == '[';

				if(IsArray) {
					//Skip over the [
					Source_Token_Iter_Move_Next(&TokenIter);
				}
                
				while (TokenIter.Token) {
					sstream_writer ValueWriter = SStream_Writer_Begin((allocator*)Scratch);
					size_t ParamStackIndex = 0;
					size_t BracketStackIndex = 0;
					size_t AngleStackIndex = 0;
					source_token* PrevValueToken = NULL;

					while(TokenIter.Token) {
						if (TokenIter.Token->Type == '(') {
							ParamStackIndex++;
						}
						
						if (TokenIter.Token->Type == ')') {
							if (!BracketStackIndex && !ParamStackIndex && !AngleStackIndex) {
								break;
							} else if(!ParamStackIndex) {
								Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected ')' in tag value '%.*s'", (int)Tag->Name.Size, Tag->Name.Ptr);
								return NULL;
							}
							
							ParamStackIndex--;
						}
						
						if(TokenIter.Token->Type == '{') {
							BracketStackIndex++;
						}
						
						if(TokenIter.Token->Type == '}') {
							if (!BracketStackIndex && !ParamStackIndex && !AngleStackIndex) {
								break;
							} else if(!BracketStackIndex) {
								Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected '}' in tag value '%.*s'", (int)Tag->Name.Size, Tag->Name.Ptr);
								return NULL;
							}
							
							BracketStackIndex--;
						}

						if (TokenIter.Token->Type == '<') {
							AngleStackIndex++;
						}

						if (TokenIter.Token->Type == '>') {
							if (AngleStackIndex == 0) {
								Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected '>' in tag value: %.*s", Tag->Name.Size, Tag->Name.Ptr);
								return NULL;
							}
							AngleStackIndex--;
						}

						if(TokenIter.Token->Type == ']') {
							if(IsArray) {
								if(!BracketStackIndex && !ParamStackIndex && !AngleStackIndex) {
									break;
								} else {
									Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected ']' in tag value '%.*s'", (int)Tag->Name.Size, Tag->Name.Ptr);
									return NULL;
								}
							} else {
								Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected ']' in tag value '%.*s'", (int)Tag->Name.Size, Tag->Name.Ptr);
								return NULL;
							}
						}
						
						if (TokenIter.Token->Type == ',') {
							if (!ParamStackIndex && !BracketStackIndex && !AngleStackIndex) {
								break;
							}                         
						}

						if (PrevValueToken &&
							PrevValueToken->Type == SOURCE_TOKEN_TYPE_IDENTIFIER &&
							TokenIter.Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER) {
							SStream_Writer_Add(&ValueWriter, String_Lit(" "));
						}
						SStream_Writer_Add(&ValueWriter, TokenIter.Token->Identifier);
						PrevValueToken = TokenIter.Token;
						Source_Token_Iter_Move_Next(&TokenIter);
					}

					meta_tag_value* Value = Arena_Push_Struct(Parser->Arena, meta_tag_value);
					Value->Value = SStream_Writer_Join(&ValueWriter, (allocator*)Parser->Arena, String_Empty());
					SLL_Push_Back(Tag->Values.First, Tag->Values.Last, Value);
					Tag->Values.Count++;

					if(IsArray) {
						if(Source_Check_Token(TokenIter.Token, ']')) {
							Source_Token_Iter_Move_Next(&TokenIter);
							break;
						}

						if(!Source_Check_Token(TokenIter.Token, ',')) {
							Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ',' after '%.*s'", Tag->Name.Size, Tag->Name.Ptr);
							return NULL;
						}

						Source_Token_Iter_Move_Next(&TokenIter);
					} else {
						break;
					}
				}

				if(IsArray && !TokenIter.Token) {
					size_t Line = TokenIter.PrevToken ? TokenIter.PrevToken->LineNumber : 0;
					Report_Error(Parser->Tokenizer->FilePath, Line, "Expected ']' to end the array for tag '%.*s'", (int)Tag->Name.Size, Tag->Name.Ptr);
					return NULL;
				}
			}
            
			if (Source_Check_Token(TokenIter.Token, ')')) {
				continue;
			}
            
			if (!Source_Check_Token(TokenIter.Token, ',')) {
				Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ',' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
				return NULL;
			}
            
			Source_Token_Iter_Move_Next(&TokenIter);
		}
        
		if (!Source_Check_Token(TokenIter.Token, ')')) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ')' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
			return NULL;
		}
        
		Source_Token_Iter_Move_Next(&TokenIter);
		return TokenIter.Token;
	}
    
	return Token;
}

function source_token* Source_Parse_Enum(source_parser* Parser, source_token* Token, source_enum_type** OutEnumType) {
	Assert(Token && Token->Type == SOURCE_TOKEN_TYPE_ENUM);
    
	source_token* EnumToken = Token;
	source_token* PrevToken = Token->Prev;
	source_token_iter TokenIter = Source_Begin_Token_Iter(EnumToken->Next);
    
	source_enum_type* Enum = Arena_Push_Struct(Parser->Arena, source_enum_type);
    
	string EnumName = String_Empty();
	if (Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER)) {
		if (!Source_Check_Token(PrevToken, SOURCE_TOKEN_TYPE_TYPEDEF)) {
			EnumName = TokenIter.Token->Identifier;
		}
        
		Source_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Source_Check_Token(TokenIter.Token, '{')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '{' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	Enum->Enum = Arena_Push_Struct(Parser->Arena, meta_enum_type);
	Enum->Enum->IsTrueName = true;
	Source_Token_Iter_Move_Next(&TokenIter);
	while (TokenIter.Token && (TokenIter.Token->Type != '}')) {
		if (TokenIter.Token->Type != SOURCE_TOKEN_TYPE_IDENTIFIER) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.Token->LineNumber, "Expected identifier after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
			return NULL;
		}
        
		meta_enum_entry* Entry = Arena_Push_Struct(Parser->Arena, meta_enum_entry);
		Entry->Name = String_Copy((allocator*)Parser->Arena, TokenIter.Token->Identifier);
        
		Source_Token_Iter_Move_Next(&TokenIter);
		if (Source_Check_Token(TokenIter.Token, '=')) {
			Source_Token_Iter_Move_Next(&TokenIter);
			b32 IsDone = false;
			while (TokenIter.Token && !IsDone) {
				switch (TokenIter.Token->Type) {
					case ',':
					case '}': {
						IsDone = true;
					} break;
                    
					case SOURCE_TOKEN_TYPE_IDENTIFIER: {
						if (String_Equals(TokenIter.Token->Identifier, String_Lit("Tags"))) {
							IsDone = true;
						}
					} break;
				}
                
				if (!IsDone) {
					Source_Token_Iter_Move_Next(&TokenIter);
				}
			}
		}
        
		arena* Scratch = Scratch_Get();
		Token = Source_Parse_Tags(Parser, TokenIter.Token, &Entry->Tags, Scratch);
		Scratch_Release();
        
		if (!Token) { return NULL; }
        
		TokenIter = Source_Begin_Token_Iter(Token);
        
		SLL_Push_Back(Enum->Enum->FirstEntry, Enum->Enum->LastEntry, Entry);
		Enum->Enum->EntryCount++;
        
		if (Source_Check_Token(TokenIter.Token, '}')) {
			continue;
		}
        
		if (!Source_Check_Token(TokenIter.Token, ',')) {
			size_t Line = TokenIter.PrevToken ? TokenIter.PrevToken->LineNumber : 0;
			string After = TokenIter.PrevToken ? TokenIter.PrevToken->Identifier : String_Empty();
			Report_Error(Parser->Tokenizer->FilePath, Line, "Expected ',' after '%.*s'", (int)After.Size, After.Ptr);
			return NULL;
		}
        
		Source_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Source_Check_Token(TokenIter.Token, '}')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '}' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	Source_Token_Iter_Move_Next(&TokenIter);
	if (Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER)) {
		EnumName = TokenIter.Token->Identifier;
		Source_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Source_Check_Token(TokenIter.Token, ';')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ';' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	if (String_Is_Empty(EnumName)) {
		Source_Token_Iter_Move_Next(&TokenIter);
		if (!Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_TYPEDEF)) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected 'typedef' after ';' to name the enum");
			return NULL;
		}
        
		Source_Token_Iter_Move_Next(&TokenIter);
		if (!Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER)) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected an identifier type after typedef");
			return NULL;
		}
        
		Enum->Enum->Type = String_Copy((allocator*)Parser->Arena, TokenIter.Token->Identifier);
        
		Source_Token_Iter_Move_Next(&TokenIter);
		if (!Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER)) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected an enum name identifier after the type");
			return NULL;
		}
        
		EnumName = TokenIter.Token->Identifier;
        
		Source_Token_Iter_Move_Next(&TokenIter);
		if (!Source_Check_Token(TokenIter.Token, ';')) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ';' after enum name");
			return NULL;
		}
	}
    
	if (String_Is_Empty(EnumName)) {
		Report_Error(Parser->Tokenizer->FilePath, EnumToken->LineNumber, "Cannot introspect anonymous enum");
		return NULL;
	}
    
	Enum->Token = EnumToken;
	Enum->Enum->Name = String_Copy((allocator*)Parser->Arena, EnumName);
    
	Hashmap_Add(&Parser->EnumMap, &Enum->Enum->Name, &Enum);

	if (OutEnumType) *OutEnumType = Enum;
	
	return TokenIter.Token;
}

function inline string Source_Generate_Struct_Name(source_parser* Parser, arena* Arena) {
    s32 Index = G_GeneratedIndex++;
	string Result = String_Format((allocator*)Arena, "meta_generated_struct_%d", Index);
	return Result;
}

function source_token* Source_Match_Open_Paren(source_token* Close) {
	size_t Depth = 0;
	for (source_token* Token = Close; Token; Token = Token->Prev) {
		if (Token->Type == ')') {
			Depth++;
		} else if (Token->Type == '(') {
			Depth--;
			if (Depth == 0) return Token;
		}
	}
	return NULL;
}

function string Source_Join_Tokens(arena* Arena, source_token* First, source_token* Last) {
	sstream_writer Writer = SStream_Writer_Begin((allocator*)Arena);
	source_token* Prev = NULL;
	for (source_token* Token = First; Token; Token = Token->Next) {
		if (Token->Type == SOURCE_TOKEN_TYPE_SINGLE_LINE_COMMENT ||
			Token->Type == SOURCE_TOKEN_TYPE_MULTI_LINE_COMMENT_START ||
			Token->Type == SOURCE_TOKEN_TYPE_MULTI_LINE_COMMENT_END) {
			if (Token == Last) break;
			continue;
		}

		if (Prev &&
			Prev->Type == SOURCE_TOKEN_TYPE_IDENTIFIER &&
			Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER) {
			SStream_Writer_Add(&Writer, String_Lit(" "));
		}
		SStream_Writer_Add(&Writer, Token->Identifier);
		Prev = Token;
		if (Token == Last) break;
	}
	return SStream_Writer_Join(&Writer, (allocator*)Arena, String_Empty());
}

function source_token* Source_Parse_Struct(source_parser* Parser, source_token* Token, arena* Scratch, source_struct_type** OutStructType) {
	Assert(Token && (Token->Type == SOURCE_TOKEN_TYPE_STRUCT || Token->Type == SOURCE_TOKEN_TYPE_UNION));
	
	source_token_type StructOrUnion = Token->Type;
    
	source_token* StructToken = Token;
	source_token* PrevToken = Token->Prev;
	source_token_iter TokenIter = Source_Begin_Token_Iter(StructToken->Next);
    
	source_struct_type* Struct = Arena_Push_Struct(Parser->Arena, source_struct_type);
    
	string StructName = String_Empty();
	if (Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER)) {
		if (!Source_Check_Token(PrevToken, SOURCE_TOKEN_TYPE_TYPEDEF)) {
			StructName = TokenIter.Token->Identifier;
		}
        
		Source_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (String_Is_Empty(StructName)) {
		StructName = Source_Generate_Struct_Name(Parser, Scratch);
	}

	//If we are inheriting from a parent, we need to store the parent name.
	//Later we will pull all the properties off the parent and add them to the 
	//struct. One requirement is that the parent struct must have the Meta() attribute.
    if(Source_Check_Token(TokenIter.Token, ':')) {
		//We will require public inheritance only for now.
		Source_Token_Iter_Move_Next(&TokenIter);
		if (!Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER)) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected identifier after ':' when inheriting");
			return NULL;
		}

		if(String_Equals(TokenIter.Token->Identifier, String_Lit("private")) || String_Equals(TokenIter.Token->Identifier, String_Lit("protected"))) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Private or protected inheritance is not supported");
			return NULL;
		}

		if (String_Equals(TokenIter.Token->Identifier, String_Lit("public"))) {
			Source_Token_Iter_Move_Next(&TokenIter);
		}

		if (!Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER)) {
			Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected an identifier after 'public'");
			return NULL;
		}

		Struct->ParentStructName = String_Copy((allocator*)Parser->Arena, TokenIter.Token->Identifier);
		Source_Token_Iter_Move_Next(&TokenIter);
	}

	if (!Source_Check_Token(TokenIter.Token, '{')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '{' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	Struct->Struct = Arena_Push_Struct(Parser->Arena, meta_struct_type);
    
	Source_Token_Iter_Move_Next(&TokenIter);
	while (TokenIter.Token && (TokenIter.Token->Type != '}')) {
		switch (TokenIter.Token->Type) {
			
			//Cannot introspect nested unions or structs. So skip the tokens
			case SOURCE_TOKEN_TYPE_STRUCT:
			case SOURCE_TOKEN_TYPE_UNION: {
                
				source_struct_type* NestedStruct;
				Token = Source_Parse_Struct(Parser, TokenIter.Token, Scratch, &NestedStruct);
				if (!Token) return NULL;
                
				TokenIter = Source_Begin_Token_Iter(Token);
                
				//Tags and names are not supported. Only anonymous unions and structs right now. No tags
				meta_variable_entry* VariableEntry = Arena_Push_Struct(Parser->Arena, meta_variable_entry);
				VariableEntry->Type = String_Copy((allocator*)Parser->Arena, NestedStruct->Struct->Name);
				SLL_Push_Back(Struct->Struct->FirstEntry, Struct->Struct->LastEntry, VariableEntry);
				Struct->Struct->EntryCount++;
			} break;
            
			case SOURCE_TOKEN_TYPE_IDENTIFIER: {
				//Easiest way to parse types is to find the semi-colon in the structure
				//entry, and then reverse the order. It'll go
				// ; -> Optional Tags and = initializer, either order -> Name -> Type List
				source_token* StartEntryToken = TokenIter.Token;

				b32 HasEqualSign = false;
                
				source_token_iter TagIter = { 0 };
				while (TokenIter.Token && TokenIter.Token->Type != ';') {
					if (Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER) &&
						String_Equals(TokenIter.Token->Identifier, String_Lit("Tags"))) {
						TagIter = Source_Begin_Token_Iter(TokenIter.Token);
					}

					if(Source_Check_Token(TokenIter.Token, '=')) {
						HasEqualSign = true;
					}
                    
					Source_Token_Iter_Move_Next(&TokenIter);
				}
                
				if (!Source_Check_Token(TokenIter.Token, ';')) {
					Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Missing ';' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
					return NULL;
				}
				source_token* EndEntryToken = TokenIter.Token;
                
				meta_tag_list Tags = { 0 };
				if (TagIter.Token) {
					Assert(TagIter.Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER && String_Equals(TagIter.Token->Identifier, String_Lit("Tags")));
                    
					arena* Scratch2 = Scratch_Get();
					source_token* TagToken = Source_Parse_Tags(Parser, TagIter.Token, &Tags, Scratch2);
					Scratch_Release();
                    
					if (!TagToken) { return NULL; }
				}
                
				source_token_iter StructEntryTokenIter = Source_Begin_Token_Iter(EndEntryToken);
				Source_Token_Iter_Move_Prev(&StructEntryTokenIter);

				// Tags(...) and `= initializer` can appear in either order after the name.
				string DefaultValue = String_Empty();
				b32 ParsedDefault = false;
				while (StructEntryTokenIter.Token) {
					if (StructEntryTokenIter.Token->Type == ')') {
						source_token* Open = Source_Match_Open_Paren(StructEntryTokenIter.Token);
						if (!Open) {
							Report_Error(Parser->Tokenizer->FilePath, StructEntryTokenIter.Token->LineNumber, "Unmatched ')'");
							return NULL;
						}

						source_token* BeforeOpen = Open->Prev;
						if (BeforeOpen &&
							BeforeOpen->Type == SOURCE_TOKEN_TYPE_IDENTIFIER &&
							String_Equals(BeforeOpen->Identifier, String_Lit("Tags"))) {
							StructEntryTokenIter = Source_Begin_Token_Iter(BeforeOpen);
							Source_Token_Iter_Move_Prev(&StructEntryTokenIter);
							continue;
						}
					}

					if (HasEqualSign && !ParsedDefault) {
						if (StructEntryTokenIter.Token->Type == '=') {
							Report_Error(Parser->Tokenizer->FilePath, StructEntryTokenIter.Token->LineNumber, "Expected a default value after '='");
							return NULL;
						}

						source_token* DefaultLast = StructEntryTokenIter.Token;
						size_t ParenDepth = 0;
						size_t BraceDepth = 0;
						size_t BracketDepth = 0;
						size_t AngleDepth = 0;
						source_token* EqualsToken = DefaultLast;
						while (EqualsToken) {
							b32 DepthClear = !ParenDepth && !BraceDepth && !BracketDepth && !AngleDepth;
							if (DepthClear && EqualsToken->Type == '=') break;

							if (EqualsToken->Type == ')') {
								ParenDepth++;
							} else if (EqualsToken->Type == '(') {
								if (!ParenDepth) break;
								ParenDepth--;
							} else if (EqualsToken->Type == '}') {
								BraceDepth++;
							} else if (EqualsToken->Type == '{') {
								if (!BraceDepth) break;
								BraceDepth--;
							} else if (EqualsToken->Type == ']') {
								BracketDepth++;
							} else if (EqualsToken->Type == '[') {
								if (!BracketDepth) break;
								BracketDepth--;
							} else if (EqualsToken->Type == '>') {
								AngleDepth++;
							} else if (EqualsToken->Type == '<') {
								if (!AngleDepth) break;
								AngleDepth--;
							}

							EqualsToken = EqualsToken->Prev;
						}

						if (!EqualsToken || EqualsToken->Type != '=') {
							Report_Error(Parser->Tokenizer->FilePath, DefaultLast->LineNumber, "Expected '=' before default value");
							return NULL;
						}

						string Joined = Source_Join_Tokens(Scratch, EqualsToken->Next, DefaultLast);
						if (String_Is_Empty(Joined)) {
							Report_Error(Parser->Tokenizer->FilePath, EqualsToken->LineNumber, "Expected a default value after '='");
							return NULL;
						}
						DefaultValue = String_Copy((allocator*)Parser->Arena, Joined);
						ParsedDefault = true;

						StructEntryTokenIter = Source_Begin_Token_Iter(EqualsToken);
						Source_Token_Iter_Move_Prev(&StructEntryTokenIter);
						continue;
					}

					break;
				}
                
				//Check if its an array 
                
				b32 IsArray = false;
				if (Source_Check_Token(StructEntryTokenIter.Token, ']')) {
					while (StructEntryTokenIter.Token->Type != '[') {
						Source_Token_Iter_Move_Prev(&StructEntryTokenIter);
					}
					Source_Token_Iter_Move_Prev(&StructEntryTokenIter);
					IsArray = true;
				}
                
				if (!Source_Check_Token(StructEntryTokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER)) {
					source_token* Shown = StructEntryTokenIter.NextToken ? StructEntryTokenIter.NextToken : StructEntryTokenIter.Token;
					size_t Line = Shown ? Shown->LineNumber : 0;
					string ShownText = Shown ? Shown->Identifier : String_Lit("end of field");
					Report_Error(Parser->Tokenizer->FilePath, Line, "Expected a field name before '%.*s'", (int)ShownText.Size, ShownText.Ptr);
					return NULL;
				}
                
				string Name = StructEntryTokenIter.Token->Identifier;
                
				b32 IsPointer = false;
				if (Source_Check_Token(StructEntryTokenIter.PrevToken, '*')) {
					Source_Token_Iter_Move_Prev(&StructEntryTokenIter);
					IsPointer = true;
				}
                
				sstream_writer TypeWriter = SStream_Writer_Begin((allocator*)Scratch);
				source_token* NextTypeToken = NULL;
				while (StructEntryTokenIter.Token != StartEntryToken) {
					Source_Token_Iter_Move_Prev(&StructEntryTokenIter);
					if (NextTypeToken &&
						StructEntryTokenIter.Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER &&
						NextTypeToken->Type == SOURCE_TOKEN_TYPE_IDENTIFIER) {
						SStream_Writer_Add_Front(&TypeWriter, String_Lit(" "));
					}
					SStream_Writer_Add_Front(&TypeWriter, StructEntryTokenIter.Token->Identifier);
					NextTypeToken = StructEntryTokenIter.Token;
				}
				string Type = SStream_Writer_Join(&TypeWriter, (allocator*)Scratch, String_Empty());
				Assert(StructEntryTokenIter.Token == StartEntryToken);
                
				meta_variable_entry* VariableEntry = Arena_Push_Struct(Parser->Arena, meta_variable_entry);
				VariableEntry->Type = String_Copy((allocator*)Parser->Arena, Type);
				VariableEntry->Name = String_Copy((allocator*)Parser->Arena, Name);
				VariableEntry->DefaultValue = DefaultValue;
				VariableEntry->IsPointer = IsPointer;
				VariableEntry->IsArray = IsArray;
				VariableEntry->Tags = Tags;
                VariableEntry->IsFromBase = String_Is_Empty(Struct->ParentStructName);

				SLL_Push_Back(Struct->Struct->FirstEntry, Struct->Struct->LastEntry, VariableEntry);
				Struct->Struct->EntryCount++;
			} break;
		}
        
		Source_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Source_Check_Token(TokenIter.Token, '}')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '}' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	Source_Token_Iter_Move_Next(&TokenIter);
	if (Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER)) {
		StructName = TokenIter.Token->Identifier;
		Source_Token_Iter_Move_Next(&TokenIter);
	}
    
	if (!Source_Check_Token(TokenIter.Token, ';')) {
		Report_Error(Parser->Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ';' after '%.*s'", TokenIter.PrevToken->Identifier.Size, TokenIter.PrevToken->Identifier.Ptr);
		return NULL;
	}
    
	if (String_Is_Empty(StructName)) {
		Report_Error(Parser->Tokenizer->FilePath, StructToken->LineNumber, "Cannot introspect anonymous structure");
		return NULL;
	}
    
	Struct->Token = StructToken;
	Struct->FilePath = Parser->Tokenizer->FilePath;
	Struct->Struct->Name = String_Copy((allocator*)Parser->Arena, StructName);
    
	hashmap* Hashmap = StructOrUnion == SOURCE_TOKEN_TYPE_STRUCT ? &Parser->StructMap : &Parser->UnionMap;
	Hashmap_Add(Hashmap, &Struct->Struct->Name, &Struct);
    
	if(OutStructType) *OutStructType = Struct;
    
	return TokenIter.Token;
}

function b32 Source_Is_Type_Qualifier(string Identifier) {
	return String_Equals(Identifier, String_Lit("const")) ||
		String_Equals(Identifier, String_Lit("volatile")) ||
		String_Equals(Identifier, String_Lit("&")) ||
		String_Equals(Identifier, String_Lit("&&"));
}

function b32 Source_Identifier_Contains(source_token* Token, char A, char B) {
	if (!Token || Token->Type != SOURCE_TOKEN_TYPE_IDENTIFIER) return false;
	for (size_t i = 0; i + 1 < Token->Identifier.Size; i++) {
		if (Token->Identifier.Ptr[i] == A && Token->Identifier.Ptr[i + 1] == B) return true;
	}
	return false;
}

function source_token* Source_Skip_Trivia(source_token* Token) {
	while (Token) {
		b32 LineComment = Token->Type == SOURCE_TOKEN_TYPE_SINGLE_LINE_COMMENT || Source_Identifier_Contains(Token, '/', '/');
		if (LineComment && Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER && Token->Identifier.Size >= 2 &&
			Token->Identifier.Ptr[0] == '/' && Token->Identifier.Ptr[1] == '/') {
			size_t Line = Token->LineNumber;
			Token = Token->Next;
			while (Token && Token->LineNumber == Line) {
				Token = Token->Next;
			}
			continue;
		}
		if (Token->Type == SOURCE_TOKEN_TYPE_SINGLE_LINE_COMMENT) {
			size_t Line = Token->LineNumber;
			Token = Token->Next;
			while (Token && Token->LineNumber == Line) {
				Token = Token->Next;
			}
			continue;
		}

		// '*' is its own token, so "/*" is the identifier "/" followed by '*'.
		b32 BlockComment = Token->Type == SOURCE_TOKEN_TYPE_MULTI_LINE_COMMENT_START ||
			(Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER && String_Equals(Token->Identifier, String_Lit("/")) &&
			 Token->Next && Token->Next->Type == '*');
		if (BlockComment) {
			if (Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER && Token->Next && Token->Next->Type == '*') {
				Token = Token->Next->Next;
			} else {
				Token = Token->Next;
			}
			while (Token) {
				b32 StarThenSlash = Token->Type == '*' && Token->Next &&
					Token->Next->Type == SOURCE_TOKEN_TYPE_IDENTIFIER &&
					Token->Next->Identifier.Size > 0 && Token->Next->Identifier.Ptr[0] == '/';
				if (StarThenSlash) {
					Token = Token->Next->Next;
					break;
				}
				if (Token->Type == SOURCE_TOKEN_TYPE_MULTI_LINE_COMMENT_END) {
					Token = Token->Next;
					break;
				}
				Token = Token->Next;
			}
			continue;
		}

		if (Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER && Token->Identifier.Size > 0 && Token->Identifier.Ptr[0] == '"') {
			if (Token->Identifier.Size >= 2 && Token->Identifier.Ptr[Token->Identifier.Size - 1] == '"') {
				Token = Token->Next;
				continue;
			}
			Token = Token->Next;
			while (Token) {
				b32 Closed = Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER && Token->Identifier.Size > 0 &&
					Token->Identifier.Ptr[Token->Identifier.Size - 1] == '"';
				Token = Token->Next;
				if (Closed) break;
			}
			continue;
		}

		break;
	}
	return Token;
}

function source_token* Source_Next_Code_Token(source_token* Token) {
	if (!Token) return NULL;
	source_token* Next = Token->Next;
	if (!Next) return NULL;
	return Source_Skip_Trivia(Next);
}

function string Source_Join_Type_Tokens(source_parser* Parser, source_token* First, source_token* End, arena* Scratch) {
	sstream_writer Writer = SStream_Writer_Begin((allocator*)Scratch);
	source_token* Prev = NULL;
	for (source_token* Token = First; Token && Token != End; Token = Token->Next) {
		b32 CurrentIsIdentifier = Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER;
		b32 PrevIsIdentifier = Prev && Prev->Type == SOURCE_TOKEN_TYPE_IDENTIFIER;
		if (PrevIsIdentifier && CurrentIsIdentifier) {
			SStream_Writer_Add(&Writer, String_Lit(" "));
		} else if (CurrentIsIdentifier && Source_Is_Type_Qualifier(Token->Identifier) && Prev) {
			SStream_Writer_Add(&Writer, String_Lit(" "));
		}
		SStream_Writer_Add(&Writer, Token->Identifier);
		Prev = Token;
	}
	return SStream_Writer_Join(&Writer, (allocator*)Parser->Arena, String_Empty());
}

function source_token* Source_Skip_Parameter_List(source_parser* Parser, source_token* OpenParen) {
	source_token* Token = OpenParen;
	size_t ParenDepth = 0;
	size_t AngleDepth = 0;
	size_t BraceDepth = 0;
	size_t BracketDepth = 0;

	while (Token) {
		source_token* Code = Source_Skip_Trivia(Token);
		if (!Code) break;
		if (Code != Token) {
			Token = Code;
			continue;
		}

		if (Token->Type == '(') {
			ParenDepth++;
		} else if (Token->Type == ')') {
			if (ParenDepth == 0) {
				Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Unexpected ')' in function declaration");
				return NULL;
			}
			ParenDepth--;
			if (ParenDepth == 0 && AngleDepth == 0 && BraceDepth == 0 && BracketDepth == 0) {
				return Token;
			}
		} else if (Token->Type == '<') {
			AngleDepth++;
		} else if (Token->Type == '>') {
			if (AngleDepth > 0) AngleDepth--;
		} else if (Token->Type == '{') {
			BraceDepth++;
		} else if (Token->Type == '}') {
			if (BraceDepth == 0) {
				Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Unexpected '}' in function declaration");
				return NULL;
			}
			BraceDepth--;
		} else if (Token->Type == '[') {
			BracketDepth++;
		} else if (Token->Type == ']') {
			if (BracketDepth == 0) {
				Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Unexpected ']' in function declaration");
				return NULL;
			}
			BracketDepth--;
		}

		Token = Token->Next;
	}

	Report_Error(Parser->Tokenizer->FilePath, OpenParen->LineNumber, "Unexpected end of function parameters");
	return NULL;
}

function source_token* Source_Skip_Function_Body(source_parser* Parser, source_token* OpenBrace) {
	source_token* Token = OpenBrace;
	size_t Depth = 0;

	while (Token) {
		source_token* Code = Source_Skip_Trivia(Token);
		if (!Code) break;
		if (Code != Token) {
			Token = Code;
			continue;
		}

		if (Token->Type == '{') {
			Depth++;
		} else if (Token->Type == '}') {
			if (Depth == 0) {
				Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Unexpected '}' in function body");
				return NULL;
			}
			Depth--;
			if (Depth == 0) return Token;
		}

		Token = Token->Next;
	}

	Report_Error(Parser->Tokenizer->FilePath, OpenBrace->LineNumber, "Unexpected end of function body");
	return NULL;
}

function void Meta_Write_Canonical_Type(sstream_writer* Writer, string Type) {
	b32 PendingSpace = false;
	b32 HasChar = false;
	char Last = 0;
	for (size_t CharIndex = 0; CharIndex < Type.Size; CharIndex++) {
		char C = Type.Ptr[CharIndex];
		if (C == ' ' || C == '\t' || C == '\n' || C == '\r') {
			if (HasChar) PendingSpace = true;
			continue;
		}

		b32 GlueRight = C == '*' || C == '&' || C == ',' || C == '>' || C == ')';
		b32 GlueLeft = HasChar && (Last == '<' || Last == ',' || Last == '(');
		if (PendingSpace && !GlueRight && !GlueLeft) {
			SStream_Writer_Add_Char(Writer, ' ');
		}
		PendingSpace = false;
		SStream_Writer_Add_Char(Writer, C);
		Last = C;
		HasChar = true;
	}
}

function string Meta_Function_Signature(allocator* Allocator, string Name, meta_parameter* FirstParameter) {
	arena* Scratch = Scratch_Get();
	sstream_writer Writer = SStream_Writer_Begin((allocator*)Scratch);
	SStream_Writer_Add(&Writer, Name);
	SStream_Writer_Add_Char(&Writer, '(');
	for (meta_parameter* Parameter = FirstParameter; Parameter; Parameter = Parameter->Next) {
		if (Parameter != FirstParameter) {
			SStream_Writer_Add_Char(&Writer, ',');
		}
		Meta_Write_Canonical_Type(&Writer, Parameter->Type);
	}
	SStream_Writer_Add_Char(&Writer, ')');
	string Result = SStream_Writer_Join(&Writer, Allocator, String_Empty());
	Scratch_Release();
	return Result;
}

function b32 Source_Parameter_Push_Depth(source_token* Token, size_t* ParenDepth, size_t* AngleDepth, size_t* BracketDepth, size_t* BraceDepth) {
	if (Token->Type == '(') {
		(*ParenDepth)++;
	} else if (Token->Type == ')') {
		if (*ParenDepth == 0) return false;
		(*ParenDepth)--;
	} else if (Token->Type == '<') {
		(*AngleDepth)++;
	} else if (Token->Type == '>') {
		if (*AngleDepth > 0) (*AngleDepth)--;
	} else if (Token->Type == '[') {
		(*BracketDepth)++;
	} else if (Token->Type == ']') {
		if (*BracketDepth == 0) return false;
		(*BracketDepth)--;
	} else if (Token->Type == '{') {
		(*BraceDepth)++;
	} else if (Token->Type == '}') {
		if (*BraceDepth == 0) return false;
		(*BraceDepth)--;
	}
	return true;
}

function source_token* Source_Skip_Default_Argument(source_token* Token, source_token* EndParen) {
	size_t ParenDepth = 0;
	size_t AngleDepth = 0;
	size_t BracketDepth = 0;
	size_t BraceDepth = 0;
	while (Token && Token != EndParen) {
		b32 AtRoot = ParenDepth == 0 && AngleDepth == 0 && BracketDepth == 0 && BraceDepth == 0;
		if (AtRoot && Token->Type == ',') return Token;
		if (!Source_Parameter_Push_Depth(Token, &ParenDepth, &AngleDepth, &BracketDepth, &BraceDepth)) {
			return Token;
		}
		Token = Source_Next_Code_Token(Token);
	}
	return Token;
}

function size_t Source_Find_Parameter_Name(source_token** Tokens, size_t Count) {
	size_t TokenIndex = Count;
	while (TokenIndex > 0) {
		TokenIndex--;
		source_token* Token = Tokens[TokenIndex];
		if (Token->Type == ']') {
			size_t Depth = 1;
			while (TokenIndex > 0 && Depth) {
				TokenIndex--;
				if (Tokens[TokenIndex]->Type == ']') Depth++;
				else if (Tokens[TokenIndex]->Type == '[') Depth--;
			}
			if (Depth != 0) return (size_t)-1;
			continue;
		}
		if (Token->Type == '*') continue;
		if (Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER && Source_Is_Type_Qualifier(Token->Identifier)) continue;
		if (Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER) return TokenIndex;
	}
	return (size_t)-1;
}

function string Source_Join_Parameter_Type(source_parser* Parser, source_token** Tokens, size_t Count, size_t NameIndex) {
	arena* Scratch = Scratch_Get();
	sstream_writer Writer = SStream_Writer_Begin((allocator*)Scratch);
	source_token* Prev = NULL;
	for (size_t TokenIndex = 0; TokenIndex < Count; TokenIndex++) {
		if (TokenIndex == NameIndex) continue;
		source_token* Token = Tokens[TokenIndex];
		b32 CurrentIsIdentifier = Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER;
		b32 PrevIsIdentifier = Prev && Prev->Type == SOURCE_TOKEN_TYPE_IDENTIFIER;
		if (PrevIsIdentifier && CurrentIsIdentifier) {
			SStream_Writer_Add(&Writer, String_Lit(" "));
		} else if (CurrentIsIdentifier && Source_Is_Type_Qualifier(Token->Identifier) && Prev) {
			SStream_Writer_Add(&Writer, String_Lit(" "));
		}
		SStream_Writer_Add(&Writer, Token->Identifier);
		Prev = Token;
	}
	string Result = SStream_Writer_Join(&Writer, (allocator*)Parser->Arena, String_Empty());
	Scratch_Release();
	return Result;
}

function b32 Source_Parse_Function_Parameters(source_parser* Parser, source_token* OpenParen, source_token* EndParen, meta_function_type* Function) {
	source_token* Token = Source_Next_Code_Token(OpenParen);
	if (!Token || Token == EndParen) return true;

	if (Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER && String_Equals(Token->Identifier, String_Lit("void"))) {
		source_token* Next = Source_Next_Code_Token(Token);
		if (!Next || Next == EndParen) return true;
	}

	while (Token && Token != EndParen) {
		source_token* ParamTokens[256];
		size_t ParamCount = 0;
		size_t ParenDepth = 0;
		size_t AngleDepth = 0;
		size_t BracketDepth = 0;
		size_t BraceDepth = 0;

		while (Token && Token != EndParen) {
			b32 AtRoot = ParenDepth == 0 && AngleDepth == 0 && BracketDepth == 0 && BraceDepth == 0;
			if (AtRoot && Token->Type == ',') break;
			if (AtRoot && Token->Type == '=') {
				Token = Source_Skip_Default_Argument(Source_Next_Code_Token(Token), EndParen);
				break;
			}

			if (ParamCount == Array_Count(ParamTokens)) {
				Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Function parameter is too long");
				return false;
			}
			ParamTokens[ParamCount++] = Token;

			if (!Source_Parameter_Push_Depth(Token, &ParenDepth, &AngleDepth, &BracketDepth, &BraceDepth)) {
				Report_Error(Parser->Tokenizer->FilePath, Token->LineNumber, "Unexpected '%.*s' in function parameter", (int)Token->Identifier.Size, Token->Identifier.Ptr);
				return false;
			}
			Token = Source_Next_Code_Token(Token);
		}

		if (ParenDepth || AngleDepth || BracketDepth || BraceDepth) {
			Report_Error(Parser->Tokenizer->FilePath, ParamCount ? ParamTokens[0]->LineNumber : OpenParen->LineNumber, "Unbalanced delimiter in function parameter");
			return false;
		}
		if (!ParamCount) {
			Report_Error(Parser->Tokenizer->FilePath, OpenParen->LineNumber, "Expected a function parameter");
			return false;
		}

		size_t NameIndex = Source_Find_Parameter_Name(ParamTokens, ParamCount);
		if (NameIndex == (size_t)-1) {
			Report_Error(Parser->Tokenizer->FilePath, ParamTokens[0]->LineNumber, "Function parameter is missing a name");
			return false;
		}

		string Type = Source_Join_Parameter_Type(Parser, ParamTokens, ParamCount, NameIndex);
		if (String_Is_Empty(Type)) {
			Report_Error(Parser->Tokenizer->FilePath, ParamTokens[NameIndex]->LineNumber, "Function parameter '%.*s' is missing a type", (int)ParamTokens[NameIndex]->Identifier.Size, ParamTokens[NameIndex]->Identifier.Ptr);
			return false;
		}

		meta_parameter* Parameter = Arena_Push_Struct(Parser->Arena, meta_parameter);
		Parameter->Name = String_Copy((allocator*)Parser->Arena, ParamTokens[NameIndex]->Identifier);
		Parameter->Type = Type;
		SLL_Push_Back(Function->FirstParameter, Function->LastParameter, Parameter);
		Function->ParameterCount++;

		if (Token && Token != EndParen && Token->Type == ',') {
			source_token* Comma = Token;
			Token = Source_Next_Code_Token(Token);
			if (!Token || Token == EndParen) {
				Report_Error(Parser->Tokenizer->FilePath, Comma->LineNumber, "Expected a parameter after ','");
				return false;
			}
		}
	}

	return true;
}

function source_token* Source_Parse_Function(source_parser* Parser, source_token* Token, source_function_type** OutFunction) {
	source_token* FunctionToken = Token;
	source_token_iter TokenIter = Source_Begin_Token_Iter(Token->Next);

	if (Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER) &&
		String_Equals(TokenIter.Token->Identifier, String_Lit("inline"))) {
		Source_Token_Iter_Move_Next(&TokenIter);
	}

	source_token* ReturnStart = TokenIter.Token;
	size_t AngleDepth = 0;
	source_token* OpenParen = NULL;
	while (TokenIter.Token) {
		if (TokenIter.Token->Type == '<') AngleDepth++;
		else if (TokenIter.Token->Type == '>') {
			if (AngleDepth > 0) AngleDepth--;
		} else if (TokenIter.Token->Type == '(' && AngleDepth == 0) {
			OpenParen = TokenIter.Token;
			break;
		}
		Source_Token_Iter_Move_Next(&TokenIter);
	}

	if (!OpenParen) {
		Report_Error(Parser->Tokenizer->FilePath, FunctionToken->LineNumber, "Expected '(' in function declaration");
		return NULL;
	}

	source_token* NameToken = OpenParen->Prev;
	while (NameToken && NameToken != ReturnStart->Prev) {
		if (NameToken->Type == '*') {
			NameToken = NameToken->Prev;
			continue;
		}
		if (NameToken->Type == SOURCE_TOKEN_TYPE_IDENTIFIER && Source_Is_Type_Qualifier(NameToken->Identifier)) {
			NameToken = NameToken->Prev;
			continue;
		}
		break;
	}

	if (!NameToken || NameToken->Type != SOURCE_TOKEN_TYPE_IDENTIFIER || Source_Is_Type_Qualifier(NameToken->Identifier)) {
		Report_Error(Parser->Tokenizer->FilePath, OpenParen->LineNumber, "Expected function name before '('");
		return NULL;
	}

	if (NameToken == ReturnStart) {
		Report_Error(Parser->Tokenizer->FilePath, NameToken->LineNumber, "Expected a return type before '%.*s'", NameToken->Identifier.Size, NameToken->Identifier.Ptr);
		return NULL;
	}

	arena* Scratch = Scratch_Get();
	string ReturnType = Source_Join_Type_Tokens(Parser, ReturnStart, NameToken, Scratch);
	Scratch_Release();
	if (String_Is_Empty(ReturnType)) {
		Report_Error(Parser->Tokenizer->FilePath, NameToken->LineNumber, "Expected a return type before '%.*s'", NameToken->Identifier.Size, NameToken->Identifier.Ptr);
		return NULL;
	}

	source_token* EndParen = Source_Skip_Parameter_List(Parser, OpenParen);
	if (!EndParen) return NULL;

	source_token* AfterParams = Source_Next_Code_Token(EndParen);
	if (!AfterParams) {
		Report_Error(Parser->Tokenizer->FilePath, EndParen->LineNumber, "Expected ';' or '{' after function parameters");
		return NULL;
	}

	source_token* EndToken = NULL;
	if (AfterParams->Type == ';') {
		EndToken = AfterParams;
	} else if (AfterParams->Type == '{') {
		EndToken = Source_Skip_Function_Body(Parser, AfterParams);
		if (!EndToken) return NULL;
	} else {
		Report_Error(Parser->Tokenizer->FilePath, AfterParams->LineNumber, "Expected ';' or '{' after function parameters");
		return NULL;
	}

	string Name = String_Copy((allocator*)Parser->Arena, NameToken->Identifier);

	meta_function_type* Function = Arena_Push_Struct(Parser->Arena, meta_function_type);
	Function->Name = Name;
	Function->ReturnType = ReturnType;
	Function->IsExport = String_Equals(FunctionToken->Identifier, String_Lit("export_function"));
	Function->IsInline = Source_Check_Token(FunctionToken->Next, SOURCE_TOKEN_TYPE_IDENTIFIER) &&
		String_Equals(FunctionToken->Next->Identifier, String_Lit("inline"));
	if (!Source_Parse_Function_Parameters(Parser, OpenParen, EndParen, Function)) return NULL;

	Function->Signature = Meta_Function_Signature((allocator*)Parser->Arena, Function->Name, Function->FirstParameter);
	source_function_type* Existing = NULL;
	if (Hashmap_Find(&Parser->FunctionMap, &Function->Signature, &Existing)) {
		Report_Error(Parser->Tokenizer->FilePath, NameToken->LineNumber, "Duplicate function '%.*s'", Function->Signature.Size, Function->Signature.Ptr);
		return NULL;
	}

	source_function_type* SourceFunction = Arena_Push_Struct(Parser->Arena, source_function_type);
	SourceFunction->Token = FunctionToken;
	SourceFunction->Function = Function;
	Hashmap_Add(&Parser->FunctionMap, &Function->Signature, &SourceFunction);

	if (OutFunction) *OutFunction = SourceFunction;
	return EndToken;
}

function source_token* Source_Parse_Tagged_Typedef(source_parser* Parser, source_token* TypedefToken, meta_tag_list Tags) {
	source_token* Token = Source_Next_Code_Token(TypedefToken);
	source_token* Alias = NULL;
	size_t AngleDepth = 0;
	size_t ParenDepth = 0;

	while (Token && Token->Type != ';') {
		if (Token->Type == '<') AngleDepth++;
		else if (Token->Type == '>') {
			if (AngleDepth) AngleDepth--;
		} else if (Token->Type == '(') ParenDepth++;
		else if (Token->Type == ')') {
			if (ParenDepth) ParenDepth--;
		} else if (!AngleDepth && !ParenDepth && Token->Type == SOURCE_TOKEN_TYPE_IDENTIFIER) {
			Alias = Token;
		}
		Token = Source_Next_Code_Token(Token);
	}

	if (!Token) {
		Report_Error(Parser->Tokenizer->FilePath, TypedefToken->LineNumber, "Expected ';' after typedef");
		return NULL;
	}
	if (!Alias) {
		Report_Error(Parser->Tokenizer->FilePath, TypedefToken->LineNumber, "Expected a typedef name");
		return NULL;
	}

	source_struct_type* Struct = Arena_Push_Struct(Parser->Arena, source_struct_type);
	Struct->Token = TypedefToken;
	Struct->FilePath = Parser->Tokenizer->FilePath;
	Struct->Struct = Arena_Push_Struct(Parser->Arena, meta_struct_type);
	Struct->Struct->Name = String_Copy((allocator*)Parser->Arena, Alias->Identifier);
	Struct->Struct->Tags = Tags;
	Hashmap_Add(&Parser->StructMap, &Struct->Struct->Name, &Struct);
	return Token;
}

function b32 Source_Parser_Evaluate(source_parser* Parser) {
	source_tokenizer* Tokenizer = Parser->Tokenizer;
	source_token_list* Tokens = &Parser->Tokenizer->Tokens;
	source_token_iter TokenIter = Source_Begin_Token_Iter(Tokens->First);
    
	while (TokenIter.Token) {
		switch (TokenIter.Token->Type) {
			case SOURCE_TOKEN_TYPE_META: {
				Source_Token_Iter_Move_Next(&TokenIter);
				if (!Source_Check_Token(TokenIter.Token, '(')) {
					Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected '(' after 'Meta'");
					return false;
				}
                
				Source_Token_Iter_Move_Next(&TokenIter);
				if (!Source_Check_Token(TokenIter.Token, ')')) {
					Report_Error(Tokenizer->FilePath, TokenIter.PrevToken->LineNumber, "Expected ')' after '('");
					return false;
				}
				
				Source_Token_Iter_Move_Next(&TokenIter);

				meta_tag_list Tags = { 0 };
				if (Source_Check_Token(TokenIter.Token, SOURCE_TOKEN_TYPE_IDENTIFIER) &&
					String_Equals(TokenIter.Token->Identifier, String_Lit("Tags"))) {
					arena* Scratch = Scratch_Get();
					source_token* Token = Source_Parse_Tags(Parser, TokenIter.Token, &Tags, Scratch);
					Scratch_Release();
					if (!Token) return false;
					TokenIter = Source_Begin_Token_Iter(Token);
				}
				
				b32 Done = false;
				while (TokenIter.Token && !Done) {
					switch (TokenIter.Token->Type) {
						case SOURCE_TOKEN_TYPE_STRUCT: {
							arena* Scratch = Scratch_Get();
							source_struct_type* StructType = NULL;
							source_token* Token = Source_Parse_Struct(Parser, TokenIter.Token, Scratch, &StructType);
							Scratch_Release();
                            
							if (!Token) return false;
							if (StructType) {
								StructType->Struct->Tags = Tags;
							}
							TokenIter = Source_Begin_Token_Iter(Token);
							Done = true;
						} break;
                        
						case SOURCE_TOKEN_TYPE_ENUM: {
							source_enum_type* EnumType = NULL;
							source_token* Token = Source_Parse_Enum(Parser, TokenIter.Token, &EnumType);
							if (!Token) return false;
							if (EnumType) {
								EnumType->Enum->Tags = Tags;
							}
							TokenIter = Source_Begin_Token_Iter(Token);
							Done = true;
						} break;
                        
						case SOURCE_TOKEN_TYPE_TYPEDEF: {
							source_token* Next = Source_Next_Code_Token(TokenIter.Token);
							if (Next && (Next->Type == SOURCE_TOKEN_TYPE_STRUCT || Next->Type == SOURCE_TOKEN_TYPE_UNION || Next->Type == SOURCE_TOKEN_TYPE_ENUM)) {
								break;
							}

							source_token* End = Source_Parse_Tagged_Typedef(Parser, TokenIter.Token, Tags);
							if (!End) return false;
							TokenIter = Source_Begin_Token_Iter(End);
							Done = true;
						} break;

						case SOURCE_TOKEN_TYPE_SINGLE_LINE_COMMENT:
						case SOURCE_TOKEN_TYPE_MULTI_LINE_COMMENT_START:
						case SOURCE_TOKEN_TYPE_IDENTIFIER: {
							source_token* Resume = Source_Skip_Trivia(TokenIter.Token);
							if (Resume != TokenIter.Token) {
								if (!Resume) {
									Report_Error(Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected end of file after Meta()");
									return false;
								}
								if (Resume->Prev) {
									TokenIter = Source_Begin_Token_Iter(Resume->Prev);
								}
								break;
							}

							if (String_Equals(TokenIter.Token->Identifier, String_Lit("function")) ||
								String_Equals(TokenIter.Token->Identifier, String_Lit("export_function"))) {
								source_function_type* FunctionType = NULL;
								source_token* Token = Source_Parse_Function(Parser, TokenIter.Token, &FunctionType);
								if (!Token) return false;
								if (FunctionType) {
									FunctionType->Function->Tags = Tags;
								}
								TokenIter = Source_Begin_Token_Iter(Token);
								Done = true;
							} else {
								Report_Error(Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected token '%.*s'", TokenIter.Token->Identifier.Size, TokenIter.Token->Identifier.Ptr);
								return false;
							}
						} break;
                        
						default: {
							Report_Error(Tokenizer->FilePath, TokenIter.Token->LineNumber, "Unexpected token '%.*s'", TokenIter.Token->Identifier.Size, TokenIter.Token->Identifier.Ptr);
							return false;
						} break;
					}
					
					if (!Done) {
						Source_Token_Iter_Move_Next(&TokenIter);
					}
				}
			} break;
		}
		Source_Token_Iter_Move_Next(&TokenIter);
	}
	
	return true;
}

function b32 Source_Parser_Parse(source_parser* Parser, string FilePath, string Content, arena* ParserArena) {
	b32 Result = false;
    
	source_tokenizer Tokenizer = { 0 };
	Tokenizer.FilePath = FilePath;
    
	arena* Scratch = Scratch_Get();
	if (Source_Parser_Generate_Tokens(&Tokenizer, Scratch, FilePath, Content)) {
		source_token_list* Tokens = &Tokenizer.Tokens;
		if (Tokens->First) {
			Parser->Arena = ParserArena;
			Parser->Tokenizer = &Tokenizer;
			Parser->StructMap = Hashmap_Init((allocator*)ParserArena, sizeof(source_struct_type*), sizeof(string), Hash_String, Compare_String);
			Parser->UnionMap = Hashmap_Init((allocator*)ParserArena, sizeof(source_struct_type*), sizeof(string), Hash_String, Compare_String);
			Parser->EnumMap = Hashmap_Init((allocator*)ParserArena, sizeof(source_enum_type*), sizeof(string), Hash_String, Compare_String);
			Parser->FunctionMap = Hashmap_Init((allocator*)ParserArena, sizeof(source_function_type*), sizeof(string), Hash_String, Compare_String);
			
			Result = Source_Parser_Evaluate(Parser);
		}
	}
	Scratch_Release();
    
	return Result;
}