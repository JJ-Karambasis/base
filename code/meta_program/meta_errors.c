global sstream_writer G_ErrorStream;
function void Report_Error(string FilePath, size_t Line, const char* Format, ...) {
	arena* Scratch = Scratch_Get();

	va_list List;
	va_start(List, Format);
	string String = String_FormatV((allocator*)Scratch, Format, List);
	va_end(List);

	// Line 0 means the diagnostic is about the file, not a source line.
	// Cast lengths before the call so %.* and %u read the value that was passed.
	if (Line != 0) {
		SStream_Writer_Add_Format(&G_ErrorStream, "%.*s(%u): error: %.*s",
			(unsigned)FilePath.Size, FilePath.Ptr, (unsigned)Line, (unsigned)String.Size, String.Ptr);
	} else if (!String_Is_Empty(FilePath)) {
		SStream_Writer_Add_Format(&G_ErrorStream, "%.*s: error: %.*s",
			(unsigned)FilePath.Size, FilePath.Ptr, (unsigned)String.Size, String.Ptr);
	} else {
		SStream_Writer_Add_Format(&G_ErrorStream, "error: %.*s", (unsigned)String.Size, String.Ptr);
	}

	Scratch_Release();
}

function void Output_Errors() {
	arena* Scratch = Scratch_Get();
	string ErrorText = SStream_Writer_Join(&G_ErrorStream, (allocator*)Scratch, String_Lit("\n"));
	Debug_Log("%.*s", ErrorText.Size, ErrorText.Ptr);
	Scratch_Release();
}

function inline b32 Has_Errors() {
	return !SStream_Writer_Is_Empty(&G_ErrorStream);
}