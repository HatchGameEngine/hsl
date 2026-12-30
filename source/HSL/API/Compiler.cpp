#ifdef HSL_LIBRARY
#include <HSL/API.h>
#include <HSL/Compiler.h>
#include <HSL/ScriptManager.h>
#include <HSL/Exceptions/CompilerErrorException.h>
#include <Utilities/StringUtils.h>

using namespace hsl;

hsl_Compiler* hsl_compiler_new(hsl_Context* context) {
	if (!context) {
		return nullptr;
	}

	Compiler* compiler = new Compiler((ScriptManager*)context);
	compiler->InREPL = false;
	compiler->CurrentSettings = Compiler::Settings;
	compiler->Type = FUNCTIONTYPE_TOPLEVEL;
	compiler->ScopeDepth = 0;
	compiler->Initialize();
	compiler->SetupLocals();

	return (hsl_Compiler*)compiler;
}

hsl_Result hsl_compiler_set_settings(hsl_Compiler* compiler, hsl_CompilerSettings* settings) {
	if (!compiler) {
		return HSL_INVALID_ARGUMENT;
	}

	CompilerSettings currentSettings = Compiler::Settings;
	if (settings) {
		currentSettings.ShowWarnings = settings->show_warnings;
		currentSettings.WriteDebugInfo = settings->write_debug_info;
		currentSettings.WriteSourceFilename = settings->write_source_filename;
		currentSettings.DoOptimizations = settings->do_optimizations;
	}

	Compiler* compilerPtr = (Compiler*)compiler;
	compilerPtr->CurrentSettings = currentSettings;

	return HSL_OK;
}

size_t hsl_compiler_class_count(hsl_Compiler* compiler) {
	if (!compiler) {
		return 0;
	}

	Compiler* compilerPtr = (Compiler*)compiler;

	return compilerPtr->ClassNameList.size();
}

const char* hsl_compiler_get_class_name(hsl_Compiler* compiler, size_t index) {
	if (!compiler) {
		return nullptr;
	}

	Compiler* compilerPtr = (Compiler*)compiler;

	if (index >= compilerPtr->ClassNameList.size()) {
		return nullptr;
	}

	return compilerPtr->ClassNameList[index].c_str();
}

hsl_Result hsl_compiler_free(hsl_Compiler* compiler) {
	if (!compiler) {
		return HSL_INVALID_ARGUMENT;
	}

	Compiler* compilerPtr = (Compiler*)compiler;
	delete compilerPtr;

	return HSL_OK;
}

hsl_Result hsl_compile(hsl_Compiler* compiler, const char* code, char** out_bytecode, size_t *out_size, const char* input_filename) {
	Compiler* compilerPtr = (Compiler*)compiler;
	if (!compilerPtr || !code || !out_bytecode || !out_size) {
		return HSL_INVALID_ARGUMENT;
	}

	Compiler::PrepareCompiling();

	if (compilerPtr->Manager->LastCompileError) {
		MEMORY_FREE(compilerPtr->Manager->LastCompileError);
		compilerPtr->Manager->LastCompileError = nullptr;
	}

	bool didCompile = false;
	try {
		compilerPtr->Compile(input_filename, code, (Uint8**)out_bytecode, out_size);

		didCompile = true;
	} catch (const CompilerErrorException& error) {
		compilerPtr->ShowWarnings();

		compilerPtr->Manager->LastCompileError = StringUtils::Duplicate(error.what());
	}

	Compiler::FinishCompiling();

	if (!didCompile) {
		return HSL_COMPILE_ERROR;
	}

	return HSL_OK;
}
#endif
