/* What the game needs from BREW, the phone's operating system, and a few shorthands. */
#ifndef BREW_H
#define BREW_H

#define NULL 0
typedef int (*Function)(...);
typedef void (*VoidFunction)(...);
typedef struct BrewHelpers BrewHelpers;
class App;

#ifdef PC
#include "../pc/bridge.h"
#endif

/* A value at a distance from an address, for the places whose type isn't known. */
#define AT(type, base, offset) (*(type *)((int)(base) + (offset)))

/* The compiler library's own helpers for arrays of objects, and its check for division by zero. */
#define Array_Construct __vecmap1c__FPvT1iPFPv_v
#define Array_Destruct __vecmap1ci__FPvT1iPFPvi_v
#define Array_New __vec_ctor__FUiT1bPFPv_vPFUi_Pv
#define Array_Delete __vec_dtor__FPvUiPFPvi_vPFPv_v
#define CheckDivisor __rt_divtest

/* Calls a method the long way, through the class's table. Used where object->Method() makes other code than the
 * original has. A table holds each method's distance from the table itself. */
#ifndef PC
#define VCALL(object, method) ((Function)(AT(int, AT(int, object, 0), method) + AT(int, object, 0)))
#define VCALL_VOID(object, method) ((void (*)(...))(AT(int, AT(int, object, 0), method) + AT(int, object, 0)))
#endif

/* The same in two steps: where a method is, by its entry in the table, and a call to it. */
#ifndef PC
#define METHOD_ADDRESS(entry, table) (entry + (int)table)
#define METHOD(address) ((Function)address)
#endif

/* Numbers with a fraction are kept as 16.16 fixed point. */
#define FIXED_MUL(a, b) ((int)(((long long)(a) >> 1) * ((long long)(b) >> 1) >> 14))

/* BREW leaves the address of its helper functions right before the game's code. */
#ifndef PC
extern "C" void game_start();
#endif
#define GET_HELPER() (*(BrewHelpers **)((int)game_start - 4))
#define GetApp() (GET_HELPER()->GetAppInstance())
#define MEMMOVE (GET_HELPER()->memmove)
#define MEMSET (GET_HELPER()->memset)
#define STRCPY (GET_HELPER()->strcpy)
#define STRCAT (GET_HELPER()->strcat)
#define STRCMP (GET_HELPER()->strcmp)
#define STRLEN (GET_HELPER()->strlen)
#define STRRCHR (GET_HELPER()->strrchr)
#define SPRINTF (GET_HELPER()->sprintf)
#define STRTOWSTR (GET_HELPER()->strtowstr)
#define MALLOC (GET_HELPER()->malloc)
#define FREE (GET_HELPER()->free)
#define REALLOC (GET_HELPER()->realloc)
#define ATOI (GET_HELPER()->atoi)
#define DBGPRINTF (GET_HELPER()->dbgprintf)
#define AEE_GETRAND (GET_HELPER()->aee_GetRand)
#define AEE_GETTIMEMS (GET_HELPER()->aee_GetTimeMS)
#define AEE_GETUPTIMEMS (GET_HELPER()->aee_GetUpTimeMS)
#define AEE_GETJULIANDATE (GET_HELPER()->aee_GetJulianDate)
#define STRSTR (GET_HELPER()->strstr)

extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void __rt_memclr(void *, unsigned int);

/* Builds an object in memory that is already there. */
#ifndef PC
#define CONSTRUCT(object, type, arguments) ((object)->type::type arguments)
#endif

/* For a method that must return a number in some classes, but not in this one. */
#define RETURN_NOTHING return 0

/* Entity::GetPosition, with its result put straight where it belongs. */
#ifndef PC
#define GET_POSITION(entity, result) (VCALL_VOID(entity, ENTITY_GET_POSITION)(result, entity))
#endif

/* The methods of each kind of object, as distances into its class table. */

#define ENTITY_DESTROY 0
#define ENTITY_UPDATE 4
#define ENTITY_RENDER 8
#define ENTITY_HANDLE_MESSAGE 12
#define ENTITY_UPDATE_FLOOR_HEIGHT 16
#define ENTITY_SET_NAME 20
#define ENTITY_GET_NAME 24
#define ENTITY_GET_POSITION 28
#define ENTITY_RESET 32
#define ENTITY_IS_HACKED 36

