// Lean compiler output
// Module: F4PolicyMain
// Imports: public import Init public meta import Init public import F4Target public import Lean.Data.Json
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
lean_object* lp_agiBlueprint_F4Grounding_reserve___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_answerCell___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_bestAction___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_robustRisk___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
lean_object* l_List_foldl___at___00List_max_x3f___at___00Std_Sat_CNF_Clause_maxLiteral_spec__1_spec__1(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* l_Lean_Json_pretty(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
lean_object* l_Lean_Json_getNat_x3f(lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_Lean_Name_mkStr2(lean_object*, lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* l_IO_FS_Stream_putStrLn(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_Lean_Json_parse(lean_object*);
lean_object* l_Lean_Json_getObjValD(lean_object*, lean_object*);
lean_object* l_Array_instInhabited(lean_object*);
lean_object* lean_array_get_borrowed(lean_object*, lean_object*, lean_object*);
lean_object* l_List_range(lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(lean_object*, lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l_Lean_JsonNumber_fromNat(lean_object*);
lean_object* lean_array_mk(lean_object*);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* l_List_foldl___at___00Array_appendList_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* lean_get_stdin();
lean_object* lean_get_stdout();
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__4___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__5(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__5___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "expected JSON array, got '"};
static const lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0 = (const lean_object*)&lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0_value;
static const lean_string_object lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1 = (const lean_object*)&lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__2(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__2___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__3_spec__6(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__3(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__3___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13_spec__15___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13_spec__15___closed__0 = (const lean_object*)&lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13_spec__15___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13_spec__15(lean_object*);
static const lean_string_object lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "expected pair, got '"};
static const lean_object* lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13___closed__0 = (const lean_object*)&lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__14(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__14___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__11(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__11___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2___boxed(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "expected"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__0 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__0_value;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "F4PolicyMain"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__1 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "Request"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__2 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__3_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(150, 82, 110, 69, 187, 163, 102, 172)}};
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__3_value_aux_0),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__2_value),LEAN_SCALAR_PTR_LITERAL(154, 123, 186, 95, 6, 228, 104, 241)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__3 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__3_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__4;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__5 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__5_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(224, 71, 164, 120, 254, 151, 172, 142)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__7 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__7_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__8;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__9_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__9;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__11;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "losses"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__12 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__12_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__12_value),LEAN_SCALAR_PTR_LITERAL(57, 240, 2, 75, 165, 182, 173, 158)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__13 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__13_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__14_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__14;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__15_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__15;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__16_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__16;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "replies"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__17 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__17_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__17_value),LEAN_SCALAR_PTR_LITERAL(223, 74, 61, 141, 118, 205, 107, 109)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__18 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__18_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__19_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__19;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__20_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__20;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__21_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__21;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__22_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "prices"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__22 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__22_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__23_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__22_value),LEAN_SCALAR_PTR_LITERAL(217, 247, 220, 132, 82, 2, 152, 154)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__23 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__23_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__24_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__24;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__25_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__25;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__26_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__26;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__27_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "groups"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__27 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__27_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__28_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__27_value),LEAN_SCALAR_PTR_LITERAL(126, 44, 179, 85, 85, 167, 189, 166)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__28 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__28_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__29_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__29;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__30_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__30;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__31_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__31;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__32_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "legal"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__32 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__32_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__33_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__32_value),LEAN_SCALAR_PTR_LITERAL(109, 90, 101, 195, 160, 244, 2, 183)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__33 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__33_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__34_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__34;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__35_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__35;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__36_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__36;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__37_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "cap"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__37 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__37_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__38_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__37_value),LEAN_SCALAR_PTR_LITERAL(10, 65, 159, 197, 28, 108, 100, 1)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__38 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__38_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__39_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__39;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__40_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__40;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__41_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__41;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__42_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "erase"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__42 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__42_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__43_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__42_value),LEAN_SCALAR_PTR_LITERAL(35, 179, 138, 78, 244, 164, 53, 126)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__43 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__43_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__44_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__44;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__45_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__45;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__46_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__46;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__47_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "budget"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__47 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__47_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__48_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__47_value),LEAN_SCALAR_PTR_LITERAL(175, 180, 217, 61, 95, 145, 49, 125)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__48 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__48_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__49_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__49;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__50_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__50;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__51_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__51;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson(lean_object*);
static const lean_closure_object lp_agiBlueprint_F4PolicyMain_instFromJsonRequest___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest___closed__0 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Option_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__2(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1_spec__1_spec__2(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1_spec__1_spec__2___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_toJson___at___00Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1(lean_object*);
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "choice"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__0 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__0_value;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "passive"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__1 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "certificate"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__2 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__2_value;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "fallback"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__3 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__3_value;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "afterReply"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__4 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__4_value;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "candidates"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__5 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__5_value;
static const lean_array_object lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__6 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__6_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson(lean_object*);
static const lean_closure_object lp_agiBlueprint_F4PolicyMain_instToJsonAnswer___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer___closed__0 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instToJsonAnswer___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_instToJsonAnswer___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__7(lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__7___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__8(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__8___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__9(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__9___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__5___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4PolicyMain_evaluate_spec__5___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4PolicyMain_evaluate_spec__6___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__7___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4PolicyMain_evaluate_spec__2(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4PolicyMain_evaluate___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 42, .m_capacity = 42, .m_length = 41, .m_data = "invalid public observation or query table"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___closed__0 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_evaluate___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_evaluate___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4PolicyMain_evaluate___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___closed__1 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_evaluate___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4PolicyMain_evaluate___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 32, .m_capacity = 32, .m_length = 31, .m_data = "invalid world/action dimensions"};
static const lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___closed__2 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_evaluate___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_F4PolicyMain_evaluate___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4PolicyMain_evaluate___closed__2_value)}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___closed__3 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_evaluate___closed__3_value;
static lean_once_cell_t lp_agiBlueprint_F4PolicyMain_evaluate___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___closed__4;
static const lean_array_object lp_agiBlueprint_F4PolicyMain_evaluate___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___closed__5 = (const lean_object*)&lp_agiBlueprint_F4PolicyMain_evaluate___closed__5_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4PolicyMain_evaluate_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4PolicyMain_evaluate_spec__6(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__7(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_run();
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_run___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* _lean_main();
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__4(lean_object* v_j_1_, lean_object* v_k_2_){
_start:
{
lean_object* v___x_3_; lean_object* v___x_4_; 
v___x_3_ = l_Lean_Json_getObjValD(v_j_1_, v_k_2_);
v___x_4_ = l_Lean_Json_getNat_x3f(v___x_3_);
return v___x_4_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__4___boxed(lean_object* v_j_5_, lean_object* v_k_6_){
_start:
{
lean_object* v_res_7_; 
v_res_7_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__4(v_j_5_, v_k_6_);
lean_dec_ref(v_k_6_);
return v_res_7_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__5(size_t v_sz_8_, size_t v_i_9_, lean_object* v_bs_10_){
_start:
{
uint8_t v___x_11_; 
v___x_11_ = lean_usize_dec_lt(v_i_9_, v_sz_8_);
if (v___x_11_ == 0)
{
lean_object* v___x_12_; 
v___x_12_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_12_, 0, v_bs_10_);
return v___x_12_;
}
else
{
lean_object* v_v_13_; lean_object* v___x_14_; 
v_v_13_ = lean_array_uget_borrowed(v_bs_10_, v_i_9_);
lean_inc(v_v_13_);
v___x_14_ = l_Lean_Json_getNat_x3f(v_v_13_);
if (lean_obj_tag(v___x_14_) == 0)
{
lean_object* v_a_15_; lean_object* v___x_17_; uint8_t v_isShared_18_; uint8_t v_isSharedCheck_22_; 
lean_dec_ref(v_bs_10_);
v_a_15_ = lean_ctor_get(v___x_14_, 0);
v_isSharedCheck_22_ = !lean_is_exclusive(v___x_14_);
if (v_isSharedCheck_22_ == 0)
{
v___x_17_ = v___x_14_;
v_isShared_18_ = v_isSharedCheck_22_;
goto v_resetjp_16_;
}
else
{
lean_inc(v_a_15_);
lean_dec(v___x_14_);
v___x_17_ = lean_box(0);
v_isShared_18_ = v_isSharedCheck_22_;
goto v_resetjp_16_;
}
v_resetjp_16_:
{
lean_object* v___x_20_; 
if (v_isShared_18_ == 0)
{
v___x_20_ = v___x_17_;
goto v_reusejp_19_;
}
else
{
lean_object* v_reuseFailAlloc_21_; 
v_reuseFailAlloc_21_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_21_, 0, v_a_15_);
v___x_20_ = v_reuseFailAlloc_21_;
goto v_reusejp_19_;
}
v_reusejp_19_:
{
return v___x_20_;
}
}
}
else
{
lean_object* v_a_23_; lean_object* v___x_24_; lean_object* v_bs_x27_25_; size_t v___x_26_; size_t v___x_27_; lean_object* v___x_28_; 
v_a_23_ = lean_ctor_get(v___x_14_, 0);
lean_inc(v_a_23_);
lean_dec_ref_known(v___x_14_, 1);
v___x_24_ = lean_unsigned_to_nat(0u);
v_bs_x27_25_ = lean_array_uset(v_bs_10_, v_i_9_, v___x_24_);
v___x_26_ = ((size_t)1ULL);
v___x_27_ = lean_usize_add(v_i_9_, v___x_26_);
v___x_28_ = lean_array_uset(v_bs_x27_25_, v_i_9_, v_a_23_);
v_i_9_ = v___x_27_;
v_bs_10_ = v___x_28_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__5___boxed(lean_object* v_sz_30_, lean_object* v_i_31_, lean_object* v_bs_32_){
_start:
{
size_t v_sz_boxed_33_; size_t v_i_boxed_34_; lean_object* v_res_35_; 
v_sz_boxed_33_ = lean_unbox_usize(v_sz_30_);
lean_dec(v_sz_30_);
v_i_boxed_34_ = lean_unbox_usize(v_i_31_);
lean_dec(v_i_31_);
v_res_35_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__5(v_sz_boxed_33_, v_i_boxed_34_, v_bs_32_);
return v_res_35_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2(lean_object* v_x_38_){
_start:
{
if (lean_obj_tag(v_x_38_) == 4)
{
lean_object* v_elems_39_; size_t v_sz_40_; size_t v___x_41_; lean_object* v___x_42_; 
v_elems_39_ = lean_ctor_get(v_x_38_, 0);
lean_inc_ref(v_elems_39_);
lean_dec_ref_known(v_x_38_, 1);
v_sz_40_ = lean_array_size(v_elems_39_);
v___x_41_ = ((size_t)0ULL);
v___x_42_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__5(v_sz_40_, v___x_41_, v_elems_39_);
return v___x_42_;
}
else
{
lean_object* v___x_43_; lean_object* v___x_44_; lean_object* v___x_45_; lean_object* v___x_46_; lean_object* v___x_47_; lean_object* v___x_48_; lean_object* v___x_49_; 
v___x_43_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_44_ = lean_unsigned_to_nat(80u);
v___x_45_ = l_Lean_Json_pretty(v_x_38_, v___x_44_);
v___x_46_ = lean_string_append(v___x_43_, v___x_45_);
lean_dec_ref(v___x_45_);
v___x_47_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_48_ = lean_string_append(v___x_46_, v___x_47_);
v___x_49_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_49_, 0, v___x_48_);
return v___x_49_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__2(size_t v_sz_50_, size_t v_i_51_, lean_object* v_bs_52_){
_start:
{
uint8_t v___x_53_; 
v___x_53_ = lean_usize_dec_lt(v_i_51_, v_sz_50_);
if (v___x_53_ == 0)
{
lean_object* v___x_54_; 
v___x_54_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_54_, 0, v_bs_52_);
return v___x_54_;
}
else
{
lean_object* v_v_55_; lean_object* v___x_56_; 
v_v_55_ = lean_array_uget_borrowed(v_bs_52_, v_i_51_);
lean_inc(v_v_55_);
v___x_56_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2(v_v_55_);
if (lean_obj_tag(v___x_56_) == 0)
{
lean_object* v_a_57_; lean_object* v___x_59_; uint8_t v_isShared_60_; uint8_t v_isSharedCheck_64_; 
lean_dec_ref(v_bs_52_);
v_a_57_ = lean_ctor_get(v___x_56_, 0);
v_isSharedCheck_64_ = !lean_is_exclusive(v___x_56_);
if (v_isSharedCheck_64_ == 0)
{
v___x_59_ = v___x_56_;
v_isShared_60_ = v_isSharedCheck_64_;
goto v_resetjp_58_;
}
else
{
lean_inc(v_a_57_);
lean_dec(v___x_56_);
v___x_59_ = lean_box(0);
v_isShared_60_ = v_isSharedCheck_64_;
goto v_resetjp_58_;
}
v_resetjp_58_:
{
lean_object* v___x_62_; 
if (v_isShared_60_ == 0)
{
v___x_62_ = v___x_59_;
goto v_reusejp_61_;
}
else
{
lean_object* v_reuseFailAlloc_63_; 
v_reuseFailAlloc_63_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_63_, 0, v_a_57_);
v___x_62_ = v_reuseFailAlloc_63_;
goto v_reusejp_61_;
}
v_reusejp_61_:
{
return v___x_62_;
}
}
}
else
{
lean_object* v_a_65_; lean_object* v___x_66_; lean_object* v_bs_x27_67_; size_t v___x_68_; size_t v___x_69_; lean_object* v___x_70_; 
v_a_65_ = lean_ctor_get(v___x_56_, 0);
lean_inc(v_a_65_);
lean_dec_ref_known(v___x_56_, 1);
v___x_66_ = lean_unsigned_to_nat(0u);
v_bs_x27_67_ = lean_array_uset(v_bs_52_, v_i_51_, v___x_66_);
v___x_68_ = ((size_t)1ULL);
v___x_69_ = lean_usize_add(v_i_51_, v___x_68_);
v___x_70_ = lean_array_uset(v_bs_x27_67_, v_i_51_, v_a_65_);
v_i_51_ = v___x_69_;
v_bs_52_ = v___x_70_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__2___boxed(lean_object* v_sz_72_, lean_object* v_i_73_, lean_object* v_bs_74_){
_start:
{
size_t v_sz_boxed_75_; size_t v_i_boxed_76_; lean_object* v_res_77_; 
v_sz_boxed_75_ = lean_unbox_usize(v_sz_72_);
lean_dec(v_sz_72_);
v_i_boxed_76_ = lean_unbox_usize(v_i_73_);
lean_dec(v_i_73_);
v_res_77_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__2(v_sz_boxed_75_, v_i_boxed_76_, v_bs_74_);
return v_res_77_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0_spec__0(lean_object* v_x_78_){
_start:
{
if (lean_obj_tag(v_x_78_) == 4)
{
lean_object* v_elems_79_; size_t v_sz_80_; size_t v___x_81_; lean_object* v___x_82_; 
v_elems_79_ = lean_ctor_get(v_x_78_, 0);
lean_inc_ref(v_elems_79_);
lean_dec_ref_known(v_x_78_, 1);
v_sz_80_ = lean_array_size(v_elems_79_);
v___x_81_ = ((size_t)0ULL);
v___x_82_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__2(v_sz_80_, v___x_81_, v_elems_79_);
return v___x_82_;
}
else
{
lean_object* v___x_83_; lean_object* v___x_84_; lean_object* v___x_85_; lean_object* v___x_86_; lean_object* v___x_87_; lean_object* v___x_88_; lean_object* v___x_89_; 
v___x_83_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_84_ = lean_unsigned_to_nat(80u);
v___x_85_ = l_Lean_Json_pretty(v_x_78_, v___x_84_);
v___x_86_ = lean_string_append(v___x_83_, v___x_85_);
lean_dec_ref(v___x_85_);
v___x_87_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_88_ = lean_string_append(v___x_86_, v___x_87_);
v___x_89_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_89_, 0, v___x_88_);
return v___x_89_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0(lean_object* v_j_90_, lean_object* v_k_91_){
_start:
{
lean_object* v___x_92_; lean_object* v___x_93_; 
v___x_92_ = l_Lean_Json_getObjValD(v_j_90_, v_k_91_);
v___x_93_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0_spec__0(v___x_92_);
return v___x_93_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0___boxed(lean_object* v_j_94_, lean_object* v_k_95_){
_start:
{
lean_object* v_res_96_; 
v_res_96_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0(v_j_94_, v_k_95_);
lean_dec_ref(v_k_95_);
return v_res_96_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1(lean_object* v_j_97_, lean_object* v_k_98_){
_start:
{
lean_object* v___x_99_; lean_object* v___x_100_; 
v___x_99_ = l_Lean_Json_getObjValD(v_j_97_, v_k_98_);
v___x_100_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2(v___x_99_);
return v___x_100_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1___boxed(lean_object* v_j_101_, lean_object* v_k_102_){
_start:
{
lean_object* v_res_103_; 
v_res_103_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1(v_j_101_, v_k_102_);
lean_dec_ref(v_k_102_);
return v_res_103_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__3_spec__6(lean_object* v_j_104_){
_start:
{
lean_object* v___x_105_; 
v___x_105_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2(v_j_104_);
if (lean_obj_tag(v___x_105_) == 0)
{
lean_object* v_a_106_; lean_object* v___x_108_; uint8_t v_isShared_109_; uint8_t v_isSharedCheck_113_; 
v_a_106_ = lean_ctor_get(v___x_105_, 0);
v_isSharedCheck_113_ = !lean_is_exclusive(v___x_105_);
if (v_isSharedCheck_113_ == 0)
{
v___x_108_ = v___x_105_;
v_isShared_109_ = v_isSharedCheck_113_;
goto v_resetjp_107_;
}
else
{
lean_inc(v_a_106_);
lean_dec(v___x_105_);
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
v_reuseFailAlloc_112_ = lean_alloc_ctor(0, 1, 0);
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
else
{
lean_object* v_a_114_; lean_object* v___x_116_; uint8_t v_isShared_117_; uint8_t v_isSharedCheck_122_; 
v_a_114_ = lean_ctor_get(v___x_105_, 0);
v_isSharedCheck_122_ = !lean_is_exclusive(v___x_105_);
if (v_isSharedCheck_122_ == 0)
{
v___x_116_ = v___x_105_;
v_isShared_117_ = v_isSharedCheck_122_;
goto v_resetjp_115_;
}
else
{
lean_inc(v_a_114_);
lean_dec(v___x_105_);
v___x_116_ = lean_box(0);
v_isShared_117_ = v_isSharedCheck_122_;
goto v_resetjp_115_;
}
v_resetjp_115_:
{
lean_object* v___x_118_; lean_object* v___x_120_; 
v___x_118_ = lean_array_to_list(v_a_114_);
if (v_isShared_117_ == 0)
{
lean_ctor_set(v___x_116_, 0, v___x_118_);
v___x_120_ = v___x_116_;
goto v_reusejp_119_;
}
else
{
lean_object* v_reuseFailAlloc_121_; 
v_reuseFailAlloc_121_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_121_, 0, v___x_118_);
v___x_120_ = v_reuseFailAlloc_121_;
goto v_reusejp_119_;
}
v_reusejp_119_:
{
return v___x_120_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__3(lean_object* v_j_123_, lean_object* v_k_124_){
_start:
{
lean_object* v___x_125_; lean_object* v___x_126_; 
v___x_125_ = l_Lean_Json_getObjValD(v_j_123_, v_k_124_);
v___x_126_ = lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__3_spec__6(v___x_125_);
return v___x_126_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__3___boxed(lean_object* v_j_127_, lean_object* v_k_128_){
_start:
{
lean_object* v_res_129_; 
v_res_129_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__3(v_j_127_, v_k_128_);
lean_dec_ref(v_k_128_);
return v_res_129_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13_spec__15(lean_object* v_x_132_){
_start:
{
if (lean_obj_tag(v_x_132_) == 0)
{
lean_object* v___x_133_; 
v___x_133_ = ((lean_object*)(lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13_spec__15___closed__0));
return v___x_133_;
}
else
{
lean_object* v___x_134_; 
v___x_134_ = l_Lean_Json_getNat_x3f(v_x_132_);
if (lean_obj_tag(v___x_134_) == 0)
{
lean_object* v_a_135_; lean_object* v___x_137_; uint8_t v_isShared_138_; uint8_t v_isSharedCheck_142_; 
v_a_135_ = lean_ctor_get(v___x_134_, 0);
v_isSharedCheck_142_ = !lean_is_exclusive(v___x_134_);
if (v_isSharedCheck_142_ == 0)
{
v___x_137_ = v___x_134_;
v_isShared_138_ = v_isSharedCheck_142_;
goto v_resetjp_136_;
}
else
{
lean_inc(v_a_135_);
lean_dec(v___x_134_);
v___x_137_ = lean_box(0);
v_isShared_138_ = v_isSharedCheck_142_;
goto v_resetjp_136_;
}
v_resetjp_136_:
{
lean_object* v___x_140_; 
if (v_isShared_138_ == 0)
{
v___x_140_ = v___x_137_;
goto v_reusejp_139_;
}
else
{
lean_object* v_reuseFailAlloc_141_; 
v_reuseFailAlloc_141_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_141_, 0, v_a_135_);
v___x_140_ = v_reuseFailAlloc_141_;
goto v_reusejp_139_;
}
v_reusejp_139_:
{
return v___x_140_;
}
}
}
else
{
lean_object* v_a_143_; lean_object* v___x_145_; uint8_t v_isShared_146_; uint8_t v_isSharedCheck_151_; 
v_a_143_ = lean_ctor_get(v___x_134_, 0);
v_isSharedCheck_151_ = !lean_is_exclusive(v___x_134_);
if (v_isSharedCheck_151_ == 0)
{
v___x_145_ = v___x_134_;
v_isShared_146_ = v_isSharedCheck_151_;
goto v_resetjp_144_;
}
else
{
lean_inc(v_a_143_);
lean_dec(v___x_134_);
v___x_145_ = lean_box(0);
v_isShared_146_ = v_isSharedCheck_151_;
goto v_resetjp_144_;
}
v_resetjp_144_:
{
lean_object* v___x_147_; lean_object* v___x_149_; 
v___x_147_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_147_, 0, v_a_143_);
if (v_isShared_146_ == 0)
{
lean_ctor_set(v___x_145_, 0, v___x_147_);
v___x_149_ = v___x_145_;
goto v_reusejp_148_;
}
else
{
lean_object* v_reuseFailAlloc_150_; 
v_reuseFailAlloc_150_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_150_, 0, v___x_147_);
v___x_149_ = v_reuseFailAlloc_150_;
goto v_reusejp_148_;
}
v_reusejp_148_:
{
return v___x_149_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13(lean_object* v_x_153_){
_start:
{
lean_object* v_j_155_; 
if (lean_obj_tag(v_x_153_) == 4)
{
lean_object* v_elems_163_; lean_object* v___x_164_; lean_object* v___x_165_; uint8_t v___x_166_; 
v_elems_163_ = lean_ctor_get(v_x_153_, 0);
v___x_164_ = lean_array_get_size(v_elems_163_);
v___x_165_ = lean_unsigned_to_nat(2u);
v___x_166_ = lean_nat_dec_eq(v___x_164_, v___x_165_);
if (v___x_166_ == 0)
{
v_j_155_ = v_x_153_;
goto v___jp_154_;
}
else
{
lean_object* v___x_167_; lean_object* v___x_168_; lean_object* v___x_169_; 
lean_inc_ref(v_elems_163_);
lean_dec_ref_known(v_x_153_, 1);
v___x_167_ = lean_unsigned_to_nat(0u);
v___x_168_ = lean_array_fget_borrowed(v_elems_163_, v___x_167_);
lean_inc(v___x_168_);
v___x_169_ = l_Lean_Json_getNat_x3f(v___x_168_);
if (lean_obj_tag(v___x_169_) == 0)
{
lean_object* v_a_170_; lean_object* v___x_172_; uint8_t v_isShared_173_; uint8_t v_isSharedCheck_177_; 
lean_dec_ref(v_elems_163_);
v_a_170_ = lean_ctor_get(v___x_169_, 0);
v_isSharedCheck_177_ = !lean_is_exclusive(v___x_169_);
if (v_isSharedCheck_177_ == 0)
{
v___x_172_ = v___x_169_;
v_isShared_173_ = v_isSharedCheck_177_;
goto v_resetjp_171_;
}
else
{
lean_inc(v_a_170_);
lean_dec(v___x_169_);
v___x_172_ = lean_box(0);
v_isShared_173_ = v_isSharedCheck_177_;
goto v_resetjp_171_;
}
v_resetjp_171_:
{
lean_object* v___x_175_; 
if (v_isShared_173_ == 0)
{
v___x_175_ = v___x_172_;
goto v_reusejp_174_;
}
else
{
lean_object* v_reuseFailAlloc_176_; 
v_reuseFailAlloc_176_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_176_, 0, v_a_170_);
v___x_175_ = v_reuseFailAlloc_176_;
goto v_reusejp_174_;
}
v_reusejp_174_:
{
return v___x_175_;
}
}
}
else
{
lean_object* v_a_178_; lean_object* v___x_179_; lean_object* v___x_180_; lean_object* v___x_181_; 
v_a_178_ = lean_ctor_get(v___x_169_, 0);
lean_inc(v_a_178_);
lean_dec_ref_known(v___x_169_, 1);
v___x_179_ = lean_unsigned_to_nat(1u);
v___x_180_ = lean_array_fget(v_elems_163_, v___x_179_);
lean_dec_ref(v_elems_163_);
v___x_181_ = lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13_spec__15(v___x_180_);
if (lean_obj_tag(v___x_181_) == 0)
{
lean_object* v_a_182_; lean_object* v___x_184_; uint8_t v_isShared_185_; uint8_t v_isSharedCheck_189_; 
lean_dec(v_a_178_);
v_a_182_ = lean_ctor_get(v___x_181_, 0);
v_isSharedCheck_189_ = !lean_is_exclusive(v___x_181_);
if (v_isSharedCheck_189_ == 0)
{
v___x_184_ = v___x_181_;
v_isShared_185_ = v_isSharedCheck_189_;
goto v_resetjp_183_;
}
else
{
lean_inc(v_a_182_);
lean_dec(v___x_181_);
v___x_184_ = lean_box(0);
v_isShared_185_ = v_isSharedCheck_189_;
goto v_resetjp_183_;
}
v_resetjp_183_:
{
lean_object* v___x_187_; 
if (v_isShared_185_ == 0)
{
v___x_187_ = v___x_184_;
goto v_reusejp_186_;
}
else
{
lean_object* v_reuseFailAlloc_188_; 
v_reuseFailAlloc_188_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_188_, 0, v_a_182_);
v___x_187_ = v_reuseFailAlloc_188_;
goto v_reusejp_186_;
}
v_reusejp_186_:
{
return v___x_187_;
}
}
}
else
{
lean_object* v_a_190_; lean_object* v___x_192_; uint8_t v_isShared_193_; uint8_t v_isSharedCheck_198_; 
v_a_190_ = lean_ctor_get(v___x_181_, 0);
v_isSharedCheck_198_ = !lean_is_exclusive(v___x_181_);
if (v_isSharedCheck_198_ == 0)
{
v___x_192_ = v___x_181_;
v_isShared_193_ = v_isSharedCheck_198_;
goto v_resetjp_191_;
}
else
{
lean_inc(v_a_190_);
lean_dec(v___x_181_);
v___x_192_ = lean_box(0);
v_isShared_193_ = v_isSharedCheck_198_;
goto v_resetjp_191_;
}
v_resetjp_191_:
{
lean_object* v___x_194_; lean_object* v___x_196_; 
v___x_194_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_194_, 0, v_a_178_);
lean_ctor_set(v___x_194_, 1, v_a_190_);
if (v_isShared_193_ == 0)
{
lean_ctor_set(v___x_192_, 0, v___x_194_);
v___x_196_ = v___x_192_;
goto v_reusejp_195_;
}
else
{
lean_object* v_reuseFailAlloc_197_; 
v_reuseFailAlloc_197_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_197_, 0, v___x_194_);
v___x_196_ = v_reuseFailAlloc_197_;
goto v_reusejp_195_;
}
v_reusejp_195_:
{
return v___x_196_;
}
}
}
}
}
}
else
{
v_j_155_ = v_x_153_;
goto v___jp_154_;
}
v___jp_154_:
{
lean_object* v___x_156_; lean_object* v___x_157_; lean_object* v___x_158_; lean_object* v___x_159_; lean_object* v___x_160_; lean_object* v___x_161_; lean_object* v___x_162_; 
v___x_156_ = ((lean_object*)(lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13___closed__0));
v___x_157_ = lean_unsigned_to_nat(80u);
v___x_158_ = l_Lean_Json_pretty(v_j_155_, v___x_157_);
v___x_159_ = lean_string_append(v___x_156_, v___x_158_);
lean_dec_ref(v___x_158_);
v___x_160_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_161_ = lean_string_append(v___x_159_, v___x_160_);
v___x_162_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_162_, 0, v___x_161_);
return v___x_162_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__14(size_t v_sz_199_, size_t v_i_200_, lean_object* v_bs_201_){
_start:
{
uint8_t v___x_202_; 
v___x_202_ = lean_usize_dec_lt(v_i_200_, v_sz_199_);
if (v___x_202_ == 0)
{
lean_object* v___x_203_; 
v___x_203_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_203_, 0, v_bs_201_);
return v___x_203_;
}
else
{
lean_object* v_v_204_; lean_object* v___x_205_; 
v_v_204_ = lean_array_uget_borrowed(v_bs_201_, v_i_200_);
lean_inc(v_v_204_);
v___x_205_ = lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__13(v_v_204_);
if (lean_obj_tag(v___x_205_) == 0)
{
lean_object* v_a_206_; lean_object* v___x_208_; uint8_t v_isShared_209_; uint8_t v_isSharedCheck_213_; 
lean_dec_ref(v_bs_201_);
v_a_206_ = lean_ctor_get(v___x_205_, 0);
v_isSharedCheck_213_ = !lean_is_exclusive(v___x_205_);
if (v_isSharedCheck_213_ == 0)
{
v___x_208_ = v___x_205_;
v_isShared_209_ = v_isSharedCheck_213_;
goto v_resetjp_207_;
}
else
{
lean_inc(v_a_206_);
lean_dec(v___x_205_);
v___x_208_ = lean_box(0);
v_isShared_209_ = v_isSharedCheck_213_;
goto v_resetjp_207_;
}
v_resetjp_207_:
{
lean_object* v___x_211_; 
if (v_isShared_209_ == 0)
{
v___x_211_ = v___x_208_;
goto v_reusejp_210_;
}
else
{
lean_object* v_reuseFailAlloc_212_; 
v_reuseFailAlloc_212_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_212_, 0, v_a_206_);
v___x_211_ = v_reuseFailAlloc_212_;
goto v_reusejp_210_;
}
v_reusejp_210_:
{
return v___x_211_;
}
}
}
else
{
lean_object* v_a_214_; lean_object* v___x_215_; lean_object* v_bs_x27_216_; size_t v___x_217_; size_t v___x_218_; lean_object* v___x_219_; 
v_a_214_ = lean_ctor_get(v___x_205_, 0);
lean_inc(v_a_214_);
lean_dec_ref_known(v___x_205_, 1);
v___x_215_ = lean_unsigned_to_nat(0u);
v_bs_x27_216_ = lean_array_uset(v_bs_201_, v_i_200_, v___x_215_);
v___x_217_ = ((size_t)1ULL);
v___x_218_ = lean_usize_add(v_i_200_, v___x_217_);
v___x_219_ = lean_array_uset(v_bs_x27_216_, v_i_200_, v_a_214_);
v_i_200_ = v___x_218_;
v_bs_201_ = v___x_219_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__14___boxed(lean_object* v_sz_221_, lean_object* v_i_222_, lean_object* v_bs_223_){
_start:
{
size_t v_sz_boxed_224_; size_t v_i_boxed_225_; lean_object* v_res_226_; 
v_sz_boxed_224_ = lean_unbox_usize(v_sz_221_);
lean_dec(v_sz_221_);
v_i_boxed_225_ = lean_unbox_usize(v_i_222_);
lean_dec(v_i_222_);
v_res_226_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__14(v_sz_boxed_224_, v_i_boxed_225_, v_bs_223_);
return v_res_226_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12(lean_object* v_x_227_){
_start:
{
if (lean_obj_tag(v_x_227_) == 4)
{
lean_object* v_elems_228_; size_t v_sz_229_; size_t v___x_230_; lean_object* v___x_231_; 
v_elems_228_ = lean_ctor_get(v_x_227_, 0);
lean_inc_ref(v_elems_228_);
lean_dec_ref_known(v_x_227_, 1);
v_sz_229_ = lean_array_size(v_elems_228_);
v___x_230_ = ((size_t)0ULL);
v___x_231_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12_spec__14(v_sz_229_, v___x_230_, v_elems_228_);
return v___x_231_;
}
else
{
lean_object* v___x_232_; lean_object* v___x_233_; lean_object* v___x_234_; lean_object* v___x_235_; lean_object* v___x_236_; lean_object* v___x_237_; lean_object* v___x_238_; 
v___x_232_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_233_ = lean_unsigned_to_nat(80u);
v___x_234_ = l_Lean_Json_pretty(v_x_227_, v___x_233_);
v___x_235_ = lean_string_append(v___x_232_, v___x_234_);
lean_dec_ref(v___x_234_);
v___x_236_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_237_ = lean_string_append(v___x_235_, v___x_236_);
v___x_238_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_238_, 0, v___x_237_);
return v___x_238_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10(lean_object* v_j_239_){
_start:
{
lean_object* v___x_240_; 
v___x_240_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10_spec__12(v_j_239_);
if (lean_obj_tag(v___x_240_) == 0)
{
lean_object* v_a_241_; lean_object* v___x_243_; uint8_t v_isShared_244_; uint8_t v_isSharedCheck_248_; 
v_a_241_ = lean_ctor_get(v___x_240_, 0);
v_isSharedCheck_248_ = !lean_is_exclusive(v___x_240_);
if (v_isSharedCheck_248_ == 0)
{
v___x_243_ = v___x_240_;
v_isShared_244_ = v_isSharedCheck_248_;
goto v_resetjp_242_;
}
else
{
lean_inc(v_a_241_);
lean_dec(v___x_240_);
v___x_243_ = lean_box(0);
v_isShared_244_ = v_isSharedCheck_248_;
goto v_resetjp_242_;
}
v_resetjp_242_:
{
lean_object* v___x_246_; 
if (v_isShared_244_ == 0)
{
v___x_246_ = v___x_243_;
goto v_reusejp_245_;
}
else
{
lean_object* v_reuseFailAlloc_247_; 
v_reuseFailAlloc_247_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_247_, 0, v_a_241_);
v___x_246_ = v_reuseFailAlloc_247_;
goto v_reusejp_245_;
}
v_reusejp_245_:
{
return v___x_246_;
}
}
}
else
{
lean_object* v_a_249_; lean_object* v___x_251_; uint8_t v_isShared_252_; uint8_t v_isSharedCheck_257_; 
v_a_249_ = lean_ctor_get(v___x_240_, 0);
v_isSharedCheck_257_ = !lean_is_exclusive(v___x_240_);
if (v_isSharedCheck_257_ == 0)
{
v___x_251_ = v___x_240_;
v_isShared_252_ = v_isSharedCheck_257_;
goto v_resetjp_250_;
}
else
{
lean_inc(v_a_249_);
lean_dec(v___x_240_);
v___x_251_ = lean_box(0);
v_isShared_252_ = v_isSharedCheck_257_;
goto v_resetjp_250_;
}
v_resetjp_250_:
{
lean_object* v___x_253_; lean_object* v___x_255_; 
v___x_253_ = lean_array_to_list(v_a_249_);
if (v_isShared_252_ == 0)
{
lean_ctor_set(v___x_251_, 0, v___x_253_);
v___x_255_ = v___x_251_;
goto v_reusejp_254_;
}
else
{
lean_object* v_reuseFailAlloc_256_; 
v_reuseFailAlloc_256_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_256_, 0, v___x_253_);
v___x_255_ = v_reuseFailAlloc_256_;
goto v_reusejp_254_;
}
v_reusejp_254_:
{
return v___x_255_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__11(size_t v_sz_258_, size_t v_i_259_, lean_object* v_bs_260_){
_start:
{
uint8_t v___x_261_; 
v___x_261_ = lean_usize_dec_lt(v_i_259_, v_sz_258_);
if (v___x_261_ == 0)
{
lean_object* v___x_262_; 
v___x_262_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_262_, 0, v_bs_260_);
return v___x_262_;
}
else
{
lean_object* v_v_263_; lean_object* v___x_264_; 
v_v_263_ = lean_array_uget_borrowed(v_bs_260_, v_i_259_);
lean_inc(v_v_263_);
v___x_264_ = lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__10(v_v_263_);
if (lean_obj_tag(v___x_264_) == 0)
{
lean_object* v_a_265_; lean_object* v___x_267_; uint8_t v_isShared_268_; uint8_t v_isSharedCheck_272_; 
lean_dec_ref(v_bs_260_);
v_a_265_ = lean_ctor_get(v___x_264_, 0);
v_isSharedCheck_272_ = !lean_is_exclusive(v___x_264_);
if (v_isSharedCheck_272_ == 0)
{
v___x_267_ = v___x_264_;
v_isShared_268_ = v_isSharedCheck_272_;
goto v_resetjp_266_;
}
else
{
lean_inc(v_a_265_);
lean_dec(v___x_264_);
v___x_267_ = lean_box(0);
v_isShared_268_ = v_isSharedCheck_272_;
goto v_resetjp_266_;
}
v_resetjp_266_:
{
lean_object* v___x_270_; 
if (v_isShared_268_ == 0)
{
v___x_270_ = v___x_267_;
goto v_reusejp_269_;
}
else
{
lean_object* v_reuseFailAlloc_271_; 
v_reuseFailAlloc_271_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_271_, 0, v_a_265_);
v___x_270_ = v_reuseFailAlloc_271_;
goto v_reusejp_269_;
}
v_reusejp_269_:
{
return v___x_270_;
}
}
}
else
{
lean_object* v_a_273_; lean_object* v___x_274_; lean_object* v_bs_x27_275_; size_t v___x_276_; size_t v___x_277_; lean_object* v___x_278_; 
v_a_273_ = lean_ctor_get(v___x_264_, 0);
lean_inc(v_a_273_);
lean_dec_ref_known(v___x_264_, 1);
v___x_274_ = lean_unsigned_to_nat(0u);
v_bs_x27_275_ = lean_array_uset(v_bs_260_, v_i_259_, v___x_274_);
v___x_276_ = ((size_t)1ULL);
v___x_277_ = lean_usize_add(v_i_259_, v___x_276_);
v___x_278_ = lean_array_uset(v_bs_x27_275_, v_i_259_, v_a_273_);
v_i_259_ = v___x_277_;
v_bs_260_ = v___x_278_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__11___boxed(lean_object* v_sz_280_, lean_object* v_i_281_, lean_object* v_bs_282_){
_start:
{
size_t v_sz_boxed_283_; size_t v_i_boxed_284_; lean_object* v_res_285_; 
v_sz_boxed_283_ = lean_unbox_usize(v_sz_280_);
lean_dec(v_sz_280_);
v_i_boxed_284_ = lean_unbox_usize(v_i_281_);
lean_dec(v_i_281_);
v_res_285_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__11(v_sz_boxed_283_, v_i_boxed_284_, v_bs_282_);
return v_res_285_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8(lean_object* v_x_286_){
_start:
{
if (lean_obj_tag(v_x_286_) == 4)
{
lean_object* v_elems_287_; size_t v_sz_288_; size_t v___x_289_; lean_object* v___x_290_; 
v_elems_287_ = lean_ctor_get(v_x_286_, 0);
lean_inc_ref(v_elems_287_);
lean_dec_ref_known(v_x_286_, 1);
v_sz_288_ = lean_array_size(v_elems_287_);
v___x_289_ = ((size_t)0ULL);
v___x_290_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8_spec__11(v_sz_288_, v___x_289_, v_elems_287_);
return v___x_290_;
}
else
{
lean_object* v___x_291_; lean_object* v___x_292_; lean_object* v___x_293_; lean_object* v___x_294_; lean_object* v___x_295_; lean_object* v___x_296_; lean_object* v___x_297_; 
v___x_291_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_292_ = lean_unsigned_to_nat(80u);
v___x_293_ = l_Lean_Json_pretty(v_x_286_, v___x_292_);
v___x_294_ = lean_string_append(v___x_291_, v___x_293_);
lean_dec_ref(v___x_293_);
v___x_295_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_296_ = lean_string_append(v___x_294_, v___x_295_);
v___x_297_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_297_, 0, v___x_296_);
return v___x_297_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4(lean_object* v_j_298_){
_start:
{
lean_object* v___x_299_; 
v___x_299_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__8(v_j_298_);
if (lean_obj_tag(v___x_299_) == 0)
{
lean_object* v_a_300_; lean_object* v___x_302_; uint8_t v_isShared_303_; uint8_t v_isSharedCheck_307_; 
v_a_300_ = lean_ctor_get(v___x_299_, 0);
v_isSharedCheck_307_ = !lean_is_exclusive(v___x_299_);
if (v_isSharedCheck_307_ == 0)
{
v___x_302_ = v___x_299_;
v_isShared_303_ = v_isSharedCheck_307_;
goto v_resetjp_301_;
}
else
{
lean_inc(v_a_300_);
lean_dec(v___x_299_);
v___x_302_ = lean_box(0);
v_isShared_303_ = v_isSharedCheck_307_;
goto v_resetjp_301_;
}
v_resetjp_301_:
{
lean_object* v___x_305_; 
if (v_isShared_303_ == 0)
{
v___x_305_ = v___x_302_;
goto v_reusejp_304_;
}
else
{
lean_object* v_reuseFailAlloc_306_; 
v_reuseFailAlloc_306_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_306_, 0, v_a_300_);
v___x_305_ = v_reuseFailAlloc_306_;
goto v_reusejp_304_;
}
v_reusejp_304_:
{
return v___x_305_;
}
}
}
else
{
lean_object* v_a_308_; lean_object* v___x_310_; uint8_t v_isShared_311_; uint8_t v_isSharedCheck_316_; 
v_a_308_ = lean_ctor_get(v___x_299_, 0);
v_isSharedCheck_316_ = !lean_is_exclusive(v___x_299_);
if (v_isSharedCheck_316_ == 0)
{
v___x_310_ = v___x_299_;
v_isShared_311_ = v_isSharedCheck_316_;
goto v_resetjp_309_;
}
else
{
lean_inc(v_a_308_);
lean_dec(v___x_299_);
v___x_310_ = lean_box(0);
v_isShared_311_ = v_isSharedCheck_316_;
goto v_resetjp_309_;
}
v_resetjp_309_:
{
lean_object* v___x_312_; lean_object* v___x_314_; 
v___x_312_ = lean_array_to_list(v_a_308_);
if (v_isShared_311_ == 0)
{
lean_ctor_set(v___x_310_, 0, v___x_312_);
v___x_314_ = v___x_310_;
goto v_reusejp_313_;
}
else
{
lean_object* v_reuseFailAlloc_315_; 
v_reuseFailAlloc_315_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_315_, 0, v___x_312_);
v___x_314_ = v_reuseFailAlloc_315_;
goto v_reusejp_313_;
}
v_reusejp_313_:
{
return v___x_314_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2(lean_object* v_j_317_, lean_object* v_k_318_){
_start:
{
lean_object* v___x_319_; lean_object* v___x_320_; 
v___x_319_ = l_Lean_Json_getObjValD(v_j_317_, v_k_318_);
v___x_320_ = lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2_spec__4(v___x_319_);
return v___x_320_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2___boxed(lean_object* v_j_321_, lean_object* v_k_322_){
_start:
{
lean_object* v_res_323_; 
v_res_323_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2(v_j_321_, v_k_322_);
lean_dec_ref(v_k_322_);
return v_res_323_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__4(void){
_start:
{
uint8_t v___x_330_; lean_object* v___x_331_; lean_object* v___x_332_; 
v___x_330_ = 1;
v___x_331_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__3));
v___x_332_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_331_, v___x_330_);
return v___x_332_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6(void){
_start:
{
lean_object* v___x_334_; lean_object* v___x_335_; lean_object* v___x_336_; 
v___x_334_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__5));
v___x_335_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__4, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__4_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__4);
v___x_336_ = lean_string_append(v___x_335_, v___x_334_);
return v___x_336_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__8(void){
_start:
{
uint8_t v___x_339_; lean_object* v___x_340_; lean_object* v___x_341_; 
v___x_339_ = 1;
v___x_340_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__7));
v___x_341_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_340_, v___x_339_);
return v___x_341_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__9(void){
_start:
{
lean_object* v___x_342_; lean_object* v___x_343_; lean_object* v___x_344_; 
v___x_342_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__8, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__8_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__8);
v___x_343_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6);
v___x_344_ = lean_string_append(v___x_343_, v___x_342_);
return v___x_344_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__11(void){
_start:
{
lean_object* v___x_346_; lean_object* v___x_347_; lean_object* v___x_348_; 
v___x_346_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10));
v___x_347_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__9, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__9_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__9);
v___x_348_ = lean_string_append(v___x_347_, v___x_346_);
return v___x_348_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__14(void){
_start:
{
uint8_t v___x_352_; lean_object* v___x_353_; lean_object* v___x_354_; 
v___x_352_ = 1;
v___x_353_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__13));
v___x_354_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_353_, v___x_352_);
return v___x_354_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__15(void){
_start:
{
lean_object* v___x_355_; lean_object* v___x_356_; lean_object* v___x_357_; 
v___x_355_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__14, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__14_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__14);
v___x_356_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6);
v___x_357_ = lean_string_append(v___x_356_, v___x_355_);
return v___x_357_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__16(void){
_start:
{
lean_object* v___x_358_; lean_object* v___x_359_; lean_object* v___x_360_; 
v___x_358_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10));
v___x_359_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__15, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__15_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__15);
v___x_360_ = lean_string_append(v___x_359_, v___x_358_);
return v___x_360_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__19(void){
_start:
{
uint8_t v___x_364_; lean_object* v___x_365_; lean_object* v___x_366_; 
v___x_364_ = 1;
v___x_365_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__18));
v___x_366_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_365_, v___x_364_);
return v___x_366_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__20(void){
_start:
{
lean_object* v___x_367_; lean_object* v___x_368_; lean_object* v___x_369_; 
v___x_367_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__19, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__19_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__19);
v___x_368_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6);
v___x_369_ = lean_string_append(v___x_368_, v___x_367_);
return v___x_369_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__21(void){
_start:
{
lean_object* v___x_370_; lean_object* v___x_371_; lean_object* v___x_372_; 
v___x_370_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10));
v___x_371_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__20, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__20_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__20);
v___x_372_ = lean_string_append(v___x_371_, v___x_370_);
return v___x_372_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__24(void){
_start:
{
uint8_t v___x_376_; lean_object* v___x_377_; lean_object* v___x_378_; 
v___x_376_ = 1;
v___x_377_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__23));
v___x_378_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_377_, v___x_376_);
return v___x_378_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__25(void){
_start:
{
lean_object* v___x_379_; lean_object* v___x_380_; lean_object* v___x_381_; 
v___x_379_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__24, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__24_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__24);
v___x_380_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6);
v___x_381_ = lean_string_append(v___x_380_, v___x_379_);
return v___x_381_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__26(void){
_start:
{
lean_object* v___x_382_; lean_object* v___x_383_; lean_object* v___x_384_; 
v___x_382_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10));
v___x_383_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__25, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__25_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__25);
v___x_384_ = lean_string_append(v___x_383_, v___x_382_);
return v___x_384_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__29(void){
_start:
{
uint8_t v___x_388_; lean_object* v___x_389_; lean_object* v___x_390_; 
v___x_388_ = 1;
v___x_389_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__28));
v___x_390_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_389_, v___x_388_);
return v___x_390_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__30(void){
_start:
{
lean_object* v___x_391_; lean_object* v___x_392_; lean_object* v___x_393_; 
v___x_391_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__29, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__29_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__29);
v___x_392_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6);
v___x_393_ = lean_string_append(v___x_392_, v___x_391_);
return v___x_393_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__31(void){
_start:
{
lean_object* v___x_394_; lean_object* v___x_395_; lean_object* v___x_396_; 
v___x_394_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10));
v___x_395_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__30, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__30_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__30);
v___x_396_ = lean_string_append(v___x_395_, v___x_394_);
return v___x_396_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__34(void){
_start:
{
uint8_t v___x_400_; lean_object* v___x_401_; lean_object* v___x_402_; 
v___x_400_ = 1;
v___x_401_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__33));
v___x_402_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_401_, v___x_400_);
return v___x_402_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__35(void){
_start:
{
lean_object* v___x_403_; lean_object* v___x_404_; lean_object* v___x_405_; 
v___x_403_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__34, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__34_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__34);
v___x_404_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6);
v___x_405_ = lean_string_append(v___x_404_, v___x_403_);
return v___x_405_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__36(void){
_start:
{
lean_object* v___x_406_; lean_object* v___x_407_; lean_object* v___x_408_; 
v___x_406_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10));
v___x_407_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__35, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__35_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__35);
v___x_408_ = lean_string_append(v___x_407_, v___x_406_);
return v___x_408_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__39(void){
_start:
{
uint8_t v___x_412_; lean_object* v___x_413_; lean_object* v___x_414_; 
v___x_412_ = 1;
v___x_413_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__38));
v___x_414_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_413_, v___x_412_);
return v___x_414_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__40(void){
_start:
{
lean_object* v___x_415_; lean_object* v___x_416_; lean_object* v___x_417_; 
v___x_415_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__39, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__39_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__39);
v___x_416_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6);
v___x_417_ = lean_string_append(v___x_416_, v___x_415_);
return v___x_417_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__41(void){
_start:
{
lean_object* v___x_418_; lean_object* v___x_419_; lean_object* v___x_420_; 
v___x_418_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10));
v___x_419_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__40, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__40_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__40);
v___x_420_ = lean_string_append(v___x_419_, v___x_418_);
return v___x_420_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__44(void){
_start:
{
uint8_t v___x_424_; lean_object* v___x_425_; lean_object* v___x_426_; 
v___x_424_ = 1;
v___x_425_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__43));
v___x_426_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_425_, v___x_424_);
return v___x_426_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__45(void){
_start:
{
lean_object* v___x_427_; lean_object* v___x_428_; lean_object* v___x_429_; 
v___x_427_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__44, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__44_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__44);
v___x_428_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6);
v___x_429_ = lean_string_append(v___x_428_, v___x_427_);
return v___x_429_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__46(void){
_start:
{
lean_object* v___x_430_; lean_object* v___x_431_; lean_object* v___x_432_; 
v___x_430_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10));
v___x_431_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__45, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__45_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__45);
v___x_432_ = lean_string_append(v___x_431_, v___x_430_);
return v___x_432_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__49(void){
_start:
{
uint8_t v___x_436_; lean_object* v___x_437_; lean_object* v___x_438_; 
v___x_436_ = 1;
v___x_437_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__48));
v___x_438_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_437_, v___x_436_);
return v___x_438_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__50(void){
_start:
{
lean_object* v___x_439_; lean_object* v___x_440_; lean_object* v___x_441_; 
v___x_439_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__49, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__49_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__49);
v___x_440_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__6);
v___x_441_ = lean_string_append(v___x_440_, v___x_439_);
return v___x_441_;
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__51(void){
_start:
{
lean_object* v___x_442_; lean_object* v___x_443_; lean_object* v___x_444_; 
v___x_442_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__10));
v___x_443_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__50, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__50_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__50);
v___x_444_ = lean_string_append(v___x_443_, v___x_442_);
return v___x_444_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson(lean_object* v_json_445_){
_start:
{
lean_object* v___x_446_; lean_object* v___x_447_; 
v___x_446_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__0));
lean_inc(v_json_445_);
v___x_447_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0(v_json_445_, v___x_446_);
if (lean_obj_tag(v___x_447_) == 0)
{
lean_object* v_a_448_; lean_object* v___x_450_; uint8_t v_isShared_451_; uint8_t v_isSharedCheck_457_; 
lean_dec(v_json_445_);
v_a_448_ = lean_ctor_get(v___x_447_, 0);
v_isSharedCheck_457_ = !lean_is_exclusive(v___x_447_);
if (v_isSharedCheck_457_ == 0)
{
v___x_450_ = v___x_447_;
v_isShared_451_ = v_isSharedCheck_457_;
goto v_resetjp_449_;
}
else
{
lean_inc(v_a_448_);
lean_dec(v___x_447_);
v___x_450_ = lean_box(0);
v_isShared_451_ = v_isSharedCheck_457_;
goto v_resetjp_449_;
}
v_resetjp_449_:
{
lean_object* v___x_452_; lean_object* v___x_453_; lean_object* v___x_455_; 
v___x_452_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__11, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__11_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__11);
v___x_453_ = lean_string_append(v___x_452_, v_a_448_);
lean_dec(v_a_448_);
if (v_isShared_451_ == 0)
{
lean_ctor_set(v___x_450_, 0, v___x_453_);
v___x_455_ = v___x_450_;
goto v_reusejp_454_;
}
else
{
lean_object* v_reuseFailAlloc_456_; 
v_reuseFailAlloc_456_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_456_, 0, v___x_453_);
v___x_455_ = v_reuseFailAlloc_456_;
goto v_reusejp_454_;
}
v_reusejp_454_:
{
return v___x_455_;
}
}
}
else
{
if (lean_obj_tag(v___x_447_) == 0)
{
lean_object* v_a_458_; lean_object* v___x_460_; uint8_t v_isShared_461_; uint8_t v_isSharedCheck_465_; 
lean_dec(v_json_445_);
v_a_458_ = lean_ctor_get(v___x_447_, 0);
v_isSharedCheck_465_ = !lean_is_exclusive(v___x_447_);
if (v_isSharedCheck_465_ == 0)
{
v___x_460_ = v___x_447_;
v_isShared_461_ = v_isSharedCheck_465_;
goto v_resetjp_459_;
}
else
{
lean_inc(v_a_458_);
lean_dec(v___x_447_);
v___x_460_ = lean_box(0);
v_isShared_461_ = v_isSharedCheck_465_;
goto v_resetjp_459_;
}
v_resetjp_459_:
{
lean_object* v___x_463_; 
if (v_isShared_461_ == 0)
{
lean_ctor_set_tag(v___x_460_, 0);
v___x_463_ = v___x_460_;
goto v_reusejp_462_;
}
else
{
lean_object* v_reuseFailAlloc_464_; 
v_reuseFailAlloc_464_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_464_, 0, v_a_458_);
v___x_463_ = v_reuseFailAlloc_464_;
goto v_reusejp_462_;
}
v_reusejp_462_:
{
return v___x_463_;
}
}
}
else
{
lean_object* v_a_466_; lean_object* v___x_467_; lean_object* v___x_468_; 
v_a_466_ = lean_ctor_get(v___x_447_, 0);
lean_inc(v_a_466_);
lean_dec_ref_known(v___x_447_, 1);
v___x_467_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__12));
lean_inc(v_json_445_);
v___x_468_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0(v_json_445_, v___x_467_);
if (lean_obj_tag(v___x_468_) == 0)
{
lean_object* v_a_469_; lean_object* v___x_471_; uint8_t v_isShared_472_; uint8_t v_isSharedCheck_478_; 
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_469_ = lean_ctor_get(v___x_468_, 0);
v_isSharedCheck_478_ = !lean_is_exclusive(v___x_468_);
if (v_isSharedCheck_478_ == 0)
{
v___x_471_ = v___x_468_;
v_isShared_472_ = v_isSharedCheck_478_;
goto v_resetjp_470_;
}
else
{
lean_inc(v_a_469_);
lean_dec(v___x_468_);
v___x_471_ = lean_box(0);
v_isShared_472_ = v_isSharedCheck_478_;
goto v_resetjp_470_;
}
v_resetjp_470_:
{
lean_object* v___x_473_; lean_object* v___x_474_; lean_object* v___x_476_; 
v___x_473_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__16, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__16_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__16);
v___x_474_ = lean_string_append(v___x_473_, v_a_469_);
lean_dec(v_a_469_);
if (v_isShared_472_ == 0)
{
lean_ctor_set(v___x_471_, 0, v___x_474_);
v___x_476_ = v___x_471_;
goto v_reusejp_475_;
}
else
{
lean_object* v_reuseFailAlloc_477_; 
v_reuseFailAlloc_477_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_477_, 0, v___x_474_);
v___x_476_ = v_reuseFailAlloc_477_;
goto v_reusejp_475_;
}
v_reusejp_475_:
{
return v___x_476_;
}
}
}
else
{
if (lean_obj_tag(v___x_468_) == 0)
{
lean_object* v_a_479_; lean_object* v___x_481_; uint8_t v_isShared_482_; uint8_t v_isSharedCheck_486_; 
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_479_ = lean_ctor_get(v___x_468_, 0);
v_isSharedCheck_486_ = !lean_is_exclusive(v___x_468_);
if (v_isSharedCheck_486_ == 0)
{
v___x_481_ = v___x_468_;
v_isShared_482_ = v_isSharedCheck_486_;
goto v_resetjp_480_;
}
else
{
lean_inc(v_a_479_);
lean_dec(v___x_468_);
v___x_481_ = lean_box(0);
v_isShared_482_ = v_isSharedCheck_486_;
goto v_resetjp_480_;
}
v_resetjp_480_:
{
lean_object* v___x_484_; 
if (v_isShared_482_ == 0)
{
lean_ctor_set_tag(v___x_481_, 0);
v___x_484_ = v___x_481_;
goto v_reusejp_483_;
}
else
{
lean_object* v_reuseFailAlloc_485_; 
v_reuseFailAlloc_485_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_485_, 0, v_a_479_);
v___x_484_ = v_reuseFailAlloc_485_;
goto v_reusejp_483_;
}
v_reusejp_483_:
{
return v___x_484_;
}
}
}
else
{
lean_object* v_a_487_; lean_object* v___x_488_; lean_object* v___x_489_; 
v_a_487_ = lean_ctor_get(v___x_468_, 0);
lean_inc(v_a_487_);
lean_dec_ref_known(v___x_468_, 1);
v___x_488_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__17));
lean_inc(v_json_445_);
v___x_489_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__0(v_json_445_, v___x_488_);
if (lean_obj_tag(v___x_489_) == 0)
{
lean_object* v_a_490_; lean_object* v___x_492_; uint8_t v_isShared_493_; uint8_t v_isSharedCheck_499_; 
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_490_ = lean_ctor_get(v___x_489_, 0);
v_isSharedCheck_499_ = !lean_is_exclusive(v___x_489_);
if (v_isSharedCheck_499_ == 0)
{
v___x_492_ = v___x_489_;
v_isShared_493_ = v_isSharedCheck_499_;
goto v_resetjp_491_;
}
else
{
lean_inc(v_a_490_);
lean_dec(v___x_489_);
v___x_492_ = lean_box(0);
v_isShared_493_ = v_isSharedCheck_499_;
goto v_resetjp_491_;
}
v_resetjp_491_:
{
lean_object* v___x_494_; lean_object* v___x_495_; lean_object* v___x_497_; 
v___x_494_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__21, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__21_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__21);
v___x_495_ = lean_string_append(v___x_494_, v_a_490_);
lean_dec(v_a_490_);
if (v_isShared_493_ == 0)
{
lean_ctor_set(v___x_492_, 0, v___x_495_);
v___x_497_ = v___x_492_;
goto v_reusejp_496_;
}
else
{
lean_object* v_reuseFailAlloc_498_; 
v_reuseFailAlloc_498_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_498_, 0, v___x_495_);
v___x_497_ = v_reuseFailAlloc_498_;
goto v_reusejp_496_;
}
v_reusejp_496_:
{
return v___x_497_;
}
}
}
else
{
if (lean_obj_tag(v___x_489_) == 0)
{
lean_object* v_a_500_; lean_object* v___x_502_; uint8_t v_isShared_503_; uint8_t v_isSharedCheck_507_; 
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_500_ = lean_ctor_get(v___x_489_, 0);
v_isSharedCheck_507_ = !lean_is_exclusive(v___x_489_);
if (v_isSharedCheck_507_ == 0)
{
v___x_502_ = v___x_489_;
v_isShared_503_ = v_isSharedCheck_507_;
goto v_resetjp_501_;
}
else
{
lean_inc(v_a_500_);
lean_dec(v___x_489_);
v___x_502_ = lean_box(0);
v_isShared_503_ = v_isSharedCheck_507_;
goto v_resetjp_501_;
}
v_resetjp_501_:
{
lean_object* v___x_505_; 
if (v_isShared_503_ == 0)
{
lean_ctor_set_tag(v___x_502_, 0);
v___x_505_ = v___x_502_;
goto v_reusejp_504_;
}
else
{
lean_object* v_reuseFailAlloc_506_; 
v_reuseFailAlloc_506_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_506_, 0, v_a_500_);
v___x_505_ = v_reuseFailAlloc_506_;
goto v_reusejp_504_;
}
v_reusejp_504_:
{
return v___x_505_;
}
}
}
else
{
lean_object* v_a_508_; lean_object* v___x_509_; lean_object* v___x_510_; 
v_a_508_ = lean_ctor_get(v___x_489_, 0);
lean_inc(v_a_508_);
lean_dec_ref_known(v___x_489_, 1);
v___x_509_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__22));
lean_inc(v_json_445_);
v___x_510_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__1(v_json_445_, v___x_509_);
if (lean_obj_tag(v___x_510_) == 0)
{
lean_object* v_a_511_; lean_object* v___x_513_; uint8_t v_isShared_514_; uint8_t v_isSharedCheck_520_; 
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_511_ = lean_ctor_get(v___x_510_, 0);
v_isSharedCheck_520_ = !lean_is_exclusive(v___x_510_);
if (v_isSharedCheck_520_ == 0)
{
v___x_513_ = v___x_510_;
v_isShared_514_ = v_isSharedCheck_520_;
goto v_resetjp_512_;
}
else
{
lean_inc(v_a_511_);
lean_dec(v___x_510_);
v___x_513_ = lean_box(0);
v_isShared_514_ = v_isSharedCheck_520_;
goto v_resetjp_512_;
}
v_resetjp_512_:
{
lean_object* v___x_515_; lean_object* v___x_516_; lean_object* v___x_518_; 
v___x_515_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__26, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__26_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__26);
v___x_516_ = lean_string_append(v___x_515_, v_a_511_);
lean_dec(v_a_511_);
if (v_isShared_514_ == 0)
{
lean_ctor_set(v___x_513_, 0, v___x_516_);
v___x_518_ = v___x_513_;
goto v_reusejp_517_;
}
else
{
lean_object* v_reuseFailAlloc_519_; 
v_reuseFailAlloc_519_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_519_, 0, v___x_516_);
v___x_518_ = v_reuseFailAlloc_519_;
goto v_reusejp_517_;
}
v_reusejp_517_:
{
return v___x_518_;
}
}
}
else
{
if (lean_obj_tag(v___x_510_) == 0)
{
lean_object* v_a_521_; lean_object* v___x_523_; uint8_t v_isShared_524_; uint8_t v_isSharedCheck_528_; 
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_521_ = lean_ctor_get(v___x_510_, 0);
v_isSharedCheck_528_ = !lean_is_exclusive(v___x_510_);
if (v_isSharedCheck_528_ == 0)
{
v___x_523_ = v___x_510_;
v_isShared_524_ = v_isSharedCheck_528_;
goto v_resetjp_522_;
}
else
{
lean_inc(v_a_521_);
lean_dec(v___x_510_);
v___x_523_ = lean_box(0);
v_isShared_524_ = v_isSharedCheck_528_;
goto v_resetjp_522_;
}
v_resetjp_522_:
{
lean_object* v___x_526_; 
if (v_isShared_524_ == 0)
{
lean_ctor_set_tag(v___x_523_, 0);
v___x_526_ = v___x_523_;
goto v_reusejp_525_;
}
else
{
lean_object* v_reuseFailAlloc_527_; 
v_reuseFailAlloc_527_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_527_, 0, v_a_521_);
v___x_526_ = v_reuseFailAlloc_527_;
goto v_reusejp_525_;
}
v_reusejp_525_:
{
return v___x_526_;
}
}
}
else
{
lean_object* v_a_529_; lean_object* v___x_530_; lean_object* v___x_531_; 
v_a_529_ = lean_ctor_get(v___x_510_, 0);
lean_inc(v_a_529_);
lean_dec_ref_known(v___x_510_, 1);
v___x_530_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__27));
lean_inc(v_json_445_);
v___x_531_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__2(v_json_445_, v___x_530_);
if (lean_obj_tag(v___x_531_) == 0)
{
lean_object* v_a_532_; lean_object* v___x_534_; uint8_t v_isShared_535_; uint8_t v_isSharedCheck_541_; 
lean_dec(v_a_529_);
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_532_ = lean_ctor_get(v___x_531_, 0);
v_isSharedCheck_541_ = !lean_is_exclusive(v___x_531_);
if (v_isSharedCheck_541_ == 0)
{
v___x_534_ = v___x_531_;
v_isShared_535_ = v_isSharedCheck_541_;
goto v_resetjp_533_;
}
else
{
lean_inc(v_a_532_);
lean_dec(v___x_531_);
v___x_534_ = lean_box(0);
v_isShared_535_ = v_isSharedCheck_541_;
goto v_resetjp_533_;
}
v_resetjp_533_:
{
lean_object* v___x_536_; lean_object* v___x_537_; lean_object* v___x_539_; 
v___x_536_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__31, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__31_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__31);
v___x_537_ = lean_string_append(v___x_536_, v_a_532_);
lean_dec(v_a_532_);
if (v_isShared_535_ == 0)
{
lean_ctor_set(v___x_534_, 0, v___x_537_);
v___x_539_ = v___x_534_;
goto v_reusejp_538_;
}
else
{
lean_object* v_reuseFailAlloc_540_; 
v_reuseFailAlloc_540_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_540_, 0, v___x_537_);
v___x_539_ = v_reuseFailAlloc_540_;
goto v_reusejp_538_;
}
v_reusejp_538_:
{
return v___x_539_;
}
}
}
else
{
if (lean_obj_tag(v___x_531_) == 0)
{
lean_object* v_a_542_; lean_object* v___x_544_; uint8_t v_isShared_545_; uint8_t v_isSharedCheck_549_; 
lean_dec(v_a_529_);
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_542_ = lean_ctor_get(v___x_531_, 0);
v_isSharedCheck_549_ = !lean_is_exclusive(v___x_531_);
if (v_isSharedCheck_549_ == 0)
{
v___x_544_ = v___x_531_;
v_isShared_545_ = v_isSharedCheck_549_;
goto v_resetjp_543_;
}
else
{
lean_inc(v_a_542_);
lean_dec(v___x_531_);
v___x_544_ = lean_box(0);
v_isShared_545_ = v_isSharedCheck_549_;
goto v_resetjp_543_;
}
v_resetjp_543_:
{
lean_object* v___x_547_; 
if (v_isShared_545_ == 0)
{
lean_ctor_set_tag(v___x_544_, 0);
v___x_547_ = v___x_544_;
goto v_reusejp_546_;
}
else
{
lean_object* v_reuseFailAlloc_548_; 
v_reuseFailAlloc_548_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_548_, 0, v_a_542_);
v___x_547_ = v_reuseFailAlloc_548_;
goto v_reusejp_546_;
}
v_reusejp_546_:
{
return v___x_547_;
}
}
}
else
{
lean_object* v_a_550_; lean_object* v___x_551_; lean_object* v___x_552_; 
v_a_550_ = lean_ctor_get(v___x_531_, 0);
lean_inc(v_a_550_);
lean_dec_ref_known(v___x_531_, 1);
v___x_551_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__32));
lean_inc(v_json_445_);
v___x_552_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__3(v_json_445_, v___x_551_);
if (lean_obj_tag(v___x_552_) == 0)
{
lean_object* v_a_553_; lean_object* v___x_555_; uint8_t v_isShared_556_; uint8_t v_isSharedCheck_562_; 
lean_dec(v_a_550_);
lean_dec(v_a_529_);
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_553_ = lean_ctor_get(v___x_552_, 0);
v_isSharedCheck_562_ = !lean_is_exclusive(v___x_552_);
if (v_isSharedCheck_562_ == 0)
{
v___x_555_ = v___x_552_;
v_isShared_556_ = v_isSharedCheck_562_;
goto v_resetjp_554_;
}
else
{
lean_inc(v_a_553_);
lean_dec(v___x_552_);
v___x_555_ = lean_box(0);
v_isShared_556_ = v_isSharedCheck_562_;
goto v_resetjp_554_;
}
v_resetjp_554_:
{
lean_object* v___x_557_; lean_object* v___x_558_; lean_object* v___x_560_; 
v___x_557_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__36, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__36_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__36);
v___x_558_ = lean_string_append(v___x_557_, v_a_553_);
lean_dec(v_a_553_);
if (v_isShared_556_ == 0)
{
lean_ctor_set(v___x_555_, 0, v___x_558_);
v___x_560_ = v___x_555_;
goto v_reusejp_559_;
}
else
{
lean_object* v_reuseFailAlloc_561_; 
v_reuseFailAlloc_561_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_561_, 0, v___x_558_);
v___x_560_ = v_reuseFailAlloc_561_;
goto v_reusejp_559_;
}
v_reusejp_559_:
{
return v___x_560_;
}
}
}
else
{
if (lean_obj_tag(v___x_552_) == 0)
{
lean_object* v_a_563_; lean_object* v___x_565_; uint8_t v_isShared_566_; uint8_t v_isSharedCheck_570_; 
lean_dec(v_a_550_);
lean_dec(v_a_529_);
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_563_ = lean_ctor_get(v___x_552_, 0);
v_isSharedCheck_570_ = !lean_is_exclusive(v___x_552_);
if (v_isSharedCheck_570_ == 0)
{
v___x_565_ = v___x_552_;
v_isShared_566_ = v_isSharedCheck_570_;
goto v_resetjp_564_;
}
else
{
lean_inc(v_a_563_);
lean_dec(v___x_552_);
v___x_565_ = lean_box(0);
v_isShared_566_ = v_isSharedCheck_570_;
goto v_resetjp_564_;
}
v_resetjp_564_:
{
lean_object* v___x_568_; 
if (v_isShared_566_ == 0)
{
lean_ctor_set_tag(v___x_565_, 0);
v___x_568_ = v___x_565_;
goto v_reusejp_567_;
}
else
{
lean_object* v_reuseFailAlloc_569_; 
v_reuseFailAlloc_569_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_569_, 0, v_a_563_);
v___x_568_ = v_reuseFailAlloc_569_;
goto v_reusejp_567_;
}
v_reusejp_567_:
{
return v___x_568_;
}
}
}
else
{
lean_object* v_a_571_; lean_object* v___x_572_; lean_object* v___x_573_; 
v_a_571_ = lean_ctor_get(v___x_552_, 0);
lean_inc(v_a_571_);
lean_dec_ref_known(v___x_552_, 1);
v___x_572_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__37));
lean_inc(v_json_445_);
v___x_573_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__4(v_json_445_, v___x_572_);
if (lean_obj_tag(v___x_573_) == 0)
{
lean_object* v_a_574_; lean_object* v___x_576_; uint8_t v_isShared_577_; uint8_t v_isSharedCheck_583_; 
lean_dec(v_a_571_);
lean_dec(v_a_550_);
lean_dec(v_a_529_);
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_574_ = lean_ctor_get(v___x_573_, 0);
v_isSharedCheck_583_ = !lean_is_exclusive(v___x_573_);
if (v_isSharedCheck_583_ == 0)
{
v___x_576_ = v___x_573_;
v_isShared_577_ = v_isSharedCheck_583_;
goto v_resetjp_575_;
}
else
{
lean_inc(v_a_574_);
lean_dec(v___x_573_);
v___x_576_ = lean_box(0);
v_isShared_577_ = v_isSharedCheck_583_;
goto v_resetjp_575_;
}
v_resetjp_575_:
{
lean_object* v___x_578_; lean_object* v___x_579_; lean_object* v___x_581_; 
v___x_578_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__41, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__41_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__41);
v___x_579_ = lean_string_append(v___x_578_, v_a_574_);
lean_dec(v_a_574_);
if (v_isShared_577_ == 0)
{
lean_ctor_set(v___x_576_, 0, v___x_579_);
v___x_581_ = v___x_576_;
goto v_reusejp_580_;
}
else
{
lean_object* v_reuseFailAlloc_582_; 
v_reuseFailAlloc_582_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_582_, 0, v___x_579_);
v___x_581_ = v_reuseFailAlloc_582_;
goto v_reusejp_580_;
}
v_reusejp_580_:
{
return v___x_581_;
}
}
}
else
{
if (lean_obj_tag(v___x_573_) == 0)
{
lean_object* v_a_584_; lean_object* v___x_586_; uint8_t v_isShared_587_; uint8_t v_isSharedCheck_591_; 
lean_dec(v_a_571_);
lean_dec(v_a_550_);
lean_dec(v_a_529_);
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_584_ = lean_ctor_get(v___x_573_, 0);
v_isSharedCheck_591_ = !lean_is_exclusive(v___x_573_);
if (v_isSharedCheck_591_ == 0)
{
v___x_586_ = v___x_573_;
v_isShared_587_ = v_isSharedCheck_591_;
goto v_resetjp_585_;
}
else
{
lean_inc(v_a_584_);
lean_dec(v___x_573_);
v___x_586_ = lean_box(0);
v_isShared_587_ = v_isSharedCheck_591_;
goto v_resetjp_585_;
}
v_resetjp_585_:
{
lean_object* v___x_589_; 
if (v_isShared_587_ == 0)
{
lean_ctor_set_tag(v___x_586_, 0);
v___x_589_ = v___x_586_;
goto v_reusejp_588_;
}
else
{
lean_object* v_reuseFailAlloc_590_; 
v_reuseFailAlloc_590_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_590_, 0, v_a_584_);
v___x_589_ = v_reuseFailAlloc_590_;
goto v_reusejp_588_;
}
v_reusejp_588_:
{
return v___x_589_;
}
}
}
else
{
lean_object* v_a_592_; lean_object* v___x_593_; lean_object* v___x_594_; 
v_a_592_ = lean_ctor_get(v___x_573_, 0);
lean_inc(v_a_592_);
lean_dec_ref_known(v___x_573_, 1);
v___x_593_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__42));
lean_inc(v_json_445_);
v___x_594_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__4(v_json_445_, v___x_593_);
if (lean_obj_tag(v___x_594_) == 0)
{
lean_object* v_a_595_; lean_object* v___x_597_; uint8_t v_isShared_598_; uint8_t v_isSharedCheck_604_; 
lean_dec(v_a_592_);
lean_dec(v_a_571_);
lean_dec(v_a_550_);
lean_dec(v_a_529_);
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_595_ = lean_ctor_get(v___x_594_, 0);
v_isSharedCheck_604_ = !lean_is_exclusive(v___x_594_);
if (v_isSharedCheck_604_ == 0)
{
v___x_597_ = v___x_594_;
v_isShared_598_ = v_isSharedCheck_604_;
goto v_resetjp_596_;
}
else
{
lean_inc(v_a_595_);
lean_dec(v___x_594_);
v___x_597_ = lean_box(0);
v_isShared_598_ = v_isSharedCheck_604_;
goto v_resetjp_596_;
}
v_resetjp_596_:
{
lean_object* v___x_599_; lean_object* v___x_600_; lean_object* v___x_602_; 
v___x_599_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__46, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__46_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__46);
v___x_600_ = lean_string_append(v___x_599_, v_a_595_);
lean_dec(v_a_595_);
if (v_isShared_598_ == 0)
{
lean_ctor_set(v___x_597_, 0, v___x_600_);
v___x_602_ = v___x_597_;
goto v_reusejp_601_;
}
else
{
lean_object* v_reuseFailAlloc_603_; 
v_reuseFailAlloc_603_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_603_, 0, v___x_600_);
v___x_602_ = v_reuseFailAlloc_603_;
goto v_reusejp_601_;
}
v_reusejp_601_:
{
return v___x_602_;
}
}
}
else
{
if (lean_obj_tag(v___x_594_) == 0)
{
lean_object* v_a_605_; lean_object* v___x_607_; uint8_t v_isShared_608_; uint8_t v_isSharedCheck_612_; 
lean_dec(v_a_592_);
lean_dec(v_a_571_);
lean_dec(v_a_550_);
lean_dec(v_a_529_);
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
lean_dec(v_json_445_);
v_a_605_ = lean_ctor_get(v___x_594_, 0);
v_isSharedCheck_612_ = !lean_is_exclusive(v___x_594_);
if (v_isSharedCheck_612_ == 0)
{
v___x_607_ = v___x_594_;
v_isShared_608_ = v_isSharedCheck_612_;
goto v_resetjp_606_;
}
else
{
lean_inc(v_a_605_);
lean_dec(v___x_594_);
v___x_607_ = lean_box(0);
v_isShared_608_ = v_isSharedCheck_612_;
goto v_resetjp_606_;
}
v_resetjp_606_:
{
lean_object* v___x_610_; 
if (v_isShared_608_ == 0)
{
lean_ctor_set_tag(v___x_607_, 0);
v___x_610_ = v___x_607_;
goto v_reusejp_609_;
}
else
{
lean_object* v_reuseFailAlloc_611_; 
v_reuseFailAlloc_611_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_611_, 0, v_a_605_);
v___x_610_ = v_reuseFailAlloc_611_;
goto v_reusejp_609_;
}
v_reusejp_609_:
{
return v___x_610_;
}
}
}
else
{
lean_object* v_a_613_; lean_object* v___x_614_; lean_object* v___x_615_; 
v_a_613_ = lean_ctor_get(v___x_594_, 0);
lean_inc(v_a_613_);
lean_dec_ref_known(v___x_594_, 1);
v___x_614_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__47));
v___x_615_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4PolicyMain_instFromJsonRequest_fromJson_spec__4(v_json_445_, v___x_614_);
if (lean_obj_tag(v___x_615_) == 0)
{
lean_object* v_a_616_; lean_object* v___x_618_; uint8_t v_isShared_619_; uint8_t v_isSharedCheck_625_; 
lean_dec(v_a_613_);
lean_dec(v_a_592_);
lean_dec(v_a_571_);
lean_dec(v_a_550_);
lean_dec(v_a_529_);
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
v_a_616_ = lean_ctor_get(v___x_615_, 0);
v_isSharedCheck_625_ = !lean_is_exclusive(v___x_615_);
if (v_isSharedCheck_625_ == 0)
{
v___x_618_ = v___x_615_;
v_isShared_619_ = v_isSharedCheck_625_;
goto v_resetjp_617_;
}
else
{
lean_inc(v_a_616_);
lean_dec(v___x_615_);
v___x_618_ = lean_box(0);
v_isShared_619_ = v_isSharedCheck_625_;
goto v_resetjp_617_;
}
v_resetjp_617_:
{
lean_object* v___x_620_; lean_object* v___x_621_; lean_object* v___x_623_; 
v___x_620_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__51, &lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__51_once, _init_lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson___closed__51);
v___x_621_ = lean_string_append(v___x_620_, v_a_616_);
lean_dec(v_a_616_);
if (v_isShared_619_ == 0)
{
lean_ctor_set(v___x_618_, 0, v___x_621_);
v___x_623_ = v___x_618_;
goto v_reusejp_622_;
}
else
{
lean_object* v_reuseFailAlloc_624_; 
v_reuseFailAlloc_624_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_624_, 0, v___x_621_);
v___x_623_ = v_reuseFailAlloc_624_;
goto v_reusejp_622_;
}
v_reusejp_622_:
{
return v___x_623_;
}
}
}
else
{
if (lean_obj_tag(v___x_615_) == 0)
{
lean_object* v_a_626_; lean_object* v___x_628_; uint8_t v_isShared_629_; uint8_t v_isSharedCheck_633_; 
lean_dec(v_a_613_);
lean_dec(v_a_592_);
lean_dec(v_a_571_);
lean_dec(v_a_550_);
lean_dec(v_a_529_);
lean_dec(v_a_508_);
lean_dec(v_a_487_);
lean_dec(v_a_466_);
v_a_626_ = lean_ctor_get(v___x_615_, 0);
v_isSharedCheck_633_ = !lean_is_exclusive(v___x_615_);
if (v_isSharedCheck_633_ == 0)
{
v___x_628_ = v___x_615_;
v_isShared_629_ = v_isSharedCheck_633_;
goto v_resetjp_627_;
}
else
{
lean_inc(v_a_626_);
lean_dec(v___x_615_);
v___x_628_ = lean_box(0);
v_isShared_629_ = v_isSharedCheck_633_;
goto v_resetjp_627_;
}
v_resetjp_627_:
{
lean_object* v___x_631_; 
if (v_isShared_629_ == 0)
{
lean_ctor_set_tag(v___x_628_, 0);
v___x_631_ = v___x_628_;
goto v_reusejp_630_;
}
else
{
lean_object* v_reuseFailAlloc_632_; 
v_reuseFailAlloc_632_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_632_, 0, v_a_626_);
v___x_631_ = v_reuseFailAlloc_632_;
goto v_reusejp_630_;
}
v_reusejp_630_:
{
return v___x_631_;
}
}
}
else
{
lean_object* v_a_634_; lean_object* v___x_636_; uint8_t v_isShared_637_; uint8_t v_isSharedCheck_642_; 
v_a_634_ = lean_ctor_get(v___x_615_, 0);
v_isSharedCheck_642_ = !lean_is_exclusive(v___x_615_);
if (v_isSharedCheck_642_ == 0)
{
v___x_636_ = v___x_615_;
v_isShared_637_ = v_isSharedCheck_642_;
goto v_resetjp_635_;
}
else
{
lean_inc(v_a_634_);
lean_dec(v___x_615_);
v___x_636_ = lean_box(0);
v_isShared_637_ = v_isSharedCheck_642_;
goto v_resetjp_635_;
}
v_resetjp_635_:
{
lean_object* v___x_638_; lean_object* v___x_640_; 
v___x_638_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v___x_638_, 0, v_a_466_);
lean_ctor_set(v___x_638_, 1, v_a_487_);
lean_ctor_set(v___x_638_, 2, v_a_508_);
lean_ctor_set(v___x_638_, 3, v_a_529_);
lean_ctor_set(v___x_638_, 4, v_a_550_);
lean_ctor_set(v___x_638_, 5, v_a_571_);
lean_ctor_set(v___x_638_, 6, v_a_592_);
lean_ctor_set(v___x_638_, 7, v_a_613_);
lean_ctor_set(v___x_638_, 8, v_a_634_);
if (v_isShared_637_ == 0)
{
lean_ctor_set(v___x_636_, 0, v___x_638_);
v___x_640_ = v___x_636_;
goto v_reusejp_639_;
}
else
{
lean_object* v_reuseFailAlloc_641_; 
v_reuseFailAlloc_641_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_641_, 0, v___x_638_);
v___x_640_ = v_reuseFailAlloc_641_;
goto v_reusejp_639_;
}
v_reusejp_639_:
{
return v___x_640_;
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Option_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__0(lean_object* v_x_645_){
_start:
{
if (lean_obj_tag(v_x_645_) == 0)
{
lean_object* v___x_646_; 
v___x_646_ = lean_box(0);
return v___x_646_;
}
else
{
lean_object* v_val_647_; lean_object* v___x_649_; uint8_t v_isShared_650_; uint8_t v_isSharedCheck_655_; 
v_val_647_ = lean_ctor_get(v_x_645_, 0);
v_isSharedCheck_655_ = !lean_is_exclusive(v_x_645_);
if (v_isSharedCheck_655_ == 0)
{
v___x_649_ = v_x_645_;
v_isShared_650_ = v_isSharedCheck_655_;
goto v_resetjp_648_;
}
else
{
lean_inc(v_val_647_);
lean_dec(v_x_645_);
v___x_649_ = lean_box(0);
v_isShared_650_ = v_isSharedCheck_655_;
goto v_resetjp_648_;
}
v_resetjp_648_:
{
lean_object* v___x_651_; lean_object* v___x_653_; 
v___x_651_ = l_Lean_JsonNumber_fromNat(v_val_647_);
if (v_isShared_650_ == 0)
{
lean_ctor_set_tag(v___x_649_, 2);
lean_ctor_set(v___x_649_, 0, v___x_651_);
v___x_653_ = v___x_649_;
goto v_reusejp_652_;
}
else
{
lean_object* v_reuseFailAlloc_654_; 
v_reuseFailAlloc_654_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v_reuseFailAlloc_654_, 0, v___x_651_);
v___x_653_ = v_reuseFailAlloc_654_;
goto v_reusejp_652_;
}
v_reusejp_652_:
{
return v___x_653_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__2(lean_object* v_a_656_, lean_object* v_a_657_){
_start:
{
if (lean_obj_tag(v_a_656_) == 0)
{
lean_object* v___x_658_; 
v___x_658_ = lean_array_to_list(v_a_657_);
return v___x_658_;
}
else
{
lean_object* v_head_659_; lean_object* v_tail_660_; lean_object* v___x_661_; 
v_head_659_ = lean_ctor_get(v_a_656_, 0);
lean_inc(v_head_659_);
v_tail_660_ = lean_ctor_get(v_a_656_, 1);
lean_inc(v_tail_660_);
lean_dec_ref_known(v_a_656_, 2);
v___x_661_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_657_, v_head_659_);
v_a_656_ = v_tail_660_;
v_a_657_ = v___x_661_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1_spec__1_spec__2(size_t v_sz_663_, size_t v_i_664_, lean_object* v_bs_665_){
_start:
{
uint8_t v___x_666_; 
v___x_666_ = lean_usize_dec_lt(v_i_664_, v_sz_663_);
if (v___x_666_ == 0)
{
return v_bs_665_;
}
else
{
lean_object* v_v_667_; lean_object* v___x_668_; lean_object* v_bs_x27_669_; lean_object* v___x_670_; lean_object* v___x_671_; size_t v___x_672_; size_t v___x_673_; lean_object* v___x_674_; 
v_v_667_ = lean_array_uget(v_bs_665_, v_i_664_);
v___x_668_ = lean_unsigned_to_nat(0u);
v_bs_x27_669_ = lean_array_uset(v_bs_665_, v_i_664_, v___x_668_);
v___x_670_ = l_Lean_JsonNumber_fromNat(v_v_667_);
v___x_671_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_671_, 0, v___x_670_);
v___x_672_ = ((size_t)1ULL);
v___x_673_ = lean_usize_add(v_i_664_, v___x_672_);
v___x_674_ = lean_array_uset(v_bs_x27_669_, v_i_664_, v___x_671_);
v_i_664_ = v___x_673_;
v_bs_665_ = v___x_674_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1_spec__1_spec__2___boxed(lean_object* v_sz_676_, lean_object* v_i_677_, lean_object* v_bs_678_){
_start:
{
size_t v_sz_boxed_679_; size_t v_i_boxed_680_; lean_object* v_res_681_; 
v_sz_boxed_679_ = lean_unbox_usize(v_sz_676_);
lean_dec(v_sz_676_);
v_i_boxed_680_ = lean_unbox_usize(v_i_677_);
lean_dec(v_i_677_);
v_res_681_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1_spec__1_spec__2(v_sz_boxed_679_, v_i_boxed_680_, v_bs_678_);
return v_res_681_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_toJson___at___00Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1_spec__1(lean_object* v_a_682_){
_start:
{
size_t v_sz_683_; size_t v___x_684_; lean_object* v___x_685_; lean_object* v___x_686_; 
v_sz_683_ = lean_array_size(v_a_682_);
v___x_684_ = ((size_t)0ULL);
v___x_685_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1_spec__1_spec__2(v_sz_683_, v___x_684_, v_a_682_);
v___x_686_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_686_, 0, v___x_685_);
return v___x_686_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1(lean_object* v_a_687_){
_start:
{
lean_object* v___x_688_; lean_object* v___x_689_; 
v___x_688_ = lean_array_mk(v_a_687_);
v___x_689_ = lp_agiBlueprint_Lean_Array_toJson___at___00Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1_spec__1(v___x_688_);
return v___x_689_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson(lean_object* v_x_698_){
_start:
{
lean_object* v_choice_699_; lean_object* v_passive_700_; lean_object* v_certificate_701_; lean_object* v_fallback_702_; lean_object* v_afterReply_703_; lean_object* v_candidates_704_; lean_object* v___x_705_; lean_object* v___x_706_; lean_object* v___x_707_; lean_object* v___x_708_; lean_object* v___x_709_; lean_object* v___x_710_; lean_object* v___x_711_; lean_object* v___x_712_; lean_object* v___x_713_; lean_object* v___x_714_; lean_object* v___x_715_; lean_object* v___x_716_; lean_object* v___x_717_; lean_object* v___x_718_; lean_object* v___x_719_; lean_object* v___x_720_; lean_object* v___x_721_; lean_object* v___x_722_; lean_object* v___x_723_; lean_object* v___x_724_; lean_object* v___x_725_; lean_object* v___x_726_; lean_object* v___x_727_; lean_object* v___x_728_; lean_object* v___x_729_; lean_object* v___x_730_; lean_object* v___x_731_; lean_object* v___x_732_; lean_object* v___x_733_; lean_object* v___x_734_; lean_object* v___x_735_; lean_object* v___x_736_; lean_object* v___x_737_; lean_object* v___x_738_; lean_object* v___x_739_; lean_object* v___x_740_; lean_object* v___x_741_; 
v_choice_699_ = lean_ctor_get(v_x_698_, 0);
lean_inc(v_choice_699_);
v_passive_700_ = lean_ctor_get(v_x_698_, 1);
lean_inc(v_passive_700_);
v_certificate_701_ = lean_ctor_get(v_x_698_, 2);
lean_inc(v_certificate_701_);
v_fallback_702_ = lean_ctor_get(v_x_698_, 3);
lean_inc(v_fallback_702_);
v_afterReply_703_ = lean_ctor_get(v_x_698_, 4);
lean_inc(v_afterReply_703_);
v_candidates_704_ = lean_ctor_get(v_x_698_, 5);
lean_inc(v_candidates_704_);
lean_dec_ref(v_x_698_);
v___x_705_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__0));
v___x_706_ = lp_agiBlueprint_Lean_Option_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__0(v_choice_699_);
v___x_707_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_707_, 0, v___x_705_);
lean_ctor_set(v___x_707_, 1, v___x_706_);
v___x_708_ = lean_box(0);
v___x_709_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_709_, 0, v___x_707_);
lean_ctor_set(v___x_709_, 1, v___x_708_);
v___x_710_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__1));
v___x_711_ = l_Lean_JsonNumber_fromNat(v_passive_700_);
v___x_712_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_712_, 0, v___x_711_);
v___x_713_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_713_, 0, v___x_710_);
lean_ctor_set(v___x_713_, 1, v___x_712_);
v___x_714_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_714_, 0, v___x_713_);
lean_ctor_set(v___x_714_, 1, v___x_708_);
v___x_715_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__2));
v___x_716_ = l_Lean_JsonNumber_fromNat(v_certificate_701_);
v___x_717_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_717_, 0, v___x_716_);
v___x_718_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_718_, 0, v___x_715_);
lean_ctor_set(v___x_718_, 1, v___x_717_);
v___x_719_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_719_, 0, v___x_718_);
lean_ctor_set(v___x_719_, 1, v___x_708_);
v___x_720_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__3));
v___x_721_ = l_Lean_JsonNumber_fromNat(v_fallback_702_);
v___x_722_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_722_, 0, v___x_721_);
v___x_723_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_723_, 0, v___x_720_);
lean_ctor_set(v___x_723_, 1, v___x_722_);
v___x_724_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_724_, 0, v___x_723_);
lean_ctor_set(v___x_724_, 1, v___x_708_);
v___x_725_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__4));
v___x_726_ = lp_agiBlueprint_Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1(v_afterReply_703_);
v___x_727_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_727_, 0, v___x_725_);
lean_ctor_set(v___x_727_, 1, v___x_726_);
v___x_728_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_728_, 0, v___x_727_);
lean_ctor_set(v___x_728_, 1, v___x_708_);
v___x_729_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__5));
v___x_730_ = lp_agiBlueprint_Lean_List_toJson___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__1(v_candidates_704_);
v___x_731_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_731_, 0, v___x_729_);
lean_ctor_set(v___x_731_, 1, v___x_730_);
v___x_732_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_732_, 0, v___x_731_);
lean_ctor_set(v___x_732_, 1, v___x_708_);
v___x_733_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_733_, 0, v___x_732_);
lean_ctor_set(v___x_733_, 1, v___x_708_);
v___x_734_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_734_, 0, v___x_728_);
lean_ctor_set(v___x_734_, 1, v___x_733_);
v___x_735_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_735_, 0, v___x_724_);
lean_ctor_set(v___x_735_, 1, v___x_734_);
v___x_736_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_736_, 0, v___x_719_);
lean_ctor_set(v___x_736_, 1, v___x_735_);
v___x_737_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_737_, 0, v___x_714_);
lean_ctor_set(v___x_737_, 1, v___x_736_);
v___x_738_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_738_, 0, v___x_709_);
lean_ctor_set(v___x_738_, 1, v___x_737_);
v___x_739_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson___closed__6));
v___x_740_ = lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00F4PolicyMain_instToJsonAnswer_toJson_spec__2(v___x_738_, v___x_739_);
v___x_741_ = l_Lean_Json_mkObj(v___x_740_);
lean_dec(v___x_740_);
return v___x_741_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__0(lean_object* v_prices_744_, lean_object* v_q_745_){
_start:
{
lean_object* v___x_746_; 
v___x_746_ = lean_array_fget_borrowed(v_prices_744_, v_q_745_);
lean_inc(v___x_746_);
return v___x_746_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__0___boxed(lean_object* v_prices_747_, lean_object* v_q_748_){
_start:
{
lean_object* v_res_749_; 
v_res_749_ = lp_agiBlueprint_F4PolicyMain_evaluate___lam__0(v_prices_747_, v_q_748_);
lean_dec(v_q_748_);
lean_dec_ref(v_prices_747_);
return v_res_749_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__1(lean_object* v___x_750_, lean_object* v_losses_751_, lean_object* v___x_752_, lean_object* v_w_753_, lean_object* v_x_754_, lean_object* v_a_755_){
_start:
{
lean_object* v___x_756_; lean_object* v___x_757_; 
v___x_756_ = lean_array_get_borrowed(v___x_750_, v_losses_751_, v_w_753_);
v___x_757_ = lean_array_get_borrowed(v___x_752_, v___x_756_, v_a_755_);
lean_inc(v___x_757_);
return v___x_757_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__1___boxed(lean_object* v___x_758_, lean_object* v_losses_759_, lean_object* v___x_760_, lean_object* v_w_761_, lean_object* v_x_762_, lean_object* v_a_763_){
_start:
{
lean_object* v_res_764_; 
v_res_764_ = lp_agiBlueprint_F4PolicyMain_evaluate___lam__1(v___x_758_, v_losses_759_, v___x_760_, v_w_761_, v_x_762_, v_a_763_);
lean_dec(v_a_763_);
lean_dec(v_w_761_);
lean_dec(v___x_760_);
lean_dec_ref(v_losses_759_);
lean_dec_ref(v___x_758_);
return v_res_764_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__2(lean_object* v___x_765_, lean_object* v_expected_766_, lean_object* v___x_767_, lean_object* v_w_768_, lean_object* v_x_769_, lean_object* v_i_770_){
_start:
{
lean_object* v___x_771_; lean_object* v___x_772_; 
v___x_771_ = lean_array_get_borrowed(v___x_765_, v_expected_766_, v_w_768_);
v___x_772_ = lean_array_get_borrowed(v___x_767_, v___x_771_, v_i_770_);
lean_inc(v___x_772_);
return v___x_772_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__2___boxed(lean_object* v___x_773_, lean_object* v_expected_774_, lean_object* v___x_775_, lean_object* v_w_776_, lean_object* v_x_777_, lean_object* v_i_778_){
_start:
{
lean_object* v_res_779_; 
v_res_779_ = lp_agiBlueprint_F4PolicyMain_evaluate___lam__2(v___x_773_, v_expected_774_, v___x_775_, v_w_776_, v_x_777_, v_i_778_);
lean_dec(v_i_778_);
lean_dec(v_x_777_);
lean_dec(v_w_776_);
lean_dec(v___x_775_);
lean_dec_ref(v_expected_774_);
lean_dec_ref(v___x_773_);
return v_res_779_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__3(lean_object* v___x_780_, lean_object* v_replies_781_, lean_object* v___x_782_, lean_object* v___x_783_, lean_object* v___x_784_, lean_object* v_w_785_, lean_object* v_q_786_){
_start:
{
lean_object* v___x_787_; lean_object* v___x_788_; uint8_t v___x_789_; 
v___x_787_ = lean_array_get_borrowed(v___x_780_, v_replies_781_, v_w_785_);
v___x_788_ = lean_array_get_borrowed(v___x_782_, v___x_787_, v_q_786_);
v___x_789_ = lean_nat_dec_eq(v___x_788_, v___x_783_);
if (v___x_789_ == 0)
{
lean_object* v___x_790_; lean_object* v___x_791_; 
v___x_790_ = lean_unsigned_to_nat(2u);
v___x_791_ = lean_nat_mod(v___x_784_, v___x_790_);
return v___x_791_;
}
else
{
lean_object* v___x_792_; lean_object* v___x_793_; 
v___x_792_ = lean_unsigned_to_nat(2u);
v___x_793_ = lean_nat_mod(v___x_783_, v___x_792_);
return v___x_793_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__3___boxed(lean_object* v___x_794_, lean_object* v_replies_795_, lean_object* v___x_796_, lean_object* v___x_797_, lean_object* v___x_798_, lean_object* v_w_799_, lean_object* v_q_800_){
_start:
{
lean_object* v_res_801_; 
v_res_801_ = lp_agiBlueprint_F4PolicyMain_evaluate___lam__3(v___x_794_, v_replies_795_, v___x_796_, v___x_797_, v___x_798_, v_w_799_, v_q_800_);
lean_dec(v_q_800_);
lean_dec(v_w_799_);
lean_dec(v___x_798_);
lean_dec(v___x_797_);
lean_dec(v___x_796_);
lean_dec_ref(v_replies_795_);
lean_dec_ref(v___x_794_);
return v_res_801_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__4(lean_object* v_m_802_, lean_object* v_ws_803_, lean_object* v_val_804_, lean_object* v___x_805_, lean_object* v_r_806_){
_start:
{
lean_object* v___x_807_; lean_object* v___x_808_; 
lean_inc_ref(v_m_802_);
v___x_807_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_802_, v_ws_803_, v_val_804_, v_r_806_);
v___x_808_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_802_, v___x_805_, v___x_807_);
return v___x_808_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate___lam__4___boxed(lean_object* v_m_809_, lean_object* v_ws_810_, lean_object* v_val_811_, lean_object* v___x_812_, lean_object* v_r_813_){
_start:
{
lean_object* v_res_814_; 
v_res_814_ = lp_agiBlueprint_F4PolicyMain_evaluate___lam__4(v_m_809_, v_ws_810_, v_val_811_, v___x_812_, v_r_813_);
lean_dec(v_r_813_);
return v_res_814_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__7(lean_object* v_as_815_, size_t v_i_816_, size_t v_stop_817_){
_start:
{
uint8_t v___x_818_; 
v___x_818_ = lean_usize_dec_eq(v_i_816_, v_stop_817_);
if (v___x_818_ == 0)
{
lean_object* v___x_819_; lean_object* v___x_820_; uint8_t v___x_821_; 
v___x_819_ = lean_array_uget_borrowed(v_as_815_, v_i_816_);
v___x_820_ = lean_unsigned_to_nat(1u);
v___x_821_ = lean_nat_dec_lt(v___x_820_, v___x_819_);
if (v___x_821_ == 0)
{
size_t v___x_822_; size_t v___x_823_; 
v___x_822_ = ((size_t)1ULL);
v___x_823_ = lean_usize_add(v_i_816_, v___x_822_);
v_i_816_ = v___x_823_;
goto _start;
}
else
{
return v___x_821_;
}
}
else
{
uint8_t v___x_825_; 
v___x_825_ = 0;
return v___x_825_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__7___boxed(lean_object* v_as_826_, lean_object* v_i_827_, lean_object* v_stop_828_){
_start:
{
size_t v_i_boxed_829_; size_t v_stop_boxed_830_; uint8_t v_res_831_; lean_object* v_r_832_; 
v_i_boxed_829_ = lean_unbox_usize(v_i_827_);
lean_dec(v_i_827_);
v_stop_boxed_830_ = lean_unbox_usize(v_stop_828_);
lean_dec(v_stop_828_);
v_res_831_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__7(v_as_826_, v_i_boxed_829_, v_stop_boxed_830_);
lean_dec_ref(v_as_826_);
v_r_832_ = lean_box(v_res_831_);
return v_r_832_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__8(lean_object* v_x_833_, lean_object* v___x_834_, lean_object* v_n_835_, uint8_t v___y_836_, lean_object* v_as_837_, size_t v_i_838_, size_t v_stop_839_){
_start:
{
uint8_t v___x_840_; 
v___x_840_ = lean_usize_dec_eq(v_i_838_, v_stop_839_);
if (v___x_840_ == 0)
{
lean_object* v_prices_841_; uint8_t v___x_842_; uint8_t v___y_844_; lean_object* v___x_848_; lean_object* v___x_849_; lean_object* v___x_850_; uint8_t v___x_851_; 
v_prices_841_ = lean_ctor_get(v_x_833_, 3);
v___x_842_ = 1;
v___x_848_ = lean_array_uget_borrowed(v_as_837_, v_i_838_);
v___x_849_ = lean_array_get_size(v___x_848_);
v___x_850_ = lean_array_get_size(v_prices_841_);
v___x_851_ = lean_nat_dec_eq(v___x_849_, v___x_850_);
if (v___x_851_ == 0)
{
uint8_t v___x_852_; 
v___x_852_ = lean_nat_dec_eq(v___x_834_, v_n_835_);
v___y_844_ = v___x_852_;
goto v___jp_843_;
}
else
{
lean_object* v___x_853_; uint8_t v___x_854_; 
v___x_853_ = lean_unsigned_to_nat(0u);
v___x_854_ = lean_nat_dec_lt(v___x_853_, v___x_849_);
if (v___x_854_ == 0)
{
v___y_844_ = v___y_836_;
goto v___jp_843_;
}
else
{
if (v___x_854_ == 0)
{
v___y_844_ = v___y_836_;
goto v___jp_843_;
}
else
{
size_t v___x_855_; size_t v___x_856_; uint8_t v___x_857_; 
v___x_855_ = ((size_t)0ULL);
v___x_856_ = lean_usize_of_nat(v___x_849_);
v___x_857_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__7(v___x_848_, v___x_855_, v___x_856_);
v___y_844_ = v___x_857_;
goto v___jp_843_;
}
}
}
v___jp_843_:
{
if (v___y_844_ == 0)
{
size_t v___x_845_; size_t v___x_846_; 
v___x_845_ = ((size_t)1ULL);
v___x_846_ = lean_usize_add(v_i_838_, v___x_845_);
v_i_838_ = v___x_846_;
goto _start;
}
else
{
return v___x_842_;
}
}
}
else
{
uint8_t v___x_858_; 
v___x_858_ = 0;
return v___x_858_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__8___boxed(lean_object* v_x_859_, lean_object* v___x_860_, lean_object* v_n_861_, lean_object* v___y_862_, lean_object* v_as_863_, lean_object* v_i_864_, lean_object* v_stop_865_){
_start:
{
uint8_t v___y_3568__boxed_866_; size_t v_i_boxed_867_; size_t v_stop_boxed_868_; uint8_t v_res_869_; lean_object* v_r_870_; 
v___y_3568__boxed_866_ = lean_unbox(v___y_862_);
v_i_boxed_867_ = lean_unbox_usize(v_i_864_);
lean_dec(v_i_864_);
v_stop_boxed_868_ = lean_unbox_usize(v_stop_865_);
lean_dec(v_stop_865_);
v_res_869_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__8(v_x_859_, v___x_860_, v_n_861_, v___y_3568__boxed_866_, v_as_863_, v_i_boxed_867_, v_stop_boxed_868_);
lean_dec_ref(v_as_863_);
lean_dec(v_n_861_);
lean_dec(v___x_860_);
lean_dec_ref(v_x_859_);
v_r_870_ = lean_box(v_res_869_);
return v_r_870_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__9(lean_object* v_actions_871_, lean_object* v___x_872_, lean_object* v_n_873_, uint8_t v___y_874_, lean_object* v_as_875_, size_t v_i_876_, size_t v_stop_877_){
_start:
{
uint8_t v___x_878_; 
v___x_878_ = lean_usize_dec_eq(v_i_876_, v_stop_877_);
if (v___x_878_ == 0)
{
uint8_t v___x_879_; uint8_t v___y_881_; lean_object* v___x_885_; lean_object* v___x_886_; uint8_t v___x_887_; 
v___x_879_ = 1;
v___x_885_ = lean_array_uget_borrowed(v_as_875_, v_i_876_);
v___x_886_ = lean_array_get_size(v___x_885_);
v___x_887_ = lean_nat_dec_eq(v___x_886_, v_actions_871_);
if (v___x_887_ == 0)
{
uint8_t v___x_888_; 
v___x_888_ = lean_nat_dec_eq(v___x_872_, v_n_873_);
v___y_881_ = v___x_888_;
goto v___jp_880_;
}
else
{
v___y_881_ = v___y_874_;
goto v___jp_880_;
}
v___jp_880_:
{
if (v___y_881_ == 0)
{
size_t v___x_882_; size_t v___x_883_; 
v___x_882_ = ((size_t)1ULL);
v___x_883_ = lean_usize_add(v_i_876_, v___x_882_);
v_i_876_ = v___x_883_;
goto _start;
}
else
{
return v___x_879_;
}
}
}
else
{
uint8_t v___x_889_; 
v___x_889_ = 0;
return v___x_889_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__9___boxed(lean_object* v_actions_890_, lean_object* v___x_891_, lean_object* v_n_892_, lean_object* v___y_893_, lean_object* v_as_894_, lean_object* v_i_895_, lean_object* v_stop_896_){
_start:
{
uint8_t v___y_3610__boxed_897_; size_t v_i_boxed_898_; size_t v_stop_boxed_899_; uint8_t v_res_900_; lean_object* v_r_901_; 
v___y_3610__boxed_897_ = lean_unbox(v___y_893_);
v_i_boxed_898_ = lean_unbox_usize(v_i_895_);
lean_dec(v_i_895_);
v_stop_boxed_899_ = lean_unbox_usize(v_stop_896_);
lean_dec(v_stop_896_);
v_res_900_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__9(v_actions_890_, v___x_891_, v_n_892_, v___y_3610__boxed_897_, v_as_894_, v_i_boxed_898_, v_stop_boxed_899_);
lean_dec_ref(v_as_894_);
lean_dec(v_n_892_);
lean_dec(v___x_891_);
lean_dec(v_actions_890_);
v_r_901_ = lean_box(v_res_900_);
return v_r_901_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__0(lean_object* v_sensors_902_, lean_object* v_x_903_){
_start:
{
if (lean_obj_tag(v_x_903_) == 0)
{
uint8_t v___x_904_; 
v___x_904_ = 0;
return v___x_904_;
}
else
{
lean_object* v_head_905_; lean_object* v_tail_906_; lean_object* v_fst_907_; uint8_t v___x_908_; 
v_head_905_ = lean_ctor_get(v_x_903_, 0);
v_tail_906_ = lean_ctor_get(v_x_903_, 1);
v_fst_907_ = lean_ctor_get(v_head_905_, 0);
v___x_908_ = lean_nat_dec_le(v_sensors_902_, v_fst_907_);
if (v___x_908_ == 0)
{
v_x_903_ = v_tail_906_;
goto _start;
}
else
{
return v___x_908_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__0___boxed(lean_object* v_sensors_910_, lean_object* v_x_911_){
_start:
{
uint8_t v_res_912_; lean_object* v_r_913_; 
v_res_912_ = lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__0(v_sensors_910_, v_x_911_);
lean_dec(v_x_911_);
lean_dec(v_sensors_910_);
v_r_913_ = lean_box(v_res_912_);
return v_r_913_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__1(lean_object* v_sensors_914_, lean_object* v_x_915_){
_start:
{
if (lean_obj_tag(v_x_915_) == 0)
{
uint8_t v___x_916_; 
v___x_916_ = 0;
return v___x_916_;
}
else
{
lean_object* v_head_917_; lean_object* v_tail_918_; uint8_t v___x_919_; 
v_head_917_ = lean_ctor_get(v_x_915_, 0);
v_tail_918_ = lean_ctor_get(v_x_915_, 1);
v___x_919_ = lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__0(v_sensors_914_, v_head_917_);
if (v___x_919_ == 0)
{
v_x_915_ = v_tail_918_;
goto _start;
}
else
{
return v___x_919_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__1___boxed(lean_object* v_sensors_921_, lean_object* v_x_922_){
_start:
{
uint8_t v_res_923_; lean_object* v_r_924_; 
v_res_923_ = lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__1(v_sensors_921_, v_x_922_);
lean_dec(v_x_922_);
lean_dec(v_sensors_921_);
v_r_924_ = lean_box(v_res_923_);
return v_r_924_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___redArg(lean_object* v_m_925_, lean_object* v_w_926_, lean_object* v_epoch_927_, lean_object* v_x_928_){
_start:
{
if (lean_obj_tag(v_x_928_) == 0)
{
uint8_t v___x_929_; 
lean_dec(v_epoch_927_);
lean_dec(v_w_926_);
lean_dec_ref(v_m_925_);
v___x_929_ = 0;
return v___x_929_;
}
else
{
lean_object* v_head_930_; lean_object* v_snd_931_; 
v_head_930_ = lean_ctor_get(v_x_928_, 0);
v_snd_931_ = lean_ctor_get(v_head_930_, 1);
if (lean_obj_tag(v_snd_931_) == 0)
{
lean_object* v_tail_932_; 
v_tail_932_ = lean_ctor_get(v_x_928_, 1);
lean_inc(v_tail_932_);
lean_dec_ref_known(v_x_928_, 2);
v_x_928_ = v_tail_932_;
goto _start;
}
else
{
lean_object* v_tail_934_; lean_object* v_fst_935_; lean_object* v_val_936_; lean_object* v_expected_937_; lean_object* v___x_938_; uint8_t v___x_939_; 
lean_inc_ref(v_snd_931_);
lean_inc(v_head_930_);
v_tail_934_ = lean_ctor_get(v_x_928_, 1);
lean_inc(v_tail_934_);
lean_dec_ref_known(v_x_928_, 2);
v_fst_935_ = lean_ctor_get(v_head_930_, 0);
lean_inc(v_fst_935_);
lean_dec(v_head_930_);
v_val_936_ = lean_ctor_get(v_snd_931_, 0);
lean_inc(v_val_936_);
lean_dec_ref_known(v_snd_931_, 1);
v_expected_937_ = lean_ctor_get(v_m_925_, 3);
lean_inc(v_expected_937_);
lean_inc(v_epoch_927_);
lean_inc(v_w_926_);
v___x_938_ = lean_apply_3(v_expected_937_, v_w_926_, v_epoch_927_, v_fst_935_);
v___x_939_ = lean_nat_dec_eq(v_val_936_, v___x_938_);
lean_dec(v___x_938_);
lean_dec(v_val_936_);
if (v___x_939_ == 0)
{
uint8_t v___x_940_; 
lean_dec(v_tail_934_);
lean_dec(v_epoch_927_);
lean_dec(v_w_926_);
lean_dec_ref(v_m_925_);
v___x_940_ = 1;
return v___x_940_;
}
else
{
v_x_928_ = v_tail_934_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___redArg___boxed(lean_object* v_m_942_, lean_object* v_w_943_, lean_object* v_epoch_944_, lean_object* v_x_945_){
_start:
{
uint8_t v_res_946_; lean_object* v_r_947_; 
v_res_946_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___redArg(v_m_942_, v_w_943_, v_epoch_944_, v_x_945_);
v_r_947_ = lean_box(v_res_946_);
return v_r_947_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__5___redArg(lean_object* v_m_948_, lean_object* v___x_949_, lean_object* v_w_950_, lean_object* v_a_951_, lean_object* v_a_952_){
_start:
{
if (lean_obj_tag(v_a_951_) == 0)
{
lean_object* v___x_953_; 
lean_dec(v_w_950_);
lean_dec(v___x_949_);
lean_dec_ref(v_m_948_);
v___x_953_ = l_List_reverse___redArg(v_a_952_);
return v___x_953_;
}
else
{
lean_object* v_head_954_; lean_object* v_tail_955_; lean_object* v___x_957_; uint8_t v_isShared_958_; uint8_t v_isSharedCheck_965_; 
v_head_954_ = lean_ctor_get(v_a_951_, 0);
v_tail_955_ = lean_ctor_get(v_a_951_, 1);
v_isSharedCheck_965_ = !lean_is_exclusive(v_a_951_);
if (v_isSharedCheck_965_ == 0)
{
v___x_957_ = v_a_951_;
v_isShared_958_ = v_isSharedCheck_965_;
goto v_resetjp_956_;
}
else
{
lean_inc(v_tail_955_);
lean_inc(v_head_954_);
lean_dec(v_a_951_);
v___x_957_ = lean_box(0);
v_isShared_958_ = v_isSharedCheck_965_;
goto v_resetjp_956_;
}
v_resetjp_956_:
{
uint8_t v___x_959_; 
lean_inc(v_head_954_);
lean_inc(v___x_949_);
lean_inc(v_w_950_);
lean_inc_ref(v_m_948_);
v___x_959_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___redArg(v_m_948_, v_w_950_, v___x_949_, v_head_954_);
if (v___x_959_ == 0)
{
lean_del_object(v___x_957_);
lean_dec(v_head_954_);
v_a_951_ = v_tail_955_;
goto _start;
}
else
{
lean_object* v___x_962_; 
if (v_isShared_958_ == 0)
{
lean_ctor_set(v___x_957_, 1, v_a_952_);
v___x_962_ = v___x_957_;
goto v_reusejp_961_;
}
else
{
lean_object* v_reuseFailAlloc_964_; 
v_reuseFailAlloc_964_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_964_, 0, v_head_954_);
lean_ctor_set(v_reuseFailAlloc_964_, 1, v_a_952_);
v___x_962_ = v_reuseFailAlloc_964_;
goto v_reusejp_961_;
}
v_reusejp_961_:
{
v_a_951_ = v_tail_955_;
v_a_952_ = v___x_962_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3___redArg(lean_object* v_m_966_, lean_object* v_p_967_, lean_object* v_w_968_){
_start:
{
lean_object* v_epoch_969_; lean_object* v_groups_970_; lean_object* v___x_971_; lean_object* v___x_972_; lean_object* v___x_973_; 
v_epoch_969_ = lean_ctor_get(v_p_967_, 0);
lean_inc(v_epoch_969_);
v_groups_970_ = lean_ctor_get(v_p_967_, 2);
lean_inc(v_groups_970_);
lean_dec_ref(v_p_967_);
v___x_971_ = lean_box(0);
v___x_972_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__5___redArg(v_m_966_, v_epoch_969_, v_w_968_, v_groups_970_, v___x_971_);
v___x_973_ = l_List_lengthTR___redArg(v___x_972_);
lean_dec(v___x_972_);
return v___x_973_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__4___redArg(lean_object* v_m_974_, lean_object* v_p_975_, lean_object* v_a_976_, lean_object* v_a_977_){
_start:
{
if (lean_obj_tag(v_a_976_) == 0)
{
lean_object* v___x_978_; 
lean_dec_ref(v_p_975_);
lean_dec_ref(v_m_974_);
v___x_978_ = l_List_reverse___redArg(v_a_977_);
return v___x_978_;
}
else
{
lean_object* v_head_979_; lean_object* v_tail_980_; lean_object* v___x_982_; uint8_t v_isShared_983_; uint8_t v_isSharedCheck_992_; 
v_head_979_ = lean_ctor_get(v_a_976_, 0);
v_tail_980_ = lean_ctor_get(v_a_976_, 1);
v_isSharedCheck_992_ = !lean_is_exclusive(v_a_976_);
if (v_isSharedCheck_992_ == 0)
{
v___x_982_ = v_a_976_;
v_isShared_983_ = v_isSharedCheck_992_;
goto v_resetjp_981_;
}
else
{
lean_inc(v_tail_980_);
lean_inc(v_head_979_);
lean_dec(v_a_976_);
v___x_982_ = lean_box(0);
v_isShared_983_ = v_isSharedCheck_992_;
goto v_resetjp_981_;
}
v_resetjp_981_:
{
lean_object* v_faultCap_984_; lean_object* v___x_985_; uint8_t v___x_986_; 
v_faultCap_984_ = lean_ctor_get(v_p_975_, 3);
lean_inc(v_head_979_);
lean_inc_ref(v_p_975_);
lean_inc_ref(v_m_974_);
v___x_985_ = lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3___redArg(v_m_974_, v_p_975_, v_head_979_);
v___x_986_ = lean_nat_dec_le(v___x_985_, v_faultCap_984_);
lean_dec(v___x_985_);
if (v___x_986_ == 0)
{
lean_del_object(v___x_982_);
lean_dec(v_head_979_);
v_a_976_ = v_tail_980_;
goto _start;
}
else
{
lean_object* v___x_989_; 
if (v_isShared_983_ == 0)
{
lean_ctor_set(v___x_982_, 1, v_a_977_);
v___x_989_ = v___x_982_;
goto v_reusejp_988_;
}
else
{
lean_object* v_reuseFailAlloc_991_; 
v_reuseFailAlloc_991_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_991_, 0, v_head_979_);
lean_ctor_set(v_reuseFailAlloc_991_, 1, v_a_977_);
v___x_989_ = v_reuseFailAlloc_991_;
goto v_reusejp_988_;
}
v_reusejp_988_:
{
v_a_976_ = v_tail_980_;
v_a_977_ = v___x_989_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3___redArg(lean_object* v_m_993_, lean_object* v_p_994_){
_start:
{
lean_object* v_worlds_995_; lean_object* v___x_996_; lean_object* v___x_997_; 
v_worlds_995_ = lean_ctor_get(v_m_993_, 0);
lean_inc(v_worlds_995_);
v___x_996_ = lean_box(0);
v___x_997_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__4___redArg(v_m_993_, v_p_994_, v_worlds_995_, v___x_996_);
return v___x_997_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4PolicyMain_evaluate_spec__5___redArg(lean_object* v_m_998_, lean_object* v_p_999_){
_start:
{
lean_object* v_goal_1000_; lean_object* v___x_1001_; lean_object* v___x_1002_; lean_object* v___x_1003_; 
v_goal_1000_ = lean_ctor_get(v_p_999_, 1);
lean_inc_n(v_goal_1000_, 2);
lean_inc_ref_n(v_m_998_, 2);
v___x_1001_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3___redArg(v_m_998_, v_p_999_);
lean_inc(v___x_1001_);
v___x_1002_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_998_, v_goal_1000_, v___x_1001_);
v___x_1003_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_998_, v_goal_1000_, v___x_1001_, v___x_1002_);
return v___x_1003_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9___redArg___lam__0(lean_object* v_p_1004_, lean_object* v_m_1005_, lean_object* v_q_1006_, lean_object* v_r_1007_){
_start:
{
lean_object* v_goal_1008_; lean_object* v___x_1009_; lean_object* v_ws_1010_; lean_object* v___x_1011_; lean_object* v___x_1012_; 
v_goal_1008_ = lean_ctor_get(v_p_1004_, 1);
lean_inc_n(v_goal_1008_, 2);
lean_inc_ref_n(v_m_1005_, 3);
v___x_1009_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3___redArg(v_m_1005_, v_p_1004_);
v_ws_1010_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_1005_, v___x_1009_, v_q_1006_, v_r_1007_);
lean_inc(v_ws_1010_);
v___x_1011_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_1005_, v_goal_1008_, v_ws_1010_);
v___x_1012_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_1005_, v_goal_1008_, v_ws_1010_, v___x_1011_);
return v___x_1012_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9___redArg___lam__0___boxed(lean_object* v_p_1013_, lean_object* v_m_1014_, lean_object* v_q_1015_, lean_object* v_r_1016_){
_start:
{
lean_object* v_res_1017_; 
v_res_1017_ = lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9___redArg___lam__0(v_p_1013_, v_m_1014_, v_q_1015_, v_r_1016_);
lean_dec(v_r_1016_);
return v_res_1017_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9___redArg(lean_object* v_m_1018_, lean_object* v_p_1019_, lean_object* v_q_1020_){
_start:
{
lean_object* v_replyCount_1021_; lean_object* v___f_1022_; lean_object* v___x_1023_; lean_object* v___x_1024_; lean_object* v___x_1025_; lean_object* v___x_1026_; lean_object* v___x_1027_; 
v_replyCount_1021_ = lean_ctor_get(v_m_1018_, 7);
lean_inc(v_replyCount_1021_);
v___f_1022_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9___redArg___lam__0___boxed), 4, 3);
lean_closure_set(v___f_1022_, 0, v_p_1019_);
lean_closure_set(v___f_1022_, 1, v_m_1018_);
lean_closure_set(v___f_1022_, 2, v_q_1020_);
v___x_1023_ = lean_unsigned_to_nat(0u);
v___x_1024_ = lean_unsigned_to_nat(1u);
v___x_1025_ = lean_nat_add(v_replyCount_1021_, v___x_1024_);
lean_dec(v_replyCount_1021_);
v___x_1026_ = l_List_ofFn___redArg(v___x_1025_, v___f_1022_);
v___x_1027_ = l_List_foldl___at___00List_max_x3f___at___00Std_Sat_CNF_Clause_maxLiteral_spec__1_spec__1(v___x_1023_, v___x_1026_);
lean_dec(v___x_1026_);
return v___x_1027_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6___redArg(lean_object* v_m_1028_, lean_object* v_p_1029_, lean_object* v_q_1030_){
_start:
{
lean_object* v___x_1031_; lean_object* v___x_1032_; lean_object* v___x_1033_; 
lean_inc(v_q_1030_);
lean_inc_ref(v_m_1028_);
v___x_1031_ = lp_agiBlueprint_F4Grounding_reserve___redArg(v_m_1028_, v_p_1029_, v_q_1030_);
v___x_1032_ = lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9___redArg(v_m_1028_, v_p_1029_, v_q_1030_);
v___x_1033_ = lean_nat_add(v___x_1031_, v___x_1032_);
lean_dec(v___x_1032_);
lean_dec(v___x_1031_);
return v___x_1033_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4PolicyMain_evaluate_spec__6___redArg(lean_object* v_m_1034_, lean_object* v_p_1035_, lean_object* v_x_1036_){
_start:
{
if (lean_obj_tag(v_x_1036_) == 0)
{
lean_object* v___x_1037_; 
v___x_1037_ = lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4PolicyMain_evaluate_spec__5___redArg(v_m_1034_, v_p_1035_);
return v___x_1037_;
}
else
{
lean_object* v_val_1038_; lean_object* v___x_1039_; 
v_val_1038_ = lean_ctor_get(v_x_1036_, 0);
lean_inc(v_val_1038_);
lean_dec_ref_known(v_x_1036_, 1);
v___x_1039_ = lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6___redArg(v_m_1034_, v_p_1035_, v_val_1038_);
return v___x_1039_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__7___redArg(lean_object* v_m_1040_, lean_object* v_p_1041_, lean_object* v_x_1042_, lean_object* v_x_1043_){
_start:
{
if (lean_obj_tag(v_x_1043_) == 0)
{
lean_dec_ref(v_p_1041_);
lean_dec_ref(v_m_1040_);
return v_x_1042_;
}
else
{
lean_object* v_head_1044_; lean_object* v_tail_1045_; lean_object* v___x_1046_; lean_object* v___x_1047_; uint8_t v___x_1048_; 
v_head_1044_ = lean_ctor_get(v_x_1043_, 0);
lean_inc_n(v_head_1044_, 2);
v_tail_1045_ = lean_ctor_get(v_x_1043_, 1);
lean_inc(v_tail_1045_);
lean_dec_ref_known(v_x_1043_, 2);
lean_inc_ref_n(v_p_1041_, 2);
lean_inc_ref_n(v_m_1040_, 2);
v___x_1046_ = lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6___redArg(v_m_1040_, v_p_1041_, v_head_1044_);
lean_inc(v_x_1042_);
v___x_1047_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4PolicyMain_evaluate_spec__6___redArg(v_m_1040_, v_p_1041_, v_x_1042_);
v___x_1048_ = lean_nat_dec_lt(v___x_1046_, v___x_1047_);
lean_dec(v___x_1047_);
lean_dec(v___x_1046_);
if (v___x_1048_ == 0)
{
lean_dec(v_head_1044_);
v_x_1043_ = v_tail_1045_;
goto _start;
}
else
{
lean_object* v___x_1050_; 
lean_dec(v_x_1042_);
v___x_1050_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1050_, 0, v_head_1044_);
v_x_1042_ = v___x_1050_;
v_x_1043_ = v_tail_1045_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4___redArg(lean_object* v_m_1052_, lean_object* v_p_1053_, lean_object* v_budget_1054_){
_start:
{
lean_object* v___x_1055_; lean_object* v___x_1056_; lean_object* v___x_1057_; 
v___x_1055_ = lean_box(0);
lean_inc_ref(v_m_1052_);
v___x_1056_ = lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(v_m_1052_, v_p_1053_, v_budget_1054_);
v___x_1057_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__7___redArg(v_m_1052_, v_p_1053_, v___x_1055_, v___x_1056_);
return v___x_1057_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4___redArg___boxed(lean_object* v_m_1058_, lean_object* v_p_1059_, lean_object* v_budget_1060_){
_start:
{
lean_object* v_res_1061_; 
v_res_1061_ = lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4___redArg(v_m_1058_, v_p_1059_, v_budget_1060_);
lean_dec(v_budget_1060_);
return v_res_1061_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4PolicyMain_evaluate_spec__2(lean_object* v_a_1062_, lean_object* v_a_1063_){
_start:
{
if (lean_obj_tag(v_a_1062_) == 0)
{
lean_object* v___x_1064_; 
v___x_1064_ = l_List_reverse___redArg(v_a_1063_);
return v___x_1064_;
}
else
{
lean_object* v_head_1065_; lean_object* v_tail_1066_; lean_object* v___x_1068_; uint8_t v_isShared_1069_; uint8_t v_isSharedCheck_1076_; 
v_head_1065_ = lean_ctor_get(v_a_1062_, 0);
v_tail_1066_ = lean_ctor_get(v_a_1062_, 1);
v_isSharedCheck_1076_ = !lean_is_exclusive(v_a_1062_);
if (v_isSharedCheck_1076_ == 0)
{
v___x_1068_ = v_a_1062_;
v_isShared_1069_ = v_isSharedCheck_1076_;
goto v_resetjp_1067_;
}
else
{
lean_inc(v_tail_1066_);
lean_inc(v_head_1065_);
lean_dec(v_a_1062_);
v___x_1068_ = lean_box(0);
v_isShared_1069_ = v_isSharedCheck_1076_;
goto v_resetjp_1067_;
}
v_resetjp_1067_:
{
lean_object* v___x_1070_; lean_object* v___x_1071_; lean_object* v___x_1073_; 
v___x_1070_ = lean_unsigned_to_nat(1u);
v___x_1071_ = lean_nat_add(v_head_1065_, v___x_1070_);
lean_dec(v_head_1065_);
if (v_isShared_1069_ == 0)
{
lean_ctor_set(v___x_1068_, 1, v_a_1063_);
lean_ctor_set(v___x_1068_, 0, v___x_1071_);
v___x_1073_ = v___x_1068_;
goto v_reusejp_1072_;
}
else
{
lean_object* v_reuseFailAlloc_1075_; 
v_reuseFailAlloc_1075_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1075_, 0, v___x_1071_);
lean_ctor_set(v_reuseFailAlloc_1075_, 1, v_a_1063_);
v___x_1073_ = v_reuseFailAlloc_1075_;
goto v_reusejp_1072_;
}
v_reusejp_1072_:
{
v_a_1062_ = v_tail_1066_;
v_a_1063_ = v___x_1073_;
goto _start;
}
}
}
}
}
static lean_object* _init_lp_agiBlueprint_F4PolicyMain_evaluate___closed__4(void){
_start:
{
lean_object* v___x_1083_; 
v___x_1083_ = l_Array_instInhabited(lean_box(0));
return v___x_1083_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_evaluate(lean_object* v_x_1086_){
_start:
{
lean_object* v___y_1088_; lean_object* v___y_1089_; lean_object* v___y_1090_; lean_object* v___y_1091_; lean_object* v___y_1092_; lean_object* v___y_1093_; lean_object* v___y_1094_; lean_object* v___y_1101_; lean_object* v___y_1102_; lean_object* v___y_1103_; lean_object* v___y_1104_; lean_object* v___y_1105_; lean_object* v___y_1106_; lean_object* v_expected_1114_; lean_object* v_losses_1115_; lean_object* v_replies_1116_; lean_object* v_prices_1117_; lean_object* v_groups_1118_; lean_object* v_legal_1119_; lean_object* v_cap_1120_; lean_object* v_erase_1121_; lean_object* v_budget_1122_; lean_object* v___x_1123_; lean_object* v___x_1124_; lean_object* v___f_1125_; lean_object* v___f_1126_; lean_object* v___f_1127_; lean_object* v_n_1128_; lean_object* v___y_1130_; lean_object* v___y_1131_; lean_object* v___y_1151_; lean_object* v___y_1152_; lean_object* v___y_1153_; uint8_t v___y_1154_; lean_object* v___y_1160_; lean_object* v___y_1161_; lean_object* v___y_1162_; lean_object* v___y_1163_; uint8_t v___y_1164_; lean_object* v___y_1170_; uint8_t v___y_1171_; lean_object* v___y_1183_; lean_object* v___x_1187_; uint8_t v___x_1188_; 
v_expected_1114_ = lean_ctor_get(v_x_1086_, 0);
v_losses_1115_ = lean_ctor_get(v_x_1086_, 1);
v_replies_1116_ = lean_ctor_get(v_x_1086_, 2);
lean_inc_ref(v_replies_1116_);
v_prices_1117_ = lean_ctor_get(v_x_1086_, 3);
lean_inc_ref_n(v_prices_1117_, 2);
v_groups_1118_ = lean_ctor_get(v_x_1086_, 4);
lean_inc(v_groups_1118_);
v_legal_1119_ = lean_ctor_get(v_x_1086_, 5);
lean_inc(v_legal_1119_);
v_cap_1120_ = lean_ctor_get(v_x_1086_, 6);
lean_inc(v_cap_1120_);
v_erase_1121_ = lean_ctor_get(v_x_1086_, 7);
lean_inc(v_erase_1121_);
v_budget_1122_ = lean_ctor_get(v_x_1086_, 8);
lean_inc(v_budget_1122_);
v___x_1123_ = lean_obj_once(&lp_agiBlueprint_F4PolicyMain_evaluate___closed__4, &lp_agiBlueprint_F4PolicyMain_evaluate___closed__4_once, _init_lp_agiBlueprint_F4PolicyMain_evaluate___closed__4);
v___x_1124_ = lean_unsigned_to_nat(0u);
v___f_1125_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4PolicyMain_evaluate___lam__0___boxed), 2, 1);
lean_closure_set(v___f_1125_, 0, v_prices_1117_);
lean_inc_ref(v_losses_1115_);
v___f_1126_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4PolicyMain_evaluate___lam__1___boxed), 6, 3);
lean_closure_set(v___f_1126_, 0, v___x_1123_);
lean_closure_set(v___f_1126_, 1, v_losses_1115_);
lean_closure_set(v___f_1126_, 2, v___x_1124_);
lean_inc_ref(v_expected_1114_);
v___f_1127_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4PolicyMain_evaluate___lam__2___boxed), 6, 3);
lean_closure_set(v___f_1127_, 0, v___x_1123_);
lean_closure_set(v___f_1127_, 1, v_expected_1114_);
lean_closure_set(v___f_1127_, 2, v___x_1124_);
v_n_1128_ = lean_array_get_size(v_expected_1114_);
v___x_1187_ = lean_array_get_size(v_losses_1115_);
v___x_1188_ = lean_nat_dec_lt(v___x_1124_, v___x_1187_);
if (v___x_1188_ == 0)
{
lean_object* v___x_1189_; 
v___x_1189_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_evaluate___closed__5));
v___y_1183_ = v___x_1189_;
goto v___jp_1182_;
}
else
{
lean_object* v___x_1190_; 
v___x_1190_ = lean_array_fget_borrowed(v_losses_1115_, v___x_1124_);
lean_inc(v___x_1190_);
v___y_1183_ = v___x_1190_;
goto v___jp_1182_;
}
v___jp_1087_:
{
lean_object* v___x_1095_; lean_object* v___x_1096_; lean_object* v___x_1097_; lean_object* v___x_1098_; lean_object* v___x_1099_; 
lean_inc_ref(v___y_1093_);
lean_inc_ref_n(v___y_1091_, 2);
v___x_1095_ = lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4PolicyMain_evaluate_spec__5___redArg(v___y_1091_, v___y_1093_);
v___x_1096_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4PolicyMain_evaluate_spec__6___redArg(v___y_1091_, v___y_1093_, v___y_1089_);
lean_inc(v___y_1088_);
v___x_1097_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v___y_1091_, v___y_1092_, v___y_1088_);
v___x_1098_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_1098_, 0, v___y_1094_);
lean_ctor_set(v___x_1098_, 1, v___x_1095_);
lean_ctor_set(v___x_1098_, 2, v___x_1096_);
lean_ctor_set(v___x_1098_, 3, v___x_1097_);
lean_ctor_set(v___x_1098_, 4, v___y_1090_);
lean_ctor_set(v___x_1098_, 5, v___y_1088_);
v___x_1099_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1099_, 0, v___x_1098_);
return v___x_1099_;
}
v___jp_1100_:
{
if (lean_obj_tag(v___y_1102_) == 0)
{
lean_object* v___x_1107_; 
v___x_1107_ = lean_box(0);
v___y_1088_ = v___y_1101_;
v___y_1089_ = v___y_1102_;
v___y_1090_ = v___y_1106_;
v___y_1091_ = v___y_1103_;
v___y_1092_ = v___y_1104_;
v___y_1093_ = v___y_1105_;
v___y_1094_ = v___x_1107_;
goto v___jp_1087_;
}
else
{
lean_object* v_val_1108_; lean_object* v___x_1109_; 
v_val_1108_ = lean_ctor_get(v___y_1102_, 0);
lean_inc(v_val_1108_);
v___x_1109_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1109_, 0, v_val_1108_);
v___y_1088_ = v___y_1101_;
v___y_1089_ = v___y_1102_;
v___y_1090_ = v___y_1106_;
v___y_1091_ = v___y_1103_;
v___y_1092_ = v___y_1104_;
v___y_1093_ = v___y_1105_;
v___y_1094_ = v___x_1109_;
goto v___jp_1087_;
}
}
v___jp_1110_:
{
lean_object* v___x_1111_; 
v___x_1111_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_evaluate___closed__1));
return v___x_1111_;
}
v___jp_1112_:
{
lean_object* v___x_1113_; 
v___x_1113_ = ((lean_object*)(lp_agiBlueprint_F4PolicyMain_evaluate___closed__3));
return v___x_1113_;
}
v___jp_1129_:
{
uint8_t v___x_1132_; 
v___x_1132_ = lp_agiBlueprint_List_any___at___00F4PolicyMain_evaluate_spec__1(v___y_1131_, v_groups_1118_);
lean_dec(v___y_1131_);
if (v___x_1132_ == 0)
{
lean_object* v___x_1133_; lean_object* v___x_1134_; lean_object* v___f_1135_; lean_object* v___x_1136_; lean_object* v___x_1137_; lean_object* v___x_1138_; lean_object* v___x_1139_; lean_object* v___x_1140_; lean_object* v_m_1141_; lean_object* v___x_1142_; lean_object* v_p_1143_; lean_object* v_ws_1144_; lean_object* v_chosen_1145_; 
v___x_1133_ = l_List_range(v_n_1128_);
v___x_1134_ = lean_unsigned_to_nat(1u);
v___f_1135_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4PolicyMain_evaluate___lam__3___boxed), 7, 5);
lean_closure_set(v___f_1135_, 0, v___x_1123_);
lean_closure_set(v___f_1135_, 1, v_replies_1116_);
lean_closure_set(v___f_1135_, 2, v___x_1124_);
lean_closure_set(v___f_1135_, 3, v___x_1124_);
lean_closure_set(v___f_1135_, 4, v___x_1134_);
v___x_1136_ = lean_nat_sub(v___y_1130_, v___x_1134_);
lean_dec(v___y_1130_);
v___x_1137_ = l_List_range(v___x_1136_);
v___x_1138_ = lean_box(0);
v___x_1139_ = lp_agiBlueprint_List_mapTR_loop___at___00F4PolicyMain_evaluate_spec__2(v___x_1137_, v___x_1138_);
v___x_1140_ = lean_array_get_size(v_prices_1117_);
lean_dec_ref(v_prices_1117_);
v_m_1141_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v_m_1141_, 0, v___x_1133_);
lean_ctor_set(v_m_1141_, 1, v___x_1124_);
lean_ctor_set(v_m_1141_, 2, v___x_1139_);
lean_ctor_set(v_m_1141_, 3, v___f_1127_);
lean_ctor_set(v_m_1141_, 4, v___f_1126_);
lean_ctor_set(v_m_1141_, 5, v___x_1140_);
lean_ctor_set(v_m_1141_, 6, v___f_1125_);
lean_ctor_set(v_m_1141_, 7, v___x_1134_);
lean_ctor_set(v_m_1141_, 8, v___f_1135_);
v___x_1142_ = lean_box(0);
v_p_1143_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_p_1143_, 0, v___x_1124_);
lean_ctor_set(v_p_1143_, 1, v___x_1142_);
lean_ctor_set(v_p_1143_, 2, v_groups_1118_);
lean_ctor_set(v_p_1143_, 3, v_cap_1120_);
lean_ctor_set(v_p_1143_, 4, v_erase_1121_);
lean_ctor_set(v_p_1143_, 5, v_legal_1119_);
lean_inc_ref_n(v_p_1143_, 2);
lean_inc_ref_n(v_m_1141_, 2);
v_ws_1144_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3___redArg(v_m_1141_, v_p_1143_);
v_chosen_1145_ = lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4___redArg(v_m_1141_, v_p_1143_, v_budget_1122_);
lean_dec(v_budget_1122_);
if (lean_obj_tag(v_chosen_1145_) == 0)
{
v___y_1101_ = v_ws_1144_;
v___y_1102_ = v_chosen_1145_;
v___y_1103_ = v_m_1141_;
v___y_1104_ = v___x_1142_;
v___y_1105_ = v_p_1143_;
v___y_1106_ = v___x_1138_;
goto v___jp_1100_;
}
else
{
lean_object* v_val_1146_; lean_object* v___f_1147_; lean_object* v___x_1148_; lean_object* v___x_1149_; 
v_val_1146_ = lean_ctor_get(v_chosen_1145_, 0);
lean_inc(v_val_1146_);
lean_inc(v_ws_1144_);
lean_inc_ref(v_m_1141_);
v___f_1147_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4PolicyMain_evaluate___lam__4___boxed), 5, 4);
lean_closure_set(v___f_1147_, 0, v_m_1141_);
lean_closure_set(v___f_1147_, 1, v_ws_1144_);
lean_closure_set(v___f_1147_, 2, v_val_1146_);
lean_closure_set(v___f_1147_, 3, v___x_1142_);
v___x_1148_ = lean_unsigned_to_nat(2u);
v___x_1149_ = l_List_ofFn___redArg(v___x_1148_, v___f_1147_);
v___y_1101_ = v_ws_1144_;
v___y_1102_ = v_chosen_1145_;
v___y_1103_ = v_m_1141_;
v___y_1104_ = v___x_1142_;
v___y_1105_ = v_p_1143_;
v___y_1106_ = v___x_1149_;
goto v___jp_1100_;
}
}
else
{
lean_dec(v___y_1130_);
lean_dec_ref(v___f_1127_);
lean_dec_ref(v___f_1126_);
lean_dec_ref(v___f_1125_);
lean_dec(v_budget_1122_);
lean_dec(v_erase_1121_);
lean_dec(v_cap_1120_);
lean_dec(v_legal_1119_);
lean_dec(v_groups_1118_);
lean_dec_ref(v_prices_1117_);
lean_dec_ref(v_replies_1116_);
goto v___jp_1110_;
}
}
v___jp_1150_:
{
uint8_t v___x_1155_; 
v___x_1155_ = lean_nat_dec_lt(v___x_1124_, v___y_1153_);
if (v___x_1155_ == 0)
{
lean_dec(v___y_1153_);
lean_dec_ref(v_x_1086_);
v___y_1130_ = v___y_1151_;
v___y_1131_ = v___y_1152_;
goto v___jp_1129_;
}
else
{
if (v___x_1155_ == 0)
{
lean_dec(v___y_1153_);
lean_dec_ref(v_x_1086_);
v___y_1130_ = v___y_1151_;
v___y_1131_ = v___y_1152_;
goto v___jp_1129_;
}
else
{
size_t v___x_1156_; size_t v___x_1157_; uint8_t v___x_1158_; 
v___x_1156_ = ((size_t)0ULL);
v___x_1157_ = lean_usize_of_nat(v___y_1153_);
v___x_1158_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__8(v_x_1086_, v___y_1153_, v_n_1128_, v___y_1154_, v_replies_1116_, v___x_1156_, v___x_1157_);
lean_dec(v___y_1153_);
lean_dec_ref(v_x_1086_);
if (v___x_1158_ == 0)
{
v___y_1130_ = v___y_1151_;
v___y_1131_ = v___y_1152_;
goto v___jp_1129_;
}
else
{
lean_dec(v___y_1152_);
lean_dec(v___y_1151_);
lean_dec_ref(v___f_1127_);
lean_dec_ref(v___f_1126_);
lean_dec_ref(v___f_1125_);
lean_dec(v_budget_1122_);
lean_dec(v_erase_1121_);
lean_dec(v_cap_1120_);
lean_dec(v_legal_1119_);
lean_dec(v_groups_1118_);
lean_dec_ref(v_prices_1117_);
lean_dec_ref(v_replies_1116_);
goto v___jp_1110_;
}
}
}
}
v___jp_1159_:
{
uint8_t v___x_1165_; 
v___x_1165_ = lean_nat_dec_lt(v___x_1124_, v___y_1160_);
if (v___x_1165_ == 0)
{
lean_dec(v___y_1160_);
v___y_1151_ = v___y_1161_;
v___y_1152_ = v___y_1163_;
v___y_1153_ = v___y_1162_;
v___y_1154_ = v___y_1164_;
goto v___jp_1150_;
}
else
{
if (v___x_1165_ == 0)
{
lean_dec(v___y_1160_);
v___y_1151_ = v___y_1161_;
v___y_1152_ = v___y_1163_;
v___y_1153_ = v___y_1162_;
v___y_1154_ = v___y_1164_;
goto v___jp_1150_;
}
else
{
size_t v___x_1166_; size_t v___x_1167_; uint8_t v___x_1168_; 
v___x_1166_ = ((size_t)0ULL);
v___x_1167_ = lean_usize_of_nat(v___y_1160_);
lean_dec(v___y_1160_);
v___x_1168_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__9(v___y_1161_, v___y_1162_, v_n_1128_, v___y_1164_, v_losses_1115_, v___x_1166_, v___x_1167_);
if (v___x_1168_ == 0)
{
v___y_1151_ = v___y_1161_;
v___y_1152_ = v___y_1163_;
v___y_1153_ = v___y_1162_;
v___y_1154_ = v___x_1168_;
goto v___jp_1150_;
}
else
{
lean_dec(v___y_1163_);
lean_dec(v___y_1162_);
lean_dec(v___y_1161_);
lean_dec_ref(v___f_1127_);
lean_dec_ref(v___f_1126_);
lean_dec_ref(v___f_1125_);
lean_dec(v_budget_1122_);
lean_dec(v_erase_1121_);
lean_dec(v_cap_1120_);
lean_dec(v_legal_1119_);
lean_dec(v_groups_1118_);
lean_dec_ref(v_prices_1117_);
lean_dec_ref(v_replies_1116_);
lean_dec_ref(v_x_1086_);
goto v___jp_1110_;
}
}
}
}
v___jp_1169_:
{
if (v___y_1171_ == 0)
{
lean_object* v___x_1172_; uint8_t v___x_1173_; 
v___x_1172_ = lean_array_get_size(v_losses_1115_);
v___x_1173_ = lean_nat_dec_eq(v___x_1172_, v_n_1128_);
if (v___x_1173_ == 0)
{
lean_dec(v___y_1170_);
lean_dec_ref(v___f_1127_);
lean_dec_ref(v___f_1126_);
lean_dec_ref(v___f_1125_);
lean_dec(v_budget_1122_);
lean_dec(v_erase_1121_);
lean_dec(v_cap_1120_);
lean_dec(v_legal_1119_);
lean_dec(v_groups_1118_);
lean_dec_ref(v_prices_1117_);
lean_dec_ref(v_replies_1116_);
lean_dec_ref(v_x_1086_);
goto v___jp_1112_;
}
else
{
lean_object* v___x_1174_; uint8_t v___x_1175_; 
v___x_1174_ = lean_array_get_size(v_replies_1116_);
v___x_1175_ = lean_nat_dec_eq(v___x_1174_, v_n_1128_);
if (v___x_1175_ == 0)
{
lean_dec(v___y_1170_);
lean_dec_ref(v___f_1127_);
lean_dec_ref(v___f_1126_);
lean_dec_ref(v___f_1125_);
lean_dec(v_budget_1122_);
lean_dec(v_erase_1121_);
lean_dec(v_cap_1120_);
lean_dec(v_legal_1119_);
lean_dec(v_groups_1118_);
lean_dec_ref(v_prices_1117_);
lean_dec_ref(v_replies_1116_);
lean_dec_ref(v_x_1086_);
goto v___jp_1112_;
}
else
{
lean_object* v___x_1176_; lean_object* v_sensors_1177_; uint8_t v___x_1178_; 
v___x_1176_ = lean_array_get_borrowed(v___x_1123_, v_expected_1114_, v___x_1124_);
v_sensors_1177_ = lean_array_get_size(v___x_1176_);
v___x_1178_ = lean_nat_dec_lt(v___x_1124_, v_n_1128_);
if (v___x_1178_ == 0)
{
v___y_1160_ = v___x_1172_;
v___y_1161_ = v___y_1170_;
v___y_1162_ = v___x_1174_;
v___y_1163_ = v_sensors_1177_;
v___y_1164_ = v___y_1171_;
goto v___jp_1159_;
}
else
{
if (v___x_1178_ == 0)
{
v___y_1160_ = v___x_1172_;
v___y_1161_ = v___y_1170_;
v___y_1162_ = v___x_1174_;
v___y_1163_ = v_sensors_1177_;
v___y_1164_ = v___y_1171_;
goto v___jp_1159_;
}
else
{
size_t v___x_1179_; size_t v___x_1180_; uint8_t v___x_1181_; 
v___x_1179_ = ((size_t)0ULL);
v___x_1180_ = lean_usize_of_nat(v_n_1128_);
v___x_1181_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4PolicyMain_evaluate_spec__9(v_sensors_1177_, v___x_1174_, v_n_1128_, v___y_1171_, v_expected_1114_, v___x_1179_, v___x_1180_);
if (v___x_1181_ == 0)
{
v___y_1160_ = v___x_1172_;
v___y_1161_ = v___y_1170_;
v___y_1162_ = v___x_1174_;
v___y_1163_ = v_sensors_1177_;
v___y_1164_ = v___x_1181_;
goto v___jp_1159_;
}
else
{
lean_dec(v___y_1170_);
lean_dec_ref(v___f_1127_);
lean_dec_ref(v___f_1126_);
lean_dec_ref(v___f_1125_);
lean_dec(v_budget_1122_);
lean_dec(v_erase_1121_);
lean_dec(v_cap_1120_);
lean_dec(v_legal_1119_);
lean_dec(v_groups_1118_);
lean_dec_ref(v_prices_1117_);
lean_dec_ref(v_replies_1116_);
lean_dec_ref(v_x_1086_);
goto v___jp_1110_;
}
}
}
}
}
}
else
{
lean_dec(v___y_1170_);
lean_dec_ref(v___f_1127_);
lean_dec_ref(v___f_1126_);
lean_dec_ref(v___f_1125_);
lean_dec(v_budget_1122_);
lean_dec(v_erase_1121_);
lean_dec(v_cap_1120_);
lean_dec(v_legal_1119_);
lean_dec(v_groups_1118_);
lean_dec_ref(v_prices_1117_);
lean_dec_ref(v_replies_1116_);
lean_dec_ref(v_x_1086_);
goto v___jp_1112_;
}
}
v___jp_1182_:
{
lean_object* v_actions_1184_; uint8_t v___x_1185_; 
v_actions_1184_ = lean_array_get_size(v___y_1183_);
lean_dec_ref(v___y_1183_);
v___x_1185_ = lean_nat_dec_eq(v_n_1128_, v___x_1124_);
if (v___x_1185_ == 0)
{
uint8_t v___x_1186_; 
v___x_1186_ = lean_nat_dec_eq(v_actions_1184_, v___x_1124_);
v___y_1170_ = v_actions_1184_;
v___y_1171_ = v___x_1186_;
goto v___jp_1169_;
}
else
{
v___y_1170_ = v_actions_1184_;
v___y_1171_ = v___x_1185_;
goto v___jp_1169_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3(lean_object* v_W_1191_, lean_object* v_A_1192_, lean_object* v_G_1193_, lean_object* v_m_1194_, lean_object* v_p_1195_){
_start:
{
lean_object* v___x_1196_; 
v___x_1196_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3___redArg(v_m_1194_, v_p_1195_);
return v___x_1196_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4(lean_object* v_W_1197_, lean_object* v_A_1198_, lean_object* v_G_1199_, lean_object* v_m_1200_, lean_object* v_p_1201_, lean_object* v_budget_1202_){
_start:
{
lean_object* v___x_1203_; 
v___x_1203_ = lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4___redArg(v_m_1200_, v_p_1201_, v_budget_1202_);
return v___x_1203_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4___boxed(lean_object* v_W_1204_, lean_object* v_A_1205_, lean_object* v_G_1206_, lean_object* v_m_1207_, lean_object* v_p_1208_, lean_object* v_budget_1209_){
_start:
{
lean_object* v_res_1210_; 
v_res_1210_ = lp_agiBlueprint_F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4(v_W_1204_, v_A_1205_, v_G_1206_, v_m_1207_, v_p_1208_, v_budget_1209_);
lean_dec(v_budget_1209_);
return v_res_1210_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4PolicyMain_evaluate_spec__5(lean_object* v_W_1211_, lean_object* v_A_1212_, lean_object* v_G_1213_, lean_object* v_m_1214_, lean_object* v_p_1215_){
_start:
{
lean_object* v___x_1216_; 
v___x_1216_ = lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4PolicyMain_evaluate_spec__5___redArg(v_m_1214_, v_p_1215_);
return v___x_1216_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4PolicyMain_evaluate_spec__6(lean_object* v_W_1217_, lean_object* v_A_1218_, lean_object* v_G_1219_, lean_object* v_m_1220_, lean_object* v_p_1221_, lean_object* v_x_1222_){
_start:
{
lean_object* v___x_1223_; 
v___x_1223_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4PolicyMain_evaluate_spec__6___redArg(v_m_1220_, v_p_1221_, v_x_1222_);
return v___x_1223_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3(lean_object* v_W_1224_, lean_object* v_A_1225_, lean_object* v_G_1226_, lean_object* v_m_1227_, lean_object* v_p_1228_, lean_object* v_w_1229_){
_start:
{
lean_object* v___x_1230_; 
v___x_1230_ = lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3___redArg(v_m_1227_, v_p_1228_, v_w_1229_);
return v___x_1230_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__4(lean_object* v_W_1231_, lean_object* v_A_1232_, lean_object* v_G_1233_, lean_object* v_m_1234_, lean_object* v_p_1235_, lean_object* v_a_1236_, lean_object* v_a_1237_){
_start:
{
lean_object* v___x_1238_; 
v___x_1238_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__4___redArg(v_m_1234_, v_p_1235_, v_a_1236_, v_a_1237_);
return v___x_1238_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6(lean_object* v_W_1239_, lean_object* v_A_1240_, lean_object* v_G_1241_, lean_object* v_m_1242_, lean_object* v_p_1243_, lean_object* v_q_1244_){
_start:
{
lean_object* v___x_1245_; 
v___x_1245_ = lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6___redArg(v_m_1242_, v_p_1243_, v_q_1244_);
return v___x_1245_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__7(lean_object* v_W_1246_, lean_object* v_A_1247_, lean_object* v_G_1248_, lean_object* v_m_1249_, lean_object* v_p_1250_, lean_object* v_x_1251_, lean_object* v_x_1252_){
_start:
{
lean_object* v___x_1253_; 
v___x_1253_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__7___redArg(v_m_1249_, v_p_1250_, v_x_1251_, v_x_1252_);
return v___x_1253_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4___redArg(lean_object* v_m_1254_, lean_object* v_epoch_1255_, lean_object* v_w_1256_, lean_object* v_rs_1257_){
_start:
{
uint8_t v___x_1258_; 
v___x_1258_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___redArg(v_m_1254_, v_w_1256_, v_epoch_1255_, v_rs_1257_);
return v___x_1258_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4___redArg___boxed(lean_object* v_m_1259_, lean_object* v_epoch_1260_, lean_object* v_w_1261_, lean_object* v_rs_1262_){
_start:
{
uint8_t v_res_1263_; lean_object* v_r_1264_; 
v_res_1263_ = lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4___redArg(v_m_1259_, v_epoch_1260_, v_w_1261_, v_rs_1262_);
v_r_1264_ = lean_box(v_res_1263_);
return v_r_1264_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4(lean_object* v_W_1265_, lean_object* v_A_1266_, lean_object* v_G_1267_, lean_object* v_m_1268_, lean_object* v_epoch_1269_, lean_object* v_w_1270_, lean_object* v_rs_1271_){
_start:
{
uint8_t v___x_1272_; 
v___x_1272_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___redArg(v_m_1268_, v_w_1270_, v_epoch_1269_, v_rs_1271_);
return v___x_1272_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4___boxed(lean_object* v_W_1273_, lean_object* v_A_1274_, lean_object* v_G_1275_, lean_object* v_m_1276_, lean_object* v_epoch_1277_, lean_object* v_w_1278_, lean_object* v_rs_1279_){
_start:
{
uint8_t v_res_1280_; lean_object* v_r_1281_; 
v_res_1280_ = lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4(v_W_1273_, v_A_1274_, v_G_1275_, v_m_1276_, v_epoch_1277_, v_w_1278_, v_rs_1279_);
v_r_1281_ = lean_box(v_res_1280_);
return v_r_1281_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__5(lean_object* v_W_1282_, lean_object* v_A_1283_, lean_object* v_G_1284_, lean_object* v_m_1285_, lean_object* v___x_1286_, lean_object* v_w_1287_, lean_object* v_a_1288_, lean_object* v_a_1289_){
_start:
{
lean_object* v___x_1290_; 
v___x_1290_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__5___redArg(v_m_1285_, v___x_1286_, v_w_1287_, v_a_1288_, v_a_1289_);
return v___x_1290_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9(lean_object* v_W_1291_, lean_object* v_A_1292_, lean_object* v_G_1293_, lean_object* v_m_1294_, lean_object* v_p_1295_, lean_object* v_q_1296_){
_start:
{
lean_object* v___x_1297_; 
v___x_1297_ = lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4PolicyMain_evaluate_spec__4_spec__6_spec__9___redArg(v_m_1294_, v_p_1295_, v_q_1296_);
return v___x_1297_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11(lean_object* v_W_1298_, lean_object* v_A_1299_, lean_object* v_G_1300_, lean_object* v_m_1301_, lean_object* v_w_1302_, lean_object* v_epoch_1303_, lean_object* v_x_1304_){
_start:
{
uint8_t v___x_1305_; 
v___x_1305_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___redArg(v_m_1301_, v_w_1302_, v_epoch_1303_, v_x_1304_);
return v___x_1305_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11___boxed(lean_object* v_W_1306_, lean_object* v_A_1307_, lean_object* v_G_1308_, lean_object* v_m_1309_, lean_object* v_w_1310_, lean_object* v_epoch_1311_, lean_object* v_x_1312_){
_start:
{
uint8_t v_res_1313_; lean_object* v_r_1314_; 
v_res_1313_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4PolicyMain_evaluate_spec__3_spec__3_spec__4_spec__11(v_W_1306_, v_A_1307_, v_G_1308_, v_m_1309_, v_w_1310_, v_epoch_1311_, v_x_1312_);
v_r_1314_ = lean_box(v_res_1313_);
return v_r_1314_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0___redArg(lean_object* v_val_1315_, lean_object* v_val_1316_){
_start:
{
lean_object* v_getLine_1318_; lean_object* v___x_1319_; 
v_getLine_1318_ = lean_ctor_get(v_val_1315_, 3);
lean_inc_ref(v_getLine_1318_);
v___x_1319_ = lean_apply_1(v_getLine_1318_, lean_box(0));
if (lean_obj_tag(v___x_1319_) == 0)
{
lean_object* v_a_1320_; lean_object* v___x_1322_; uint8_t v_isShared_1323_; uint8_t v_isSharedCheck_1353_; 
v_a_1320_ = lean_ctor_get(v___x_1319_, 0);
v_isSharedCheck_1353_ = !lean_is_exclusive(v___x_1319_);
if (v_isSharedCheck_1353_ == 0)
{
v___x_1322_ = v___x_1319_;
v_isShared_1323_ = v_isSharedCheck_1353_;
goto v_resetjp_1321_;
}
else
{
lean_inc(v_a_1320_);
lean_dec(v___x_1319_);
v___x_1322_ = lean_box(0);
v_isShared_1323_ = v_isSharedCheck_1353_;
goto v_resetjp_1321_;
}
v_resetjp_1321_:
{
lean_object* v_a_1325_; lean_object* v_a_1332_; lean_object* v___x_1337_; lean_object* v___x_1338_; uint8_t v___x_1339_; 
v___x_1337_ = lean_string_utf8_byte_size(v_a_1320_);
v___x_1338_ = lean_unsigned_to_nat(0u);
v___x_1339_ = lean_nat_dec_eq(v___x_1337_, v___x_1338_);
if (v___x_1339_ == 0)
{
lean_object* v___x_1340_; 
v___x_1340_ = l_Lean_Json_parse(v_a_1320_);
if (lean_obj_tag(v___x_1340_) == 0)
{
if (lean_obj_tag(v___x_1340_) == 0)
{
lean_object* v_a_1341_; 
lean_dec_ref(v_val_1316_);
lean_dec_ref(v_val_1315_);
v_a_1341_ = lean_ctor_get(v___x_1340_, 0);
lean_inc(v_a_1341_);
lean_dec_ref_known(v___x_1340_, 1);
v_a_1332_ = v_a_1341_;
goto v___jp_1331_;
}
else
{
lean_object* v_a_1342_; 
lean_del_object(v___x_1322_);
v_a_1342_ = lean_ctor_get(v___x_1340_, 0);
lean_inc(v_a_1342_);
lean_dec_ref_known(v___x_1340_, 1);
v_a_1325_ = v_a_1342_;
goto v___jp_1324_;
}
}
else
{
lean_object* v_a_1343_; lean_object* v___x_1344_; 
v_a_1343_ = lean_ctor_get(v___x_1340_, 0);
lean_inc(v_a_1343_);
lean_dec_ref_known(v___x_1340_, 1);
v___x_1344_ = lp_agiBlueprint_F4PolicyMain_instFromJsonRequest_fromJson(v_a_1343_);
if (lean_obj_tag(v___x_1344_) == 0)
{
lean_object* v_a_1345_; 
lean_dec_ref(v_val_1316_);
lean_dec_ref(v_val_1315_);
v_a_1345_ = lean_ctor_get(v___x_1344_, 0);
lean_inc(v_a_1345_);
lean_dec_ref_known(v___x_1344_, 1);
v_a_1332_ = v_a_1345_;
goto v___jp_1331_;
}
else
{
lean_object* v_a_1346_; lean_object* v___x_1347_; 
v_a_1346_ = lean_ctor_get(v___x_1344_, 0);
lean_inc(v_a_1346_);
lean_dec_ref_known(v___x_1344_, 1);
v___x_1347_ = lp_agiBlueprint_F4PolicyMain_evaluate(v_a_1346_);
if (lean_obj_tag(v___x_1347_) == 0)
{
lean_object* v_a_1348_; 
lean_dec_ref(v_val_1316_);
lean_dec_ref(v_val_1315_);
v_a_1348_ = lean_ctor_get(v___x_1347_, 0);
lean_inc(v_a_1348_);
lean_dec_ref_known(v___x_1347_, 1);
v_a_1332_ = v_a_1348_;
goto v___jp_1331_;
}
else
{
lean_object* v_a_1349_; lean_object* v___x_1350_; 
lean_del_object(v___x_1322_);
v_a_1349_ = lean_ctor_get(v___x_1347_, 0);
lean_inc(v_a_1349_);
lean_dec_ref_known(v___x_1347_, 1);
v___x_1350_ = lp_agiBlueprint_F4PolicyMain_instToJsonAnswer_toJson(v_a_1349_);
v_a_1325_ = v___x_1350_;
goto v___jp_1324_;
}
}
}
}
else
{
lean_object* v___x_1351_; lean_object* v___x_1352_; 
lean_del_object(v___x_1322_);
lean_dec(v_a_1320_);
lean_dec_ref(v_val_1316_);
lean_dec_ref(v_val_1315_);
v___x_1351_ = lean_box(0);
v___x_1352_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1352_, 0, v___x_1351_);
return v___x_1352_;
}
v___jp_1324_:
{
lean_object* v___x_1326_; lean_object* v___x_1327_; 
v___x_1326_ = l_Lean_Json_compress(v_a_1325_);
lean_inc_ref(v_val_1316_);
v___x_1327_ = l_IO_FS_Stream_putStrLn(v_val_1316_, v___x_1326_);
if (lean_obj_tag(v___x_1327_) == 0)
{
lean_object* v_flush_1328_; lean_object* v___x_1329_; 
lean_dec_ref_known(v___x_1327_, 1);
v_flush_1328_ = lean_ctor_get(v_val_1316_, 0);
lean_inc_ref(v_flush_1328_);
v___x_1329_ = lean_apply_1(v_flush_1328_, lean_box(0));
if (lean_obj_tag(v___x_1329_) == 0)
{
lean_dec_ref_known(v___x_1329_, 1);
goto _start;
}
else
{
lean_dec_ref(v_val_1316_);
lean_dec_ref(v_val_1315_);
return v___x_1329_;
}
}
else
{
lean_dec_ref(v_val_1316_);
lean_dec_ref(v_val_1315_);
return v___x_1327_;
}
}
v___jp_1331_:
{
lean_object* v___x_1333_; lean_object* v___x_1335_; 
v___x_1333_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_1333_, 0, v_a_1332_);
if (v_isShared_1323_ == 0)
{
lean_ctor_set_tag(v___x_1322_, 1);
lean_ctor_set(v___x_1322_, 0, v___x_1333_);
v___x_1335_ = v___x_1322_;
goto v_reusejp_1334_;
}
else
{
lean_object* v_reuseFailAlloc_1336_; 
v_reuseFailAlloc_1336_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1336_, 0, v___x_1333_);
v___x_1335_ = v_reuseFailAlloc_1336_;
goto v_reusejp_1334_;
}
v_reusejp_1334_:
{
return v___x_1335_;
}
}
}
}
else
{
lean_object* v_a_1354_; lean_object* v___x_1356_; uint8_t v_isShared_1357_; uint8_t v_isSharedCheck_1361_; 
lean_dec_ref(v_val_1316_);
lean_dec_ref(v_val_1315_);
v_a_1354_ = lean_ctor_get(v___x_1319_, 0);
v_isSharedCheck_1361_ = !lean_is_exclusive(v___x_1319_);
if (v_isSharedCheck_1361_ == 0)
{
v___x_1356_ = v___x_1319_;
v_isShared_1357_ = v_isSharedCheck_1361_;
goto v_resetjp_1355_;
}
else
{
lean_inc(v_a_1354_);
lean_dec(v___x_1319_);
v___x_1356_ = lean_box(0);
v_isShared_1357_ = v_isSharedCheck_1361_;
goto v_resetjp_1355_;
}
v_resetjp_1355_:
{
lean_object* v___x_1359_; 
if (v_isShared_1357_ == 0)
{
v___x_1359_ = v___x_1356_;
goto v_reusejp_1358_;
}
else
{
lean_object* v_reuseFailAlloc_1360_; 
v_reuseFailAlloc_1360_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1360_, 0, v_a_1354_);
v___x_1359_ = v_reuseFailAlloc_1360_;
goto v_reusejp_1358_;
}
v_reusejp_1358_:
{
return v___x_1359_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0___redArg___boxed(lean_object* v_val_1362_, lean_object* v_val_1363_, lean_object* v___y_1364_){
_start:
{
lean_object* v_res_1365_; 
v_res_1365_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0___redArg(v_val_1362_, v_val_1363_);
return v_res_1365_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_run(){
_start:
{
lean_object* v___x_1367_; lean_object* v___x_1368_; lean_object* v___x_1369_; 
v___x_1367_ = lean_get_stdin();
v___x_1368_ = lean_get_stdout();
v___x_1369_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0___redArg(v___x_1367_, v___x_1368_);
if (lean_obj_tag(v___x_1369_) == 0)
{
lean_object* v___x_1371_; uint8_t v_isShared_1372_; uint8_t v_isSharedCheck_1377_; 
v_isSharedCheck_1377_ = !lean_is_exclusive(v___x_1369_);
if (v_isSharedCheck_1377_ == 0)
{
lean_object* v_unused_1378_; 
v_unused_1378_ = lean_ctor_get(v___x_1369_, 0);
lean_dec(v_unused_1378_);
v___x_1371_ = v___x_1369_;
v_isShared_1372_ = v_isSharedCheck_1377_;
goto v_resetjp_1370_;
}
else
{
lean_dec(v___x_1369_);
v___x_1371_ = lean_box(0);
v_isShared_1372_ = v_isSharedCheck_1377_;
goto v_resetjp_1370_;
}
v_resetjp_1370_:
{
lean_object* v___x_1373_; lean_object* v___x_1375_; 
v___x_1373_ = lean_box(0);
if (v_isShared_1372_ == 0)
{
lean_ctor_set(v___x_1371_, 0, v___x_1373_);
v___x_1375_ = v___x_1371_;
goto v_reusejp_1374_;
}
else
{
lean_object* v_reuseFailAlloc_1376_; 
v_reuseFailAlloc_1376_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1376_, 0, v___x_1373_);
v___x_1375_ = v_reuseFailAlloc_1376_;
goto v_reusejp_1374_;
}
v_reusejp_1374_:
{
return v___x_1375_;
}
}
}
else
{
return v___x_1369_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4PolicyMain_run___boxed(lean_object* v_a_1379_){
_start:
{
lean_object* v_res_1380_; 
v_res_1380_ = lp_agiBlueprint_F4PolicyMain_run();
return v_res_1380_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0(lean_object* v_val_1381_, lean_object* v_val_1382_, lean_object* v_inst_1383_, lean_object* v_a_1384_){
_start:
{
lean_object* v___x_1386_; 
v___x_1386_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0___redArg(v_val_1381_, v_val_1382_);
return v___x_1386_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0___boxed(lean_object* v_val_1387_, lean_object* v_val_1388_, lean_object* v_inst_1389_, lean_object* v_a_1390_, lean_object* v___y_1391_){
_start:
{
lean_object* v_res_1392_; 
v_res_1392_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4PolicyMain_run_spec__0(v_val_1387_, v_val_1388_, v_inst_1389_, v_a_1390_);
return v_res_1392_;
}
}
LEAN_EXPORT lean_object* _lean_main(){
_start:
{
lean_object* v___x_1394_; 
v___x_1394_ = lp_agiBlueprint_F4PolicyMain_run();
return v___x_1394_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object* v_a_1395_){
_start:
{
lean_object* v_res_1396_; 
v_res_1396_ = _lean_main();
return v_res_1396_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F4Target(uint8_t builtin);
lean_object* initialize_Lean_Data_Json(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F4PolicyMain(uint8_t builtin) {
lean_object * res;
if (_G_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_initialized = true;
lean_initialize();
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_agiBlueprint_F4Target(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Data_Json(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
char ** lean_setup_args(int argc, char ** argv);
#if defined(WIN32) || defined(_WIN32)
#include <windows.h>
#endif
lean_object* run_main(int argc, char ** argv) {
    return _lean_main();
}
int main(int argc, char ** argv) {
#if defined(WIN32) || defined(_WIN32)
  SetErrorMode(SEM_FAILCRITICALERRORS);
  SetConsoleOutputCP(CP_UTF8);
#endif
  lean_object* res;
  argv = lean_setup_args(argc, argv);
  res = initialize_agiBlueprint_F4PolicyMain(1 /* builtin */);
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
