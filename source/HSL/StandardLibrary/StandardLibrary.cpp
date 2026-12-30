#include <HSL/StandardLibrary/File.h>
#include <HSL/StandardLibrary/Number.h>
#include <HSL/StandardLibrary/Serializer.h>
#include <HSL/StandardLibrary/StandardLibrary.h>
#include <HSL/Types.h>

namespace hsl {

void StandardLibrary::Link(ScriptManager* manager) {
	ObjClass* klass = nullptr;

#define INIT_CLASS(className) \
	klass = manager->NewClass(#className); \
	manager->Constants->Put(#className, OBJECT_VAL(klass))

#define DEF_FUNCTION(className, funcName) manager->DefineNative(klass, #funcName, stdlib::className##_##funcName)

#ifdef HSL_VM
#ifdef HSL_STDLIB_FILE
	// #region File
	/***
	* \class File
	* \desc Filesystem file manipulation.
	*/
	INIT_CLASS(File);
	DEF_FUNCTION(File, Exists);
	DEF_FUNCTION(File, ReadAllText);
	DEF_FUNCTION(File, WriteAllText);
	// #endregion
#endif

#ifdef HSL_STDLIB_NUMBER
	// #region Number
	/***
	* \class Number
	* \desc Number type related functions.
	*/
	INIT_CLASS(Number);
	DEF_FUNCTION(Number, ToString);
	DEF_FUNCTION(Number, AsInteger);
	DEF_FUNCTION(Number, AsDecimal);
	// #endregion
#endif

#ifdef HSL_STDLIB_SERIALIZER
	// #region Serializer
	/***
	* \class Serializer
	* \desc Functions for serializing values.<br/>\
<br/>Supported types:<ul>\
<li>integer</li>\
<li>decimal</li>\
<li>null</li>\
<li>string</li>\
<li>array</li>\
<li>map</li>\
</ul>
    */
	INIT_CLASS(Serializer);
	DEF_FUNCTION(Serializer, WriteToStream);
	DEF_FUNCTION(Serializer, ReadFromStream);
	// #endregion
#endif
#endif

#undef DEF_FUNCTION
#undef INIT_CLASS
}

}