#define MODEL_DESTROY 0
#define MODEL_UPDATE 20
#define MODEL_LOAD_MESHES 24
#define MODEL_READ_RECORDS 28
#define MODEL_SET_ROTATION 36
#define MODEL_ROTATE 40
#define MODEL_SET_POSITION 44
#define MODEL_SET_SCALE 48

#define QUAD_DESTROY 0
#define QUAD_INITIALISE 4
#define QUAD_RENDER 8
#define QUAD_LOAD_TEXTURE 12
#define QUAD_SET_TEXTURE_COORDS 16

#define SOUND_DESTROY 0
#define SOUND_LOAD 4
#define SOUND_STOP_ALL 24
#define SOUND_PLAY 28
#define SOUND_STOP 32

#define INPUT_IS_KEY_DOWN 4
#define INPUT_CLEAR_KEY 8
#define INPUT_CLEAR_ALL_KEYS 12
#define INPUT_KEY_PRESSED 16
#define INPUT_GET_LAST_KEY 32
#define INPUT_IS_ANY_KEY_DOWN 40

#define FILE_OPEN 4
#define FILE_CLOSE 8
#define FILE_REMOVE 12
#define FILE_WRITE 16
#define FILE_READ 24
#define FILE_READ_BYTE 28
#define FILE_SEEK 32
#define FILE_GET_SIZE 48
#define FILE_GET_POSITION 52

#define RENDERER_INITIALISE 4
#define RENDERER_SHUTDOWN 8
#define RENDERER_BEGIN_FRAME 12
#define RENDERER_END_FRAME 16
#define RENDERER_DRAW_MODEL 20
#define RENDERER_DRAW_SCALED_MODEL 28
#define RENDERER_DRAW_MESH 32
#define RENDERER_GET_WIDTH 40
#define RENDERER_GET_HEIGHT 44
#define RENDERER_DRAW_NODE 56
#define RENDERER_BEGIN_2D 60
#define RENDERER_END_2D 64
#define RENDERER_SET_TEXTURE 68
#define RENDERER_SET_DEPTH_TEST 72
#define RENDERER_SET_DEPTH_WRITE 76
#define RENDERER_SET_LIGHTING 80
#define RENDERER_SET_NORMALS 84
#define RENDERER_SET_VERTICES 88
#define RENDERER_SET_MATERIAL 92
#define RENDERER_SET_BLEND_MODE 96
#define RENDERER_RESET_STATE 104
#define RENDERER_GET_MODEL_MATRIX 116
#define RENDERER_GET_VIEW_MATRIX 120

#define WEAPON_DESTROY 0
#define WEAPON_LOAD 4
#define WEAPON_UPDATE 8
#define WEAPON_START_FIRING 12
#define WEAPON_RENDER_ICON 20
#define WEAPON_USE_AMMO 24
#define WEAPON_IS_READY 28
#define WEAPON_APPLY_UPGRADE 32
#define WEAPON_RELOAD 48
#define WEAPON_PLAY_SOUND 52
#define WEAPON_LOAD_AMMO 56
#define WEAPON_GET_AMMO 60
#define WEAPON_SET_AMMO 64

#define CAMERA_DESTROY 0
#define CAMERA_SET_PERSPECTIVE 8
#define CAMERA_UPDATE_VIEW 12
#define CAMERA_LOOK_AT 16
#define CAMERA_SET_TARGET 20
#define CAMERA_SET_VIEW 24
#define CAMERA_SET_YAW 28
#define CAMERA_SET_ROLL 36
#define CAMERA_SET_ANGLES 40

#define SCREEN_DESTROY 0
#define SCREEN_RENDER 8

/* The phone's keys. */
#define KEY_0 57377
#define KEY_1 57378
#define KEY_2 57379
#define KEY_3 57380
#define KEY_4 57381
#define KEY_5 57382
#define KEY_6 57383
#define KEY_7 57384
#define KEY_8 57385
#define KEY_9 57386
#define KEY_CLEAR 57392
#define KEY_UP 57393
#define KEY_DOWN 57394
#define KEY_LEFT 57395
#define KEY_RIGHT 57396
#define KEY_SELECT 57397
#define KEY_SOFT_LEFT 57398
#define KEY_SOFT_RIGHT 57399

#define OBJECT_DESTROY 0

#endif
