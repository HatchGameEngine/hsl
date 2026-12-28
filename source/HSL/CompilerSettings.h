#ifndef HSL_COMPILERSETTINGS_H
#define HSL_COMPILERSETTINGS_H

namespace hsl {

struct CompilerSettings {
	bool PrintToLog;
	bool WriteDebugInfo;
	bool WriteSourceFilename;
	bool DoOptimizations;
	bool PrintChunks;
	bool ShowWarnings;
	bool WarnUnusedVariables;
	bool WarnConstVariables;
	bool WarnShadowedVariables;
	bool WarnUnreachable;
	bool WarnDivideByZero;
	bool WarnModuloByZero;
	bool WarnEnumerationTypeChange;
};

}

#endif /* HSL_COMPILERSETTINGS_H */
