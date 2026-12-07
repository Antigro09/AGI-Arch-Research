// Lean compiler output
// Module: F2OnlineMain
// Imports: public import Init public meta import Init public import F2OnlineSketch
#include <lean/lean.h>
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-label"
#elif defined(__GNUC__) && !defined(__CLANG__)
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-label"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#ifdef __cplusplus
extern "C" {
#endif
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_String_Slice_toNat_x3f(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* l_IO_FS_Stream_putStrLn(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_f2Decode(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Bool_toNat(uint8_t);
lean_object* l_Nat_reprFast(lean_object*);
uint8_t l_Nat_testBit(lean_object*, lean_object*);
lean_object* lean_nat_pow(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_get_stdin();
lean_object* lp_agiBlueprint_F2OnlineSketch_step(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
uint32_t lean_io_process_get_pid();
lean_object* lean_io_mono_nanos_now();
lean_object* lean_uint32_to_nat(uint32_t);
lean_object* l_System_FilePath_addExtension(lean_object*, lean_object*);
lean_object* lean_io_remove_file(lean_object*);
lean_object* lean_io_prim_handle_mk(lean_object*, uint8_t);
lean_object* lp_agiBlueprint_F2OnlineSketch_serialize(lean_object*, lean_object*);
lean_object* lean_array_mk(lean_object*);
lean_object* lean_byte_array_mk(lean_object*);
lean_object* lean_io_prim_handle_write(lean_object*, lean_object*);
lean_object* lean_io_prim_handle_flush(lean_object*);
lean_object* lean_io_rename(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F2OnlineSketch_byteWidth(lean_object*);
extern lean_object* l_ByteArray_empty;
lean_object* lean_byte_array_size(lean_object*);
size_t lean_usize_of_nat(lean_object*);
lean_object* lean_io_prim_handle_read(lean_object*, size_t);
uint8_t l_ByteArray_isEmpty(lean_object*);
lean_object* lean_byte_array_copy_slice(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
lean_object* lean_byte_array_data(lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* lp_agiBlueprint_F2OnlineSketch_parse(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
lean_object* lean_get_stdout();
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "expected decimal "};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "coordinate"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__0_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 40, .m_capacity = 40, .m_length = 39, .m_data = "coordinate outside the public dimension"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__1_value;
static const lean_ctor_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__1_value)}};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__2 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__2_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "N"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__0_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "B"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__1_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 40, .m_capacity = 40, .m_length = 39, .m_data = "require N in [1,4096] and B in [0,4096]"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__2 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__2_value;
static const lean_ctor_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__2_value)}};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__3 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__3_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 48, .m_capacity = 48, .m_length = 47, .m_data = "unexpected checkpoint length or nonzero padding"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load___closed__0_value;
static const lean_ctor_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load___closed__0_value)}};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store___closed__0_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = ".tmp"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "-"};
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__0_value;
static const lean_string_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 32, .m_capacity = 32, .m_length = 31, .m_data = "event stream ended before COUNT"};
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__1_value;
static const lean_ctor_object lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__1_value)}};
static const lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__2 = (const lean_object*)&lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__2_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 31, .m_capacity = 31, .m_length = 30, .m_data = "event stream longer than COUNT"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest___closed__0_value;
static const lean_ctor_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest___closed__0_value)}};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_emit(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_emit___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___lam__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 38, .m_capacity = 38, .m_length = 37, .m_data = "expected ERASE or SURVIVORS <decimal>"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__0_value;
static const lean_ctor_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__0_value)}};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__1_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__2 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__2_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "ERASE"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__3 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__3_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "SURVIVORS"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__4 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__4_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = "survivors field"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__5 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__5_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 51, .m_capacity = 51, .m_length = 50, .m_data = "survivors field exceeds N bits or exposes the goal"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__6 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__6_value;
static const lean_ctor_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__6_value)}};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__7 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__7_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = "missing reply to READ"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__8 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__8_value;
static const lean_ctor_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__8_value)}};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__9 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__9_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "COMMIT "};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__0_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 33, .m_capacity = 33, .m_length = 32, .m_data = "plan exceeded public read budget"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__1_value;
static const lean_ctor_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__1_value)}};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__2 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__2_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "READ"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__3 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__3_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 39, .m_capacity = 39, .m_length = 38, .m_data = "channel exceeded public erasure budget"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__4 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__4_value;
static const lean_ctor_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__4_value)}};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__5 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__5_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "expected GOAL <decimal>"};
static const lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0___closed__0 = (const lean_object*)&lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0___closed__0_value;
static const lean_ctor_object lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0___closed__0_value)}};
static const lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0___closed__1 = (const lean_object*)&lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "GOAL"};
static const lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "Q"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__0 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__0_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "E"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__1 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__1_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "price"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__2 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__2_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "penalty"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__3 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__3_value;
static const lean_string_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = "require Q in [0,4096]"};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__4 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__4_value;
static const lean_ctor_object lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__4_value)}};
static const lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__5 = (const lean_object*)&lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__5_value;
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_main___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 129, .m_capacity = 129, .m_length = 128, .m_data = "expected ingest N B COUNT INPUT|- OUTPUT, query N B Q E PRICE PENALTY GOAL CHECKPOINT, or batch N B Q E PRICE PENALTY CHECKPOINT"};
static const lean_object* lp_agiBlueprint_main___closed__0 = (const lean_object*)&lp_agiBlueprint_main___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_main___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint_main___closed__0_value)}};
static const lean_object* lp_agiBlueprint_main___closed__1 = (const lean_object*)&lp_agiBlueprint_main___closed__1_value;
static const lean_string_object lp_agiBlueprint_main___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "ingest"};
static const lean_object* lp_agiBlueprint_main___closed__2 = (const lean_object*)&lp_agiBlueprint_main___closed__2_value;
static const lean_string_object lp_agiBlueprint_main___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "query"};
static const lean_object* lp_agiBlueprint_main___closed__3 = (const lean_object*)&lp_agiBlueprint_main___closed__3_value;
static const lean_string_object lp_agiBlueprint_main___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "batch"};
static const lean_object* lp_agiBlueprint_main___closed__4 = (const lean_object*)&lp_agiBlueprint_main___closed__4_value;
static const lean_string_object lp_agiBlueprint_main___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "COUNT"};
static const lean_object* lp_agiBlueprint_main___closed__5 = (const lean_object*)&lp_agiBlueprint_main___closed__5_value;
LEAN_EXPORT lean_object* _lean_main(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(lean_object* v_label_2_, lean_object* v_raw_3_){
_start:
{
lean_object* v___x_5_; lean_object* v___x_6_; lean_object* v___x_7_; lean_object* v___x_8_; 
v___x_5_ = lean_unsigned_to_nat(0u);
v___x_6_ = lean_string_utf8_byte_size(v_raw_3_);
v___x_7_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_7_, 0, v_raw_3_);
lean_ctor_set(v___x_7_, 1, v___x_5_);
lean_ctor_set(v___x_7_, 2, v___x_6_);
v___x_8_ = l_String_Slice_toNat_x3f(v___x_7_);
lean_dec_ref_known(v___x_7_, 3);
if (lean_obj_tag(v___x_8_) == 1)
{
lean_object* v_val_9_; lean_object* v___x_11_; uint8_t v_isShared_12_; uint8_t v_isSharedCheck_16_; 
v_val_9_ = lean_ctor_get(v___x_8_, 0);
v_isSharedCheck_16_ = !lean_is_exclusive(v___x_8_);
if (v_isSharedCheck_16_ == 0)
{
v___x_11_ = v___x_8_;
v_isShared_12_ = v_isSharedCheck_16_;
goto v_resetjp_10_;
}
else
{
lean_inc(v_val_9_);
lean_dec(v___x_8_);
v___x_11_ = lean_box(0);
v_isShared_12_ = v_isSharedCheck_16_;
goto v_resetjp_10_;
}
v_resetjp_10_:
{
lean_object* v___x_14_; 
if (v_isShared_12_ == 0)
{
lean_ctor_set_tag(v___x_11_, 0);
v___x_14_ = v___x_11_;
goto v_reusejp_13_;
}
else
{
lean_object* v_reuseFailAlloc_15_; 
v_reuseFailAlloc_15_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_15_, 0, v_val_9_);
v___x_14_ = v_reuseFailAlloc_15_;
goto v_reusejp_13_;
}
v_reusejp_13_:
{
return v___x_14_;
}
}
}
else
{
lean_object* v___x_17_; lean_object* v___x_18_; lean_object* v___x_19_; lean_object* v___x_20_; 
lean_dec(v___x_8_);
v___x_17_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField___closed__0));
v___x_18_ = lean_string_append(v___x_17_, v_label_2_);
v___x_19_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_19_, 0, v___x_18_);
v___x_20_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_20_, 0, v___x_19_);
return v___x_20_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField___boxed(lean_object* v_label_21_, lean_object* v_raw_22_, lean_object* v_a_23_){
_start:
{
lean_object* v_res_24_; 
v_res_24_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(v_label_21_, v_raw_22_);
lean_dec_ref(v_label_21_);
return v_res_24_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate(lean_object* v_n_29_, lean_object* v_raw_30_){
_start:
{
lean_object* v___x_32_; lean_object* v___x_33_; 
v___x_32_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__0));
v___x_33_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(v___x_32_, v_raw_30_);
if (lean_obj_tag(v___x_33_) == 0)
{
lean_object* v_a_34_; lean_object* v___x_36_; uint8_t v_isShared_37_; uint8_t v_isSharedCheck_46_; 
v_a_34_ = lean_ctor_get(v___x_33_, 0);
v_isSharedCheck_46_ = !lean_is_exclusive(v___x_33_);
if (v_isSharedCheck_46_ == 0)
{
v___x_36_ = v___x_33_;
v_isShared_37_ = v_isSharedCheck_46_;
goto v_resetjp_35_;
}
else
{
lean_inc(v_a_34_);
lean_dec(v___x_33_);
v___x_36_ = lean_box(0);
v_isShared_37_ = v_isSharedCheck_46_;
goto v_resetjp_35_;
}
v_resetjp_35_:
{
uint8_t v___x_38_; 
v___x_38_ = lean_nat_dec_lt(v_a_34_, v_n_29_);
if (v___x_38_ == 0)
{
lean_object* v___x_39_; lean_object* v___x_41_; 
lean_dec(v_a_34_);
v___x_39_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___closed__2));
if (v_isShared_37_ == 0)
{
lean_ctor_set_tag(v___x_36_, 1);
lean_ctor_set(v___x_36_, 0, v___x_39_);
v___x_41_ = v___x_36_;
goto v_reusejp_40_;
}
else
{
lean_object* v_reuseFailAlloc_42_; 
v_reuseFailAlloc_42_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_42_, 0, v___x_39_);
v___x_41_ = v_reuseFailAlloc_42_;
goto v_reusejp_40_;
}
v_reusejp_40_:
{
return v___x_41_;
}
}
else
{
lean_object* v___x_44_; 
if (v_isShared_37_ == 0)
{
v___x_44_ = v___x_36_;
goto v_reusejp_43_;
}
else
{
lean_object* v_reuseFailAlloc_45_; 
v_reuseFailAlloc_45_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_45_, 0, v_a_34_);
v___x_44_ = v_reuseFailAlloc_45_;
goto v_reusejp_43_;
}
v_reusejp_43_:
{
return v___x_44_;
}
}
}
}
else
{
lean_object* v_a_47_; lean_object* v___x_49_; uint8_t v_isShared_50_; uint8_t v_isSharedCheck_54_; 
v_a_47_ = lean_ctor_get(v___x_33_, 0);
v_isSharedCheck_54_ = !lean_is_exclusive(v___x_33_);
if (v_isSharedCheck_54_ == 0)
{
v___x_49_ = v___x_33_;
v_isShared_50_ = v_isSharedCheck_54_;
goto v_resetjp_48_;
}
else
{
lean_inc(v_a_47_);
lean_dec(v___x_33_);
v___x_49_ = lean_box(0);
v_isShared_50_ = v_isSharedCheck_54_;
goto v_resetjp_48_;
}
v_resetjp_48_:
{
lean_object* v___x_52_; 
if (v_isShared_50_ == 0)
{
v___x_52_ = v___x_49_;
goto v_reusejp_51_;
}
else
{
lean_object* v_reuseFailAlloc_53_; 
v_reuseFailAlloc_53_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_53_, 0, v_a_47_);
v___x_52_ = v_reuseFailAlloc_53_;
goto v_reusejp_51_;
}
v_reusejp_51_:
{
return v___x_52_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate___boxed(lean_object* v_n_55_, lean_object* v_raw_56_, lean_object* v_a_57_){
_start:
{
lean_object* v_res_58_; 
v_res_58_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate(v_n_55_, v_raw_56_);
lean_dec(v_n_55_);
return v_res_58_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions(lean_object* v_width_64_, lean_object* v_budget_65_){
_start:
{
lean_object* v___x_67_; lean_object* v___x_68_; 
v___x_67_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__0));
v___x_68_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(v___x_67_, v_width_64_);
if (lean_obj_tag(v___x_68_) == 0)
{
lean_object* v_a_69_; lean_object* v___x_71_; uint8_t v_isShared_72_; uint8_t v_isSharedCheck_105_; 
v_a_69_ = lean_ctor_get(v___x_68_, 0);
v_isSharedCheck_105_ = !lean_is_exclusive(v___x_68_);
if (v_isSharedCheck_105_ == 0)
{
v___x_71_ = v___x_68_;
v_isShared_72_ = v_isSharedCheck_105_;
goto v_resetjp_70_;
}
else
{
lean_inc(v_a_69_);
lean_dec(v___x_68_);
v___x_71_ = lean_box(0);
v_isShared_72_ = v_isSharedCheck_105_;
goto v_resetjp_70_;
}
v_resetjp_70_:
{
lean_object* v___x_73_; lean_object* v___x_74_; 
v___x_73_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__1));
v___x_74_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(v___x_73_, v_budget_65_);
if (lean_obj_tag(v___x_74_) == 0)
{
lean_object* v_a_75_; lean_object* v___x_77_; uint8_t v_isShared_78_; uint8_t v_isSharedCheck_96_; 
v_a_75_ = lean_ctor_get(v___x_74_, 0);
v_isSharedCheck_96_ = !lean_is_exclusive(v___x_74_);
if (v_isSharedCheck_96_ == 0)
{
v___x_77_ = v___x_74_;
v_isShared_78_ = v_isSharedCheck_96_;
goto v_resetjp_76_;
}
else
{
lean_inc(v_a_75_);
lean_dec(v___x_74_);
v___x_77_ = lean_box(0);
v_isShared_78_ = v_isSharedCheck_96_;
goto v_resetjp_76_;
}
v_resetjp_76_:
{
uint8_t v___y_85_; lean_object* v___x_92_; uint8_t v___x_93_; 
v___x_92_ = lean_unsigned_to_nat(0u);
v___x_93_ = lean_nat_dec_lt(v___x_92_, v_a_69_);
if (v___x_93_ == 0)
{
v___y_85_ = v___x_93_;
goto v___jp_84_;
}
else
{
lean_object* v___x_94_; uint8_t v___x_95_; 
v___x_94_ = lean_unsigned_to_nat(4096u);
v___x_95_ = lean_nat_dec_le(v_a_69_, v___x_94_);
v___y_85_ = v___x_95_;
goto v___jp_84_;
}
v___jp_79_:
{
lean_object* v___x_80_; lean_object* v___x_82_; 
v___x_80_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___closed__3));
if (v_isShared_78_ == 0)
{
lean_ctor_set_tag(v___x_77_, 1);
lean_ctor_set(v___x_77_, 0, v___x_80_);
v___x_82_ = v___x_77_;
goto v_reusejp_81_;
}
else
{
lean_object* v_reuseFailAlloc_83_; 
v_reuseFailAlloc_83_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_83_, 0, v___x_80_);
v___x_82_ = v_reuseFailAlloc_83_;
goto v_reusejp_81_;
}
v_reusejp_81_:
{
return v___x_82_;
}
}
v___jp_84_:
{
if (v___y_85_ == 0)
{
lean_dec(v_a_75_);
lean_del_object(v___x_71_);
lean_dec(v_a_69_);
goto v___jp_79_;
}
else
{
lean_object* v___x_86_; uint8_t v___x_87_; 
v___x_86_ = lean_unsigned_to_nat(4096u);
v___x_87_ = lean_nat_dec_le(v_a_75_, v___x_86_);
if (v___x_87_ == 0)
{
lean_dec(v_a_75_);
lean_del_object(v___x_71_);
lean_dec(v_a_69_);
goto v___jp_79_;
}
else
{
lean_object* v___x_88_; lean_object* v___x_90_; 
lean_del_object(v___x_77_);
v___x_88_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_88_, 0, v_a_69_);
lean_ctor_set(v___x_88_, 1, v_a_75_);
if (v_isShared_72_ == 0)
{
lean_ctor_set(v___x_71_, 0, v___x_88_);
v___x_90_ = v___x_71_;
goto v_reusejp_89_;
}
else
{
lean_object* v_reuseFailAlloc_91_; 
v_reuseFailAlloc_91_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_91_, 0, v___x_88_);
v___x_90_ = v_reuseFailAlloc_91_;
goto v_reusejp_89_;
}
v_reusejp_89_:
{
return v___x_90_;
}
}
}
}
}
}
else
{
lean_object* v_a_97_; lean_object* v___x_99_; uint8_t v_isShared_100_; uint8_t v_isSharedCheck_104_; 
lean_del_object(v___x_71_);
lean_dec(v_a_69_);
v_a_97_ = lean_ctor_get(v___x_74_, 0);
v_isSharedCheck_104_ = !lean_is_exclusive(v___x_74_);
if (v_isSharedCheck_104_ == 0)
{
v___x_99_ = v___x_74_;
v_isShared_100_ = v_isSharedCheck_104_;
goto v_resetjp_98_;
}
else
{
lean_inc(v_a_97_);
lean_dec(v___x_74_);
v___x_99_ = lean_box(0);
v_isShared_100_ = v_isSharedCheck_104_;
goto v_resetjp_98_;
}
v_resetjp_98_:
{
lean_object* v___x_102_; 
if (v_isShared_100_ == 0)
{
v___x_102_ = v___x_99_;
goto v_reusejp_101_;
}
else
{
lean_object* v_reuseFailAlloc_103_; 
v_reuseFailAlloc_103_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_103_, 0, v_a_97_);
v___x_102_ = v_reuseFailAlloc_103_;
goto v_reusejp_101_;
}
v_reusejp_101_:
{
return v___x_102_;
}
}
}
}
}
else
{
lean_object* v_a_106_; lean_object* v___x_108_; uint8_t v_isShared_109_; uint8_t v_isSharedCheck_113_; 
lean_dec_ref(v_budget_65_);
v_a_106_ = lean_ctor_get(v___x_68_, 0);
v_isSharedCheck_113_ = !lean_is_exclusive(v___x_68_);
if (v_isSharedCheck_113_ == 0)
{
v___x_108_ = v___x_68_;
v_isShared_109_ = v_isSharedCheck_113_;
goto v_resetjp_107_;
}
else
{
lean_inc(v_a_106_);
lean_dec(v___x_68_);
v___x_108_ = lean_box(0);
v_isShared_109_ = v_isSharedCheck_113_;
goto v_resetjp_107_;
}
v_resetjp_107_:
{
lean_object* v___x_111_; 
if (v_isShared_109_ == 0)
{
v___x_111_ = v___x_108_;
goto v_reusejp_110_;
}
else
{
lean_object* v_reuseFailAlloc_112_; 
v_reuseFailAlloc_112_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_112_, 0, v_a_106_);
v___x_111_ = v_reuseFailAlloc_112_;
goto v_reusejp_110_;
}
v_reusejp_110_:
{
return v___x_111_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions___boxed(lean_object* v_width_114_, lean_object* v_budget_115_, lean_object* v_a_116_){
_start:
{
lean_object* v_res_117_; 
v_res_117_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions(v_width_114_, v_budget_115_);
return v_res_117_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0___redArg(lean_object* v___x_118_, lean_object* v_a_119_, lean_object* v_a_120_){
_start:
{
lean_object* v___x_122_; uint8_t v___x_123_; 
v___x_122_ = lean_byte_array_size(v_a_120_);
v___x_123_ = lean_nat_dec_le(v___x_122_, v___x_118_);
if (v___x_123_ == 0)
{
lean_object* v___x_124_; 
v___x_124_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_124_, 0, v_a_120_);
return v___x_124_;
}
else
{
lean_object* v___x_125_; lean_object* v___x_126_; lean_object* v___x_127_; size_t v___x_128_; lean_object* v___x_129_; 
v___x_125_ = lean_unsigned_to_nat(1u);
v___x_126_ = lean_nat_add(v___x_118_, v___x_125_);
v___x_127_ = lean_nat_sub(v___x_126_, v___x_122_);
lean_dec(v___x_126_);
v___x_128_ = lean_usize_of_nat(v___x_127_);
lean_dec(v___x_127_);
v___x_129_ = lean_io_prim_handle_read(v_a_119_, v___x_128_);
if (lean_obj_tag(v___x_129_) == 0)
{
lean_object* v_a_130_; lean_object* v___x_132_; uint8_t v_isShared_133_; uint8_t v_isSharedCheck_142_; 
v_a_130_ = lean_ctor_get(v___x_129_, 0);
v_isSharedCheck_142_ = !lean_is_exclusive(v___x_129_);
if (v_isSharedCheck_142_ == 0)
{
v___x_132_ = v___x_129_;
v_isShared_133_ = v_isSharedCheck_142_;
goto v_resetjp_131_;
}
else
{
lean_inc(v_a_130_);
lean_dec(v___x_129_);
v___x_132_ = lean_box(0);
v_isShared_133_ = v_isSharedCheck_142_;
goto v_resetjp_131_;
}
v_resetjp_131_:
{
uint8_t v___x_134_; 
v___x_134_ = l_ByteArray_isEmpty(v_a_130_);
if (v___x_134_ == 0)
{
lean_object* v___x_135_; lean_object* v___x_136_; lean_object* v___x_137_; 
lean_del_object(v___x_132_);
v___x_135_ = lean_unsigned_to_nat(0u);
v___x_136_ = lean_byte_array_size(v_a_130_);
v___x_137_ = lean_byte_array_copy_slice(v_a_130_, v___x_135_, v_a_120_, v___x_122_, v___x_136_, v___x_134_);
lean_dec(v_a_130_);
v_a_120_ = v___x_137_;
goto _start;
}
else
{
lean_object* v___x_140_; 
lean_dec(v_a_130_);
if (v_isShared_133_ == 0)
{
lean_ctor_set(v___x_132_, 0, v_a_120_);
v___x_140_ = v___x_132_;
goto v_reusejp_139_;
}
else
{
lean_object* v_reuseFailAlloc_141_; 
v_reuseFailAlloc_141_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_141_, 0, v_a_120_);
v___x_140_ = v_reuseFailAlloc_141_;
goto v_reusejp_139_;
}
v_reusejp_139_:
{
return v___x_140_;
}
}
}
}
else
{
lean_dec_ref(v_a_120_);
return v___x_129_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0___redArg___boxed(lean_object* v___x_143_, lean_object* v_a_144_, lean_object* v_a_145_, lean_object* v___y_146_){
_start:
{
lean_object* v_res_147_; 
v_res_147_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0___redArg(v___x_143_, v_a_144_, v_a_145_);
lean_dec(v_a_144_);
lean_dec(v___x_143_);
return v_res_147_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load(lean_object* v_bits_151_, lean_object* v_path_152_){
_start:
{
uint8_t v___x_154_; lean_object* v___x_155_; 
v___x_154_ = 0;
v___x_155_ = lean_io_prim_handle_mk(v_path_152_, v___x_154_);
if (lean_obj_tag(v___x_155_) == 0)
{
lean_object* v_a_156_; lean_object* v___x_157_; lean_object* v___x_158_; lean_object* v___x_159_; 
v_a_156_ = lean_ctor_get(v___x_155_, 0);
lean_inc(v_a_156_);
lean_dec_ref_known(v___x_155_, 1);
v___x_157_ = lp_agiBlueprint_F2OnlineSketch_byteWidth(v_bits_151_);
v___x_158_ = l_ByteArray_empty;
v___x_159_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0___redArg(v___x_157_, v_a_156_, v___x_158_);
lean_dec(v_a_156_);
lean_dec(v___x_157_);
if (lean_obj_tag(v___x_159_) == 0)
{
lean_object* v_a_160_; lean_object* v___x_162_; uint8_t v_isShared_163_; uint8_t v_isSharedCheck_175_; 
v_a_160_ = lean_ctor_get(v___x_159_, 0);
v_isSharedCheck_175_ = !lean_is_exclusive(v___x_159_);
if (v_isSharedCheck_175_ == 0)
{
v___x_162_ = v___x_159_;
v_isShared_163_ = v_isSharedCheck_175_;
goto v_resetjp_161_;
}
else
{
lean_inc(v_a_160_);
lean_dec(v___x_159_);
v___x_162_ = lean_box(0);
v_isShared_163_ = v_isSharedCheck_175_;
goto v_resetjp_161_;
}
v_resetjp_161_:
{
lean_object* v___x_164_; lean_object* v___x_165_; lean_object* v___x_166_; 
v___x_164_ = lean_byte_array_data(v_a_160_);
v___x_165_ = lean_array_to_list(v___x_164_);
v___x_166_ = lp_agiBlueprint_F2OnlineSketch_parse(v_bits_151_, v___x_165_);
if (lean_obj_tag(v___x_166_) == 1)
{
lean_object* v_val_167_; lean_object* v___x_169_; 
v_val_167_ = lean_ctor_get(v___x_166_, 0);
lean_inc(v_val_167_);
lean_dec_ref_known(v___x_166_, 1);
if (v_isShared_163_ == 0)
{
lean_ctor_set(v___x_162_, 0, v_val_167_);
v___x_169_ = v___x_162_;
goto v_reusejp_168_;
}
else
{
lean_object* v_reuseFailAlloc_170_; 
v_reuseFailAlloc_170_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_170_, 0, v_val_167_);
v___x_169_ = v_reuseFailAlloc_170_;
goto v_reusejp_168_;
}
v_reusejp_168_:
{
return v___x_169_;
}
}
else
{
lean_object* v___x_171_; lean_object* v___x_173_; 
lean_dec(v___x_166_);
v___x_171_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load___closed__1));
if (v_isShared_163_ == 0)
{
lean_ctor_set_tag(v___x_162_, 1);
lean_ctor_set(v___x_162_, 0, v___x_171_);
v___x_173_ = v___x_162_;
goto v_reusejp_172_;
}
else
{
lean_object* v_reuseFailAlloc_174_; 
v_reuseFailAlloc_174_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_174_, 0, v___x_171_);
v___x_173_ = v_reuseFailAlloc_174_;
goto v_reusejp_172_;
}
v_reusejp_172_:
{
return v___x_173_;
}
}
}
}
else
{
lean_object* v_a_176_; lean_object* v___x_178_; uint8_t v_isShared_179_; uint8_t v_isSharedCheck_183_; 
v_a_176_ = lean_ctor_get(v___x_159_, 0);
v_isSharedCheck_183_ = !lean_is_exclusive(v___x_159_);
if (v_isSharedCheck_183_ == 0)
{
v___x_178_ = v___x_159_;
v_isShared_179_ = v_isSharedCheck_183_;
goto v_resetjp_177_;
}
else
{
lean_inc(v_a_176_);
lean_dec(v___x_159_);
v___x_178_ = lean_box(0);
v_isShared_179_ = v_isSharedCheck_183_;
goto v_resetjp_177_;
}
v_resetjp_177_:
{
lean_object* v___x_181_; 
if (v_isShared_179_ == 0)
{
v___x_181_ = v___x_178_;
goto v_reusejp_180_;
}
else
{
lean_object* v_reuseFailAlloc_182_; 
v_reuseFailAlloc_182_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_182_, 0, v_a_176_);
v___x_181_ = v_reuseFailAlloc_182_;
goto v_reusejp_180_;
}
v_reusejp_180_:
{
return v___x_181_;
}
}
}
}
else
{
lean_object* v_a_184_; lean_object* v___x_186_; uint8_t v_isShared_187_; uint8_t v_isSharedCheck_191_; 
v_a_184_ = lean_ctor_get(v___x_155_, 0);
v_isSharedCheck_191_ = !lean_is_exclusive(v___x_155_);
if (v_isSharedCheck_191_ == 0)
{
v___x_186_ = v___x_155_;
v_isShared_187_ = v_isSharedCheck_191_;
goto v_resetjp_185_;
}
else
{
lean_inc(v_a_184_);
lean_dec(v___x_155_);
v___x_186_ = lean_box(0);
v_isShared_187_ = v_isSharedCheck_191_;
goto v_resetjp_185_;
}
v_resetjp_185_:
{
lean_object* v___x_189_; 
if (v_isShared_187_ == 0)
{
v___x_189_ = v___x_186_;
goto v_reusejp_188_;
}
else
{
lean_object* v_reuseFailAlloc_190_; 
v_reuseFailAlloc_190_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_190_, 0, v_a_184_);
v___x_189_ = v_reuseFailAlloc_190_;
goto v_reusejp_188_;
}
v_reusejp_188_:
{
return v___x_189_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load___boxed(lean_object* v_bits_192_, lean_object* v_path_193_, lean_object* v_a_194_){
_start:
{
lean_object* v_res_195_; 
v_res_195_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load(v_bits_192_, v_path_193_);
lean_dec_ref(v_path_193_);
lean_dec(v_bits_192_);
return v_res_195_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0(lean_object* v___x_196_, lean_object* v_a_197_, lean_object* v_inst_198_, lean_object* v_a_199_){
_start:
{
lean_object* v___x_201_; 
v___x_201_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0___redArg(v___x_196_, v_a_197_, v_a_199_);
return v___x_201_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0___boxed(lean_object* v___x_202_, lean_object* v_a_203_, lean_object* v_inst_204_, lean_object* v_a_205_, lean_object* v___y_206_){
_start:
{
lean_object* v_res_207_; 
v_res_207_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_load_spec__0(v___x_202_, v_a_203_, v_inst_204_, v_a_205_);
lean_dec(v_a_203_);
lean_dec(v___x_202_);
return v_res_207_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store(lean_object* v_bits_210_, lean_object* v_state_211_, lean_object* v_path_212_){
_start:
{
uint32_t v___x_214_; lean_object* v___x_215_; lean_object* v___x_216_; lean_object* v___x_217_; lean_object* v___x_218_; lean_object* v___x_219_; lean_object* v___x_220_; lean_object* v___x_221_; lean_object* v___x_222_; lean_object* v___x_223_; lean_object* v___x_224_; lean_object* v___y_226_; uint8_t v___x_237_; lean_object* v___x_238_; 
v___x_214_ = lean_io_process_get_pid();
v___x_215_ = lean_io_mono_nanos_now();
v___x_216_ = lean_uint32_to_nat(v___x_214_);
v___x_217_ = l_Nat_reprFast(v___x_216_);
v___x_218_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store___closed__0));
v___x_219_ = lean_string_append(v___x_217_, v___x_218_);
v___x_220_ = l_Nat_reprFast(v___x_215_);
v___x_221_ = lean_string_append(v___x_219_, v___x_220_);
lean_dec_ref(v___x_220_);
v___x_222_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store___closed__1));
v___x_223_ = lean_string_append(v___x_221_, v___x_222_);
lean_inc_ref(v_path_212_);
v___x_224_ = l_System_FilePath_addExtension(v_path_212_, v___x_223_);
lean_dec_ref(v___x_223_);
v___x_237_ = 2;
v___x_238_ = lean_io_prim_handle_mk(v___x_224_, v___x_237_);
if (lean_obj_tag(v___x_238_) == 0)
{
lean_object* v_a_239_; lean_object* v___x_240_; lean_object* v___x_241_; lean_object* v_payload_242_; lean_object* v___x_243_; 
v_a_239_ = lean_ctor_get(v___x_238_, 0);
lean_inc(v_a_239_);
lean_dec_ref_known(v___x_238_, 1);
v___x_240_ = lp_agiBlueprint_F2OnlineSketch_serialize(v_bits_210_, v_state_211_);
v___x_241_ = lean_array_mk(v___x_240_);
v_payload_242_ = lean_byte_array_mk(v___x_241_);
v___x_243_ = lean_io_prim_handle_write(v_a_239_, v_payload_242_);
lean_dec_ref(v_payload_242_);
if (lean_obj_tag(v___x_243_) == 0)
{
lean_object* v___x_244_; 
lean_dec_ref_known(v___x_243_, 1);
v___x_244_ = lean_io_prim_handle_flush(v_a_239_);
lean_dec(v_a_239_);
if (lean_obj_tag(v___x_244_) == 0)
{
lean_object* v___x_245_; 
lean_dec_ref_known(v___x_244_, 1);
v___x_245_ = lean_io_rename(v___x_224_, v_path_212_);
lean_dec_ref(v_path_212_);
v___y_226_ = v___x_245_;
goto v___jp_225_;
}
else
{
lean_dec_ref(v_path_212_);
v___y_226_ = v___x_244_;
goto v___jp_225_;
}
}
else
{
lean_dec(v_a_239_);
lean_dec_ref(v_path_212_);
v___y_226_ = v___x_243_;
goto v___jp_225_;
}
}
else
{
lean_object* v_a_246_; lean_object* v___x_248_; uint8_t v_isShared_249_; uint8_t v_isSharedCheck_253_; 
lean_dec_ref(v___x_224_);
lean_dec_ref(v_path_212_);
lean_dec(v_state_211_);
v_a_246_ = lean_ctor_get(v___x_238_, 0);
v_isSharedCheck_253_ = !lean_is_exclusive(v___x_238_);
if (v_isSharedCheck_253_ == 0)
{
v___x_248_ = v___x_238_;
v_isShared_249_ = v_isSharedCheck_253_;
goto v_resetjp_247_;
}
else
{
lean_inc(v_a_246_);
lean_dec(v___x_238_);
v___x_248_ = lean_box(0);
v_isShared_249_ = v_isSharedCheck_253_;
goto v_resetjp_247_;
}
v_resetjp_247_:
{
lean_object* v___x_251_; 
if (v_isShared_249_ == 0)
{
v___x_251_ = v___x_248_;
goto v_reusejp_250_;
}
else
{
lean_object* v_reuseFailAlloc_252_; 
v_reuseFailAlloc_252_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_252_, 0, v_a_246_);
v___x_251_ = v_reuseFailAlloc_252_;
goto v_reusejp_250_;
}
v_reusejp_250_:
{
return v___x_251_;
}
}
}
v___jp_225_:
{
if (lean_obj_tag(v___y_226_) == 0)
{
lean_dec_ref(v___x_224_);
return v___y_226_;
}
else
{
lean_object* v_a_227_; lean_object* v___x_228_; 
v_a_227_ = lean_ctor_get(v___y_226_, 0);
lean_inc(v_a_227_);
lean_dec_ref_known(v___y_226_, 1);
v___x_228_ = lean_io_remove_file(v___x_224_);
lean_dec_ref(v___x_224_);
if (lean_obj_tag(v___x_228_) == 0)
{
lean_object* v___x_230_; uint8_t v_isShared_231_; uint8_t v_isSharedCheck_235_; 
v_isSharedCheck_235_ = !lean_is_exclusive(v___x_228_);
if (v_isSharedCheck_235_ == 0)
{
lean_object* v_unused_236_; 
v_unused_236_ = lean_ctor_get(v___x_228_, 0);
lean_dec(v_unused_236_);
v___x_230_ = v___x_228_;
v_isShared_231_ = v_isSharedCheck_235_;
goto v_resetjp_229_;
}
else
{
lean_dec(v___x_228_);
v___x_230_ = lean_box(0);
v_isShared_231_ = v_isSharedCheck_235_;
goto v_resetjp_229_;
}
v_resetjp_229_:
{
lean_object* v___x_233_; 
if (v_isShared_231_ == 0)
{
lean_ctor_set_tag(v___x_230_, 1);
lean_ctor_set(v___x_230_, 0, v_a_227_);
v___x_233_ = v___x_230_;
goto v_reusejp_232_;
}
else
{
lean_object* v_reuseFailAlloc_234_; 
v_reuseFailAlloc_234_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_234_, 0, v_a_227_);
v___x_233_ = v_reuseFailAlloc_234_;
goto v_reusejp_232_;
}
v_reusejp_232_:
{
return v___x_233_;
}
}
}
else
{
lean_dec(v_a_227_);
return v___x_228_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store___boxed(lean_object* v_bits_254_, lean_object* v_state_255_, lean_object* v_path_256_, lean_object* v_a_257_){
_start:
{
lean_object* v_res_258_; 
v_res_258_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store(v_bits_254_, v_state_255_, v_path_256_);
lean_dec(v_bits_254_);
return v_res_258_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg(lean_object* v_n_263_, lean_object* v_bits_264_, lean_object* v_val_265_, lean_object* v_range_266_, lean_object* v_b_267_, lean_object* v_i_268_){
_start:
{
lean_object* v_stop_270_; lean_object* v_step_271_; lean_object* v_fact_273_; uint8_t v___x_277_; 
v_stop_270_ = lean_ctor_get(v_range_266_, 1);
v_step_271_ = lean_ctor_get(v_range_266_, 2);
v___x_277_ = lean_nat_dec_lt(v_i_268_, v_stop_270_);
if (v___x_277_ == 0)
{
lean_object* v___x_278_; 
lean_dec(v_i_268_);
lean_dec_ref(v_val_265_);
v___x_278_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_278_, 0, v_b_267_);
return v___x_278_;
}
else
{
lean_object* v_getLine_279_; lean_object* v___x_280_; 
v_getLine_279_ = lean_ctor_get(v_val_265_, 3);
lean_inc_ref(v_getLine_279_);
v___x_280_ = lean_apply_1(v_getLine_279_, lean_box(0));
if (lean_obj_tag(v___x_280_) == 0)
{
lean_object* v_a_281_; lean_object* v___x_283_; uint8_t v_isShared_284_; uint8_t v_isSharedCheck_307_; 
v_a_281_ = lean_ctor_get(v___x_280_, 0);
v_isSharedCheck_307_ = !lean_is_exclusive(v___x_280_);
if (v_isSharedCheck_307_ == 0)
{
v___x_283_ = v___x_280_;
v_isShared_284_ = v_isSharedCheck_307_;
goto v_resetjp_282_;
}
else
{
lean_inc(v_a_281_);
lean_dec(v___x_280_);
v___x_283_ = lean_box(0);
v_isShared_284_ = v_isSharedCheck_307_;
goto v_resetjp_282_;
}
v_resetjp_282_:
{
lean_object* v___x_285_; lean_object* v___x_286_; uint8_t v___x_287_; 
v___x_285_ = lean_string_utf8_byte_size(v_a_281_);
v___x_286_ = lean_unsigned_to_nat(0u);
v___x_287_ = lean_nat_dec_eq(v___x_285_, v___x_286_);
if (v___x_287_ == 0)
{
lean_object* v___x_288_; lean_object* v___x_289_; lean_object* v___x_290_; lean_object* v___x_291_; uint8_t v___x_292_; 
lean_del_object(v___x_283_);
v___x_288_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_288_, 0, v_a_281_);
lean_ctor_set(v___x_288_, 1, v___x_286_);
lean_ctor_set(v___x_288_, 2, v___x_285_);
v___x_289_ = l_String_Slice_trimAscii(v___x_288_);
v___x_290_ = l_String_Slice_toString(v___x_289_);
lean_dec_ref(v___x_289_);
v___x_291_ = ((lean_object*)(lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__0));
v___x_292_ = lean_string_dec_eq(v___x_290_, v___x_291_);
if (v___x_292_ == 0)
{
lean_object* v___x_293_; 
v___x_293_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate(v_n_263_, v___x_290_);
if (lean_obj_tag(v___x_293_) == 0)
{
lean_object* v_a_294_; lean_object* v___x_296_; uint8_t v_isShared_297_; uint8_t v_isSharedCheck_301_; 
v_a_294_ = lean_ctor_get(v___x_293_, 0);
v_isSharedCheck_301_ = !lean_is_exclusive(v___x_293_);
if (v_isSharedCheck_301_ == 0)
{
v___x_296_ = v___x_293_;
v_isShared_297_ = v_isSharedCheck_301_;
goto v_resetjp_295_;
}
else
{
lean_inc(v_a_294_);
lean_dec(v___x_293_);
v___x_296_ = lean_box(0);
v_isShared_297_ = v_isSharedCheck_301_;
goto v_resetjp_295_;
}
v_resetjp_295_:
{
lean_object* v___x_299_; 
if (v_isShared_297_ == 0)
{
lean_ctor_set_tag(v___x_296_, 1);
v___x_299_ = v___x_296_;
goto v_reusejp_298_;
}
else
{
lean_object* v_reuseFailAlloc_300_; 
v_reuseFailAlloc_300_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_300_, 0, v_a_294_);
v___x_299_ = v_reuseFailAlloc_300_;
goto v_reusejp_298_;
}
v_reusejp_298_:
{
v_fact_273_ = v___x_299_;
goto v___jp_272_;
}
}
}
else
{
lean_dec(v_i_268_);
lean_dec(v_b_267_);
lean_dec_ref(v_val_265_);
return v___x_293_;
}
}
else
{
lean_object* v___x_302_; 
lean_dec_ref(v___x_290_);
v___x_302_ = lean_box(0);
v_fact_273_ = v___x_302_;
goto v___jp_272_;
}
}
else
{
lean_object* v___x_303_; lean_object* v___x_305_; 
lean_dec(v_a_281_);
lean_dec(v_i_268_);
lean_dec(v_b_267_);
lean_dec_ref(v_val_265_);
v___x_303_ = ((lean_object*)(lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__2));
if (v_isShared_284_ == 0)
{
lean_ctor_set_tag(v___x_283_, 1);
lean_ctor_set(v___x_283_, 0, v___x_303_);
v___x_305_ = v___x_283_;
goto v_reusejp_304_;
}
else
{
lean_object* v_reuseFailAlloc_306_; 
v_reuseFailAlloc_306_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_306_, 0, v___x_303_);
v___x_305_ = v_reuseFailAlloc_306_;
goto v_reusejp_304_;
}
v_reusejp_304_:
{
return v___x_305_;
}
}
}
}
else
{
lean_object* v_a_308_; lean_object* v___x_310_; uint8_t v_isShared_311_; uint8_t v_isSharedCheck_315_; 
lean_dec(v_i_268_);
lean_dec(v_b_267_);
lean_dec_ref(v_val_265_);
v_a_308_ = lean_ctor_get(v___x_280_, 0);
v_isSharedCheck_315_ = !lean_is_exclusive(v___x_280_);
if (v_isSharedCheck_315_ == 0)
{
v___x_310_ = v___x_280_;
v_isShared_311_ = v_isSharedCheck_315_;
goto v_resetjp_309_;
}
else
{
lean_inc(v_a_308_);
lean_dec(v___x_280_);
v___x_310_ = lean_box(0);
v_isShared_311_ = v_isSharedCheck_315_;
goto v_resetjp_309_;
}
v_resetjp_309_:
{
lean_object* v___x_313_; 
if (v_isShared_311_ == 0)
{
v___x_313_ = v___x_310_;
goto v_reusejp_312_;
}
else
{
lean_object* v_reuseFailAlloc_314_; 
v_reuseFailAlloc_314_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_314_, 0, v_a_308_);
v___x_313_ = v_reuseFailAlloc_314_;
goto v_reusejp_312_;
}
v_reusejp_312_:
{
return v___x_313_;
}
}
}
}
v___jp_272_:
{
lean_object* v___x_274_; lean_object* v___x_275_; 
v___x_274_ = lp_agiBlueprint_F2OnlineSketch_step(v_n_263_, v_bits_264_, v_b_267_, v_fact_273_);
lean_dec(v_fact_273_);
lean_dec(v_b_267_);
v___x_275_ = lean_nat_add(v_i_268_, v_step_271_);
lean_dec(v_i_268_);
v_b_267_ = v___x_274_;
v_i_268_ = v___x_275_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___boxed(lean_object* v_n_316_, lean_object* v_bits_317_, lean_object* v_val_318_, lean_object* v_range_319_, lean_object* v_b_320_, lean_object* v_i_321_, lean_object* v___y_322_){
_start:
{
lean_object* v_res_323_; 
v_res_323_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg(v_n_316_, v_bits_317_, v_val_318_, v_range_319_, v_b_320_, v_i_321_);
lean_dec_ref(v_range_319_);
lean_dec(v_bits_317_);
lean_dec(v_n_316_);
return v_res_323_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest(lean_object* v_n_327_, lean_object* v_bits_328_, lean_object* v_count_329_, lean_object* v_source_330_, lean_object* v_dest_331_){
_start:
{
lean_object* v_state_334_; lean_object* v___x_371_; uint8_t v___x_372_; 
v___x_371_ = ((lean_object*)(lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg___closed__0));
v___x_372_ = lean_string_dec_eq(v_source_330_, v___x_371_);
if (v___x_372_ == 0)
{
lean_object* v___x_373_; 
v___x_373_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load(v_bits_328_, v_source_330_);
if (lean_obj_tag(v___x_373_) == 0)
{
lean_object* v_a_374_; 
v_a_374_ = lean_ctor_get(v___x_373_, 0);
lean_inc(v_a_374_);
lean_dec_ref_known(v___x_373_, 1);
v_state_334_ = v_a_374_;
goto v___jp_333_;
}
else
{
lean_object* v_a_375_; lean_object* v___x_377_; uint8_t v_isShared_378_; uint8_t v_isSharedCheck_382_; 
lean_dec_ref(v_dest_331_);
lean_dec(v_count_329_);
v_a_375_ = lean_ctor_get(v___x_373_, 0);
v_isSharedCheck_382_ = !lean_is_exclusive(v___x_373_);
if (v_isSharedCheck_382_ == 0)
{
v___x_377_ = v___x_373_;
v_isShared_378_ = v_isSharedCheck_382_;
goto v_resetjp_376_;
}
else
{
lean_inc(v_a_375_);
lean_dec(v___x_373_);
v___x_377_ = lean_box(0);
v_isShared_378_ = v_isSharedCheck_382_;
goto v_resetjp_376_;
}
v_resetjp_376_:
{
lean_object* v___x_380_; 
if (v_isShared_378_ == 0)
{
v___x_380_ = v___x_377_;
goto v_reusejp_379_;
}
else
{
lean_object* v_reuseFailAlloc_381_; 
v_reuseFailAlloc_381_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_381_, 0, v_a_375_);
v___x_380_ = v_reuseFailAlloc_381_;
goto v_reusejp_379_;
}
v_reusejp_379_:
{
return v___x_380_;
}
}
}
}
else
{
lean_object* v___x_383_; lean_object* v___x_384_; lean_object* v___x_385_; lean_object* v___x_386_; 
v___x_383_ = lean_unsigned_to_nat(2u);
v___x_384_ = lean_nat_pow(v___x_383_, v_bits_328_);
v___x_385_ = lean_unsigned_to_nat(0u);
v___x_386_ = lean_nat_mod(v___x_385_, v___x_384_);
lean_dec(v___x_384_);
v_state_334_ = v___x_386_;
goto v___jp_333_;
}
v___jp_333_:
{
lean_object* v___x_335_; lean_object* v___x_336_; lean_object* v___x_337_; lean_object* v___x_338_; lean_object* v___x_339_; 
v___x_335_ = lean_get_stdin();
v___x_336_ = lean_unsigned_to_nat(0u);
v___x_337_ = lean_unsigned_to_nat(1u);
v___x_338_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_338_, 0, v___x_336_);
lean_ctor_set(v___x_338_, 1, v_count_329_);
lean_ctor_set(v___x_338_, 2, v___x_337_);
lean_inc_ref(v___x_335_);
v___x_339_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg(v_n_327_, v_bits_328_, v___x_335_, v___x_338_, v_state_334_, v___x_336_);
lean_dec_ref_known(v___x_338_, 3);
if (lean_obj_tag(v___x_339_) == 0)
{
lean_object* v_a_340_; lean_object* v_getLine_341_; lean_object* v___x_342_; 
v_a_340_ = lean_ctor_get(v___x_339_, 0);
lean_inc(v_a_340_);
lean_dec_ref_known(v___x_339_, 1);
v_getLine_341_ = lean_ctor_get(v___x_335_, 3);
lean_inc_ref(v_getLine_341_);
lean_dec_ref(v___x_335_);
v___x_342_ = lean_apply_1(v_getLine_341_, lean_box(0));
if (lean_obj_tag(v___x_342_) == 0)
{
lean_object* v_a_343_; lean_object* v___x_345_; uint8_t v_isShared_346_; uint8_t v_isSharedCheck_354_; 
v_a_343_ = lean_ctor_get(v___x_342_, 0);
v_isSharedCheck_354_ = !lean_is_exclusive(v___x_342_);
if (v_isSharedCheck_354_ == 0)
{
v___x_345_ = v___x_342_;
v_isShared_346_ = v_isSharedCheck_354_;
goto v_resetjp_344_;
}
else
{
lean_inc(v_a_343_);
lean_dec(v___x_342_);
v___x_345_ = lean_box(0);
v_isShared_346_ = v_isSharedCheck_354_;
goto v_resetjp_344_;
}
v_resetjp_344_:
{
lean_object* v___x_347_; uint8_t v___x_348_; 
v___x_347_ = lean_string_utf8_byte_size(v_a_343_);
lean_dec(v_a_343_);
v___x_348_ = lean_nat_dec_eq(v___x_347_, v___x_336_);
if (v___x_348_ == 0)
{
lean_object* v___x_349_; lean_object* v___x_351_; 
lean_dec(v_a_340_);
lean_dec_ref(v_dest_331_);
v___x_349_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest___closed__1));
if (v_isShared_346_ == 0)
{
lean_ctor_set_tag(v___x_345_, 1);
lean_ctor_set(v___x_345_, 0, v___x_349_);
v___x_351_ = v___x_345_;
goto v_reusejp_350_;
}
else
{
lean_object* v_reuseFailAlloc_352_; 
v_reuseFailAlloc_352_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_352_, 0, v___x_349_);
v___x_351_ = v_reuseFailAlloc_352_;
goto v_reusejp_350_;
}
v_reusejp_350_:
{
return v___x_351_;
}
}
else
{
lean_object* v___x_353_; 
lean_del_object(v___x_345_);
v___x_353_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_store(v_bits_328_, v_a_340_, v_dest_331_);
return v___x_353_;
}
}
}
else
{
lean_object* v_a_355_; lean_object* v___x_357_; uint8_t v_isShared_358_; uint8_t v_isSharedCheck_362_; 
lean_dec(v_a_340_);
lean_dec_ref(v_dest_331_);
v_a_355_ = lean_ctor_get(v___x_342_, 0);
v_isSharedCheck_362_ = !lean_is_exclusive(v___x_342_);
if (v_isSharedCheck_362_ == 0)
{
v___x_357_ = v___x_342_;
v_isShared_358_ = v_isSharedCheck_362_;
goto v_resetjp_356_;
}
else
{
lean_inc(v_a_355_);
lean_dec(v___x_342_);
v___x_357_ = lean_box(0);
v_isShared_358_ = v_isSharedCheck_362_;
goto v_resetjp_356_;
}
v_resetjp_356_:
{
lean_object* v___x_360_; 
if (v_isShared_358_ == 0)
{
v___x_360_ = v___x_357_;
goto v_reusejp_359_;
}
else
{
lean_object* v_reuseFailAlloc_361_; 
v_reuseFailAlloc_361_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_361_, 0, v_a_355_);
v___x_360_ = v_reuseFailAlloc_361_;
goto v_reusejp_359_;
}
v_reusejp_359_:
{
return v___x_360_;
}
}
}
}
else
{
lean_object* v_a_363_; lean_object* v___x_365_; uint8_t v_isShared_366_; uint8_t v_isSharedCheck_370_; 
lean_dec_ref(v___x_335_);
lean_dec_ref(v_dest_331_);
v_a_363_ = lean_ctor_get(v___x_339_, 0);
v_isSharedCheck_370_ = !lean_is_exclusive(v___x_339_);
if (v_isSharedCheck_370_ == 0)
{
v___x_365_ = v___x_339_;
v_isShared_366_ = v_isSharedCheck_370_;
goto v_resetjp_364_;
}
else
{
lean_inc(v_a_363_);
lean_dec(v___x_339_);
v___x_365_ = lean_box(0);
v_isShared_366_ = v_isSharedCheck_370_;
goto v_resetjp_364_;
}
v_resetjp_364_:
{
lean_object* v___x_368_; 
if (v_isShared_366_ == 0)
{
v___x_368_ = v___x_365_;
goto v_reusejp_367_;
}
else
{
lean_object* v_reuseFailAlloc_369_; 
v_reuseFailAlloc_369_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_369_, 0, v_a_363_);
v___x_368_ = v_reuseFailAlloc_369_;
goto v_reusejp_367_;
}
v_reusejp_367_:
{
return v___x_368_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest___boxed(lean_object* v_n_387_, lean_object* v_bits_388_, lean_object* v_count_389_, lean_object* v_source_390_, lean_object* v_dest_391_, lean_object* v_a_392_){
_start:
{
lean_object* v_res_393_; 
v_res_393_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest(v_n_387_, v_bits_388_, v_count_389_, v_source_390_, v_dest_391_);
lean_dec_ref(v_source_390_);
lean_dec(v_bits_388_);
lean_dec(v_n_387_);
return v_res_393_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0(lean_object* v_n_394_, lean_object* v_bits_395_, lean_object* v_val_396_, lean_object* v_range_397_, lean_object* v_b_398_, lean_object* v_i_399_, lean_object* v_hs_400_, lean_object* v_hl_401_){
_start:
{
lean_object* v___x_403_; 
v___x_403_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___redArg(v_n_394_, v_bits_395_, v_val_396_, v_range_397_, v_b_398_, v_i_399_);
return v___x_403_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0___boxed(lean_object* v_n_404_, lean_object* v_bits_405_, lean_object* v_val_406_, lean_object* v_range_407_, lean_object* v_b_408_, lean_object* v_i_409_, lean_object* v_hs_410_, lean_object* v_hl_411_, lean_object* v___y_412_){
_start:
{
lean_object* v_res_413_; 
v_res_413_ = lp_agiBlueprint___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_F2OnlineMain_0__F2OnlineMain_ingest_spec__0(v_n_404_, v_bits_405_, v_val_406_, v_range_407_, v_b_408_, v_i_409_, v_hs_410_, v_hl_411_);
lean_dec_ref(v_range_407_);
lean_dec(v_bits_405_);
lean_dec(v_n_404_);
return v_res_413_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_emit(lean_object* v_out_414_, lean_object* v_message_415_){
_start:
{
lean_object* v___x_417_; 
lean_inc_ref(v_out_414_);
v___x_417_ = l_IO_FS_Stream_putStrLn(v_out_414_, v_message_415_);
if (lean_obj_tag(v___x_417_) == 0)
{
lean_object* v_flush_418_; lean_object* v___x_419_; 
lean_dec_ref_known(v___x_417_, 1);
v_flush_418_ = lean_ctor_get(v_out_414_, 0);
lean_inc_ref(v_flush_418_);
lean_dec_ref(v_out_414_);
v___x_419_ = lean_apply_1(v_flush_418_, lean_box(0));
return v___x_419_;
}
else
{
lean_dec_ref(v_out_414_);
return v___x_417_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_emit___boxed(lean_object* v_out_420_, lean_object* v_message_421_, lean_object* v_a_422_){
_start:
{
lean_object* v_res_423_; 
v_res_423_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_emit(v_out_420_, v_message_421_);
return v_res_423_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___lam__0(lean_object* v_a_424_, lean_object* v_i_425_){
_start:
{
uint8_t v___x_426_; 
v___x_426_ = l_Nat_testBit(v_a_424_, v_i_425_);
return v___x_426_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___lam__0___boxed(lean_object* v_a_427_, lean_object* v_i_428_){
_start:
{
uint8_t v_res_429_; lean_object* v_r_430_; 
v_res_429_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___lam__0(v_a_427_, v_i_428_);
lean_dec(v_i_428_);
lean_dec(v_a_427_);
v_r_430_ = lean_box(v_res_429_);
return v_r_430_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply(lean_object* v_n_444_, lean_object* v_input_445_, lean_object* v_goal_446_){
_start:
{
lean_object* v_getLine_451_; lean_object* v___x_452_; 
v_getLine_451_ = lean_ctor_get(v_input_445_, 3);
lean_inc_ref(v_getLine_451_);
lean_dec_ref(v_input_445_);
v___x_452_ = lean_apply_1(v_getLine_451_, lean_box(0));
if (lean_obj_tag(v___x_452_) == 0)
{
lean_object* v_a_453_; lean_object* v___x_455_; uint8_t v_isShared_456_; uint8_t v_isSharedCheck_512_; 
v_a_453_ = lean_ctor_get(v___x_452_, 0);
v_isSharedCheck_512_ = !lean_is_exclusive(v___x_452_);
if (v_isSharedCheck_512_ == 0)
{
v___x_455_ = v___x_452_;
v_isShared_456_ = v_isSharedCheck_512_;
goto v_resetjp_454_;
}
else
{
lean_inc(v_a_453_);
lean_dec(v___x_452_);
v___x_455_ = lean_box(0);
v_isShared_456_ = v_isSharedCheck_512_;
goto v_resetjp_454_;
}
v_resetjp_454_:
{
lean_object* v___x_457_; lean_object* v___x_458_; uint8_t v___x_459_; 
v___x_457_ = lean_string_utf8_byte_size(v_a_453_);
v___x_458_ = lean_unsigned_to_nat(0u);
v___x_459_ = lean_nat_dec_eq(v___x_457_, v___x_458_);
if (v___x_459_ == 0)
{
lean_object* v___x_460_; lean_object* v___x_461_; lean_object* v___x_462_; lean_object* v___x_463_; lean_object* v___x_464_; lean_object* v___x_465_; 
v___x_460_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_460_, 0, v_a_453_);
lean_ctor_set(v___x_460_, 1, v___x_458_);
lean_ctor_set(v___x_460_, 2, v___x_457_);
v___x_461_ = l_String_Slice_trimAscii(v___x_460_);
v___x_462_ = l_String_Slice_toString(v___x_461_);
lean_dec_ref(v___x_461_);
v___x_463_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__2));
v___x_464_ = lean_box(0);
v___x_465_ = l_String_splitOnAux(v___x_462_, v___x_463_, v___x_458_, v___x_458_, v___x_458_, v___x_464_);
lean_dec_ref(v___x_462_);
if (lean_obj_tag(v___x_465_) == 1)
{
lean_object* v_head_466_; lean_object* v_tail_467_; lean_object* v___x_468_; uint8_t v___x_469_; 
v_head_466_ = lean_ctor_get(v___x_465_, 0);
lean_inc(v_head_466_);
v_tail_467_ = lean_ctor_get(v___x_465_, 1);
lean_inc(v_tail_467_);
lean_dec_ref_known(v___x_465_, 2);
v___x_468_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__3));
v___x_469_ = lean_string_dec_eq(v_head_466_, v___x_468_);
if (v___x_469_ == 0)
{
lean_object* v___x_470_; uint8_t v___x_471_; 
lean_del_object(v___x_455_);
v___x_470_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__4));
v___x_471_ = lean_string_dec_eq(v_head_466_, v___x_470_);
lean_dec(v_head_466_);
if (v___x_471_ == 0)
{
lean_dec(v_tail_467_);
goto v___jp_448_;
}
else
{
if (lean_obj_tag(v_tail_467_) == 1)
{
lean_object* v_tail_472_; 
v_tail_472_ = lean_ctor_get(v_tail_467_, 1);
if (lean_obj_tag(v_tail_472_) == 0)
{
lean_object* v_head_473_; lean_object* v___x_474_; lean_object* v___x_475_; 
v_head_473_ = lean_ctor_get(v_tail_467_, 0);
lean_inc(v_head_473_);
lean_dec_ref_known(v_tail_467_, 2);
v___x_474_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__5));
v___x_475_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(v___x_474_, v_head_473_);
if (lean_obj_tag(v___x_475_) == 0)
{
lean_object* v_a_476_; lean_object* v___x_478_; uint8_t v_isShared_479_; uint8_t v_isSharedCheck_495_; 
v_a_476_ = lean_ctor_get(v___x_475_, 0);
v_isSharedCheck_495_ = !lean_is_exclusive(v___x_475_);
if (v_isSharedCheck_495_ == 0)
{
v___x_478_ = v___x_475_;
v_isShared_479_ = v_isSharedCheck_495_;
goto v_resetjp_477_;
}
else
{
lean_inc(v_a_476_);
lean_dec(v___x_475_);
v___x_478_ = lean_box(0);
v_isShared_479_ = v_isSharedCheck_495_;
goto v_resetjp_477_;
}
v_resetjp_477_:
{
lean_object* v___f_480_; uint8_t v___y_482_; lean_object* v___x_491_; lean_object* v___x_492_; uint8_t v___x_493_; 
lean_inc(v_a_476_);
v___f_480_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___lam__0___boxed), 2, 1);
lean_closure_set(v___f_480_, 0, v_a_476_);
v___x_491_ = lean_unsigned_to_nat(2u);
v___x_492_ = lean_nat_pow(v___x_491_, v_n_444_);
v___x_493_ = lean_nat_dec_le(v___x_492_, v_a_476_);
lean_dec(v___x_492_);
if (v___x_493_ == 0)
{
uint8_t v___x_494_; 
v___x_494_ = l_Nat_testBit(v_a_476_, v_goal_446_);
lean_dec(v_a_476_);
v___y_482_ = v___x_494_;
goto v___jp_481_;
}
else
{
lean_dec(v_a_476_);
v___y_482_ = v___x_493_;
goto v___jp_481_;
}
v___jp_481_:
{
if (v___y_482_ == 0)
{
lean_object* v___x_483_; lean_object* v___x_485_; 
v___x_483_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_483_, 0, v___f_480_);
if (v_isShared_479_ == 0)
{
lean_ctor_set(v___x_478_, 0, v___x_483_);
v___x_485_ = v___x_478_;
goto v_reusejp_484_;
}
else
{
lean_object* v_reuseFailAlloc_486_; 
v_reuseFailAlloc_486_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_486_, 0, v___x_483_);
v___x_485_ = v_reuseFailAlloc_486_;
goto v_reusejp_484_;
}
v_reusejp_484_:
{
return v___x_485_;
}
}
else
{
lean_object* v___x_487_; lean_object* v___x_489_; 
lean_dec_ref(v___f_480_);
v___x_487_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__7));
if (v_isShared_479_ == 0)
{
lean_ctor_set_tag(v___x_478_, 1);
lean_ctor_set(v___x_478_, 0, v___x_487_);
v___x_489_ = v___x_478_;
goto v_reusejp_488_;
}
else
{
lean_object* v_reuseFailAlloc_490_; 
v_reuseFailAlloc_490_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_490_, 0, v___x_487_);
v___x_489_ = v_reuseFailAlloc_490_;
goto v_reusejp_488_;
}
v_reusejp_488_:
{
return v___x_489_;
}
}
}
}
}
else
{
lean_object* v_a_496_; lean_object* v___x_498_; uint8_t v_isShared_499_; uint8_t v_isSharedCheck_503_; 
v_a_496_ = lean_ctor_get(v___x_475_, 0);
v_isSharedCheck_503_ = !lean_is_exclusive(v___x_475_);
if (v_isSharedCheck_503_ == 0)
{
v___x_498_ = v___x_475_;
v_isShared_499_ = v_isSharedCheck_503_;
goto v_resetjp_497_;
}
else
{
lean_inc(v_a_496_);
lean_dec(v___x_475_);
v___x_498_ = lean_box(0);
v_isShared_499_ = v_isSharedCheck_503_;
goto v_resetjp_497_;
}
v_resetjp_497_:
{
lean_object* v___x_501_; 
if (v_isShared_499_ == 0)
{
v___x_501_ = v___x_498_;
goto v_reusejp_500_;
}
else
{
lean_object* v_reuseFailAlloc_502_; 
v_reuseFailAlloc_502_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_502_, 0, v_a_496_);
v___x_501_ = v_reuseFailAlloc_502_;
goto v_reusejp_500_;
}
v_reusejp_500_:
{
return v___x_501_;
}
}
}
}
else
{
lean_dec_ref_known(v_tail_467_, 2);
goto v___jp_448_;
}
}
else
{
lean_dec(v_tail_467_);
goto v___jp_448_;
}
}
}
else
{
lean_dec(v_head_466_);
if (lean_obj_tag(v_tail_467_) == 0)
{
lean_object* v___x_504_; lean_object* v___x_506_; 
v___x_504_ = lean_box(0);
if (v_isShared_456_ == 0)
{
lean_ctor_set(v___x_455_, 0, v___x_504_);
v___x_506_ = v___x_455_;
goto v_reusejp_505_;
}
else
{
lean_object* v_reuseFailAlloc_507_; 
v_reuseFailAlloc_507_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_507_, 0, v___x_504_);
v___x_506_ = v_reuseFailAlloc_507_;
goto v_reusejp_505_;
}
v_reusejp_505_:
{
return v___x_506_;
}
}
else
{
lean_dec(v_tail_467_);
lean_del_object(v___x_455_);
goto v___jp_448_;
}
}
}
else
{
lean_dec(v___x_465_);
lean_del_object(v___x_455_);
goto v___jp_448_;
}
}
else
{
lean_object* v___x_508_; lean_object* v___x_510_; 
lean_dec(v_a_453_);
v___x_508_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__9));
if (v_isShared_456_ == 0)
{
lean_ctor_set_tag(v___x_455_, 1);
lean_ctor_set(v___x_455_, 0, v___x_508_);
v___x_510_ = v___x_455_;
goto v_reusejp_509_;
}
else
{
lean_object* v_reuseFailAlloc_511_; 
v_reuseFailAlloc_511_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_511_, 0, v___x_508_);
v___x_510_ = v_reuseFailAlloc_511_;
goto v_reusejp_509_;
}
v_reusejp_509_:
{
return v___x_510_;
}
}
}
}
else
{
lean_object* v_a_513_; lean_object* v___x_515_; uint8_t v_isShared_516_; uint8_t v_isSharedCheck_520_; 
v_a_513_ = lean_ctor_get(v___x_452_, 0);
v_isSharedCheck_520_ = !lean_is_exclusive(v___x_452_);
if (v_isSharedCheck_520_ == 0)
{
v___x_515_ = v___x_452_;
v_isShared_516_ = v_isSharedCheck_520_;
goto v_resetjp_514_;
}
else
{
lean_inc(v_a_513_);
lean_dec(v___x_452_);
v___x_515_ = lean_box(0);
v_isShared_516_ = v_isSharedCheck_520_;
goto v_resetjp_514_;
}
v_resetjp_514_:
{
lean_object* v___x_518_; 
if (v_isShared_516_ == 0)
{
v___x_518_ = v___x_515_;
goto v_reusejp_517_;
}
else
{
lean_object* v_reuseFailAlloc_519_; 
v_reuseFailAlloc_519_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_519_, 0, v_a_513_);
v___x_518_ = v_reuseFailAlloc_519_;
goto v_reusejp_517_;
}
v_reusejp_517_:
{
return v___x_518_;
}
}
}
v___jp_448_:
{
lean_object* v___x_449_; lean_object* v___x_450_; 
v___x_449_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__1));
v___x_450_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_450_, 0, v___x_449_);
return v___x_450_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___boxed(lean_object* v_n_521_, lean_object* v_input_522_, lean_object* v_goal_523_, lean_object* v_a_524_){
_start:
{
lean_object* v_res_525_; 
v_res_525_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply(v_n_521_, v_input_522_, v_goal_523_);
lean_dec(v_goal_523_);
lean_dec(v_n_521_);
return v_res_525_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve(lean_object* v_n_534_, lean_object* v_input_535_, lean_object* v_out_536_, lean_object* v_goal_537_, lean_object* v_x_538_, lean_object* v_x_539_, lean_object* v_x_540_){
_start:
{
if (lean_obj_tag(v_x_540_) == 0)
{
uint8_t v_a_542_; lean_object* v___x_543_; lean_object* v___x_544_; lean_object* v___x_545_; lean_object* v___x_546_; lean_object* v___x_547_; 
lean_dec(v_x_539_);
lean_dec(v_x_538_);
lean_dec_ref(v_input_535_);
v_a_542_ = lean_ctor_get_uint8(v_x_540_, 0);
lean_dec_ref_known(v_x_540_, 0);
v___x_543_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__0));
v___x_544_ = l_Bool_toNat(v_a_542_);
v___x_545_ = l_Nat_reprFast(v___x_544_);
v___x_546_ = lean_string_append(v___x_543_, v___x_545_);
lean_dec_ref(v___x_545_);
v___x_547_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_emit(v_out_536_, v___x_546_);
return v___x_547_;
}
else
{
lean_object* v_a_548_; lean_object* v___x_550_; uint8_t v_isShared_551_; uint8_t v_isSharedCheck_586_; 
v_a_548_ = lean_ctor_get(v_x_540_, 0);
v_isSharedCheck_586_ = !lean_is_exclusive(v_x_540_);
if (v_isSharedCheck_586_ == 0)
{
v___x_550_ = v_x_540_;
v_isShared_551_ = v_isSharedCheck_586_;
goto v_resetjp_549_;
}
else
{
lean_inc(v_a_548_);
lean_dec(v_x_540_);
v___x_550_ = lean_box(0);
v_isShared_551_ = v_isSharedCheck_586_;
goto v_resetjp_549_;
}
v_resetjp_549_:
{
lean_object* v_zero_552_; uint8_t v_isZero_553_; 
v_zero_552_ = lean_unsigned_to_nat(0u);
v_isZero_553_ = lean_nat_dec_eq(v_x_538_, v_zero_552_);
if (v_isZero_553_ == 1)
{
lean_object* v___x_554_; lean_object* v___x_556_; 
lean_dec_ref(v_a_548_);
lean_dec(v_x_539_);
lean_dec(v_x_538_);
lean_dec_ref(v_out_536_);
lean_dec_ref(v_input_535_);
v___x_554_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__2));
if (v_isShared_551_ == 0)
{
lean_ctor_set(v___x_550_, 0, v___x_554_);
v___x_556_ = v___x_550_;
goto v_reusejp_555_;
}
else
{
lean_object* v_reuseFailAlloc_557_; 
v_reuseFailAlloc_557_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_557_, 0, v___x_554_);
v___x_556_ = v_reuseFailAlloc_557_;
goto v_reusejp_555_;
}
v_reusejp_555_:
{
return v___x_556_;
}
}
else
{
lean_object* v___x_558_; lean_object* v___x_559_; 
lean_del_object(v___x_550_);
v___x_558_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__3));
lean_inc_ref(v_out_536_);
v___x_559_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_emit(v_out_536_, v___x_558_);
if (lean_obj_tag(v___x_559_) == 0)
{
lean_object* v___x_560_; 
lean_dec_ref_known(v___x_559_, 1);
lean_inc_ref(v_input_535_);
v___x_560_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply(v_n_534_, v_input_535_, v_goal_537_);
if (lean_obj_tag(v___x_560_) == 0)
{
lean_object* v_a_561_; lean_object* v___x_563_; uint8_t v_isShared_564_; uint8_t v_isSharedCheck_577_; 
v_a_561_ = lean_ctor_get(v___x_560_, 0);
v_isSharedCheck_577_ = !lean_is_exclusive(v___x_560_);
if (v_isSharedCheck_577_ == 0)
{
v___x_563_ = v___x_560_;
v_isShared_564_ = v_isSharedCheck_577_;
goto v_resetjp_562_;
}
else
{
lean_inc(v_a_561_);
lean_dec(v___x_560_);
v___x_563_ = lean_box(0);
v_isShared_564_ = v_isSharedCheck_577_;
goto v_resetjp_562_;
}
v_resetjp_562_:
{
lean_object* v_one_565_; lean_object* v_n_566_; 
v_one_565_ = lean_unsigned_to_nat(1u);
v_n_566_ = lean_nat_sub(v_x_538_, v_one_565_);
lean_dec(v_x_538_);
if (lean_obj_tag(v_a_561_) == 0)
{
uint8_t v___x_567_; 
v___x_567_ = lean_nat_dec_eq(v_x_539_, v_zero_552_);
if (v___x_567_ == 0)
{
lean_object* v___x_568_; lean_object* v___x_569_; 
lean_del_object(v___x_563_);
v___x_568_ = lean_nat_sub(v_x_539_, v_one_565_);
lean_dec(v_x_539_);
v___x_569_ = lean_apply_1(v_a_548_, v_a_561_);
v_x_538_ = v_n_566_;
v_x_539_ = v___x_568_;
v_x_540_ = v___x_569_;
goto _start;
}
else
{
lean_object* v___x_571_; lean_object* v___x_573_; 
lean_dec(v_n_566_);
lean_dec_ref(v_a_548_);
lean_dec(v_x_539_);
lean_dec_ref(v_out_536_);
lean_dec_ref(v_input_535_);
v___x_571_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___closed__5));
if (v_isShared_564_ == 0)
{
lean_ctor_set_tag(v___x_563_, 1);
lean_ctor_set(v___x_563_, 0, v___x_571_);
v___x_573_ = v___x_563_;
goto v_reusejp_572_;
}
else
{
lean_object* v_reuseFailAlloc_574_; 
v_reuseFailAlloc_574_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_574_, 0, v___x_571_);
v___x_573_ = v_reuseFailAlloc_574_;
goto v_reusejp_572_;
}
v_reusejp_572_:
{
return v___x_573_;
}
}
}
else
{
lean_object* v___x_575_; 
lean_del_object(v___x_563_);
v___x_575_ = lean_apply_1(v_a_548_, v_a_561_);
v_x_538_ = v_n_566_;
v_x_540_ = v___x_575_;
goto _start;
}
}
}
else
{
lean_object* v_a_578_; lean_object* v___x_580_; uint8_t v_isShared_581_; uint8_t v_isSharedCheck_585_; 
lean_dec_ref(v_a_548_);
lean_dec(v_x_539_);
lean_dec(v_x_538_);
lean_dec_ref(v_out_536_);
lean_dec_ref(v_input_535_);
v_a_578_ = lean_ctor_get(v___x_560_, 0);
v_isSharedCheck_585_ = !lean_is_exclusive(v___x_560_);
if (v_isSharedCheck_585_ == 0)
{
v___x_580_ = v___x_560_;
v_isShared_581_ = v_isSharedCheck_585_;
goto v_resetjp_579_;
}
else
{
lean_inc(v_a_578_);
lean_dec(v___x_560_);
v___x_580_ = lean_box(0);
v_isShared_581_ = v_isSharedCheck_585_;
goto v_resetjp_579_;
}
v_resetjp_579_:
{
lean_object* v___x_583_; 
if (v_isShared_581_ == 0)
{
v___x_583_ = v___x_580_;
goto v_reusejp_582_;
}
else
{
lean_object* v_reuseFailAlloc_584_; 
v_reuseFailAlloc_584_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_584_, 0, v_a_578_);
v___x_583_ = v_reuseFailAlloc_584_;
goto v_reusejp_582_;
}
v_reusejp_582_:
{
return v___x_583_;
}
}
}
}
else
{
lean_dec_ref(v_a_548_);
lean_dec(v_x_539_);
lean_dec(v_x_538_);
lean_dec_ref(v_out_536_);
lean_dec_ref(v_input_535_);
return v___x_559_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve___boxed(lean_object* v_n_587_, lean_object* v_input_588_, lean_object* v_out_589_, lean_object* v_goal_590_, lean_object* v_x_591_, lean_object* v_x_592_, lean_object* v_x_593_, lean_object* v_a_594_){
_start:
{
lean_object* v_res_595_; 
v_res_595_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve(v_n_587_, v_input_588_, v_out_589_, v_goal_590_, v_x_591_, v_x_592_, v_x_593_);
lean_dec(v_goal_590_);
lean_dec(v_n_587_);
return v_res_595_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(lean_object* v_x_599_){
_start:
{
lean_object* v___x_601_; lean_object* v___x_602_; 
v___x_601_ = ((lean_object*)(lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0___closed__1));
v___x_602_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_602_, 0, v___x_601_);
return v___x_602_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0___boxed(lean_object* v_x_603_, lean_object* v___y_604_){
_start:
{
lean_object* v_res_605_; 
v_res_605_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(v_x_603_);
lean_dec(v_x_603_);
return v_res_605_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg(lean_object* v_val_607_, lean_object* v_fst_608_, lean_object* v_snd_609_, lean_object* v_a_610_, lean_object* v_a_611_, lean_object* v_a_612_, lean_object* v_a_613_, lean_object* v_a_614_, lean_object* v_val_615_){
_start:
{
lean_object* v___y_618_; lean_object* v_getLine_637_; lean_object* v___x_638_; 
v_getLine_637_ = lean_ctor_get(v_val_607_, 3);
lean_inc_ref(v_getLine_637_);
v___x_638_ = lean_apply_1(v_getLine_637_, lean_box(0));
if (lean_obj_tag(v___x_638_) == 0)
{
lean_object* v_a_639_; lean_object* v___x_641_; uint8_t v_isShared_642_; uint8_t v_isSharedCheck_691_; 
v_a_639_ = lean_ctor_get(v___x_638_, 0);
v_isSharedCheck_691_ = !lean_is_exclusive(v___x_638_);
if (v_isSharedCheck_691_ == 0)
{
v___x_641_ = v___x_638_;
v_isShared_642_ = v_isSharedCheck_691_;
goto v_resetjp_640_;
}
else
{
lean_inc(v_a_639_);
lean_dec(v___x_638_);
v___x_641_ = lean_box(0);
v_isShared_642_ = v_isSharedCheck_691_;
goto v_resetjp_640_;
}
v_resetjp_640_:
{
lean_object* v___x_643_; lean_object* v___x_644_; uint8_t v___x_645_; 
v___x_643_ = lean_string_utf8_byte_size(v_a_639_);
v___x_644_ = lean_unsigned_to_nat(0u);
v___x_645_ = lean_nat_dec_eq(v___x_643_, v___x_644_);
if (v___x_645_ == 0)
{
lean_object* v___x_646_; lean_object* v___x_647_; lean_object* v___x_648_; lean_object* v___x_649_; lean_object* v___x_650_; lean_object* v___x_651_; 
lean_del_object(v___x_641_);
v___x_646_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_646_, 0, v_a_639_);
lean_ctor_set(v___x_646_, 1, v___x_644_);
lean_ctor_set(v___x_646_, 2, v___x_643_);
v___x_647_ = l_String_Slice_trimAscii(v___x_646_);
v___x_648_ = l_String_Slice_toString(v___x_647_);
lean_dec_ref(v___x_647_);
v___x_649_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__2));
v___x_650_ = lean_box(0);
v___x_651_ = l_String_splitOnAux(v___x_648_, v___x_649_, v___x_644_, v___x_644_, v___x_644_, v___x_650_);
lean_dec_ref(v___x_648_);
if (lean_obj_tag(v___x_651_) == 1)
{
lean_object* v_head_652_; lean_object* v_tail_653_; lean_object* v___x_654_; uint8_t v___x_655_; 
v_head_652_ = lean_ctor_get(v___x_651_, 0);
lean_inc(v_head_652_);
v_tail_653_ = lean_ctor_get(v___x_651_, 1);
lean_inc(v_tail_653_);
v___x_654_ = ((lean_object*)(lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg___closed__0));
v___x_655_ = lean_string_dec_eq(v_head_652_, v___x_654_);
lean_dec(v_head_652_);
if (v___x_655_ == 0)
{
lean_object* v___x_656_; 
lean_dec(v_tail_653_);
v___x_656_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(v___x_651_);
lean_dec_ref_known(v___x_651_, 2);
v___y_618_ = v___x_656_;
goto v___jp_617_;
}
else
{
lean_object* v___x_658_; uint8_t v_isShared_659_; uint8_t v_isSharedCheck_683_; 
v_isSharedCheck_683_ = !lean_is_exclusive(v___x_651_);
if (v_isSharedCheck_683_ == 0)
{
lean_object* v_unused_684_; lean_object* v_unused_685_; 
v_unused_684_ = lean_ctor_get(v___x_651_, 1);
lean_dec(v_unused_684_);
v_unused_685_ = lean_ctor_get(v___x_651_, 0);
lean_dec(v_unused_685_);
v___x_658_ = v___x_651_;
v_isShared_659_ = v_isSharedCheck_683_;
goto v_resetjp_657_;
}
else
{
lean_dec(v___x_651_);
v___x_658_ = lean_box(0);
v_isShared_659_ = v_isSharedCheck_683_;
goto v_resetjp_657_;
}
v_resetjp_657_:
{
if (lean_obj_tag(v_tail_653_) == 1)
{
lean_object* v_tail_660_; 
v_tail_660_ = lean_ctor_get(v_tail_653_, 1);
if (lean_obj_tag(v_tail_660_) == 0)
{
lean_object* v_head_661_; lean_object* v___x_662_; 
lean_del_object(v___x_658_);
v_head_661_ = lean_ctor_get(v_tail_653_, 0);
lean_inc(v_head_661_);
lean_dec_ref_known(v_tail_653_, 2);
v___x_662_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate(v_fst_608_, v_head_661_);
if (lean_obj_tag(v___x_662_) == 0)
{
lean_object* v_a_663_; lean_object* v___x_664_; lean_object* v___x_665_; 
v_a_663_ = lean_ctor_get(v___x_662_, 0);
lean_inc(v_a_663_);
lean_dec_ref_known(v___x_662_, 1);
lean_inc(v_fst_608_);
v___x_664_ = lp_agiBlueprint_FullFrontier_f2Decode(v_fst_608_, v_snd_609_, v_a_610_, v_a_611_, v_a_612_, v_a_613_, v_a_614_, v_a_663_);
lean_inc(v_a_611_);
lean_inc(v_a_610_);
lean_inc_ref(v_val_615_);
lean_inc_ref(v_val_607_);
v___x_665_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve(v_fst_608_, v_val_607_, v_val_615_, v_a_663_, v_a_610_, v_a_611_, v___x_664_);
lean_dec(v_a_663_);
if (lean_obj_tag(v___x_665_) == 0)
{
lean_dec_ref_known(v___x_665_, 1);
goto _start;
}
else
{
lean_dec_ref(v_val_615_);
lean_dec(v_a_611_);
lean_dec(v_a_610_);
lean_dec(v_fst_608_);
lean_dec_ref(v_val_607_);
return v___x_665_;
}
}
else
{
lean_object* v_a_667_; lean_object* v___x_669_; uint8_t v_isShared_670_; uint8_t v_isSharedCheck_674_; 
lean_dec_ref(v_val_615_);
lean_dec(v_a_611_);
lean_dec(v_a_610_);
lean_dec(v_fst_608_);
lean_dec_ref(v_val_607_);
v_a_667_ = lean_ctor_get(v___x_662_, 0);
v_isSharedCheck_674_ = !lean_is_exclusive(v___x_662_);
if (v_isSharedCheck_674_ == 0)
{
v___x_669_ = v___x_662_;
v_isShared_670_ = v_isSharedCheck_674_;
goto v_resetjp_668_;
}
else
{
lean_inc(v_a_667_);
lean_dec(v___x_662_);
v___x_669_ = lean_box(0);
v_isShared_670_ = v_isSharedCheck_674_;
goto v_resetjp_668_;
}
v_resetjp_668_:
{
lean_object* v___x_672_; 
if (v_isShared_670_ == 0)
{
v___x_672_ = v___x_669_;
goto v_reusejp_671_;
}
else
{
lean_object* v_reuseFailAlloc_673_; 
v_reuseFailAlloc_673_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_673_, 0, v_a_667_);
v___x_672_ = v_reuseFailAlloc_673_;
goto v_reusejp_671_;
}
v_reusejp_671_:
{
return v___x_672_;
}
}
}
}
else
{
lean_object* v___x_676_; 
if (v_isShared_659_ == 0)
{
lean_ctor_set(v___x_658_, 0, v___x_654_);
v___x_676_ = v___x_658_;
goto v_reusejp_675_;
}
else
{
lean_object* v_reuseFailAlloc_678_; 
v_reuseFailAlloc_678_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_678_, 0, v___x_654_);
lean_ctor_set(v_reuseFailAlloc_678_, 1, v_tail_653_);
v___x_676_ = v_reuseFailAlloc_678_;
goto v_reusejp_675_;
}
v_reusejp_675_:
{
lean_object* v___x_677_; 
v___x_677_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(v___x_676_);
lean_dec_ref(v___x_676_);
v___y_618_ = v___x_677_;
goto v___jp_617_;
}
}
}
else
{
lean_object* v___x_680_; 
if (v_isShared_659_ == 0)
{
lean_ctor_set(v___x_658_, 0, v___x_654_);
v___x_680_ = v___x_658_;
goto v_reusejp_679_;
}
else
{
lean_object* v_reuseFailAlloc_682_; 
v_reuseFailAlloc_682_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_682_, 0, v___x_654_);
lean_ctor_set(v_reuseFailAlloc_682_, 1, v_tail_653_);
v___x_680_ = v_reuseFailAlloc_682_;
goto v_reusejp_679_;
}
v_reusejp_679_:
{
lean_object* v___x_681_; 
v___x_681_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(v___x_680_);
lean_dec_ref(v___x_680_);
v___y_618_ = v___x_681_;
goto v___jp_617_;
}
}
}
}
}
else
{
lean_object* v___x_686_; 
v___x_686_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(v___x_651_);
lean_dec(v___x_651_);
v___y_618_ = v___x_686_;
goto v___jp_617_;
}
}
else
{
lean_object* v___x_687_; lean_object* v___x_689_; 
lean_dec(v_a_639_);
lean_dec_ref(v_val_615_);
lean_dec(v_a_611_);
lean_dec(v_a_610_);
lean_dec(v_fst_608_);
lean_dec_ref(v_val_607_);
v___x_687_ = lean_box(0);
if (v_isShared_642_ == 0)
{
lean_ctor_set(v___x_641_, 0, v___x_687_);
v___x_689_ = v___x_641_;
goto v_reusejp_688_;
}
else
{
lean_object* v_reuseFailAlloc_690_; 
v_reuseFailAlloc_690_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_690_, 0, v___x_687_);
v___x_689_ = v_reuseFailAlloc_690_;
goto v_reusejp_688_;
}
v_reusejp_688_:
{
return v___x_689_;
}
}
}
}
else
{
lean_object* v_a_692_; lean_object* v___x_694_; uint8_t v_isShared_695_; uint8_t v_isSharedCheck_699_; 
lean_dec_ref(v_val_615_);
lean_dec(v_a_611_);
lean_dec(v_a_610_);
lean_dec(v_fst_608_);
lean_dec_ref(v_val_607_);
v_a_692_ = lean_ctor_get(v___x_638_, 0);
v_isSharedCheck_699_ = !lean_is_exclusive(v___x_638_);
if (v_isSharedCheck_699_ == 0)
{
v___x_694_ = v___x_638_;
v_isShared_695_ = v_isSharedCheck_699_;
goto v_resetjp_693_;
}
else
{
lean_inc(v_a_692_);
lean_dec(v___x_638_);
v___x_694_ = lean_box(0);
v_isShared_695_ = v_isSharedCheck_699_;
goto v_resetjp_693_;
}
v_resetjp_693_:
{
lean_object* v___x_697_; 
if (v_isShared_695_ == 0)
{
v___x_697_ = v___x_694_;
goto v_reusejp_696_;
}
else
{
lean_object* v_reuseFailAlloc_698_; 
v_reuseFailAlloc_698_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_698_, 0, v_a_692_);
v___x_697_ = v_reuseFailAlloc_698_;
goto v_reusejp_696_;
}
v_reusejp_696_:
{
return v___x_697_;
}
}
}
v___jp_617_:
{
if (lean_obj_tag(v___y_618_) == 0)
{
lean_object* v_a_619_; lean_object* v___x_621_; uint8_t v_isShared_622_; uint8_t v_isSharedCheck_628_; 
v_a_619_ = lean_ctor_get(v___y_618_, 0);
v_isSharedCheck_628_ = !lean_is_exclusive(v___y_618_);
if (v_isSharedCheck_628_ == 0)
{
v___x_621_ = v___y_618_;
v_isShared_622_ = v_isSharedCheck_628_;
goto v_resetjp_620_;
}
else
{
lean_inc(v_a_619_);
lean_dec(v___y_618_);
v___x_621_ = lean_box(0);
v_isShared_622_ = v_isSharedCheck_628_;
goto v_resetjp_620_;
}
v_resetjp_620_:
{
if (lean_obj_tag(v_a_619_) == 0)
{
lean_object* v_a_623_; lean_object* v___x_625_; 
lean_dec_ref(v_val_615_);
lean_dec(v_a_611_);
lean_dec(v_a_610_);
lean_dec(v_fst_608_);
lean_dec_ref(v_val_607_);
v_a_623_ = lean_ctor_get(v_a_619_, 0);
lean_inc(v_a_623_);
lean_dec_ref_known(v_a_619_, 1);
if (v_isShared_622_ == 0)
{
lean_ctor_set(v___x_621_, 0, v_a_623_);
v___x_625_ = v___x_621_;
goto v_reusejp_624_;
}
else
{
lean_object* v_reuseFailAlloc_626_; 
v_reuseFailAlloc_626_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_626_, 0, v_a_623_);
v___x_625_ = v_reuseFailAlloc_626_;
goto v_reusejp_624_;
}
v_reusejp_624_:
{
return v___x_625_;
}
}
else
{
lean_dec_ref_known(v_a_619_, 1);
lean_del_object(v___x_621_);
goto _start;
}
}
}
else
{
lean_object* v_a_629_; lean_object* v___x_631_; uint8_t v_isShared_632_; uint8_t v_isSharedCheck_636_; 
lean_dec_ref(v_val_615_);
lean_dec(v_a_611_);
lean_dec(v_a_610_);
lean_dec(v_fst_608_);
lean_dec_ref(v_val_607_);
v_a_629_ = lean_ctor_get(v___y_618_, 0);
v_isSharedCheck_636_ = !lean_is_exclusive(v___y_618_);
if (v_isSharedCheck_636_ == 0)
{
v___x_631_ = v___y_618_;
v_isShared_632_ = v_isSharedCheck_636_;
goto v_resetjp_630_;
}
else
{
lean_inc(v_a_629_);
lean_dec(v___y_618_);
v___x_631_ = lean_box(0);
v_isShared_632_ = v_isSharedCheck_636_;
goto v_resetjp_630_;
}
v_resetjp_630_:
{
lean_object* v___x_634_; 
if (v_isShared_632_ == 0)
{
v___x_634_ = v___x_631_;
goto v_reusejp_633_;
}
else
{
lean_object* v_reuseFailAlloc_635_; 
v_reuseFailAlloc_635_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_635_, 0, v_a_629_);
v___x_634_ = v_reuseFailAlloc_635_;
goto v_reusejp_633_;
}
v_reusejp_633_:
{
return v___x_634_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg___boxed(lean_object* v_val_700_, lean_object* v_fst_701_, lean_object* v_snd_702_, lean_object* v_a_703_, lean_object* v_a_704_, lean_object* v_a_705_, lean_object* v_a_706_, lean_object* v_a_707_, lean_object* v_val_708_, lean_object* v___y_709_){
_start:
{
lean_object* v_res_710_; 
v_res_710_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg(v_val_700_, v_fst_701_, v_snd_702_, v_a_703_, v_a_704_, v_a_705_, v_a_706_, v_a_707_, v_val_708_);
lean_dec(v_a_707_);
lean_dec(v_a_706_);
lean_dec(v_a_705_);
lean_dec(v_snd_702_);
return v_res_710_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg(lean_object* v_val_711_, lean_object* v_fst_712_, lean_object* v_snd_713_, lean_object* v_a_714_, lean_object* v_a_715_, lean_object* v_a_716_, lean_object* v_a_717_, lean_object* v_a_718_, lean_object* v_val_719_){
_start:
{
lean_object* v___y_722_; lean_object* v_getLine_741_; lean_object* v___x_742_; 
v_getLine_741_ = lean_ctor_get(v_val_711_, 3);
lean_inc_ref(v_getLine_741_);
v___x_742_ = lean_apply_1(v_getLine_741_, lean_box(0));
if (lean_obj_tag(v___x_742_) == 0)
{
lean_object* v_a_743_; lean_object* v___x_745_; uint8_t v_isShared_746_; uint8_t v_isSharedCheck_795_; 
v_a_743_ = lean_ctor_get(v___x_742_, 0);
v_isSharedCheck_795_ = !lean_is_exclusive(v___x_742_);
if (v_isSharedCheck_795_ == 0)
{
v___x_745_ = v___x_742_;
v_isShared_746_ = v_isSharedCheck_795_;
goto v_resetjp_744_;
}
else
{
lean_inc(v_a_743_);
lean_dec(v___x_742_);
v___x_745_ = lean_box(0);
v_isShared_746_ = v_isSharedCheck_795_;
goto v_resetjp_744_;
}
v_resetjp_744_:
{
lean_object* v___x_747_; lean_object* v___x_748_; uint8_t v___x_749_; 
v___x_747_ = lean_string_utf8_byte_size(v_a_743_);
v___x_748_ = lean_unsigned_to_nat(0u);
v___x_749_ = lean_nat_dec_eq(v___x_747_, v___x_748_);
if (v___x_749_ == 0)
{
lean_object* v___x_750_; lean_object* v___x_751_; lean_object* v___x_752_; lean_object* v___x_753_; lean_object* v___x_754_; lean_object* v___x_755_; 
lean_del_object(v___x_745_);
v___x_750_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_750_, 0, v_a_743_);
lean_ctor_set(v___x_750_, 1, v___x_748_);
lean_ctor_set(v___x_750_, 2, v___x_747_);
v___x_751_ = l_String_Slice_trimAscii(v___x_750_);
v___x_752_ = l_String_Slice_toString(v___x_751_);
lean_dec_ref(v___x_751_);
v___x_753_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_readReply___closed__2));
v___x_754_ = lean_box(0);
v___x_755_ = l_String_splitOnAux(v___x_752_, v___x_753_, v___x_748_, v___x_748_, v___x_748_, v___x_754_);
lean_dec_ref(v___x_752_);
if (lean_obj_tag(v___x_755_) == 1)
{
lean_object* v_head_756_; lean_object* v_tail_757_; lean_object* v___x_758_; uint8_t v___x_759_; 
v_head_756_ = lean_ctor_get(v___x_755_, 0);
lean_inc(v_head_756_);
v_tail_757_ = lean_ctor_get(v___x_755_, 1);
lean_inc(v_tail_757_);
v___x_758_ = ((lean_object*)(lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg___closed__0));
v___x_759_ = lean_string_dec_eq(v_head_756_, v___x_758_);
lean_dec(v_head_756_);
if (v___x_759_ == 0)
{
lean_object* v___x_760_; 
lean_dec(v_tail_757_);
v___x_760_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(v___x_755_);
lean_dec_ref_known(v___x_755_, 2);
v___y_722_ = v___x_760_;
goto v___jp_721_;
}
else
{
lean_object* v___x_762_; uint8_t v_isShared_763_; uint8_t v_isSharedCheck_787_; 
v_isSharedCheck_787_ = !lean_is_exclusive(v___x_755_);
if (v_isSharedCheck_787_ == 0)
{
lean_object* v_unused_788_; lean_object* v_unused_789_; 
v_unused_788_ = lean_ctor_get(v___x_755_, 1);
lean_dec(v_unused_788_);
v_unused_789_ = lean_ctor_get(v___x_755_, 0);
lean_dec(v_unused_789_);
v___x_762_ = v___x_755_;
v_isShared_763_ = v_isSharedCheck_787_;
goto v_resetjp_761_;
}
else
{
lean_dec(v___x_755_);
v___x_762_ = lean_box(0);
v_isShared_763_ = v_isSharedCheck_787_;
goto v_resetjp_761_;
}
v_resetjp_761_:
{
if (lean_obj_tag(v_tail_757_) == 1)
{
lean_object* v_tail_764_; 
v_tail_764_ = lean_ctor_get(v_tail_757_, 1);
if (lean_obj_tag(v_tail_764_) == 0)
{
lean_object* v_head_765_; lean_object* v___x_766_; 
lean_del_object(v___x_762_);
v_head_765_ = lean_ctor_get(v_tail_757_, 0);
lean_inc(v_head_765_);
lean_dec_ref_known(v_tail_757_, 2);
v___x_766_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate(v_fst_712_, v_head_765_);
if (lean_obj_tag(v___x_766_) == 0)
{
lean_object* v_a_767_; lean_object* v___x_768_; lean_object* v___x_769_; 
v_a_767_ = lean_ctor_get(v___x_766_, 0);
lean_inc(v_a_767_);
lean_dec_ref_known(v___x_766_, 1);
lean_inc(v_fst_712_);
v___x_768_ = lp_agiBlueprint_FullFrontier_f2Decode(v_fst_712_, v_snd_713_, v_a_714_, v_a_715_, v_a_716_, v_a_717_, v_a_718_, v_a_767_);
lean_inc(v_a_715_);
lean_inc(v_a_714_);
lean_inc_ref(v_val_719_);
lean_inc_ref(v_val_711_);
v___x_769_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve(v_fst_712_, v_val_711_, v_val_719_, v_a_767_, v_a_714_, v_a_715_, v___x_768_);
lean_dec(v_a_767_);
if (lean_obj_tag(v___x_769_) == 0)
{
lean_object* v___x_770_; 
lean_dec_ref_known(v___x_769_, 1);
v___x_770_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg(v_val_711_, v_fst_712_, v_snd_713_, v_a_714_, v_a_715_, v_a_716_, v_a_717_, v_a_718_, v_val_719_);
return v___x_770_;
}
else
{
lean_dec_ref(v_val_719_);
lean_dec(v_a_715_);
lean_dec(v_a_714_);
lean_dec(v_fst_712_);
lean_dec_ref(v_val_711_);
return v___x_769_;
}
}
else
{
lean_object* v_a_771_; lean_object* v___x_773_; uint8_t v_isShared_774_; uint8_t v_isSharedCheck_778_; 
lean_dec_ref(v_val_719_);
lean_dec(v_a_715_);
lean_dec(v_a_714_);
lean_dec(v_fst_712_);
lean_dec_ref(v_val_711_);
v_a_771_ = lean_ctor_get(v___x_766_, 0);
v_isSharedCheck_778_ = !lean_is_exclusive(v___x_766_);
if (v_isSharedCheck_778_ == 0)
{
v___x_773_ = v___x_766_;
v_isShared_774_ = v_isSharedCheck_778_;
goto v_resetjp_772_;
}
else
{
lean_inc(v_a_771_);
lean_dec(v___x_766_);
v___x_773_ = lean_box(0);
v_isShared_774_ = v_isSharedCheck_778_;
goto v_resetjp_772_;
}
v_resetjp_772_:
{
lean_object* v___x_776_; 
if (v_isShared_774_ == 0)
{
v___x_776_ = v___x_773_;
goto v_reusejp_775_;
}
else
{
lean_object* v_reuseFailAlloc_777_; 
v_reuseFailAlloc_777_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_777_, 0, v_a_771_);
v___x_776_ = v_reuseFailAlloc_777_;
goto v_reusejp_775_;
}
v_reusejp_775_:
{
return v___x_776_;
}
}
}
}
else
{
lean_object* v___x_780_; 
if (v_isShared_763_ == 0)
{
lean_ctor_set(v___x_762_, 0, v___x_758_);
v___x_780_ = v___x_762_;
goto v_reusejp_779_;
}
else
{
lean_object* v_reuseFailAlloc_782_; 
v_reuseFailAlloc_782_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_782_, 0, v___x_758_);
lean_ctor_set(v_reuseFailAlloc_782_, 1, v_tail_757_);
v___x_780_ = v_reuseFailAlloc_782_;
goto v_reusejp_779_;
}
v_reusejp_779_:
{
lean_object* v___x_781_; 
v___x_781_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(v___x_780_);
lean_dec_ref(v___x_780_);
v___y_722_ = v___x_781_;
goto v___jp_721_;
}
}
}
else
{
lean_object* v___x_784_; 
if (v_isShared_763_ == 0)
{
lean_ctor_set(v___x_762_, 0, v___x_758_);
v___x_784_ = v___x_762_;
goto v_reusejp_783_;
}
else
{
lean_object* v_reuseFailAlloc_786_; 
v_reuseFailAlloc_786_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_786_, 0, v___x_758_);
lean_ctor_set(v_reuseFailAlloc_786_, 1, v_tail_757_);
v___x_784_ = v_reuseFailAlloc_786_;
goto v_reusejp_783_;
}
v_reusejp_783_:
{
lean_object* v___x_785_; 
v___x_785_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(v___x_784_);
lean_dec_ref(v___x_784_);
v___y_722_ = v___x_785_;
goto v___jp_721_;
}
}
}
}
}
else
{
lean_object* v___x_790_; 
v___x_790_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___lam__0(v___x_755_);
lean_dec(v___x_755_);
v___y_722_ = v___x_790_;
goto v___jp_721_;
}
}
else
{
lean_object* v___x_791_; lean_object* v___x_793_; 
lean_dec(v_a_743_);
lean_dec_ref(v_val_719_);
lean_dec(v_a_715_);
lean_dec(v_a_714_);
lean_dec(v_fst_712_);
lean_dec_ref(v_val_711_);
v___x_791_ = lean_box(0);
if (v_isShared_746_ == 0)
{
lean_ctor_set(v___x_745_, 0, v___x_791_);
v___x_793_ = v___x_745_;
goto v_reusejp_792_;
}
else
{
lean_object* v_reuseFailAlloc_794_; 
v_reuseFailAlloc_794_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_794_, 0, v___x_791_);
v___x_793_ = v_reuseFailAlloc_794_;
goto v_reusejp_792_;
}
v_reusejp_792_:
{
return v___x_793_;
}
}
}
}
else
{
lean_object* v_a_796_; lean_object* v___x_798_; uint8_t v_isShared_799_; uint8_t v_isSharedCheck_803_; 
lean_dec_ref(v_val_719_);
lean_dec(v_a_715_);
lean_dec(v_a_714_);
lean_dec(v_fst_712_);
lean_dec_ref(v_val_711_);
v_a_796_ = lean_ctor_get(v___x_742_, 0);
v_isSharedCheck_803_ = !lean_is_exclusive(v___x_742_);
if (v_isSharedCheck_803_ == 0)
{
v___x_798_ = v___x_742_;
v_isShared_799_ = v_isSharedCheck_803_;
goto v_resetjp_797_;
}
else
{
lean_inc(v_a_796_);
lean_dec(v___x_742_);
v___x_798_ = lean_box(0);
v_isShared_799_ = v_isSharedCheck_803_;
goto v_resetjp_797_;
}
v_resetjp_797_:
{
lean_object* v___x_801_; 
if (v_isShared_799_ == 0)
{
v___x_801_ = v___x_798_;
goto v_reusejp_800_;
}
else
{
lean_object* v_reuseFailAlloc_802_; 
v_reuseFailAlloc_802_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_802_, 0, v_a_796_);
v___x_801_ = v_reuseFailAlloc_802_;
goto v_reusejp_800_;
}
v_reusejp_800_:
{
return v___x_801_;
}
}
}
v___jp_721_:
{
if (lean_obj_tag(v___y_722_) == 0)
{
lean_object* v_a_723_; lean_object* v___x_725_; uint8_t v_isShared_726_; uint8_t v_isSharedCheck_732_; 
v_a_723_ = lean_ctor_get(v___y_722_, 0);
v_isSharedCheck_732_ = !lean_is_exclusive(v___y_722_);
if (v_isSharedCheck_732_ == 0)
{
v___x_725_ = v___y_722_;
v_isShared_726_ = v_isSharedCheck_732_;
goto v_resetjp_724_;
}
else
{
lean_inc(v_a_723_);
lean_dec(v___y_722_);
v___x_725_ = lean_box(0);
v_isShared_726_ = v_isSharedCheck_732_;
goto v_resetjp_724_;
}
v_resetjp_724_:
{
if (lean_obj_tag(v_a_723_) == 0)
{
lean_object* v_a_727_; lean_object* v___x_729_; 
lean_dec_ref(v_val_719_);
lean_dec(v_a_715_);
lean_dec(v_a_714_);
lean_dec(v_fst_712_);
lean_dec_ref(v_val_711_);
v_a_727_ = lean_ctor_get(v_a_723_, 0);
lean_inc(v_a_727_);
lean_dec_ref_known(v_a_723_, 1);
if (v_isShared_726_ == 0)
{
lean_ctor_set(v___x_725_, 0, v_a_727_);
v___x_729_ = v___x_725_;
goto v_reusejp_728_;
}
else
{
lean_object* v_reuseFailAlloc_730_; 
v_reuseFailAlloc_730_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_730_, 0, v_a_727_);
v___x_729_ = v_reuseFailAlloc_730_;
goto v_reusejp_728_;
}
v_reusejp_728_:
{
return v___x_729_;
}
}
else
{
lean_object* v___x_731_; 
lean_dec_ref_known(v_a_723_, 1);
lean_del_object(v___x_725_);
v___x_731_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg(v_val_711_, v_fst_712_, v_snd_713_, v_a_714_, v_a_715_, v_a_716_, v_a_717_, v_a_718_, v_val_719_);
return v___x_731_;
}
}
}
else
{
lean_object* v_a_733_; lean_object* v___x_735_; uint8_t v_isShared_736_; uint8_t v_isSharedCheck_740_; 
lean_dec_ref(v_val_719_);
lean_dec(v_a_715_);
lean_dec(v_a_714_);
lean_dec(v_fst_712_);
lean_dec_ref(v_val_711_);
v_a_733_ = lean_ctor_get(v___y_722_, 0);
v_isSharedCheck_740_ = !lean_is_exclusive(v___y_722_);
if (v_isSharedCheck_740_ == 0)
{
v___x_735_ = v___y_722_;
v_isShared_736_ = v_isSharedCheck_740_;
goto v_resetjp_734_;
}
else
{
lean_inc(v_a_733_);
lean_dec(v___y_722_);
v___x_735_ = lean_box(0);
v_isShared_736_ = v_isSharedCheck_740_;
goto v_resetjp_734_;
}
v_resetjp_734_:
{
lean_object* v___x_738_; 
if (v_isShared_736_ == 0)
{
v___x_738_ = v___x_735_;
goto v_reusejp_737_;
}
else
{
lean_object* v_reuseFailAlloc_739_; 
v_reuseFailAlloc_739_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_739_, 0, v_a_733_);
v___x_738_ = v_reuseFailAlloc_739_;
goto v_reusejp_737_;
}
v_reusejp_737_:
{
return v___x_738_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg___boxed(lean_object* v_val_804_, lean_object* v_fst_805_, lean_object* v_snd_806_, lean_object* v_a_807_, lean_object* v_a_808_, lean_object* v_a_809_, lean_object* v_a_810_, lean_object* v_a_811_, lean_object* v_val_812_, lean_object* v___y_813_){
_start:
{
lean_object* v_res_814_; 
v_res_814_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg(v_val_804_, v_fst_805_, v_snd_806_, v_a_807_, v_a_808_, v_a_809_, v_a_810_, v_a_811_, v_val_812_);
lean_dec(v_a_811_);
lean_dec(v_a_810_);
lean_dec(v_a_809_);
lean_dec(v_snd_806_);
return v_res_814_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query(lean_object* v_width_822_, lean_object* v_budget_823_, lean_object* v_maxReads_824_, lean_object* v_maxErasures_825_, lean_object* v_unitPrice_826_, lean_object* v_wrongPenalty_827_, lean_object* v_path_828_, lean_object* v_goalArg_829_){
_start:
{
lean_object* v___x_831_; 
v___x_831_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions(v_width_822_, v_budget_823_);
if (lean_obj_tag(v___x_831_) == 0)
{
lean_object* v_a_832_; lean_object* v_fst_833_; lean_object* v_snd_834_; lean_object* v___x_835_; lean_object* v___x_836_; 
v_a_832_ = lean_ctor_get(v___x_831_, 0);
lean_inc(v_a_832_);
lean_dec_ref_known(v___x_831_, 1);
v_fst_833_ = lean_ctor_get(v_a_832_, 0);
lean_inc(v_fst_833_);
v_snd_834_ = lean_ctor_get(v_a_832_, 1);
lean_inc(v_snd_834_);
lean_dec(v_a_832_);
v___x_835_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__0));
v___x_836_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(v___x_835_, v_maxReads_824_);
if (lean_obj_tag(v___x_836_) == 0)
{
lean_object* v_a_837_; lean_object* v___x_839_; uint8_t v_isShared_840_; uint8_t v_isSharedCheck_915_; 
v_a_837_ = lean_ctor_get(v___x_836_, 0);
v_isSharedCheck_915_ = !lean_is_exclusive(v___x_836_);
if (v_isSharedCheck_915_ == 0)
{
v___x_839_ = v___x_836_;
v_isShared_840_ = v_isSharedCheck_915_;
goto v_resetjp_838_;
}
else
{
lean_inc(v_a_837_);
lean_dec(v___x_836_);
v___x_839_ = lean_box(0);
v_isShared_840_ = v_isSharedCheck_915_;
goto v_resetjp_838_;
}
v_resetjp_838_:
{
lean_object* v___x_841_; uint8_t v___x_842_; 
v___x_841_ = lean_unsigned_to_nat(4096u);
v___x_842_ = lean_nat_dec_lt(v___x_841_, v_a_837_);
if (v___x_842_ == 0)
{
lean_object* v___x_843_; lean_object* v___x_844_; 
lean_del_object(v___x_839_);
v___x_843_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__1));
v___x_844_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(v___x_843_, v_maxErasures_825_);
if (lean_obj_tag(v___x_844_) == 0)
{
lean_object* v_a_845_; lean_object* v___x_846_; lean_object* v___x_847_; 
v_a_845_ = lean_ctor_get(v___x_844_, 0);
lean_inc(v_a_845_);
lean_dec_ref_known(v___x_844_, 1);
v___x_846_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__2));
v___x_847_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(v___x_846_, v_unitPrice_826_);
if (lean_obj_tag(v___x_847_) == 0)
{
lean_object* v_a_848_; lean_object* v___x_849_; lean_object* v___x_850_; 
v_a_848_ = lean_ctor_get(v___x_847_, 0);
lean_inc(v_a_848_);
lean_dec_ref_known(v___x_847_, 1);
v___x_849_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__3));
v___x_850_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(v___x_849_, v_wrongPenalty_827_);
if (lean_obj_tag(v___x_850_) == 0)
{
lean_object* v_a_851_; lean_object* v___x_852_; 
v_a_851_ = lean_ctor_get(v___x_850_, 0);
lean_inc(v_a_851_);
lean_dec_ref_known(v___x_850_, 1);
v___x_852_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_load(v_snd_834_, v_path_828_);
if (lean_obj_tag(v___x_852_) == 0)
{
lean_object* v_a_853_; lean_object* v___x_854_; lean_object* v___x_855_; 
v_a_853_ = lean_ctor_get(v___x_852_, 0);
lean_inc(v_a_853_);
lean_dec_ref_known(v___x_852_, 1);
v___x_854_ = lean_get_stdin();
v___x_855_ = lean_get_stdout();
if (lean_obj_tag(v_goalArg_829_) == 0)
{
lean_object* v___x_856_; 
v___x_856_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg(v___x_854_, v_fst_833_, v_snd_834_, v_a_837_, v_a_845_, v_a_848_, v_a_851_, v_a_853_, v___x_855_);
lean_dec(v_a_853_);
lean_dec(v_a_851_);
lean_dec(v_a_848_);
lean_dec(v_snd_834_);
if (lean_obj_tag(v___x_856_) == 0)
{
lean_object* v___x_858_; uint8_t v_isShared_859_; uint8_t v_isSharedCheck_864_; 
v_isSharedCheck_864_ = !lean_is_exclusive(v___x_856_);
if (v_isSharedCheck_864_ == 0)
{
lean_object* v_unused_865_; 
v_unused_865_ = lean_ctor_get(v___x_856_, 0);
lean_dec(v_unused_865_);
v___x_858_ = v___x_856_;
v_isShared_859_ = v_isSharedCheck_864_;
goto v_resetjp_857_;
}
else
{
lean_dec(v___x_856_);
v___x_858_ = lean_box(0);
v_isShared_859_ = v_isSharedCheck_864_;
goto v_resetjp_857_;
}
v_resetjp_857_:
{
lean_object* v___x_860_; lean_object* v___x_862_; 
v___x_860_ = lean_box(0);
if (v_isShared_859_ == 0)
{
lean_ctor_set(v___x_858_, 0, v___x_860_);
v___x_862_ = v___x_858_;
goto v_reusejp_861_;
}
else
{
lean_object* v_reuseFailAlloc_863_; 
v_reuseFailAlloc_863_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_863_, 0, v___x_860_);
v___x_862_ = v_reuseFailAlloc_863_;
goto v_reusejp_861_;
}
v_reusejp_861_:
{
return v___x_862_;
}
}
}
else
{
return v___x_856_;
}
}
else
{
lean_object* v_val_866_; lean_object* v___x_867_; 
v_val_866_ = lean_ctor_get(v_goalArg_829_, 0);
lean_inc(v_val_866_);
lean_dec_ref_known(v_goalArg_829_, 1);
v___x_867_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_coordinate(v_fst_833_, v_val_866_);
if (lean_obj_tag(v___x_867_) == 0)
{
lean_object* v_a_868_; lean_object* v___x_869_; lean_object* v___x_870_; 
v_a_868_ = lean_ctor_get(v___x_867_, 0);
lean_inc(v_a_868_);
lean_dec_ref_known(v___x_867_, 1);
lean_inc(v_fst_833_);
v___x_869_ = lp_agiBlueprint_FullFrontier_f2Decode(v_fst_833_, v_snd_834_, v_a_837_, v_a_845_, v_a_848_, v_a_851_, v_a_853_, v_a_868_);
lean_dec(v_a_853_);
lean_dec(v_a_851_);
lean_dec(v_a_848_);
lean_dec(v_snd_834_);
v___x_870_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_serve(v_fst_833_, v___x_854_, v___x_855_, v_a_868_, v_a_837_, v_a_845_, v___x_869_);
lean_dec(v_a_868_);
lean_dec(v_fst_833_);
return v___x_870_;
}
else
{
lean_object* v_a_871_; lean_object* v___x_873_; uint8_t v_isShared_874_; uint8_t v_isSharedCheck_878_; 
lean_dec_ref(v___x_855_);
lean_dec_ref(v___x_854_);
lean_dec(v_a_853_);
lean_dec(v_a_851_);
lean_dec(v_a_848_);
lean_dec(v_a_845_);
lean_dec(v_a_837_);
lean_dec(v_snd_834_);
lean_dec(v_fst_833_);
v_a_871_ = lean_ctor_get(v___x_867_, 0);
v_isSharedCheck_878_ = !lean_is_exclusive(v___x_867_);
if (v_isSharedCheck_878_ == 0)
{
v___x_873_ = v___x_867_;
v_isShared_874_ = v_isSharedCheck_878_;
goto v_resetjp_872_;
}
else
{
lean_inc(v_a_871_);
lean_dec(v___x_867_);
v___x_873_ = lean_box(0);
v_isShared_874_ = v_isSharedCheck_878_;
goto v_resetjp_872_;
}
v_resetjp_872_:
{
lean_object* v___x_876_; 
if (v_isShared_874_ == 0)
{
v___x_876_ = v___x_873_;
goto v_reusejp_875_;
}
else
{
lean_object* v_reuseFailAlloc_877_; 
v_reuseFailAlloc_877_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_877_, 0, v_a_871_);
v___x_876_ = v_reuseFailAlloc_877_;
goto v_reusejp_875_;
}
v_reusejp_875_:
{
return v___x_876_;
}
}
}
}
}
else
{
lean_object* v_a_879_; lean_object* v___x_881_; uint8_t v_isShared_882_; uint8_t v_isSharedCheck_886_; 
lean_dec(v_a_851_);
lean_dec(v_a_848_);
lean_dec(v_a_845_);
lean_dec(v_a_837_);
lean_dec(v_snd_834_);
lean_dec(v_fst_833_);
lean_dec(v_goalArg_829_);
v_a_879_ = lean_ctor_get(v___x_852_, 0);
v_isSharedCheck_886_ = !lean_is_exclusive(v___x_852_);
if (v_isSharedCheck_886_ == 0)
{
v___x_881_ = v___x_852_;
v_isShared_882_ = v_isSharedCheck_886_;
goto v_resetjp_880_;
}
else
{
lean_inc(v_a_879_);
lean_dec(v___x_852_);
v___x_881_ = lean_box(0);
v_isShared_882_ = v_isSharedCheck_886_;
goto v_resetjp_880_;
}
v_resetjp_880_:
{
lean_object* v___x_884_; 
if (v_isShared_882_ == 0)
{
v___x_884_ = v___x_881_;
goto v_reusejp_883_;
}
else
{
lean_object* v_reuseFailAlloc_885_; 
v_reuseFailAlloc_885_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_885_, 0, v_a_879_);
v___x_884_ = v_reuseFailAlloc_885_;
goto v_reusejp_883_;
}
v_reusejp_883_:
{
return v___x_884_;
}
}
}
}
else
{
lean_object* v_a_887_; lean_object* v___x_889_; uint8_t v_isShared_890_; uint8_t v_isSharedCheck_894_; 
lean_dec(v_a_848_);
lean_dec(v_a_845_);
lean_dec(v_a_837_);
lean_dec(v_snd_834_);
lean_dec(v_fst_833_);
lean_dec(v_goalArg_829_);
v_a_887_ = lean_ctor_get(v___x_850_, 0);
v_isSharedCheck_894_ = !lean_is_exclusive(v___x_850_);
if (v_isSharedCheck_894_ == 0)
{
v___x_889_ = v___x_850_;
v_isShared_890_ = v_isSharedCheck_894_;
goto v_resetjp_888_;
}
else
{
lean_inc(v_a_887_);
lean_dec(v___x_850_);
v___x_889_ = lean_box(0);
v_isShared_890_ = v_isSharedCheck_894_;
goto v_resetjp_888_;
}
v_resetjp_888_:
{
lean_object* v___x_892_; 
if (v_isShared_890_ == 0)
{
v___x_892_ = v___x_889_;
goto v_reusejp_891_;
}
else
{
lean_object* v_reuseFailAlloc_893_; 
v_reuseFailAlloc_893_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_893_, 0, v_a_887_);
v___x_892_ = v_reuseFailAlloc_893_;
goto v_reusejp_891_;
}
v_reusejp_891_:
{
return v___x_892_;
}
}
}
}
else
{
lean_object* v_a_895_; lean_object* v___x_897_; uint8_t v_isShared_898_; uint8_t v_isSharedCheck_902_; 
lean_dec(v_a_845_);
lean_dec(v_a_837_);
lean_dec(v_snd_834_);
lean_dec(v_fst_833_);
lean_dec(v_goalArg_829_);
lean_dec_ref(v_wrongPenalty_827_);
v_a_895_ = lean_ctor_get(v___x_847_, 0);
v_isSharedCheck_902_ = !lean_is_exclusive(v___x_847_);
if (v_isSharedCheck_902_ == 0)
{
v___x_897_ = v___x_847_;
v_isShared_898_ = v_isSharedCheck_902_;
goto v_resetjp_896_;
}
else
{
lean_inc(v_a_895_);
lean_dec(v___x_847_);
v___x_897_ = lean_box(0);
v_isShared_898_ = v_isSharedCheck_902_;
goto v_resetjp_896_;
}
v_resetjp_896_:
{
lean_object* v___x_900_; 
if (v_isShared_898_ == 0)
{
v___x_900_ = v___x_897_;
goto v_reusejp_899_;
}
else
{
lean_object* v_reuseFailAlloc_901_; 
v_reuseFailAlloc_901_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_901_, 0, v_a_895_);
v___x_900_ = v_reuseFailAlloc_901_;
goto v_reusejp_899_;
}
v_reusejp_899_:
{
return v___x_900_;
}
}
}
}
else
{
lean_object* v_a_903_; lean_object* v___x_905_; uint8_t v_isShared_906_; uint8_t v_isSharedCheck_910_; 
lean_dec(v_a_837_);
lean_dec(v_snd_834_);
lean_dec(v_fst_833_);
lean_dec(v_goalArg_829_);
lean_dec_ref(v_wrongPenalty_827_);
lean_dec_ref(v_unitPrice_826_);
v_a_903_ = lean_ctor_get(v___x_844_, 0);
v_isSharedCheck_910_ = !lean_is_exclusive(v___x_844_);
if (v_isSharedCheck_910_ == 0)
{
v___x_905_ = v___x_844_;
v_isShared_906_ = v_isSharedCheck_910_;
goto v_resetjp_904_;
}
else
{
lean_inc(v_a_903_);
lean_dec(v___x_844_);
v___x_905_ = lean_box(0);
v_isShared_906_ = v_isSharedCheck_910_;
goto v_resetjp_904_;
}
v_resetjp_904_:
{
lean_object* v___x_908_; 
if (v_isShared_906_ == 0)
{
v___x_908_ = v___x_905_;
goto v_reusejp_907_;
}
else
{
lean_object* v_reuseFailAlloc_909_; 
v_reuseFailAlloc_909_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_909_, 0, v_a_903_);
v___x_908_ = v_reuseFailAlloc_909_;
goto v_reusejp_907_;
}
v_reusejp_907_:
{
return v___x_908_;
}
}
}
}
else
{
lean_object* v___x_911_; lean_object* v___x_913_; 
lean_dec(v_a_837_);
lean_dec(v_snd_834_);
lean_dec(v_fst_833_);
lean_dec(v_goalArg_829_);
lean_dec_ref(v_wrongPenalty_827_);
lean_dec_ref(v_unitPrice_826_);
lean_dec_ref(v_maxErasures_825_);
v___x_911_ = ((lean_object*)(lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___closed__5));
if (v_isShared_840_ == 0)
{
lean_ctor_set_tag(v___x_839_, 1);
lean_ctor_set(v___x_839_, 0, v___x_911_);
v___x_913_ = v___x_839_;
goto v_reusejp_912_;
}
else
{
lean_object* v_reuseFailAlloc_914_; 
v_reuseFailAlloc_914_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_914_, 0, v___x_911_);
v___x_913_ = v_reuseFailAlloc_914_;
goto v_reusejp_912_;
}
v_reusejp_912_:
{
return v___x_913_;
}
}
}
}
else
{
lean_object* v_a_916_; lean_object* v___x_918_; uint8_t v_isShared_919_; uint8_t v_isSharedCheck_923_; 
lean_dec(v_snd_834_);
lean_dec(v_fst_833_);
lean_dec(v_goalArg_829_);
lean_dec_ref(v_wrongPenalty_827_);
lean_dec_ref(v_unitPrice_826_);
lean_dec_ref(v_maxErasures_825_);
v_a_916_ = lean_ctor_get(v___x_836_, 0);
v_isSharedCheck_923_ = !lean_is_exclusive(v___x_836_);
if (v_isSharedCheck_923_ == 0)
{
v___x_918_ = v___x_836_;
v_isShared_919_ = v_isSharedCheck_923_;
goto v_resetjp_917_;
}
else
{
lean_inc(v_a_916_);
lean_dec(v___x_836_);
v___x_918_ = lean_box(0);
v_isShared_919_ = v_isSharedCheck_923_;
goto v_resetjp_917_;
}
v_resetjp_917_:
{
lean_object* v___x_921_; 
if (v_isShared_919_ == 0)
{
v___x_921_ = v___x_918_;
goto v_reusejp_920_;
}
else
{
lean_object* v_reuseFailAlloc_922_; 
v_reuseFailAlloc_922_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_922_, 0, v_a_916_);
v___x_921_ = v_reuseFailAlloc_922_;
goto v_reusejp_920_;
}
v_reusejp_920_:
{
return v___x_921_;
}
}
}
}
else
{
lean_object* v_a_924_; lean_object* v___x_926_; uint8_t v_isShared_927_; uint8_t v_isSharedCheck_931_; 
lean_dec(v_goalArg_829_);
lean_dec_ref(v_wrongPenalty_827_);
lean_dec_ref(v_unitPrice_826_);
lean_dec_ref(v_maxErasures_825_);
lean_dec_ref(v_maxReads_824_);
v_a_924_ = lean_ctor_get(v___x_831_, 0);
v_isSharedCheck_931_ = !lean_is_exclusive(v___x_831_);
if (v_isSharedCheck_931_ == 0)
{
v___x_926_ = v___x_831_;
v_isShared_927_ = v_isSharedCheck_931_;
goto v_resetjp_925_;
}
else
{
lean_inc(v_a_924_);
lean_dec(v___x_831_);
v___x_926_ = lean_box(0);
v_isShared_927_ = v_isSharedCheck_931_;
goto v_resetjp_925_;
}
v_resetjp_925_:
{
lean_object* v___x_929_; 
if (v_isShared_927_ == 0)
{
v___x_929_ = v___x_926_;
goto v_reusejp_928_;
}
else
{
lean_object* v_reuseFailAlloc_930_; 
v_reuseFailAlloc_930_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_930_, 0, v_a_924_);
v___x_929_ = v_reuseFailAlloc_930_;
goto v_reusejp_928_;
}
v_reusejp_928_:
{
return v___x_929_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query___boxed(lean_object* v_width_932_, lean_object* v_budget_933_, lean_object* v_maxReads_934_, lean_object* v_maxErasures_935_, lean_object* v_unitPrice_936_, lean_object* v_wrongPenalty_937_, lean_object* v_path_938_, lean_object* v_goalArg_939_, lean_object* v_a_940_){
_start:
{
lean_object* v_res_941_; 
v_res_941_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query(v_width_932_, v_budget_933_, v_maxReads_934_, v_maxErasures_935_, v_unitPrice_936_, v_wrongPenalty_937_, v_path_938_, v_goalArg_939_);
lean_dec_ref(v_path_938_);
return v_res_941_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0(lean_object* v_val_942_, lean_object* v_fst_943_, lean_object* v_snd_944_, lean_object* v_a_945_, lean_object* v_a_946_, lean_object* v_a_947_, lean_object* v_a_948_, lean_object* v_a_949_, lean_object* v_val_950_, lean_object* v_inst_951_, lean_object* v_a_952_){
_start:
{
lean_object* v___x_954_; 
v___x_954_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___redArg(v_val_942_, v_fst_943_, v_snd_944_, v_a_945_, v_a_946_, v_a_947_, v_a_948_, v_a_949_, v_val_950_);
return v___x_954_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0___boxed(lean_object* v_val_955_, lean_object* v_fst_956_, lean_object* v_snd_957_, lean_object* v_a_958_, lean_object* v_a_959_, lean_object* v_a_960_, lean_object* v_a_961_, lean_object* v_a_962_, lean_object* v_val_963_, lean_object* v_inst_964_, lean_object* v_a_965_, lean_object* v___y_966_){
_start:
{
lean_object* v_res_967_; 
v_res_967_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0(v_val_955_, v_fst_956_, v_snd_957_, v_a_958_, v_a_959_, v_a_960_, v_a_961_, v_a_962_, v_val_963_, v_inst_964_, v_a_965_);
lean_dec(v_a_962_);
lean_dec(v_a_961_);
lean_dec(v_a_960_);
lean_dec(v_snd_957_);
return v_res_967_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0(lean_object* v_val_968_, lean_object* v_fst_969_, lean_object* v_snd_970_, lean_object* v_a_971_, lean_object* v_a_972_, lean_object* v_a_973_, lean_object* v_a_974_, lean_object* v_a_975_, lean_object* v_val_976_, lean_object* v_inst_977_, lean_object* v_a_978_){
_start:
{
lean_object* v___x_980_; 
v___x_980_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___redArg(v_val_968_, v_fst_969_, v_snd_970_, v_a_971_, v_a_972_, v_a_973_, v_a_974_, v_a_975_, v_val_976_);
return v___x_980_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0___boxed(lean_object* v_val_981_, lean_object* v_fst_982_, lean_object* v_snd_983_, lean_object* v_a_984_, lean_object* v_a_985_, lean_object* v_a_986_, lean_object* v_a_987_, lean_object* v_a_988_, lean_object* v_val_989_, lean_object* v_inst_990_, lean_object* v_a_991_, lean_object* v___y_992_){
_start:
{
lean_object* v_res_993_; 
v_res_993_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00__private_F2OnlineMain_0__F2OnlineMain_query_spec__0_spec__0(v_val_981_, v_fst_982_, v_snd_983_, v_a_984_, v_a_985_, v_a_986_, v_a_987_, v_a_988_, v_val_989_, v_inst_990_, v_a_991_);
lean_dec(v_a_988_);
lean_dec(v_a_987_);
lean_dec(v_a_986_);
lean_dec(v_snd_983_);
return v_res_993_;
}
}
LEAN_EXPORT lean_object* _lean_main(lean_object* v_args_1001_){
_start:
{
if (lean_obj_tag(v_args_1001_) == 1)
{
lean_object* v_head_1006_; lean_object* v_tail_1007_; lean_object* v___x_1008_; uint8_t v___x_1009_; 
v_head_1006_ = lean_ctor_get(v_args_1001_, 0);
lean_inc(v_head_1006_);
v_tail_1007_ = lean_ctor_get(v_args_1001_, 1);
lean_inc(v_tail_1007_);
lean_dec_ref_known(v_args_1001_, 2);
v___x_1008_ = ((lean_object*)(lp_agiBlueprint_main___closed__2));
v___x_1009_ = lean_string_dec_eq(v_head_1006_, v___x_1008_);
if (v___x_1009_ == 0)
{
lean_object* v___x_1010_; uint8_t v___x_1011_; 
v___x_1010_ = ((lean_object*)(lp_agiBlueprint_main___closed__3));
v___x_1011_ = lean_string_dec_eq(v_head_1006_, v___x_1010_);
if (v___x_1011_ == 0)
{
lean_object* v___x_1012_; uint8_t v___x_1013_; 
v___x_1012_ = ((lean_object*)(lp_agiBlueprint_main___closed__4));
v___x_1013_ = lean_string_dec_eq(v_head_1006_, v___x_1012_);
lean_dec(v_head_1006_);
if (v___x_1013_ == 0)
{
lean_dec(v_tail_1007_);
goto v___jp_1003_;
}
else
{
if (lean_obj_tag(v_tail_1007_) == 1)
{
lean_object* v_tail_1014_; 
v_tail_1014_ = lean_ctor_get(v_tail_1007_, 1);
lean_inc(v_tail_1014_);
if (lean_obj_tag(v_tail_1014_) == 1)
{
lean_object* v_tail_1015_; 
v_tail_1015_ = lean_ctor_get(v_tail_1014_, 1);
lean_inc(v_tail_1015_);
if (lean_obj_tag(v_tail_1015_) == 1)
{
lean_object* v_tail_1016_; 
v_tail_1016_ = lean_ctor_get(v_tail_1015_, 1);
lean_inc(v_tail_1016_);
if (lean_obj_tag(v_tail_1016_) == 1)
{
lean_object* v_tail_1017_; 
v_tail_1017_ = lean_ctor_get(v_tail_1016_, 1);
lean_inc(v_tail_1017_);
if (lean_obj_tag(v_tail_1017_) == 1)
{
lean_object* v_tail_1018_; 
v_tail_1018_ = lean_ctor_get(v_tail_1017_, 1);
lean_inc(v_tail_1018_);
if (lean_obj_tag(v_tail_1018_) == 1)
{
lean_object* v_tail_1019_; 
v_tail_1019_ = lean_ctor_get(v_tail_1018_, 1);
lean_inc(v_tail_1019_);
if (lean_obj_tag(v_tail_1019_) == 1)
{
lean_object* v_tail_1020_; 
v_tail_1020_ = lean_ctor_get(v_tail_1019_, 1);
if (lean_obj_tag(v_tail_1020_) == 0)
{
lean_object* v_head_1021_; lean_object* v_head_1022_; lean_object* v_head_1023_; lean_object* v_head_1024_; lean_object* v_head_1025_; lean_object* v_head_1026_; lean_object* v_head_1027_; lean_object* v___x_1028_; lean_object* v___x_1029_; 
v_head_1021_ = lean_ctor_get(v_tail_1007_, 0);
lean_inc(v_head_1021_);
lean_dec_ref_known(v_tail_1007_, 2);
v_head_1022_ = lean_ctor_get(v_tail_1014_, 0);
lean_inc(v_head_1022_);
lean_dec_ref_known(v_tail_1014_, 2);
v_head_1023_ = lean_ctor_get(v_tail_1015_, 0);
lean_inc(v_head_1023_);
lean_dec_ref_known(v_tail_1015_, 2);
v_head_1024_ = lean_ctor_get(v_tail_1016_, 0);
lean_inc(v_head_1024_);
lean_dec_ref_known(v_tail_1016_, 2);
v_head_1025_ = lean_ctor_get(v_tail_1017_, 0);
lean_inc(v_head_1025_);
lean_dec_ref_known(v_tail_1017_, 2);
v_head_1026_ = lean_ctor_get(v_tail_1018_, 0);
lean_inc(v_head_1026_);
lean_dec_ref_known(v_tail_1018_, 2);
v_head_1027_ = lean_ctor_get(v_tail_1019_, 0);
lean_inc(v_head_1027_);
lean_dec_ref_known(v_tail_1019_, 2);
v___x_1028_ = lean_box(0);
v___x_1029_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query(v_head_1021_, v_head_1022_, v_head_1023_, v_head_1024_, v_head_1025_, v_head_1026_, v_head_1027_, v___x_1028_);
lean_dec(v_head_1027_);
return v___x_1029_;
}
else
{
lean_dec_ref_known(v_tail_1019_, 2);
lean_dec_ref_known(v_tail_1018_, 2);
lean_dec_ref_known(v_tail_1017_, 2);
lean_dec_ref_known(v_tail_1016_, 2);
lean_dec_ref_known(v_tail_1015_, 2);
lean_dec_ref_known(v_tail_1014_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1019_);
lean_dec_ref_known(v_tail_1018_, 2);
lean_dec_ref_known(v_tail_1017_, 2);
lean_dec_ref_known(v_tail_1016_, 2);
lean_dec_ref_known(v_tail_1015_, 2);
lean_dec_ref_known(v_tail_1014_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1018_);
lean_dec_ref_known(v_tail_1017_, 2);
lean_dec_ref_known(v_tail_1016_, 2);
lean_dec_ref_known(v_tail_1015_, 2);
lean_dec_ref_known(v_tail_1014_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1017_);
lean_dec_ref_known(v_tail_1016_, 2);
lean_dec_ref_known(v_tail_1015_, 2);
lean_dec_ref_known(v_tail_1014_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1016_);
lean_dec_ref_known(v_tail_1015_, 2);
lean_dec_ref_known(v_tail_1014_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec_ref_known(v_tail_1014_, 2);
lean_dec(v_tail_1015_);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec_ref_known(v_tail_1007_, 2);
lean_dec(v_tail_1014_);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1007_);
goto v___jp_1003_;
}
}
}
else
{
lean_dec(v_head_1006_);
if (lean_obj_tag(v_tail_1007_) == 1)
{
lean_object* v_tail_1030_; 
v_tail_1030_ = lean_ctor_get(v_tail_1007_, 1);
lean_inc(v_tail_1030_);
if (lean_obj_tag(v_tail_1030_) == 1)
{
lean_object* v_tail_1031_; 
v_tail_1031_ = lean_ctor_get(v_tail_1030_, 1);
lean_inc(v_tail_1031_);
if (lean_obj_tag(v_tail_1031_) == 1)
{
lean_object* v_tail_1032_; 
v_tail_1032_ = lean_ctor_get(v_tail_1031_, 1);
lean_inc(v_tail_1032_);
if (lean_obj_tag(v_tail_1032_) == 1)
{
lean_object* v_tail_1033_; 
v_tail_1033_ = lean_ctor_get(v_tail_1032_, 1);
lean_inc(v_tail_1033_);
if (lean_obj_tag(v_tail_1033_) == 1)
{
lean_object* v_tail_1034_; 
v_tail_1034_ = lean_ctor_get(v_tail_1033_, 1);
lean_inc(v_tail_1034_);
if (lean_obj_tag(v_tail_1034_) == 1)
{
lean_object* v_tail_1035_; 
v_tail_1035_ = lean_ctor_get(v_tail_1034_, 1);
lean_inc(v_tail_1035_);
if (lean_obj_tag(v_tail_1035_) == 1)
{
lean_object* v_tail_1036_; 
v_tail_1036_ = lean_ctor_get(v_tail_1035_, 1);
lean_inc(v_tail_1036_);
if (lean_obj_tag(v_tail_1036_) == 1)
{
lean_object* v_tail_1037_; 
v_tail_1037_ = lean_ctor_get(v_tail_1036_, 1);
if (lean_obj_tag(v_tail_1037_) == 0)
{
lean_object* v_head_1038_; lean_object* v_head_1039_; lean_object* v_head_1040_; lean_object* v_head_1041_; lean_object* v_head_1042_; lean_object* v_head_1043_; lean_object* v_head_1044_; lean_object* v_head_1045_; lean_object* v___x_1046_; lean_object* v___x_1047_; 
v_head_1038_ = lean_ctor_get(v_tail_1007_, 0);
lean_inc(v_head_1038_);
lean_dec_ref_known(v_tail_1007_, 2);
v_head_1039_ = lean_ctor_get(v_tail_1030_, 0);
lean_inc(v_head_1039_);
lean_dec_ref_known(v_tail_1030_, 2);
v_head_1040_ = lean_ctor_get(v_tail_1031_, 0);
lean_inc(v_head_1040_);
lean_dec_ref_known(v_tail_1031_, 2);
v_head_1041_ = lean_ctor_get(v_tail_1032_, 0);
lean_inc(v_head_1041_);
lean_dec_ref_known(v_tail_1032_, 2);
v_head_1042_ = lean_ctor_get(v_tail_1033_, 0);
lean_inc(v_head_1042_);
lean_dec_ref_known(v_tail_1033_, 2);
v_head_1043_ = lean_ctor_get(v_tail_1034_, 0);
lean_inc(v_head_1043_);
lean_dec_ref_known(v_tail_1034_, 2);
v_head_1044_ = lean_ctor_get(v_tail_1035_, 0);
lean_inc(v_head_1044_);
lean_dec_ref_known(v_tail_1035_, 2);
v_head_1045_ = lean_ctor_get(v_tail_1036_, 0);
lean_inc(v_head_1045_);
lean_dec_ref_known(v_tail_1036_, 2);
v___x_1046_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1046_, 0, v_head_1044_);
v___x_1047_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_query(v_head_1038_, v_head_1039_, v_head_1040_, v_head_1041_, v_head_1042_, v_head_1043_, v_head_1045_, v___x_1046_);
lean_dec(v_head_1045_);
return v___x_1047_;
}
else
{
lean_dec_ref_known(v_tail_1036_, 2);
lean_dec_ref_known(v_tail_1035_, 2);
lean_dec_ref_known(v_tail_1034_, 2);
lean_dec_ref_known(v_tail_1033_, 2);
lean_dec_ref_known(v_tail_1032_, 2);
lean_dec_ref_known(v_tail_1031_, 2);
lean_dec_ref_known(v_tail_1030_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec_ref_known(v_tail_1035_, 2);
lean_dec(v_tail_1036_);
lean_dec_ref_known(v_tail_1034_, 2);
lean_dec_ref_known(v_tail_1033_, 2);
lean_dec_ref_known(v_tail_1032_, 2);
lean_dec_ref_known(v_tail_1031_, 2);
lean_dec_ref_known(v_tail_1030_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec_ref_known(v_tail_1034_, 2);
lean_dec(v_tail_1035_);
lean_dec_ref_known(v_tail_1033_, 2);
lean_dec_ref_known(v_tail_1032_, 2);
lean_dec_ref_known(v_tail_1031_, 2);
lean_dec_ref_known(v_tail_1030_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1034_);
lean_dec_ref_known(v_tail_1033_, 2);
lean_dec_ref_known(v_tail_1032_, 2);
lean_dec_ref_known(v_tail_1031_, 2);
lean_dec_ref_known(v_tail_1030_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec_ref_known(v_tail_1032_, 2);
lean_dec(v_tail_1033_);
lean_dec_ref_known(v_tail_1031_, 2);
lean_dec_ref_known(v_tail_1030_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec_ref_known(v_tail_1031_, 2);
lean_dec(v_tail_1032_);
lean_dec_ref_known(v_tail_1030_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1031_);
lean_dec_ref_known(v_tail_1030_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1030_);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1007_);
goto v___jp_1003_;
}
}
}
else
{
lean_dec(v_head_1006_);
if (lean_obj_tag(v_tail_1007_) == 1)
{
lean_object* v_tail_1048_; 
v_tail_1048_ = lean_ctor_get(v_tail_1007_, 1);
lean_inc(v_tail_1048_);
if (lean_obj_tag(v_tail_1048_) == 1)
{
lean_object* v_tail_1049_; 
v_tail_1049_ = lean_ctor_get(v_tail_1048_, 1);
lean_inc(v_tail_1049_);
if (lean_obj_tag(v_tail_1049_) == 1)
{
lean_object* v_tail_1050_; 
v_tail_1050_ = lean_ctor_get(v_tail_1049_, 1);
lean_inc(v_tail_1050_);
if (lean_obj_tag(v_tail_1050_) == 1)
{
lean_object* v_tail_1051_; 
v_tail_1051_ = lean_ctor_get(v_tail_1050_, 1);
lean_inc(v_tail_1051_);
if (lean_obj_tag(v_tail_1051_) == 1)
{
lean_object* v_tail_1052_; 
v_tail_1052_ = lean_ctor_get(v_tail_1051_, 1);
if (lean_obj_tag(v_tail_1052_) == 0)
{
lean_object* v_head_1053_; lean_object* v_head_1054_; lean_object* v_head_1055_; lean_object* v_head_1056_; lean_object* v_head_1057_; lean_object* v___x_1058_; 
v_head_1053_ = lean_ctor_get(v_tail_1007_, 0);
lean_inc(v_head_1053_);
lean_dec_ref_known(v_tail_1007_, 2);
v_head_1054_ = lean_ctor_get(v_tail_1048_, 0);
lean_inc(v_head_1054_);
lean_dec_ref_known(v_tail_1048_, 2);
v_head_1055_ = lean_ctor_get(v_tail_1049_, 0);
lean_inc(v_head_1055_);
lean_dec_ref_known(v_tail_1049_, 2);
v_head_1056_ = lean_ctor_get(v_tail_1050_, 0);
lean_inc(v_head_1056_);
lean_dec_ref_known(v_tail_1050_, 2);
v_head_1057_ = lean_ctor_get(v_tail_1051_, 0);
lean_inc(v_head_1057_);
lean_dec_ref_known(v_tail_1051_, 2);
v___x_1058_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_dimensions(v_head_1053_, v_head_1054_);
if (lean_obj_tag(v___x_1058_) == 0)
{
lean_object* v_a_1059_; lean_object* v_fst_1060_; lean_object* v_snd_1061_; lean_object* v___x_1062_; lean_object* v___x_1063_; 
v_a_1059_ = lean_ctor_get(v___x_1058_, 0);
lean_inc(v_a_1059_);
lean_dec_ref_known(v___x_1058_, 1);
v_fst_1060_ = lean_ctor_get(v_a_1059_, 0);
lean_inc(v_fst_1060_);
v_snd_1061_ = lean_ctor_get(v_a_1059_, 1);
lean_inc(v_snd_1061_);
lean_dec(v_a_1059_);
v___x_1062_ = ((lean_object*)(lp_agiBlueprint_main___closed__5));
v___x_1063_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_natField(v___x_1062_, v_head_1055_);
if (lean_obj_tag(v___x_1063_) == 0)
{
lean_object* v_a_1064_; lean_object* v___x_1065_; 
v_a_1064_ = lean_ctor_get(v___x_1063_, 0);
lean_inc(v_a_1064_);
lean_dec_ref_known(v___x_1063_, 1);
v___x_1065_ = lp_agiBlueprint___private_F2OnlineMain_0__F2OnlineMain_ingest(v_fst_1060_, v_snd_1061_, v_a_1064_, v_head_1056_, v_head_1057_);
lean_dec(v_head_1056_);
lean_dec(v_snd_1061_);
lean_dec(v_fst_1060_);
return v___x_1065_;
}
else
{
lean_object* v_a_1066_; lean_object* v___x_1068_; uint8_t v_isShared_1069_; uint8_t v_isSharedCheck_1073_; 
lean_dec(v_snd_1061_);
lean_dec(v_fst_1060_);
lean_dec(v_head_1057_);
lean_dec(v_head_1056_);
v_a_1066_ = lean_ctor_get(v___x_1063_, 0);
v_isSharedCheck_1073_ = !lean_is_exclusive(v___x_1063_);
if (v_isSharedCheck_1073_ == 0)
{
v___x_1068_ = v___x_1063_;
v_isShared_1069_ = v_isSharedCheck_1073_;
goto v_resetjp_1067_;
}
else
{
lean_inc(v_a_1066_);
lean_dec(v___x_1063_);
v___x_1068_ = lean_box(0);
v_isShared_1069_ = v_isSharedCheck_1073_;
goto v_resetjp_1067_;
}
v_resetjp_1067_:
{
lean_object* v___x_1071_; 
if (v_isShared_1069_ == 0)
{
v___x_1071_ = v___x_1068_;
goto v_reusejp_1070_;
}
else
{
lean_object* v_reuseFailAlloc_1072_; 
v_reuseFailAlloc_1072_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1072_, 0, v_a_1066_);
v___x_1071_ = v_reuseFailAlloc_1072_;
goto v_reusejp_1070_;
}
v_reusejp_1070_:
{
return v___x_1071_;
}
}
}
}
else
{
lean_object* v_a_1074_; lean_object* v___x_1076_; uint8_t v_isShared_1077_; uint8_t v_isSharedCheck_1081_; 
lean_dec(v_head_1057_);
lean_dec(v_head_1056_);
lean_dec(v_head_1055_);
v_a_1074_ = lean_ctor_get(v___x_1058_, 0);
v_isSharedCheck_1081_ = !lean_is_exclusive(v___x_1058_);
if (v_isSharedCheck_1081_ == 0)
{
v___x_1076_ = v___x_1058_;
v_isShared_1077_ = v_isSharedCheck_1081_;
goto v_resetjp_1075_;
}
else
{
lean_inc(v_a_1074_);
lean_dec(v___x_1058_);
v___x_1076_ = lean_box(0);
v_isShared_1077_ = v_isSharedCheck_1081_;
goto v_resetjp_1075_;
}
v_resetjp_1075_:
{
lean_object* v___x_1079_; 
if (v_isShared_1077_ == 0)
{
v___x_1079_ = v___x_1076_;
goto v_reusejp_1078_;
}
else
{
lean_object* v_reuseFailAlloc_1080_; 
v_reuseFailAlloc_1080_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1080_, 0, v_a_1074_);
v___x_1079_ = v_reuseFailAlloc_1080_;
goto v_reusejp_1078_;
}
v_reusejp_1078_:
{
return v___x_1079_;
}
}
}
}
else
{
lean_dec_ref_known(v_tail_1051_, 2);
lean_dec_ref_known(v_tail_1050_, 2);
lean_dec_ref_known(v_tail_1049_, 2);
lean_dec_ref_known(v_tail_1048_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1051_);
lean_dec_ref_known(v_tail_1050_, 2);
lean_dec_ref_known(v_tail_1049_, 2);
lean_dec_ref_known(v_tail_1048_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec_ref_known(v_tail_1049_, 2);
lean_dec(v_tail_1050_);
lean_dec_ref_known(v_tail_1048_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1049_);
lean_dec_ref_known(v_tail_1048_, 2);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1048_);
lean_dec_ref_known(v_tail_1007_, 2);
goto v___jp_1003_;
}
}
else
{
lean_dec(v_tail_1007_);
goto v___jp_1003_;
}
}
}
else
{
lean_dec(v_args_1001_);
goto v___jp_1003_;
}
v___jp_1003_:
{
lean_object* v___x_1004_; lean_object* v___x_1005_; 
v___x_1004_ = ((lean_object*)(lp_agiBlueprint_main___closed__1));
v___x_1005_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1005_, 0, v___x_1004_);
return v___x_1005_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object* v_args_1082_, lean_object* v_a_1083_){
_start:
{
lean_object* v_res_1084_; 
v_res_1084_ = _lean_main(v_args_1082_);
return v_res_1084_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F2OnlineSketch(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F2OnlineMain(uint8_t builtin) {
lean_object * res;
if (_G_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_initialized = true;
lean_initialize_runtime_module();
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_agiBlueprint_F2OnlineSketch(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
char ** lean_setup_args(int argc, char ** argv);
#if defined(WIN32) || defined(_WIN32)
#include <windows.h>
#endif
lean_object* run_main(int argc, char ** argv) {
    lean_object* in = lean_box(0);
    int i = argc;
    while (i > 1) {
      lean_object* n;
      i--;
      n = lean_alloc_ctor(1,2,0); lean_ctor_set(n, 0, lean_mk_string(argv[i])); lean_ctor_set(n, 1, in);
      in = n;
    }
    return _lean_main(in);
}
int main(int argc, char ** argv) {
#if defined(WIN32) || defined(_WIN32)
  SetErrorMode(SEM_FAILCRITICALERRORS);
  SetConsoleOutputCP(CP_UTF8);
#endif
  lean_object* res;
  argv = lean_setup_args(argc, argv);
  res = initialize_agiBlueprint_F2OnlineMain(1 /* builtin */);
  lean_io_mark_end_initialization();
  if (lean_io_result_is_ok(res)) {
    lean_dec_ref(res);
    lean_init_task_manager();
    res = lean_run_main(&run_main, argc, argv);
  }
  lean_finalize_task_manager();
  if (lean_io_result_is_ok(res)) {
    int ret = 0;
    lean_dec_ref(res);
    return ret;
  } else {
    lean_io_result_show_error(res);
    lean_dec_ref(res);
    return 1;
  }
}
#ifdef __cplusplus
}
#endif
