//! PSYQ=3.3 CC1=2.6.3 COMM=true
// The windows of the world map are those of the field, with a single window and without the event debugger.
#define WORLD_DIALOG
#define WINDOW_BUFFER_LENGTH 8
#if !defined(RETAIL_JP) && !defined(RETAIL_JP_INT)
#define NAME_LENGTH 9
#endif

// That of the field is a variable of the executable.
#define g_FieldText g_WorldDialogText

#include "world_field.h"
#include "../../common/field/field_dialog.c"
