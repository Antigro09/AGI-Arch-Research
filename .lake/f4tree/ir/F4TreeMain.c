// Lean compiler output
// Module: F4TreeMain
// Imports: public import Init public meta import Init public import F4Tree public import Lean.Data.Json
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
lean_object* lean_array_get_borrowed(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* l_List_reverse___redArg(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_Lean_Name_mkStr2(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_Lean_Json_getNat_x3f(lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_reserve___redArg(lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_answerCell___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_bestAction___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_robustRisk___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
lean_object* l_List_foldl___at___00List_max_x3f___at___00Std_Sat_CNF_Clause_maxLiteral_spec__1_spec__1(lean_object*, lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
size_t lean_array_size(lean_object*);
lean_object* l_Lean_Json_pretty(lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_Lean_Json_getObjValD(lean_object*, lean_object*);
lean_object* lean_array_uget(lean_object*, size_t);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_actions___redArg(lean_object*);
uint8_t l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_branches(lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Json_getBool_x3f(lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* l_IO_FS_Stream_putStrLn(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_Lean_Json_parse(lean_object*);
lean_object* l_Lean_Json_getObj_x3f(lean_object*);
lean_object* l_Lean_JsonNumber_fromNat(lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* l_Lean_Json_mergeObj(lean_object*, lean_object*);
lean_object* lean_array_mk(lean_object*);
lean_object* l_Array_ofFn___redArg(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Array_instInhabited(lean_object*);
lean_object* l_List_range(lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l_Lean_Json_getObjVal_x3f(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_execute___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_get_stdin();
lean_object* lean_get_stdout();
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__5(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__5___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__6(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__6___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "expected JSON array, got '"};
static const lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0 = (const lean_object*)&lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0_value;
static const lean_string_object lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1 = (const lean_object*)&lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__3(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__3___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__3_spec__6(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__3(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__3___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14_spec__16___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14_spec__16___closed__0 = (const lean_object*)&lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14_spec__16___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14_spec__16(lean_object*);
static const lean_string_object lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "expected pair, got '"};
static const lean_object* lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14___closed__0 = (const lean_object*)&lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__15(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__15___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__12(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__12___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2___boxed(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "expected"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__0 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__0_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "F4TreeMain"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__1 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "Request"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__2 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__3_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(14, 253, 69, 92, 97, 219, 29, 5)}};
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__3_value_aux_0),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__2_value),LEAN_SCALAR_PTR_LITERAL(114, 155, 240, 183, 208, 2, 189, 121)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__3 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__3_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__4;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__5 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__5_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(224, 71, 164, 120, 254, 151, 172, 142)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__7 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__7_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__8;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__9_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__9;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__11;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "losses"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__12 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__12_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__12_value),LEAN_SCALAR_PTR_LITERAL(57, 240, 2, 75, 165, 182, 173, 158)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__13 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__13_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__14_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__14;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__15_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__15;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__16_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__16;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "replies"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__17 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__17_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__17_value),LEAN_SCALAR_PTR_LITERAL(223, 74, 61, 141, 118, 205, 107, 109)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__18 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__18_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__19_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__19;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__20_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__20;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__21_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__21;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__22_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "prices"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__22 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__22_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__23_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__22_value),LEAN_SCALAR_PTR_LITERAL(217, 247, 220, 132, 82, 2, 152, 154)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__23 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__23_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__24_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__24;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__25_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__25;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__26_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__26;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__27_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "groups"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__27 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__27_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__28_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__27_value),LEAN_SCALAR_PTR_LITERAL(126, 44, 179, 85, 85, 167, 189, 166)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__28 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__28_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__29_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__29;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__30_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__30;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__31_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__31;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__32_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "legal"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__32 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__32_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__33_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__32_value),LEAN_SCALAR_PTR_LITERAL(109, 90, 101, 195, 160, 244, 2, 183)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__33 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__33_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__34_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__34;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__35_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__35;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__36_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__36;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__37_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "cap"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__37 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__37_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__38_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__37_value),LEAN_SCALAR_PTR_LITERAL(10, 65, 159, 197, 28, 108, 100, 1)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__38 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__38_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__39_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__39;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__40_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__40;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__41_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__41;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__42_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "erase"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__42 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__42_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__43_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__42_value),LEAN_SCALAR_PTR_LITERAL(35, 179, 138, 78, 244, 164, 53, 126)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__43 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__43_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__44_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__44;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__45_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__45;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__46_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__46;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__47_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "budget"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__47 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__47_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__48_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__47_value),LEAN_SCALAR_PTR_LITERAL(175, 180, 217, 61, 95, 145, 49, 125)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__48 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__48_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__49_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__49;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__50_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__50;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__51_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__51;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__52_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "replyCount"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__52 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__52_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__53_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__52_value),LEAN_SCALAR_PTR_LITERAL(251, 4, 15, 169, 5, 39, 206, 125)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__53 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__53_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__54_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__54;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__55_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__55;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__56_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__56;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__57_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "plan"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__57 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__57_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson(lean_object*);
static const lean_closure_object lp_agiBlueprint_F4TreeMain_instFromJsonRequest___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest___closed__0 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4TreeMain_readRequest_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4TreeMain_readRequest_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00F4TreeMain_readRequest_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00F4TreeMain_readRequest_spec__0___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__57_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__0 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__52_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__0_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__1 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__47_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__1_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__2 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__42_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__2_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__3 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__37_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__3_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__4 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__32_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__4_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__5 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__27_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__5_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__6 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__6_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__22_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__6_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__7 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__7_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__17_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__7_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__8 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__8_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__12_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__8_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__9 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__9_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__0_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__9_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__10 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__10_value;
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___boxed(lean_object*);
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_readRequest___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_readRequest___closed__0;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_readRequest___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_readRequest___closed__1;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_readRequest___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_readRequest___closed__2;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_readRequest___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_readRequest___closed__3;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_readRequest___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_readRequest___closed__4;
static const lean_string_object lp_agiBlueprint_F4TreeMain_readRequest___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 29, .m_capacity = 29, .m_length = 28, .m_data = "unknown public request field"};
static const lean_object* lp_agiBlueprint_F4TreeMain_readRequest___closed__5 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readRequest___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_readRequest___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_readRequest___closed__5_value)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_readRequest___closed__6 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readRequest___closed__6_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_readRequest(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_readTree___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_readTree___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0_spec__0_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0_spec__0_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4TreeMain_readTree___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "invalid query branches"};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__0 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_readTree___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__1 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_readTree___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "act"};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__2 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__2_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_readTree___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "unexpected leaf fields"};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__3 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_readTree___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__3_value)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__4 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__4_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_readTree___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "action outside model"};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__5 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_readTree___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__5_value)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__6 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__6_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_readTree___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "ask"};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__7 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__7_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_readTree___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "erased"};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__8 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__8_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_readTree___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 30, .m_capacity = 30, .m_length = 29, .m_data = "proposal exceeds action depth"};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__9 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__9_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_readTree___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__9_value)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__10 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__10_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_readTree___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "query ID outside model"};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__11 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__11_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_readTree___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__11_value)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_readTree___closed__12 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_readTree___closed__12_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_readTree(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00F4TreeMain_readTree_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00F4TreeMain_readTree_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_readTree___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_render___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_render___redArg___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_render(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_render___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4TreeMain_model_spec__0(lean_object*, lean_object*);
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_model___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_model___closed__0;
static const lean_array_object lp_agiBlueprint_F4TreeMain_model___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_F4TreeMain_model___closed__1 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_model___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Option_toJson___at___00F4TreeMain_evaluate_spec__5(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__5___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__12(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__12___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__13(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__13___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7_spec__11_spec__15(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7_spec__11_spec__15___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_toJson___at___00Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7_spec__11(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4TreeMain_evaluate_spec__6___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4TreeMain_evaluate_spec__4___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__6___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__14(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__14___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4TreeMain_evaluate___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 32, .m_capacity = 32, .m_length = 31, .m_data = "invalid world/action dimensions"};
static const lean_object* lp_agiBlueprint_F4TreeMain_evaluate___closed__0 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_evaluate___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_evaluate___closed__1 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_evaluate___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 26, .m_capacity = 26, .m_length = 25, .m_data = "invalid public hypotheses"};
static const lean_object* lp_agiBlueprint_F4TreeMain_evaluate___closed__2 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_evaluate___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__2_value)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_evaluate___closed__3 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__3_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_evaluate___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "passive"};
static const lean_object* lp_agiBlueprint_F4TreeMain_evaluate___closed__4 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__4_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_evaluate___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "candidates"};
static const lean_object* lp_agiBlueprint_F4TreeMain_evaluate___closed__5 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__5_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_evaluate___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "accepted"};
static const lean_object* lp_agiBlueprint_F4TreeMain_evaluate___closed__6 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__6_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_evaluate___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "certificate"};
static const lean_object* lp_agiBlueprint_F4TreeMain_evaluate___closed__7 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__7_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_evaluate___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "treeRisk"};
static const lean_object* lp_agiBlueprint_F4TreeMain_evaluate___closed__8 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_evaluate___closed__8_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_evaluate(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4TreeMain_evaluate_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4TreeMain_evaluate_spec__6(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__6(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0_spec__1_spec__2(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0_spec__1_spec__2___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "tape"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__0 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__0_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "Instrument"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__1 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__2_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(14, 253, 69, 92, 97, 219, 29, 5)}};
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__2_value_aux_0),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(78, 43, 196, 20, 172, 98, 117, 139)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__2 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__2_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__3;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__4;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(159, 130, 138, 95, 148, 112, 141, 152)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__5 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__5_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__6;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__7;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__8;
static const lean_string_object lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "payload"};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__9 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__9_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__9_value),LEAN_SCALAR_PTR_LITERAL(210, 147, 211, 102, 2, 17, 139, 254)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__10 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__10_value;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__11;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__12_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__12;
static lean_once_cell_t lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__13_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__13;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson(lean_object*);
static const lean_closure_object lp_agiBlueprint_F4TreeMain_instFromJsonInstrument___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument___closed__0 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument = (const lean_object*)&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_auditLine___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_auditLine___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0_spec__0_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0_spec__0_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4TreeMain_auditLine_spec__1(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_auditLine_spec__2(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_auditLine_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4TreeMain_auditLine___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 36, .m_capacity = 36, .m_length = 35, .m_data = "invalid audit instrument dimensions"};
static const lean_object* lp_agiBlueprint_F4TreeMain_auditLine___closed__0 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_auditLine___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4TreeMain_auditLine___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4TreeMain_auditLine___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4TreeMain_auditLine___closed__1 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_auditLine___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_auditLine___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "public"};
static const lean_object* lp_agiBlueprint_F4TreeMain_auditLine___closed__2 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_auditLine___closed__2_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_auditLine___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "channels"};
static const lean_object* lp_agiBlueprint_F4TreeMain_auditLine___closed__3 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_auditLine___closed__3_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_auditLine___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "action"};
static const lean_object* lp_agiBlueprint_F4TreeMain_auditLine___closed__4 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_auditLine___closed__4_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_auditLine___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "spend"};
static const lean_object* lp_agiBlueprint_F4TreeMain_auditLine___closed__5 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_auditLine___closed__5_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_auditLine___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "attempts"};
static const lean_object* lp_agiBlueprint_F4TreeMain_auditLine___closed__6 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_auditLine___closed__6_value;
static const lean_string_object lp_agiBlueprint_F4TreeMain_auditLine___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "queries"};
static const lean_object* lp_agiBlueprint_F4TreeMain_auditLine___closed__7 = (const lean_object*)&lp_agiBlueprint_F4TreeMain_auditLine___closed__7_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_auditLine(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0___redArg(lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_service(uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_service___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_main___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "usage: f4tree [--audit]"};
static const lean_object* lp_agiBlueprint_main___closed__0 = (const lean_object*)&lp_agiBlueprint_main___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_main___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_agiBlueprint_main___closed__0_value)}};
static const lean_object* lp_agiBlueprint_main___closed__1 = (const lean_object*)&lp_agiBlueprint_main___closed__1_value;
static const lean_string_object lp_agiBlueprint_main___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "--audit"};
static const lean_object* lp_agiBlueprint_main___closed__2 = (const lean_object*)&lp_agiBlueprint_main___closed__2_value;
LEAN_EXPORT lean_object* _lean_main(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4(lean_object* v_j_1_, lean_object* v_k_2_){
_start:
{
lean_object* v___x_3_; lean_object* v___x_4_; 
v___x_3_ = l_Lean_Json_getObjValD(v_j_1_, v_k_2_);
v___x_4_ = l_Lean_Json_getNat_x3f(v___x_3_);
return v___x_4_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4___boxed(lean_object* v_j_5_, lean_object* v_k_6_){
_start:
{
lean_object* v_res_7_; 
v_res_7_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4(v_j_5_, v_k_6_);
lean_dec_ref(v_k_6_);
return v_res_7_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__5(lean_object* v_j_8_, lean_object* v_k_9_){
_start:
{
lean_object* v___x_10_; lean_object* v___x_11_; 
v___x_10_ = l_Lean_Json_getObjValD(v_j_8_, v_k_9_);
v___x_11_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_11_, 0, v___x_10_);
return v___x_11_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__5___boxed(lean_object* v_j_12_, lean_object* v_k_13_){
_start:
{
lean_object* v_res_14_; 
v_res_14_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__5(v_j_12_, v_k_13_);
lean_dec_ref(v_k_13_);
return v_res_14_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__6(size_t v_sz_15_, size_t v_i_16_, lean_object* v_bs_17_){
_start:
{
uint8_t v___x_18_; 
v___x_18_ = lean_usize_dec_lt(v_i_16_, v_sz_15_);
if (v___x_18_ == 0)
{
lean_object* v___x_19_; 
v___x_19_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_19_, 0, v_bs_17_);
return v___x_19_;
}
else
{
lean_object* v_v_20_; lean_object* v___x_21_; 
v_v_20_ = lean_array_uget_borrowed(v_bs_17_, v_i_16_);
lean_inc(v_v_20_);
v___x_21_ = l_Lean_Json_getNat_x3f(v_v_20_);
if (lean_obj_tag(v___x_21_) == 0)
{
lean_object* v_a_22_; lean_object* v___x_24_; uint8_t v_isShared_25_; uint8_t v_isSharedCheck_29_; 
lean_dec_ref(v_bs_17_);
v_a_22_ = lean_ctor_get(v___x_21_, 0);
v_isSharedCheck_29_ = !lean_is_exclusive(v___x_21_);
if (v_isSharedCheck_29_ == 0)
{
v___x_24_ = v___x_21_;
v_isShared_25_ = v_isSharedCheck_29_;
goto v_resetjp_23_;
}
else
{
lean_inc(v_a_22_);
lean_dec(v___x_21_);
v___x_24_ = lean_box(0);
v_isShared_25_ = v_isSharedCheck_29_;
goto v_resetjp_23_;
}
v_resetjp_23_:
{
lean_object* v___x_27_; 
if (v_isShared_25_ == 0)
{
v___x_27_ = v___x_24_;
goto v_reusejp_26_;
}
else
{
lean_object* v_reuseFailAlloc_28_; 
v_reuseFailAlloc_28_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_28_, 0, v_a_22_);
v___x_27_ = v_reuseFailAlloc_28_;
goto v_reusejp_26_;
}
v_reusejp_26_:
{
return v___x_27_;
}
}
}
else
{
lean_object* v_a_30_; lean_object* v___x_31_; lean_object* v_bs_x27_32_; size_t v___x_33_; size_t v___x_34_; lean_object* v___x_35_; 
v_a_30_ = lean_ctor_get(v___x_21_, 0);
lean_inc(v_a_30_);
lean_dec_ref_known(v___x_21_, 1);
v___x_31_ = lean_unsigned_to_nat(0u);
v_bs_x27_32_ = lean_array_uset(v_bs_17_, v_i_16_, v___x_31_);
v___x_33_ = ((size_t)1ULL);
v___x_34_ = lean_usize_add(v_i_16_, v___x_33_);
v___x_35_ = lean_array_uset(v_bs_x27_32_, v_i_16_, v_a_30_);
v_i_16_ = v___x_34_;
v_bs_17_ = v___x_35_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__6___boxed(lean_object* v_sz_37_, lean_object* v_i_38_, lean_object* v_bs_39_){
_start:
{
size_t v_sz_boxed_40_; size_t v_i_boxed_41_; lean_object* v_res_42_; 
v_sz_boxed_40_ = lean_unbox_usize(v_sz_37_);
lean_dec(v_sz_37_);
v_i_boxed_41_ = lean_unbox_usize(v_i_38_);
lean_dec(v_i_38_);
v_res_42_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__6(v_sz_boxed_40_, v_i_boxed_41_, v_bs_39_);
return v_res_42_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2(lean_object* v_x_45_){
_start:
{
if (lean_obj_tag(v_x_45_) == 4)
{
lean_object* v_elems_46_; size_t v_sz_47_; size_t v___x_48_; lean_object* v___x_49_; 
v_elems_46_ = lean_ctor_get(v_x_45_, 0);
lean_inc_ref(v_elems_46_);
lean_dec_ref_known(v_x_45_, 1);
v_sz_47_ = lean_array_size(v_elems_46_);
v___x_48_ = ((size_t)0ULL);
v___x_49_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2_spec__6(v_sz_47_, v___x_48_, v_elems_46_);
return v___x_49_;
}
else
{
lean_object* v___x_50_; lean_object* v___x_51_; lean_object* v___x_52_; lean_object* v___x_53_; lean_object* v___x_54_; lean_object* v___x_55_; lean_object* v___x_56_; 
v___x_50_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_51_ = lean_unsigned_to_nat(80u);
v___x_52_ = l_Lean_Json_pretty(v_x_45_, v___x_51_);
v___x_53_ = lean_string_append(v___x_50_, v___x_52_);
lean_dec_ref(v___x_52_);
v___x_54_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_55_ = lean_string_append(v___x_53_, v___x_54_);
v___x_56_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_56_, 0, v___x_55_);
return v___x_56_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1(lean_object* v_j_57_, lean_object* v_k_58_){
_start:
{
lean_object* v___x_59_; lean_object* v___x_60_; 
v___x_59_ = l_Lean_Json_getObjValD(v_j_57_, v_k_58_);
v___x_60_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2(v___x_59_);
return v___x_60_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1___boxed(lean_object* v_j_61_, lean_object* v_k_62_){
_start:
{
lean_object* v_res_63_; 
v_res_63_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1(v_j_61_, v_k_62_);
lean_dec_ref(v_k_62_);
return v_res_63_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__3(size_t v_sz_64_, size_t v_i_65_, lean_object* v_bs_66_){
_start:
{
uint8_t v___x_67_; 
v___x_67_ = lean_usize_dec_lt(v_i_65_, v_sz_64_);
if (v___x_67_ == 0)
{
lean_object* v___x_68_; 
v___x_68_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_68_, 0, v_bs_66_);
return v___x_68_;
}
else
{
lean_object* v_v_69_; lean_object* v___x_70_; 
v_v_69_ = lean_array_uget_borrowed(v_bs_66_, v_i_65_);
lean_inc(v_v_69_);
v___x_70_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2(v_v_69_);
if (lean_obj_tag(v___x_70_) == 0)
{
lean_object* v_a_71_; lean_object* v___x_73_; uint8_t v_isShared_74_; uint8_t v_isSharedCheck_78_; 
lean_dec_ref(v_bs_66_);
v_a_71_ = lean_ctor_get(v___x_70_, 0);
v_isSharedCheck_78_ = !lean_is_exclusive(v___x_70_);
if (v_isSharedCheck_78_ == 0)
{
v___x_73_ = v___x_70_;
v_isShared_74_ = v_isSharedCheck_78_;
goto v_resetjp_72_;
}
else
{
lean_inc(v_a_71_);
lean_dec(v___x_70_);
v___x_73_ = lean_box(0);
v_isShared_74_ = v_isSharedCheck_78_;
goto v_resetjp_72_;
}
v_resetjp_72_:
{
lean_object* v___x_76_; 
if (v_isShared_74_ == 0)
{
v___x_76_ = v___x_73_;
goto v_reusejp_75_;
}
else
{
lean_object* v_reuseFailAlloc_77_; 
v_reuseFailAlloc_77_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_77_, 0, v_a_71_);
v___x_76_ = v_reuseFailAlloc_77_;
goto v_reusejp_75_;
}
v_reusejp_75_:
{
return v___x_76_;
}
}
}
else
{
lean_object* v_a_79_; lean_object* v___x_80_; lean_object* v_bs_x27_81_; size_t v___x_82_; size_t v___x_83_; lean_object* v___x_84_; 
v_a_79_ = lean_ctor_get(v___x_70_, 0);
lean_inc(v_a_79_);
lean_dec_ref_known(v___x_70_, 1);
v___x_80_ = lean_unsigned_to_nat(0u);
v_bs_x27_81_ = lean_array_uset(v_bs_66_, v_i_65_, v___x_80_);
v___x_82_ = ((size_t)1ULL);
v___x_83_ = lean_usize_add(v_i_65_, v___x_82_);
v___x_84_ = lean_array_uset(v_bs_x27_81_, v_i_65_, v_a_79_);
v_i_65_ = v___x_83_;
v_bs_66_ = v___x_84_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__3___boxed(lean_object* v_sz_86_, lean_object* v_i_87_, lean_object* v_bs_88_){
_start:
{
size_t v_sz_boxed_89_; size_t v_i_boxed_90_; lean_object* v_res_91_; 
v_sz_boxed_89_ = lean_unbox_usize(v_sz_86_);
lean_dec(v_sz_86_);
v_i_boxed_90_ = lean_unbox_usize(v_i_87_);
lean_dec(v_i_87_);
v_res_91_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__3(v_sz_boxed_89_, v_i_boxed_90_, v_bs_88_);
return v_res_91_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0_spec__0(lean_object* v_x_92_){
_start:
{
if (lean_obj_tag(v_x_92_) == 4)
{
lean_object* v_elems_93_; size_t v_sz_94_; size_t v___x_95_; lean_object* v___x_96_; 
v_elems_93_ = lean_ctor_get(v_x_92_, 0);
lean_inc_ref(v_elems_93_);
lean_dec_ref_known(v_x_92_, 1);
v_sz_94_ = lean_array_size(v_elems_93_);
v___x_95_ = ((size_t)0ULL);
v___x_96_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0_spec__0_spec__3(v_sz_94_, v___x_95_, v_elems_93_);
return v___x_96_;
}
else
{
lean_object* v___x_97_; lean_object* v___x_98_; lean_object* v___x_99_; lean_object* v___x_100_; lean_object* v___x_101_; lean_object* v___x_102_; lean_object* v___x_103_; 
v___x_97_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_98_ = lean_unsigned_to_nat(80u);
v___x_99_ = l_Lean_Json_pretty(v_x_92_, v___x_98_);
v___x_100_ = lean_string_append(v___x_97_, v___x_99_);
lean_dec_ref(v___x_99_);
v___x_101_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_102_ = lean_string_append(v___x_100_, v___x_101_);
v___x_103_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_103_, 0, v___x_102_);
return v___x_103_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0(lean_object* v_j_104_, lean_object* v_k_105_){
_start:
{
lean_object* v___x_106_; lean_object* v___x_107_; 
v___x_106_ = l_Lean_Json_getObjValD(v_j_104_, v_k_105_);
v___x_107_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0_spec__0(v___x_106_);
return v___x_107_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0___boxed(lean_object* v_j_108_, lean_object* v_k_109_){
_start:
{
lean_object* v_res_110_; 
v_res_110_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0(v_j_108_, v_k_109_);
lean_dec_ref(v_k_109_);
return v_res_110_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__3_spec__6(lean_object* v_j_111_){
_start:
{
lean_object* v___x_112_; 
v___x_112_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2(v_j_111_);
if (lean_obj_tag(v___x_112_) == 0)
{
lean_object* v_a_113_; lean_object* v___x_115_; uint8_t v_isShared_116_; uint8_t v_isSharedCheck_120_; 
v_a_113_ = lean_ctor_get(v___x_112_, 0);
v_isSharedCheck_120_ = !lean_is_exclusive(v___x_112_);
if (v_isSharedCheck_120_ == 0)
{
v___x_115_ = v___x_112_;
v_isShared_116_ = v_isSharedCheck_120_;
goto v_resetjp_114_;
}
else
{
lean_inc(v_a_113_);
lean_dec(v___x_112_);
v___x_115_ = lean_box(0);
v_isShared_116_ = v_isSharedCheck_120_;
goto v_resetjp_114_;
}
v_resetjp_114_:
{
lean_object* v___x_118_; 
if (v_isShared_116_ == 0)
{
v___x_118_ = v___x_115_;
goto v_reusejp_117_;
}
else
{
lean_object* v_reuseFailAlloc_119_; 
v_reuseFailAlloc_119_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_119_, 0, v_a_113_);
v___x_118_ = v_reuseFailAlloc_119_;
goto v_reusejp_117_;
}
v_reusejp_117_:
{
return v___x_118_;
}
}
}
else
{
lean_object* v_a_121_; lean_object* v___x_123_; uint8_t v_isShared_124_; uint8_t v_isSharedCheck_129_; 
v_a_121_ = lean_ctor_get(v___x_112_, 0);
v_isSharedCheck_129_ = !lean_is_exclusive(v___x_112_);
if (v_isSharedCheck_129_ == 0)
{
v___x_123_ = v___x_112_;
v_isShared_124_ = v_isSharedCheck_129_;
goto v_resetjp_122_;
}
else
{
lean_inc(v_a_121_);
lean_dec(v___x_112_);
v___x_123_ = lean_box(0);
v_isShared_124_ = v_isSharedCheck_129_;
goto v_resetjp_122_;
}
v_resetjp_122_:
{
lean_object* v___x_125_; lean_object* v___x_127_; 
v___x_125_ = lean_array_to_list(v_a_121_);
if (v_isShared_124_ == 0)
{
lean_ctor_set(v___x_123_, 0, v___x_125_);
v___x_127_ = v___x_123_;
goto v_reusejp_126_;
}
else
{
lean_object* v_reuseFailAlloc_128_; 
v_reuseFailAlloc_128_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_128_, 0, v___x_125_);
v___x_127_ = v_reuseFailAlloc_128_;
goto v_reusejp_126_;
}
v_reusejp_126_:
{
return v___x_127_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__3(lean_object* v_j_130_, lean_object* v_k_131_){
_start:
{
lean_object* v___x_132_; lean_object* v___x_133_; 
v___x_132_ = l_Lean_Json_getObjValD(v_j_130_, v_k_131_);
v___x_133_ = lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__3_spec__6(v___x_132_);
return v___x_133_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__3___boxed(lean_object* v_j_134_, lean_object* v_k_135_){
_start:
{
lean_object* v_res_136_; 
v_res_136_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__3(v_j_134_, v_k_135_);
lean_dec_ref(v_k_135_);
return v_res_136_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14_spec__16(lean_object* v_x_139_){
_start:
{
if (lean_obj_tag(v_x_139_) == 0)
{
lean_object* v___x_140_; 
v___x_140_ = ((lean_object*)(lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14_spec__16___closed__0));
return v___x_140_;
}
else
{
lean_object* v___x_141_; 
v___x_141_ = l_Lean_Json_getNat_x3f(v_x_139_);
if (lean_obj_tag(v___x_141_) == 0)
{
lean_object* v_a_142_; lean_object* v___x_144_; uint8_t v_isShared_145_; uint8_t v_isSharedCheck_149_; 
v_a_142_ = lean_ctor_get(v___x_141_, 0);
v_isSharedCheck_149_ = !lean_is_exclusive(v___x_141_);
if (v_isSharedCheck_149_ == 0)
{
v___x_144_ = v___x_141_;
v_isShared_145_ = v_isSharedCheck_149_;
goto v_resetjp_143_;
}
else
{
lean_inc(v_a_142_);
lean_dec(v___x_141_);
v___x_144_ = lean_box(0);
v_isShared_145_ = v_isSharedCheck_149_;
goto v_resetjp_143_;
}
v_resetjp_143_:
{
lean_object* v___x_147_; 
if (v_isShared_145_ == 0)
{
v___x_147_ = v___x_144_;
goto v_reusejp_146_;
}
else
{
lean_object* v_reuseFailAlloc_148_; 
v_reuseFailAlloc_148_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_148_, 0, v_a_142_);
v___x_147_ = v_reuseFailAlloc_148_;
goto v_reusejp_146_;
}
v_reusejp_146_:
{
return v___x_147_;
}
}
}
else
{
lean_object* v_a_150_; lean_object* v___x_152_; uint8_t v_isShared_153_; uint8_t v_isSharedCheck_158_; 
v_a_150_ = lean_ctor_get(v___x_141_, 0);
v_isSharedCheck_158_ = !lean_is_exclusive(v___x_141_);
if (v_isSharedCheck_158_ == 0)
{
v___x_152_ = v___x_141_;
v_isShared_153_ = v_isSharedCheck_158_;
goto v_resetjp_151_;
}
else
{
lean_inc(v_a_150_);
lean_dec(v___x_141_);
v___x_152_ = lean_box(0);
v_isShared_153_ = v_isSharedCheck_158_;
goto v_resetjp_151_;
}
v_resetjp_151_:
{
lean_object* v___x_154_; lean_object* v___x_156_; 
v___x_154_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_154_, 0, v_a_150_);
if (v_isShared_153_ == 0)
{
lean_ctor_set(v___x_152_, 0, v___x_154_);
v___x_156_ = v___x_152_;
goto v_reusejp_155_;
}
else
{
lean_object* v_reuseFailAlloc_157_; 
v_reuseFailAlloc_157_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_157_, 0, v___x_154_);
v___x_156_ = v_reuseFailAlloc_157_;
goto v_reusejp_155_;
}
v_reusejp_155_:
{
return v___x_156_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14(lean_object* v_x_160_){
_start:
{
lean_object* v_j_162_; 
if (lean_obj_tag(v_x_160_) == 4)
{
lean_object* v_elems_170_; lean_object* v___x_171_; lean_object* v___x_172_; uint8_t v___x_173_; 
v_elems_170_ = lean_ctor_get(v_x_160_, 0);
v___x_171_ = lean_array_get_size(v_elems_170_);
v___x_172_ = lean_unsigned_to_nat(2u);
v___x_173_ = lean_nat_dec_eq(v___x_171_, v___x_172_);
if (v___x_173_ == 0)
{
v_j_162_ = v_x_160_;
goto v___jp_161_;
}
else
{
lean_object* v___x_174_; lean_object* v___x_175_; lean_object* v___x_176_; 
lean_inc_ref(v_elems_170_);
lean_dec_ref_known(v_x_160_, 1);
v___x_174_ = lean_unsigned_to_nat(0u);
v___x_175_ = lean_array_fget_borrowed(v_elems_170_, v___x_174_);
lean_inc(v___x_175_);
v___x_176_ = l_Lean_Json_getNat_x3f(v___x_175_);
if (lean_obj_tag(v___x_176_) == 0)
{
lean_object* v_a_177_; lean_object* v___x_179_; uint8_t v_isShared_180_; uint8_t v_isSharedCheck_184_; 
lean_dec_ref(v_elems_170_);
v_a_177_ = lean_ctor_get(v___x_176_, 0);
v_isSharedCheck_184_ = !lean_is_exclusive(v___x_176_);
if (v_isSharedCheck_184_ == 0)
{
v___x_179_ = v___x_176_;
v_isShared_180_ = v_isSharedCheck_184_;
goto v_resetjp_178_;
}
else
{
lean_inc(v_a_177_);
lean_dec(v___x_176_);
v___x_179_ = lean_box(0);
v_isShared_180_ = v_isSharedCheck_184_;
goto v_resetjp_178_;
}
v_resetjp_178_:
{
lean_object* v___x_182_; 
if (v_isShared_180_ == 0)
{
v___x_182_ = v___x_179_;
goto v_reusejp_181_;
}
else
{
lean_object* v_reuseFailAlloc_183_; 
v_reuseFailAlloc_183_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_183_, 0, v_a_177_);
v___x_182_ = v_reuseFailAlloc_183_;
goto v_reusejp_181_;
}
v_reusejp_181_:
{
return v___x_182_;
}
}
}
else
{
lean_object* v_a_185_; lean_object* v___x_186_; lean_object* v___x_187_; lean_object* v___x_188_; 
v_a_185_ = lean_ctor_get(v___x_176_, 0);
lean_inc(v_a_185_);
lean_dec_ref_known(v___x_176_, 1);
v___x_186_ = lean_unsigned_to_nat(1u);
v___x_187_ = lean_array_fget(v_elems_170_, v___x_186_);
lean_dec_ref(v_elems_170_);
v___x_188_ = lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14_spec__16(v___x_187_);
if (lean_obj_tag(v___x_188_) == 0)
{
lean_object* v_a_189_; lean_object* v___x_191_; uint8_t v_isShared_192_; uint8_t v_isSharedCheck_196_; 
lean_dec(v_a_185_);
v_a_189_ = lean_ctor_get(v___x_188_, 0);
v_isSharedCheck_196_ = !lean_is_exclusive(v___x_188_);
if (v_isSharedCheck_196_ == 0)
{
v___x_191_ = v___x_188_;
v_isShared_192_ = v_isSharedCheck_196_;
goto v_resetjp_190_;
}
else
{
lean_inc(v_a_189_);
lean_dec(v___x_188_);
v___x_191_ = lean_box(0);
v_isShared_192_ = v_isSharedCheck_196_;
goto v_resetjp_190_;
}
v_resetjp_190_:
{
lean_object* v___x_194_; 
if (v_isShared_192_ == 0)
{
v___x_194_ = v___x_191_;
goto v_reusejp_193_;
}
else
{
lean_object* v_reuseFailAlloc_195_; 
v_reuseFailAlloc_195_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_195_, 0, v_a_189_);
v___x_194_ = v_reuseFailAlloc_195_;
goto v_reusejp_193_;
}
v_reusejp_193_:
{
return v___x_194_;
}
}
}
else
{
lean_object* v_a_197_; lean_object* v___x_199_; uint8_t v_isShared_200_; uint8_t v_isSharedCheck_205_; 
v_a_197_ = lean_ctor_get(v___x_188_, 0);
v_isSharedCheck_205_ = !lean_is_exclusive(v___x_188_);
if (v_isSharedCheck_205_ == 0)
{
v___x_199_ = v___x_188_;
v_isShared_200_ = v_isSharedCheck_205_;
goto v_resetjp_198_;
}
else
{
lean_inc(v_a_197_);
lean_dec(v___x_188_);
v___x_199_ = lean_box(0);
v_isShared_200_ = v_isSharedCheck_205_;
goto v_resetjp_198_;
}
v_resetjp_198_:
{
lean_object* v___x_201_; lean_object* v___x_203_; 
v___x_201_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_201_, 0, v_a_185_);
lean_ctor_set(v___x_201_, 1, v_a_197_);
if (v_isShared_200_ == 0)
{
lean_ctor_set(v___x_199_, 0, v___x_201_);
v___x_203_ = v___x_199_;
goto v_reusejp_202_;
}
else
{
lean_object* v_reuseFailAlloc_204_; 
v_reuseFailAlloc_204_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_204_, 0, v___x_201_);
v___x_203_ = v_reuseFailAlloc_204_;
goto v_reusejp_202_;
}
v_reusejp_202_:
{
return v___x_203_;
}
}
}
}
}
}
else
{
v_j_162_ = v_x_160_;
goto v___jp_161_;
}
v___jp_161_:
{
lean_object* v___x_163_; lean_object* v___x_164_; lean_object* v___x_165_; lean_object* v___x_166_; lean_object* v___x_167_; lean_object* v___x_168_; lean_object* v___x_169_; 
v___x_163_ = ((lean_object*)(lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14___closed__0));
v___x_164_ = lean_unsigned_to_nat(80u);
v___x_165_ = l_Lean_Json_pretty(v_j_162_, v___x_164_);
v___x_166_ = lean_string_append(v___x_163_, v___x_165_);
lean_dec_ref(v___x_165_);
v___x_167_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_168_ = lean_string_append(v___x_166_, v___x_167_);
v___x_169_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_169_, 0, v___x_168_);
return v___x_169_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__15(size_t v_sz_206_, size_t v_i_207_, lean_object* v_bs_208_){
_start:
{
uint8_t v___x_209_; 
v___x_209_ = lean_usize_dec_lt(v_i_207_, v_sz_206_);
if (v___x_209_ == 0)
{
lean_object* v___x_210_; 
v___x_210_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_210_, 0, v_bs_208_);
return v___x_210_;
}
else
{
lean_object* v_v_211_; lean_object* v___x_212_; 
v_v_211_ = lean_array_uget_borrowed(v_bs_208_, v_i_207_);
lean_inc(v_v_211_);
v___x_212_ = lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__14(v_v_211_);
if (lean_obj_tag(v___x_212_) == 0)
{
lean_object* v_a_213_; lean_object* v___x_215_; uint8_t v_isShared_216_; uint8_t v_isSharedCheck_220_; 
lean_dec_ref(v_bs_208_);
v_a_213_ = lean_ctor_get(v___x_212_, 0);
v_isSharedCheck_220_ = !lean_is_exclusive(v___x_212_);
if (v_isSharedCheck_220_ == 0)
{
v___x_215_ = v___x_212_;
v_isShared_216_ = v_isSharedCheck_220_;
goto v_resetjp_214_;
}
else
{
lean_inc(v_a_213_);
lean_dec(v___x_212_);
v___x_215_ = lean_box(0);
v_isShared_216_ = v_isSharedCheck_220_;
goto v_resetjp_214_;
}
v_resetjp_214_:
{
lean_object* v___x_218_; 
if (v_isShared_216_ == 0)
{
v___x_218_ = v___x_215_;
goto v_reusejp_217_;
}
else
{
lean_object* v_reuseFailAlloc_219_; 
v_reuseFailAlloc_219_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_219_, 0, v_a_213_);
v___x_218_ = v_reuseFailAlloc_219_;
goto v_reusejp_217_;
}
v_reusejp_217_:
{
return v___x_218_;
}
}
}
else
{
lean_object* v_a_221_; lean_object* v___x_222_; lean_object* v_bs_x27_223_; size_t v___x_224_; size_t v___x_225_; lean_object* v___x_226_; 
v_a_221_ = lean_ctor_get(v___x_212_, 0);
lean_inc(v_a_221_);
lean_dec_ref_known(v___x_212_, 1);
v___x_222_ = lean_unsigned_to_nat(0u);
v_bs_x27_223_ = lean_array_uset(v_bs_208_, v_i_207_, v___x_222_);
v___x_224_ = ((size_t)1ULL);
v___x_225_ = lean_usize_add(v_i_207_, v___x_224_);
v___x_226_ = lean_array_uset(v_bs_x27_223_, v_i_207_, v_a_221_);
v_i_207_ = v___x_225_;
v_bs_208_ = v___x_226_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__15___boxed(lean_object* v_sz_228_, lean_object* v_i_229_, lean_object* v_bs_230_){
_start:
{
size_t v_sz_boxed_231_; size_t v_i_boxed_232_; lean_object* v_res_233_; 
v_sz_boxed_231_ = lean_unbox_usize(v_sz_228_);
lean_dec(v_sz_228_);
v_i_boxed_232_ = lean_unbox_usize(v_i_229_);
lean_dec(v_i_229_);
v_res_233_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__15(v_sz_boxed_231_, v_i_boxed_232_, v_bs_230_);
return v_res_233_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13(lean_object* v_x_234_){
_start:
{
if (lean_obj_tag(v_x_234_) == 4)
{
lean_object* v_elems_235_; size_t v_sz_236_; size_t v___x_237_; lean_object* v___x_238_; 
v_elems_235_ = lean_ctor_get(v_x_234_, 0);
lean_inc_ref(v_elems_235_);
lean_dec_ref_known(v_x_234_, 1);
v_sz_236_ = lean_array_size(v_elems_235_);
v___x_237_ = ((size_t)0ULL);
v___x_238_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13_spec__15(v_sz_236_, v___x_237_, v_elems_235_);
return v___x_238_;
}
else
{
lean_object* v___x_239_; lean_object* v___x_240_; lean_object* v___x_241_; lean_object* v___x_242_; lean_object* v___x_243_; lean_object* v___x_244_; lean_object* v___x_245_; 
v___x_239_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_240_ = lean_unsigned_to_nat(80u);
v___x_241_ = l_Lean_Json_pretty(v_x_234_, v___x_240_);
v___x_242_ = lean_string_append(v___x_239_, v___x_241_);
lean_dec_ref(v___x_241_);
v___x_243_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_244_ = lean_string_append(v___x_242_, v___x_243_);
v___x_245_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_245_, 0, v___x_244_);
return v___x_245_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11(lean_object* v_j_246_){
_start:
{
lean_object* v___x_247_; 
v___x_247_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11_spec__13(v_j_246_);
if (lean_obj_tag(v___x_247_) == 0)
{
lean_object* v_a_248_; lean_object* v___x_250_; uint8_t v_isShared_251_; uint8_t v_isSharedCheck_255_; 
v_a_248_ = lean_ctor_get(v___x_247_, 0);
v_isSharedCheck_255_ = !lean_is_exclusive(v___x_247_);
if (v_isSharedCheck_255_ == 0)
{
v___x_250_ = v___x_247_;
v_isShared_251_ = v_isSharedCheck_255_;
goto v_resetjp_249_;
}
else
{
lean_inc(v_a_248_);
lean_dec(v___x_247_);
v___x_250_ = lean_box(0);
v_isShared_251_ = v_isSharedCheck_255_;
goto v_resetjp_249_;
}
v_resetjp_249_:
{
lean_object* v___x_253_; 
if (v_isShared_251_ == 0)
{
v___x_253_ = v___x_250_;
goto v_reusejp_252_;
}
else
{
lean_object* v_reuseFailAlloc_254_; 
v_reuseFailAlloc_254_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_254_, 0, v_a_248_);
v___x_253_ = v_reuseFailAlloc_254_;
goto v_reusejp_252_;
}
v_reusejp_252_:
{
return v___x_253_;
}
}
}
else
{
lean_object* v_a_256_; lean_object* v___x_258_; uint8_t v_isShared_259_; uint8_t v_isSharedCheck_264_; 
v_a_256_ = lean_ctor_get(v___x_247_, 0);
v_isSharedCheck_264_ = !lean_is_exclusive(v___x_247_);
if (v_isSharedCheck_264_ == 0)
{
v___x_258_ = v___x_247_;
v_isShared_259_ = v_isSharedCheck_264_;
goto v_resetjp_257_;
}
else
{
lean_inc(v_a_256_);
lean_dec(v___x_247_);
v___x_258_ = lean_box(0);
v_isShared_259_ = v_isSharedCheck_264_;
goto v_resetjp_257_;
}
v_resetjp_257_:
{
lean_object* v___x_260_; lean_object* v___x_262_; 
v___x_260_ = lean_array_to_list(v_a_256_);
if (v_isShared_259_ == 0)
{
lean_ctor_set(v___x_258_, 0, v___x_260_);
v___x_262_ = v___x_258_;
goto v_reusejp_261_;
}
else
{
lean_object* v_reuseFailAlloc_263_; 
v_reuseFailAlloc_263_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_263_, 0, v___x_260_);
v___x_262_ = v_reuseFailAlloc_263_;
goto v_reusejp_261_;
}
v_reusejp_261_:
{
return v___x_262_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__12(size_t v_sz_265_, size_t v_i_266_, lean_object* v_bs_267_){
_start:
{
uint8_t v___x_268_; 
v___x_268_ = lean_usize_dec_lt(v_i_266_, v_sz_265_);
if (v___x_268_ == 0)
{
lean_object* v___x_269_; 
v___x_269_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_269_, 0, v_bs_267_);
return v___x_269_;
}
else
{
lean_object* v_v_270_; lean_object* v___x_271_; 
v_v_270_ = lean_array_uget_borrowed(v_bs_267_, v_i_266_);
lean_inc(v_v_270_);
v___x_271_ = lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__11(v_v_270_);
if (lean_obj_tag(v___x_271_) == 0)
{
lean_object* v_a_272_; lean_object* v___x_274_; uint8_t v_isShared_275_; uint8_t v_isSharedCheck_279_; 
lean_dec_ref(v_bs_267_);
v_a_272_ = lean_ctor_get(v___x_271_, 0);
v_isSharedCheck_279_ = !lean_is_exclusive(v___x_271_);
if (v_isSharedCheck_279_ == 0)
{
v___x_274_ = v___x_271_;
v_isShared_275_ = v_isSharedCheck_279_;
goto v_resetjp_273_;
}
else
{
lean_inc(v_a_272_);
lean_dec(v___x_271_);
v___x_274_ = lean_box(0);
v_isShared_275_ = v_isSharedCheck_279_;
goto v_resetjp_273_;
}
v_resetjp_273_:
{
lean_object* v___x_277_; 
if (v_isShared_275_ == 0)
{
v___x_277_ = v___x_274_;
goto v_reusejp_276_;
}
else
{
lean_object* v_reuseFailAlloc_278_; 
v_reuseFailAlloc_278_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_278_, 0, v_a_272_);
v___x_277_ = v_reuseFailAlloc_278_;
goto v_reusejp_276_;
}
v_reusejp_276_:
{
return v___x_277_;
}
}
}
else
{
lean_object* v_a_280_; lean_object* v___x_281_; lean_object* v_bs_x27_282_; size_t v___x_283_; size_t v___x_284_; lean_object* v___x_285_; 
v_a_280_ = lean_ctor_get(v___x_271_, 0);
lean_inc(v_a_280_);
lean_dec_ref_known(v___x_271_, 1);
v___x_281_ = lean_unsigned_to_nat(0u);
v_bs_x27_282_ = lean_array_uset(v_bs_267_, v_i_266_, v___x_281_);
v___x_283_ = ((size_t)1ULL);
v___x_284_ = lean_usize_add(v_i_266_, v___x_283_);
v___x_285_ = lean_array_uset(v_bs_x27_282_, v_i_266_, v_a_280_);
v_i_266_ = v___x_284_;
v_bs_267_ = v___x_285_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__12___boxed(lean_object* v_sz_287_, lean_object* v_i_288_, lean_object* v_bs_289_){
_start:
{
size_t v_sz_boxed_290_; size_t v_i_boxed_291_; lean_object* v_res_292_; 
v_sz_boxed_290_ = lean_unbox_usize(v_sz_287_);
lean_dec(v_sz_287_);
v_i_boxed_291_ = lean_unbox_usize(v_i_288_);
lean_dec(v_i_288_);
v_res_292_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__12(v_sz_boxed_290_, v_i_boxed_291_, v_bs_289_);
return v_res_292_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9(lean_object* v_x_293_){
_start:
{
if (lean_obj_tag(v_x_293_) == 4)
{
lean_object* v_elems_294_; size_t v_sz_295_; size_t v___x_296_; lean_object* v___x_297_; 
v_elems_294_ = lean_ctor_get(v_x_293_, 0);
lean_inc_ref(v_elems_294_);
lean_dec_ref_known(v_x_293_, 1);
v_sz_295_ = lean_array_size(v_elems_294_);
v___x_296_ = ((size_t)0ULL);
v___x_297_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9_spec__12(v_sz_295_, v___x_296_, v_elems_294_);
return v___x_297_;
}
else
{
lean_object* v___x_298_; lean_object* v___x_299_; lean_object* v___x_300_; lean_object* v___x_301_; lean_object* v___x_302_; lean_object* v___x_303_; lean_object* v___x_304_; 
v___x_298_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_299_ = lean_unsigned_to_nat(80u);
v___x_300_ = l_Lean_Json_pretty(v_x_293_, v___x_299_);
v___x_301_ = lean_string_append(v___x_298_, v___x_300_);
lean_dec_ref(v___x_300_);
v___x_302_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_303_ = lean_string_append(v___x_301_, v___x_302_);
v___x_304_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_304_, 0, v___x_303_);
return v___x_304_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4(lean_object* v_j_305_){
_start:
{
lean_object* v___x_306_; 
v___x_306_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4_spec__9(v_j_305_);
if (lean_obj_tag(v___x_306_) == 0)
{
lean_object* v_a_307_; lean_object* v___x_309_; uint8_t v_isShared_310_; uint8_t v_isSharedCheck_314_; 
v_a_307_ = lean_ctor_get(v___x_306_, 0);
v_isSharedCheck_314_ = !lean_is_exclusive(v___x_306_);
if (v_isSharedCheck_314_ == 0)
{
v___x_309_ = v___x_306_;
v_isShared_310_ = v_isSharedCheck_314_;
goto v_resetjp_308_;
}
else
{
lean_inc(v_a_307_);
lean_dec(v___x_306_);
v___x_309_ = lean_box(0);
v_isShared_310_ = v_isSharedCheck_314_;
goto v_resetjp_308_;
}
v_resetjp_308_:
{
lean_object* v___x_312_; 
if (v_isShared_310_ == 0)
{
v___x_312_ = v___x_309_;
goto v_reusejp_311_;
}
else
{
lean_object* v_reuseFailAlloc_313_; 
v_reuseFailAlloc_313_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_313_, 0, v_a_307_);
v___x_312_ = v_reuseFailAlloc_313_;
goto v_reusejp_311_;
}
v_reusejp_311_:
{
return v___x_312_;
}
}
}
else
{
lean_object* v_a_315_; lean_object* v___x_317_; uint8_t v_isShared_318_; uint8_t v_isSharedCheck_323_; 
v_a_315_ = lean_ctor_get(v___x_306_, 0);
v_isSharedCheck_323_ = !lean_is_exclusive(v___x_306_);
if (v_isSharedCheck_323_ == 0)
{
v___x_317_ = v___x_306_;
v_isShared_318_ = v_isSharedCheck_323_;
goto v_resetjp_316_;
}
else
{
lean_inc(v_a_315_);
lean_dec(v___x_306_);
v___x_317_ = lean_box(0);
v_isShared_318_ = v_isSharedCheck_323_;
goto v_resetjp_316_;
}
v_resetjp_316_:
{
lean_object* v___x_319_; lean_object* v___x_321_; 
v___x_319_ = lean_array_to_list(v_a_315_);
if (v_isShared_318_ == 0)
{
lean_ctor_set(v___x_317_, 0, v___x_319_);
v___x_321_ = v___x_317_;
goto v_reusejp_320_;
}
else
{
lean_object* v_reuseFailAlloc_322_; 
v_reuseFailAlloc_322_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_322_, 0, v___x_319_);
v___x_321_ = v_reuseFailAlloc_322_;
goto v_reusejp_320_;
}
v_reusejp_320_:
{
return v___x_321_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2(lean_object* v_j_324_, lean_object* v_k_325_){
_start:
{
lean_object* v___x_326_; lean_object* v___x_327_; 
v___x_326_ = l_Lean_Json_getObjValD(v_j_324_, v_k_325_);
v___x_327_ = lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2_spec__4(v___x_326_);
return v___x_327_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2___boxed(lean_object* v_j_328_, lean_object* v_k_329_){
_start:
{
lean_object* v_res_330_; 
v_res_330_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2(v_j_328_, v_k_329_);
lean_dec_ref(v_k_329_);
return v_res_330_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__4(void){
_start:
{
uint8_t v___x_337_; lean_object* v___x_338_; lean_object* v___x_339_; 
v___x_337_ = 1;
v___x_338_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__3));
v___x_339_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_338_, v___x_337_);
return v___x_339_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6(void){
_start:
{
lean_object* v___x_341_; lean_object* v___x_342_; lean_object* v___x_343_; 
v___x_341_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__5));
v___x_342_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__4, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__4_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__4);
v___x_343_ = lean_string_append(v___x_342_, v___x_341_);
return v___x_343_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__8(void){
_start:
{
uint8_t v___x_346_; lean_object* v___x_347_; lean_object* v___x_348_; 
v___x_346_ = 1;
v___x_347_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__7));
v___x_348_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_347_, v___x_346_);
return v___x_348_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__9(void){
_start:
{
lean_object* v___x_349_; lean_object* v___x_350_; lean_object* v___x_351_; 
v___x_349_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__8, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__8_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__8);
v___x_350_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6);
v___x_351_ = lean_string_append(v___x_350_, v___x_349_);
return v___x_351_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__11(void){
_start:
{
lean_object* v___x_353_; lean_object* v___x_354_; lean_object* v___x_355_; 
v___x_353_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_354_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__9, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__9_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__9);
v___x_355_ = lean_string_append(v___x_354_, v___x_353_);
return v___x_355_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__14(void){
_start:
{
uint8_t v___x_359_; lean_object* v___x_360_; lean_object* v___x_361_; 
v___x_359_ = 1;
v___x_360_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__13));
v___x_361_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_360_, v___x_359_);
return v___x_361_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__15(void){
_start:
{
lean_object* v___x_362_; lean_object* v___x_363_; lean_object* v___x_364_; 
v___x_362_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__14, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__14_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__14);
v___x_363_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6);
v___x_364_ = lean_string_append(v___x_363_, v___x_362_);
return v___x_364_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__16(void){
_start:
{
lean_object* v___x_365_; lean_object* v___x_366_; lean_object* v___x_367_; 
v___x_365_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_366_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__15, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__15_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__15);
v___x_367_ = lean_string_append(v___x_366_, v___x_365_);
return v___x_367_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__19(void){
_start:
{
uint8_t v___x_371_; lean_object* v___x_372_; lean_object* v___x_373_; 
v___x_371_ = 1;
v___x_372_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__18));
v___x_373_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_372_, v___x_371_);
return v___x_373_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__20(void){
_start:
{
lean_object* v___x_374_; lean_object* v___x_375_; lean_object* v___x_376_; 
v___x_374_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__19, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__19_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__19);
v___x_375_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6);
v___x_376_ = lean_string_append(v___x_375_, v___x_374_);
return v___x_376_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__21(void){
_start:
{
lean_object* v___x_377_; lean_object* v___x_378_; lean_object* v___x_379_; 
v___x_377_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_378_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__20, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__20_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__20);
v___x_379_ = lean_string_append(v___x_378_, v___x_377_);
return v___x_379_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__24(void){
_start:
{
uint8_t v___x_383_; lean_object* v___x_384_; lean_object* v___x_385_; 
v___x_383_ = 1;
v___x_384_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__23));
v___x_385_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_384_, v___x_383_);
return v___x_385_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__25(void){
_start:
{
lean_object* v___x_386_; lean_object* v___x_387_; lean_object* v___x_388_; 
v___x_386_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__24, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__24_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__24);
v___x_387_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6);
v___x_388_ = lean_string_append(v___x_387_, v___x_386_);
return v___x_388_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__26(void){
_start:
{
lean_object* v___x_389_; lean_object* v___x_390_; lean_object* v___x_391_; 
v___x_389_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_390_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__25, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__25_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__25);
v___x_391_ = lean_string_append(v___x_390_, v___x_389_);
return v___x_391_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__29(void){
_start:
{
uint8_t v___x_395_; lean_object* v___x_396_; lean_object* v___x_397_; 
v___x_395_ = 1;
v___x_396_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__28));
v___x_397_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_396_, v___x_395_);
return v___x_397_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__30(void){
_start:
{
lean_object* v___x_398_; lean_object* v___x_399_; lean_object* v___x_400_; 
v___x_398_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__29, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__29_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__29);
v___x_399_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6);
v___x_400_ = lean_string_append(v___x_399_, v___x_398_);
return v___x_400_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__31(void){
_start:
{
lean_object* v___x_401_; lean_object* v___x_402_; lean_object* v___x_403_; 
v___x_401_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_402_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__30, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__30_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__30);
v___x_403_ = lean_string_append(v___x_402_, v___x_401_);
return v___x_403_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__34(void){
_start:
{
uint8_t v___x_407_; lean_object* v___x_408_; lean_object* v___x_409_; 
v___x_407_ = 1;
v___x_408_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__33));
v___x_409_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_408_, v___x_407_);
return v___x_409_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__35(void){
_start:
{
lean_object* v___x_410_; lean_object* v___x_411_; lean_object* v___x_412_; 
v___x_410_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__34, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__34_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__34);
v___x_411_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6);
v___x_412_ = lean_string_append(v___x_411_, v___x_410_);
return v___x_412_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__36(void){
_start:
{
lean_object* v___x_413_; lean_object* v___x_414_; lean_object* v___x_415_; 
v___x_413_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_414_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__35, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__35_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__35);
v___x_415_ = lean_string_append(v___x_414_, v___x_413_);
return v___x_415_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__39(void){
_start:
{
uint8_t v___x_419_; lean_object* v___x_420_; lean_object* v___x_421_; 
v___x_419_ = 1;
v___x_420_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__38));
v___x_421_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_420_, v___x_419_);
return v___x_421_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__40(void){
_start:
{
lean_object* v___x_422_; lean_object* v___x_423_; lean_object* v___x_424_; 
v___x_422_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__39, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__39_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__39);
v___x_423_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6);
v___x_424_ = lean_string_append(v___x_423_, v___x_422_);
return v___x_424_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__41(void){
_start:
{
lean_object* v___x_425_; lean_object* v___x_426_; lean_object* v___x_427_; 
v___x_425_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_426_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__40, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__40_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__40);
v___x_427_ = lean_string_append(v___x_426_, v___x_425_);
return v___x_427_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__44(void){
_start:
{
uint8_t v___x_431_; lean_object* v___x_432_; lean_object* v___x_433_; 
v___x_431_ = 1;
v___x_432_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__43));
v___x_433_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_432_, v___x_431_);
return v___x_433_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__45(void){
_start:
{
lean_object* v___x_434_; lean_object* v___x_435_; lean_object* v___x_436_; 
v___x_434_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__44, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__44_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__44);
v___x_435_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6);
v___x_436_ = lean_string_append(v___x_435_, v___x_434_);
return v___x_436_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__46(void){
_start:
{
lean_object* v___x_437_; lean_object* v___x_438_; lean_object* v___x_439_; 
v___x_437_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_438_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__45, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__45_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__45);
v___x_439_ = lean_string_append(v___x_438_, v___x_437_);
return v___x_439_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__49(void){
_start:
{
uint8_t v___x_443_; lean_object* v___x_444_; lean_object* v___x_445_; 
v___x_443_ = 1;
v___x_444_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__48));
v___x_445_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_444_, v___x_443_);
return v___x_445_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__50(void){
_start:
{
lean_object* v___x_446_; lean_object* v___x_447_; lean_object* v___x_448_; 
v___x_446_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__49, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__49_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__49);
v___x_447_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6);
v___x_448_ = lean_string_append(v___x_447_, v___x_446_);
return v___x_448_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__51(void){
_start:
{
lean_object* v___x_449_; lean_object* v___x_450_; lean_object* v___x_451_; 
v___x_449_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_450_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__50, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__50_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__50);
v___x_451_ = lean_string_append(v___x_450_, v___x_449_);
return v___x_451_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__54(void){
_start:
{
uint8_t v___x_455_; lean_object* v___x_456_; lean_object* v___x_457_; 
v___x_455_ = 1;
v___x_456_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__53));
v___x_457_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_456_, v___x_455_);
return v___x_457_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__55(void){
_start:
{
lean_object* v___x_458_; lean_object* v___x_459_; lean_object* v___x_460_; 
v___x_458_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__54, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__54_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__54);
v___x_459_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__6);
v___x_460_ = lean_string_append(v___x_459_, v___x_458_);
return v___x_460_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__56(void){
_start:
{
lean_object* v___x_461_; lean_object* v___x_462_; lean_object* v___x_463_; 
v___x_461_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_462_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__55, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__55_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__55);
v___x_463_ = lean_string_append(v___x_462_, v___x_461_);
return v___x_463_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson(lean_object* v_json_465_){
_start:
{
lean_object* v___x_466_; lean_object* v___x_467_; 
v___x_466_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__0));
lean_inc(v_json_465_);
v___x_467_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0(v_json_465_, v___x_466_);
if (lean_obj_tag(v___x_467_) == 0)
{
lean_object* v_a_468_; lean_object* v___x_470_; uint8_t v_isShared_471_; uint8_t v_isSharedCheck_477_; 
lean_dec(v_json_465_);
v_a_468_ = lean_ctor_get(v___x_467_, 0);
v_isSharedCheck_477_ = !lean_is_exclusive(v___x_467_);
if (v_isSharedCheck_477_ == 0)
{
v___x_470_ = v___x_467_;
v_isShared_471_ = v_isSharedCheck_477_;
goto v_resetjp_469_;
}
else
{
lean_inc(v_a_468_);
lean_dec(v___x_467_);
v___x_470_ = lean_box(0);
v_isShared_471_ = v_isSharedCheck_477_;
goto v_resetjp_469_;
}
v_resetjp_469_:
{
lean_object* v___x_472_; lean_object* v___x_473_; lean_object* v___x_475_; 
v___x_472_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__11, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__11_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__11);
v___x_473_ = lean_string_append(v___x_472_, v_a_468_);
lean_dec(v_a_468_);
if (v_isShared_471_ == 0)
{
lean_ctor_set(v___x_470_, 0, v___x_473_);
v___x_475_ = v___x_470_;
goto v_reusejp_474_;
}
else
{
lean_object* v_reuseFailAlloc_476_; 
v_reuseFailAlloc_476_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_476_, 0, v___x_473_);
v___x_475_ = v_reuseFailAlloc_476_;
goto v_reusejp_474_;
}
v_reusejp_474_:
{
return v___x_475_;
}
}
}
else
{
if (lean_obj_tag(v___x_467_) == 0)
{
lean_object* v_a_478_; lean_object* v___x_480_; uint8_t v_isShared_481_; uint8_t v_isSharedCheck_485_; 
lean_dec(v_json_465_);
v_a_478_ = lean_ctor_get(v___x_467_, 0);
v_isSharedCheck_485_ = !lean_is_exclusive(v___x_467_);
if (v_isSharedCheck_485_ == 0)
{
v___x_480_ = v___x_467_;
v_isShared_481_ = v_isSharedCheck_485_;
goto v_resetjp_479_;
}
else
{
lean_inc(v_a_478_);
lean_dec(v___x_467_);
v___x_480_ = lean_box(0);
v_isShared_481_ = v_isSharedCheck_485_;
goto v_resetjp_479_;
}
v_resetjp_479_:
{
lean_object* v___x_483_; 
if (v_isShared_481_ == 0)
{
lean_ctor_set_tag(v___x_480_, 0);
v___x_483_ = v___x_480_;
goto v_reusejp_482_;
}
else
{
lean_object* v_reuseFailAlloc_484_; 
v_reuseFailAlloc_484_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_484_, 0, v_a_478_);
v___x_483_ = v_reuseFailAlloc_484_;
goto v_reusejp_482_;
}
v_reusejp_482_:
{
return v___x_483_;
}
}
}
else
{
lean_object* v_a_486_; lean_object* v___x_487_; lean_object* v___x_488_; 
v_a_486_ = lean_ctor_get(v___x_467_, 0);
lean_inc(v_a_486_);
lean_dec_ref_known(v___x_467_, 1);
v___x_487_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__12));
lean_inc(v_json_465_);
v___x_488_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0(v_json_465_, v___x_487_);
if (lean_obj_tag(v___x_488_) == 0)
{
lean_object* v_a_489_; lean_object* v___x_491_; uint8_t v_isShared_492_; uint8_t v_isSharedCheck_498_; 
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_489_ = lean_ctor_get(v___x_488_, 0);
v_isSharedCheck_498_ = !lean_is_exclusive(v___x_488_);
if (v_isSharedCheck_498_ == 0)
{
v___x_491_ = v___x_488_;
v_isShared_492_ = v_isSharedCheck_498_;
goto v_resetjp_490_;
}
else
{
lean_inc(v_a_489_);
lean_dec(v___x_488_);
v___x_491_ = lean_box(0);
v_isShared_492_ = v_isSharedCheck_498_;
goto v_resetjp_490_;
}
v_resetjp_490_:
{
lean_object* v___x_493_; lean_object* v___x_494_; lean_object* v___x_496_; 
v___x_493_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__16, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__16_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__16);
v___x_494_ = lean_string_append(v___x_493_, v_a_489_);
lean_dec(v_a_489_);
if (v_isShared_492_ == 0)
{
lean_ctor_set(v___x_491_, 0, v___x_494_);
v___x_496_ = v___x_491_;
goto v_reusejp_495_;
}
else
{
lean_object* v_reuseFailAlloc_497_; 
v_reuseFailAlloc_497_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_497_, 0, v___x_494_);
v___x_496_ = v_reuseFailAlloc_497_;
goto v_reusejp_495_;
}
v_reusejp_495_:
{
return v___x_496_;
}
}
}
else
{
if (lean_obj_tag(v___x_488_) == 0)
{
lean_object* v_a_499_; lean_object* v___x_501_; uint8_t v_isShared_502_; uint8_t v_isSharedCheck_506_; 
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_499_ = lean_ctor_get(v___x_488_, 0);
v_isSharedCheck_506_ = !lean_is_exclusive(v___x_488_);
if (v_isSharedCheck_506_ == 0)
{
v___x_501_ = v___x_488_;
v_isShared_502_ = v_isSharedCheck_506_;
goto v_resetjp_500_;
}
else
{
lean_inc(v_a_499_);
lean_dec(v___x_488_);
v___x_501_ = lean_box(0);
v_isShared_502_ = v_isSharedCheck_506_;
goto v_resetjp_500_;
}
v_resetjp_500_:
{
lean_object* v___x_504_; 
if (v_isShared_502_ == 0)
{
lean_ctor_set_tag(v___x_501_, 0);
v___x_504_ = v___x_501_;
goto v_reusejp_503_;
}
else
{
lean_object* v_reuseFailAlloc_505_; 
v_reuseFailAlloc_505_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_505_, 0, v_a_499_);
v___x_504_ = v_reuseFailAlloc_505_;
goto v_reusejp_503_;
}
v_reusejp_503_:
{
return v___x_504_;
}
}
}
else
{
lean_object* v_a_507_; lean_object* v___x_508_; lean_object* v___x_509_; 
v_a_507_ = lean_ctor_get(v___x_488_, 0);
lean_inc(v_a_507_);
lean_dec_ref_known(v___x_488_, 1);
v___x_508_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__17));
lean_inc(v_json_465_);
v___x_509_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__0(v_json_465_, v___x_508_);
if (lean_obj_tag(v___x_509_) == 0)
{
lean_object* v_a_510_; lean_object* v___x_512_; uint8_t v_isShared_513_; uint8_t v_isSharedCheck_519_; 
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_510_ = lean_ctor_get(v___x_509_, 0);
v_isSharedCheck_519_ = !lean_is_exclusive(v___x_509_);
if (v_isSharedCheck_519_ == 0)
{
v___x_512_ = v___x_509_;
v_isShared_513_ = v_isSharedCheck_519_;
goto v_resetjp_511_;
}
else
{
lean_inc(v_a_510_);
lean_dec(v___x_509_);
v___x_512_ = lean_box(0);
v_isShared_513_ = v_isSharedCheck_519_;
goto v_resetjp_511_;
}
v_resetjp_511_:
{
lean_object* v___x_514_; lean_object* v___x_515_; lean_object* v___x_517_; 
v___x_514_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__21, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__21_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__21);
v___x_515_ = lean_string_append(v___x_514_, v_a_510_);
lean_dec(v_a_510_);
if (v_isShared_513_ == 0)
{
lean_ctor_set(v___x_512_, 0, v___x_515_);
v___x_517_ = v___x_512_;
goto v_reusejp_516_;
}
else
{
lean_object* v_reuseFailAlloc_518_; 
v_reuseFailAlloc_518_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_518_, 0, v___x_515_);
v___x_517_ = v_reuseFailAlloc_518_;
goto v_reusejp_516_;
}
v_reusejp_516_:
{
return v___x_517_;
}
}
}
else
{
if (lean_obj_tag(v___x_509_) == 0)
{
lean_object* v_a_520_; lean_object* v___x_522_; uint8_t v_isShared_523_; uint8_t v_isSharedCheck_527_; 
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_520_ = lean_ctor_get(v___x_509_, 0);
v_isSharedCheck_527_ = !lean_is_exclusive(v___x_509_);
if (v_isSharedCheck_527_ == 0)
{
v___x_522_ = v___x_509_;
v_isShared_523_ = v_isSharedCheck_527_;
goto v_resetjp_521_;
}
else
{
lean_inc(v_a_520_);
lean_dec(v___x_509_);
v___x_522_ = lean_box(0);
v_isShared_523_ = v_isSharedCheck_527_;
goto v_resetjp_521_;
}
v_resetjp_521_:
{
lean_object* v___x_525_; 
if (v_isShared_523_ == 0)
{
lean_ctor_set_tag(v___x_522_, 0);
v___x_525_ = v___x_522_;
goto v_reusejp_524_;
}
else
{
lean_object* v_reuseFailAlloc_526_; 
v_reuseFailAlloc_526_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_526_, 0, v_a_520_);
v___x_525_ = v_reuseFailAlloc_526_;
goto v_reusejp_524_;
}
v_reusejp_524_:
{
return v___x_525_;
}
}
}
else
{
lean_object* v_a_528_; lean_object* v___x_529_; lean_object* v___x_530_; 
v_a_528_ = lean_ctor_get(v___x_509_, 0);
lean_inc(v_a_528_);
lean_dec_ref_known(v___x_509_, 1);
v___x_529_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__22));
lean_inc(v_json_465_);
v___x_530_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1(v_json_465_, v___x_529_);
if (lean_obj_tag(v___x_530_) == 0)
{
lean_object* v_a_531_; lean_object* v___x_533_; uint8_t v_isShared_534_; uint8_t v_isSharedCheck_540_; 
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_531_ = lean_ctor_get(v___x_530_, 0);
v_isSharedCheck_540_ = !lean_is_exclusive(v___x_530_);
if (v_isSharedCheck_540_ == 0)
{
v___x_533_ = v___x_530_;
v_isShared_534_ = v_isSharedCheck_540_;
goto v_resetjp_532_;
}
else
{
lean_inc(v_a_531_);
lean_dec(v___x_530_);
v___x_533_ = lean_box(0);
v_isShared_534_ = v_isSharedCheck_540_;
goto v_resetjp_532_;
}
v_resetjp_532_:
{
lean_object* v___x_535_; lean_object* v___x_536_; lean_object* v___x_538_; 
v___x_535_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__26, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__26_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__26);
v___x_536_ = lean_string_append(v___x_535_, v_a_531_);
lean_dec(v_a_531_);
if (v_isShared_534_ == 0)
{
lean_ctor_set(v___x_533_, 0, v___x_536_);
v___x_538_ = v___x_533_;
goto v_reusejp_537_;
}
else
{
lean_object* v_reuseFailAlloc_539_; 
v_reuseFailAlloc_539_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_539_, 0, v___x_536_);
v___x_538_ = v_reuseFailAlloc_539_;
goto v_reusejp_537_;
}
v_reusejp_537_:
{
return v___x_538_;
}
}
}
else
{
if (lean_obj_tag(v___x_530_) == 0)
{
lean_object* v_a_541_; lean_object* v___x_543_; uint8_t v_isShared_544_; uint8_t v_isSharedCheck_548_; 
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_541_ = lean_ctor_get(v___x_530_, 0);
v_isSharedCheck_548_ = !lean_is_exclusive(v___x_530_);
if (v_isSharedCheck_548_ == 0)
{
v___x_543_ = v___x_530_;
v_isShared_544_ = v_isSharedCheck_548_;
goto v_resetjp_542_;
}
else
{
lean_inc(v_a_541_);
lean_dec(v___x_530_);
v___x_543_ = lean_box(0);
v_isShared_544_ = v_isSharedCheck_548_;
goto v_resetjp_542_;
}
v_resetjp_542_:
{
lean_object* v___x_546_; 
if (v_isShared_544_ == 0)
{
lean_ctor_set_tag(v___x_543_, 0);
v___x_546_ = v___x_543_;
goto v_reusejp_545_;
}
else
{
lean_object* v_reuseFailAlloc_547_; 
v_reuseFailAlloc_547_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_547_, 0, v_a_541_);
v___x_546_ = v_reuseFailAlloc_547_;
goto v_reusejp_545_;
}
v_reusejp_545_:
{
return v___x_546_;
}
}
}
else
{
lean_object* v_a_549_; lean_object* v___x_550_; lean_object* v___x_551_; 
v_a_549_ = lean_ctor_get(v___x_530_, 0);
lean_inc(v_a_549_);
lean_dec_ref_known(v___x_530_, 1);
v___x_550_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__27));
lean_inc(v_json_465_);
v___x_551_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__2(v_json_465_, v___x_550_);
if (lean_obj_tag(v___x_551_) == 0)
{
lean_object* v_a_552_; lean_object* v___x_554_; uint8_t v_isShared_555_; uint8_t v_isSharedCheck_561_; 
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_552_ = lean_ctor_get(v___x_551_, 0);
v_isSharedCheck_561_ = !lean_is_exclusive(v___x_551_);
if (v_isSharedCheck_561_ == 0)
{
v___x_554_ = v___x_551_;
v_isShared_555_ = v_isSharedCheck_561_;
goto v_resetjp_553_;
}
else
{
lean_inc(v_a_552_);
lean_dec(v___x_551_);
v___x_554_ = lean_box(0);
v_isShared_555_ = v_isSharedCheck_561_;
goto v_resetjp_553_;
}
v_resetjp_553_:
{
lean_object* v___x_556_; lean_object* v___x_557_; lean_object* v___x_559_; 
v___x_556_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__31, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__31_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__31);
v___x_557_ = lean_string_append(v___x_556_, v_a_552_);
lean_dec(v_a_552_);
if (v_isShared_555_ == 0)
{
lean_ctor_set(v___x_554_, 0, v___x_557_);
v___x_559_ = v___x_554_;
goto v_reusejp_558_;
}
else
{
lean_object* v_reuseFailAlloc_560_; 
v_reuseFailAlloc_560_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_560_, 0, v___x_557_);
v___x_559_ = v_reuseFailAlloc_560_;
goto v_reusejp_558_;
}
v_reusejp_558_:
{
return v___x_559_;
}
}
}
else
{
if (lean_obj_tag(v___x_551_) == 0)
{
lean_object* v_a_562_; lean_object* v___x_564_; uint8_t v_isShared_565_; uint8_t v_isSharedCheck_569_; 
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_562_ = lean_ctor_get(v___x_551_, 0);
v_isSharedCheck_569_ = !lean_is_exclusive(v___x_551_);
if (v_isSharedCheck_569_ == 0)
{
v___x_564_ = v___x_551_;
v_isShared_565_ = v_isSharedCheck_569_;
goto v_resetjp_563_;
}
else
{
lean_inc(v_a_562_);
lean_dec(v___x_551_);
v___x_564_ = lean_box(0);
v_isShared_565_ = v_isSharedCheck_569_;
goto v_resetjp_563_;
}
v_resetjp_563_:
{
lean_object* v___x_567_; 
if (v_isShared_565_ == 0)
{
lean_ctor_set_tag(v___x_564_, 0);
v___x_567_ = v___x_564_;
goto v_reusejp_566_;
}
else
{
lean_object* v_reuseFailAlloc_568_; 
v_reuseFailAlloc_568_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_568_, 0, v_a_562_);
v___x_567_ = v_reuseFailAlloc_568_;
goto v_reusejp_566_;
}
v_reusejp_566_:
{
return v___x_567_;
}
}
}
else
{
lean_object* v_a_570_; lean_object* v___x_571_; lean_object* v___x_572_; 
v_a_570_ = lean_ctor_get(v___x_551_, 0);
lean_inc(v_a_570_);
lean_dec_ref_known(v___x_551_, 1);
v___x_571_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__32));
lean_inc(v_json_465_);
v___x_572_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__3(v_json_465_, v___x_571_);
if (lean_obj_tag(v___x_572_) == 0)
{
lean_object* v_a_573_; lean_object* v___x_575_; uint8_t v_isShared_576_; uint8_t v_isSharedCheck_582_; 
lean_dec(v_a_570_);
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_573_ = lean_ctor_get(v___x_572_, 0);
v_isSharedCheck_582_ = !lean_is_exclusive(v___x_572_);
if (v_isSharedCheck_582_ == 0)
{
v___x_575_ = v___x_572_;
v_isShared_576_ = v_isSharedCheck_582_;
goto v_resetjp_574_;
}
else
{
lean_inc(v_a_573_);
lean_dec(v___x_572_);
v___x_575_ = lean_box(0);
v_isShared_576_ = v_isSharedCheck_582_;
goto v_resetjp_574_;
}
v_resetjp_574_:
{
lean_object* v___x_577_; lean_object* v___x_578_; lean_object* v___x_580_; 
v___x_577_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__36, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__36_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__36);
v___x_578_ = lean_string_append(v___x_577_, v_a_573_);
lean_dec(v_a_573_);
if (v_isShared_576_ == 0)
{
lean_ctor_set(v___x_575_, 0, v___x_578_);
v___x_580_ = v___x_575_;
goto v_reusejp_579_;
}
else
{
lean_object* v_reuseFailAlloc_581_; 
v_reuseFailAlloc_581_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_581_, 0, v___x_578_);
v___x_580_ = v_reuseFailAlloc_581_;
goto v_reusejp_579_;
}
v_reusejp_579_:
{
return v___x_580_;
}
}
}
else
{
if (lean_obj_tag(v___x_572_) == 0)
{
lean_object* v_a_583_; lean_object* v___x_585_; uint8_t v_isShared_586_; uint8_t v_isSharedCheck_590_; 
lean_dec(v_a_570_);
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_583_ = lean_ctor_get(v___x_572_, 0);
v_isSharedCheck_590_ = !lean_is_exclusive(v___x_572_);
if (v_isSharedCheck_590_ == 0)
{
v___x_585_ = v___x_572_;
v_isShared_586_ = v_isSharedCheck_590_;
goto v_resetjp_584_;
}
else
{
lean_inc(v_a_583_);
lean_dec(v___x_572_);
v___x_585_ = lean_box(0);
v_isShared_586_ = v_isSharedCheck_590_;
goto v_resetjp_584_;
}
v_resetjp_584_:
{
lean_object* v___x_588_; 
if (v_isShared_586_ == 0)
{
lean_ctor_set_tag(v___x_585_, 0);
v___x_588_ = v___x_585_;
goto v_reusejp_587_;
}
else
{
lean_object* v_reuseFailAlloc_589_; 
v_reuseFailAlloc_589_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_589_, 0, v_a_583_);
v___x_588_ = v_reuseFailAlloc_589_;
goto v_reusejp_587_;
}
v_reusejp_587_:
{
return v___x_588_;
}
}
}
else
{
lean_object* v_a_591_; lean_object* v___x_592_; lean_object* v___x_593_; 
v_a_591_ = lean_ctor_get(v___x_572_, 0);
lean_inc(v_a_591_);
lean_dec_ref_known(v___x_572_, 1);
v___x_592_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__37));
lean_inc(v_json_465_);
v___x_593_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4(v_json_465_, v___x_592_);
if (lean_obj_tag(v___x_593_) == 0)
{
lean_object* v_a_594_; lean_object* v___x_596_; uint8_t v_isShared_597_; uint8_t v_isSharedCheck_603_; 
lean_dec(v_a_591_);
lean_dec(v_a_570_);
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_594_ = lean_ctor_get(v___x_593_, 0);
v_isSharedCheck_603_ = !lean_is_exclusive(v___x_593_);
if (v_isSharedCheck_603_ == 0)
{
v___x_596_ = v___x_593_;
v_isShared_597_ = v_isSharedCheck_603_;
goto v_resetjp_595_;
}
else
{
lean_inc(v_a_594_);
lean_dec(v___x_593_);
v___x_596_ = lean_box(0);
v_isShared_597_ = v_isSharedCheck_603_;
goto v_resetjp_595_;
}
v_resetjp_595_:
{
lean_object* v___x_598_; lean_object* v___x_599_; lean_object* v___x_601_; 
v___x_598_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__41, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__41_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__41);
v___x_599_ = lean_string_append(v___x_598_, v_a_594_);
lean_dec(v_a_594_);
if (v_isShared_597_ == 0)
{
lean_ctor_set(v___x_596_, 0, v___x_599_);
v___x_601_ = v___x_596_;
goto v_reusejp_600_;
}
else
{
lean_object* v_reuseFailAlloc_602_; 
v_reuseFailAlloc_602_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_602_, 0, v___x_599_);
v___x_601_ = v_reuseFailAlloc_602_;
goto v_reusejp_600_;
}
v_reusejp_600_:
{
return v___x_601_;
}
}
}
else
{
if (lean_obj_tag(v___x_593_) == 0)
{
lean_object* v_a_604_; lean_object* v___x_606_; uint8_t v_isShared_607_; uint8_t v_isSharedCheck_611_; 
lean_dec(v_a_591_);
lean_dec(v_a_570_);
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_604_ = lean_ctor_get(v___x_593_, 0);
v_isSharedCheck_611_ = !lean_is_exclusive(v___x_593_);
if (v_isSharedCheck_611_ == 0)
{
v___x_606_ = v___x_593_;
v_isShared_607_ = v_isSharedCheck_611_;
goto v_resetjp_605_;
}
else
{
lean_inc(v_a_604_);
lean_dec(v___x_593_);
v___x_606_ = lean_box(0);
v_isShared_607_ = v_isSharedCheck_611_;
goto v_resetjp_605_;
}
v_resetjp_605_:
{
lean_object* v___x_609_; 
if (v_isShared_607_ == 0)
{
lean_ctor_set_tag(v___x_606_, 0);
v___x_609_ = v___x_606_;
goto v_reusejp_608_;
}
else
{
lean_object* v_reuseFailAlloc_610_; 
v_reuseFailAlloc_610_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_610_, 0, v_a_604_);
v___x_609_ = v_reuseFailAlloc_610_;
goto v_reusejp_608_;
}
v_reusejp_608_:
{
return v___x_609_;
}
}
}
else
{
lean_object* v_a_612_; lean_object* v___x_613_; lean_object* v___x_614_; 
v_a_612_ = lean_ctor_get(v___x_593_, 0);
lean_inc(v_a_612_);
lean_dec_ref_known(v___x_593_, 1);
v___x_613_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__42));
lean_inc(v_json_465_);
v___x_614_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4(v_json_465_, v___x_613_);
if (lean_obj_tag(v___x_614_) == 0)
{
lean_object* v_a_615_; lean_object* v___x_617_; uint8_t v_isShared_618_; uint8_t v_isSharedCheck_624_; 
lean_dec(v_a_612_);
lean_dec(v_a_591_);
lean_dec(v_a_570_);
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_615_ = lean_ctor_get(v___x_614_, 0);
v_isSharedCheck_624_ = !lean_is_exclusive(v___x_614_);
if (v_isSharedCheck_624_ == 0)
{
v___x_617_ = v___x_614_;
v_isShared_618_ = v_isSharedCheck_624_;
goto v_resetjp_616_;
}
else
{
lean_inc(v_a_615_);
lean_dec(v___x_614_);
v___x_617_ = lean_box(0);
v_isShared_618_ = v_isSharedCheck_624_;
goto v_resetjp_616_;
}
v_resetjp_616_:
{
lean_object* v___x_619_; lean_object* v___x_620_; lean_object* v___x_622_; 
v___x_619_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__46, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__46_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__46);
v___x_620_ = lean_string_append(v___x_619_, v_a_615_);
lean_dec(v_a_615_);
if (v_isShared_618_ == 0)
{
lean_ctor_set(v___x_617_, 0, v___x_620_);
v___x_622_ = v___x_617_;
goto v_reusejp_621_;
}
else
{
lean_object* v_reuseFailAlloc_623_; 
v_reuseFailAlloc_623_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_623_, 0, v___x_620_);
v___x_622_ = v_reuseFailAlloc_623_;
goto v_reusejp_621_;
}
v_reusejp_621_:
{
return v___x_622_;
}
}
}
else
{
if (lean_obj_tag(v___x_614_) == 0)
{
lean_object* v_a_625_; lean_object* v___x_627_; uint8_t v_isShared_628_; uint8_t v_isSharedCheck_632_; 
lean_dec(v_a_612_);
lean_dec(v_a_591_);
lean_dec(v_a_570_);
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_625_ = lean_ctor_get(v___x_614_, 0);
v_isSharedCheck_632_ = !lean_is_exclusive(v___x_614_);
if (v_isSharedCheck_632_ == 0)
{
v___x_627_ = v___x_614_;
v_isShared_628_ = v_isSharedCheck_632_;
goto v_resetjp_626_;
}
else
{
lean_inc(v_a_625_);
lean_dec(v___x_614_);
v___x_627_ = lean_box(0);
v_isShared_628_ = v_isSharedCheck_632_;
goto v_resetjp_626_;
}
v_resetjp_626_:
{
lean_object* v___x_630_; 
if (v_isShared_628_ == 0)
{
lean_ctor_set_tag(v___x_627_, 0);
v___x_630_ = v___x_627_;
goto v_reusejp_629_;
}
else
{
lean_object* v_reuseFailAlloc_631_; 
v_reuseFailAlloc_631_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_631_, 0, v_a_625_);
v___x_630_ = v_reuseFailAlloc_631_;
goto v_reusejp_629_;
}
v_reusejp_629_:
{
return v___x_630_;
}
}
}
else
{
lean_object* v_a_633_; lean_object* v___x_634_; lean_object* v___x_635_; 
v_a_633_ = lean_ctor_get(v___x_614_, 0);
lean_inc(v_a_633_);
lean_dec_ref_known(v___x_614_, 1);
v___x_634_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__47));
lean_inc(v_json_465_);
v___x_635_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4(v_json_465_, v___x_634_);
if (lean_obj_tag(v___x_635_) == 0)
{
lean_object* v_a_636_; lean_object* v___x_638_; uint8_t v_isShared_639_; uint8_t v_isSharedCheck_645_; 
lean_dec(v_a_633_);
lean_dec(v_a_612_);
lean_dec(v_a_591_);
lean_dec(v_a_570_);
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_636_ = lean_ctor_get(v___x_635_, 0);
v_isSharedCheck_645_ = !lean_is_exclusive(v___x_635_);
if (v_isSharedCheck_645_ == 0)
{
v___x_638_ = v___x_635_;
v_isShared_639_ = v_isSharedCheck_645_;
goto v_resetjp_637_;
}
else
{
lean_inc(v_a_636_);
lean_dec(v___x_635_);
v___x_638_ = lean_box(0);
v_isShared_639_ = v_isSharedCheck_645_;
goto v_resetjp_637_;
}
v_resetjp_637_:
{
lean_object* v___x_640_; lean_object* v___x_641_; lean_object* v___x_643_; 
v___x_640_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__51, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__51_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__51);
v___x_641_ = lean_string_append(v___x_640_, v_a_636_);
lean_dec(v_a_636_);
if (v_isShared_639_ == 0)
{
lean_ctor_set(v___x_638_, 0, v___x_641_);
v___x_643_ = v___x_638_;
goto v_reusejp_642_;
}
else
{
lean_object* v_reuseFailAlloc_644_; 
v_reuseFailAlloc_644_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_644_, 0, v___x_641_);
v___x_643_ = v_reuseFailAlloc_644_;
goto v_reusejp_642_;
}
v_reusejp_642_:
{
return v___x_643_;
}
}
}
else
{
if (lean_obj_tag(v___x_635_) == 0)
{
lean_object* v_a_646_; lean_object* v___x_648_; uint8_t v_isShared_649_; uint8_t v_isSharedCheck_653_; 
lean_dec(v_a_633_);
lean_dec(v_a_612_);
lean_dec(v_a_591_);
lean_dec(v_a_570_);
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_646_ = lean_ctor_get(v___x_635_, 0);
v_isSharedCheck_653_ = !lean_is_exclusive(v___x_635_);
if (v_isSharedCheck_653_ == 0)
{
v___x_648_ = v___x_635_;
v_isShared_649_ = v_isSharedCheck_653_;
goto v_resetjp_647_;
}
else
{
lean_inc(v_a_646_);
lean_dec(v___x_635_);
v___x_648_ = lean_box(0);
v_isShared_649_ = v_isSharedCheck_653_;
goto v_resetjp_647_;
}
v_resetjp_647_:
{
lean_object* v___x_651_; 
if (v_isShared_649_ == 0)
{
lean_ctor_set_tag(v___x_648_, 0);
v___x_651_ = v___x_648_;
goto v_reusejp_650_;
}
else
{
lean_object* v_reuseFailAlloc_652_; 
v_reuseFailAlloc_652_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_652_, 0, v_a_646_);
v___x_651_ = v_reuseFailAlloc_652_;
goto v_reusejp_650_;
}
v_reusejp_650_:
{
return v___x_651_;
}
}
}
else
{
lean_object* v_a_654_; lean_object* v___x_655_; lean_object* v___x_656_; 
v_a_654_ = lean_ctor_get(v___x_635_, 0);
lean_inc(v_a_654_);
lean_dec_ref_known(v___x_635_, 1);
v___x_655_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__52));
lean_inc(v_json_465_);
v___x_656_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4(v_json_465_, v___x_655_);
if (lean_obj_tag(v___x_656_) == 0)
{
lean_object* v_a_657_; lean_object* v___x_659_; uint8_t v_isShared_660_; uint8_t v_isSharedCheck_666_; 
lean_dec(v_a_654_);
lean_dec(v_a_633_);
lean_dec(v_a_612_);
lean_dec(v_a_591_);
lean_dec(v_a_570_);
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_657_ = lean_ctor_get(v___x_656_, 0);
v_isSharedCheck_666_ = !lean_is_exclusive(v___x_656_);
if (v_isSharedCheck_666_ == 0)
{
v___x_659_ = v___x_656_;
v_isShared_660_ = v_isSharedCheck_666_;
goto v_resetjp_658_;
}
else
{
lean_inc(v_a_657_);
lean_dec(v___x_656_);
v___x_659_ = lean_box(0);
v_isShared_660_ = v_isSharedCheck_666_;
goto v_resetjp_658_;
}
v_resetjp_658_:
{
lean_object* v___x_661_; lean_object* v___x_662_; lean_object* v___x_664_; 
v___x_661_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__56, &lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__56_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__56);
v___x_662_ = lean_string_append(v___x_661_, v_a_657_);
lean_dec(v_a_657_);
if (v_isShared_660_ == 0)
{
lean_ctor_set(v___x_659_, 0, v___x_662_);
v___x_664_ = v___x_659_;
goto v_reusejp_663_;
}
else
{
lean_object* v_reuseFailAlloc_665_; 
v_reuseFailAlloc_665_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_665_, 0, v___x_662_);
v___x_664_ = v_reuseFailAlloc_665_;
goto v_reusejp_663_;
}
v_reusejp_663_:
{
return v___x_664_;
}
}
}
else
{
if (lean_obj_tag(v___x_656_) == 0)
{
lean_object* v_a_667_; lean_object* v___x_669_; uint8_t v_isShared_670_; uint8_t v_isSharedCheck_674_; 
lean_dec(v_a_654_);
lean_dec(v_a_633_);
lean_dec(v_a_612_);
lean_dec(v_a_591_);
lean_dec(v_a_570_);
lean_dec(v_a_549_);
lean_dec(v_a_528_);
lean_dec(v_a_507_);
lean_dec(v_a_486_);
lean_dec(v_json_465_);
v_a_667_ = lean_ctor_get(v___x_656_, 0);
v_isSharedCheck_674_ = !lean_is_exclusive(v___x_656_);
if (v_isSharedCheck_674_ == 0)
{
v___x_669_ = v___x_656_;
v_isShared_670_ = v_isSharedCheck_674_;
goto v_resetjp_668_;
}
else
{
lean_inc(v_a_667_);
lean_dec(v___x_656_);
v___x_669_ = lean_box(0);
v_isShared_670_ = v_isSharedCheck_674_;
goto v_resetjp_668_;
}
v_resetjp_668_:
{
lean_object* v___x_672_; 
if (v_isShared_670_ == 0)
{
lean_ctor_set_tag(v___x_669_, 0);
v___x_672_ = v___x_669_;
goto v_reusejp_671_;
}
else
{
lean_object* v_reuseFailAlloc_673_; 
v_reuseFailAlloc_673_ = lean_alloc_ctor(0, 1, 0);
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
else
{
lean_object* v_a_675_; lean_object* v___x_676_; lean_object* v___x_677_; lean_object* v_a_678_; lean_object* v___x_680_; uint8_t v_isShared_681_; uint8_t v_isSharedCheck_686_; 
v_a_675_ = lean_ctor_get(v___x_656_, 0);
lean_inc(v_a_675_);
lean_dec_ref_known(v___x_656_, 1);
v___x_676_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__57));
v___x_677_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__5(v_json_465_, v___x_676_);
v_a_678_ = lean_ctor_get(v___x_677_, 0);
v_isSharedCheck_686_ = !lean_is_exclusive(v___x_677_);
if (v_isSharedCheck_686_ == 0)
{
v___x_680_ = v___x_677_;
v_isShared_681_ = v_isSharedCheck_686_;
goto v_resetjp_679_;
}
else
{
lean_inc(v_a_678_);
lean_dec(v___x_677_);
v___x_680_ = lean_box(0);
v_isShared_681_ = v_isSharedCheck_686_;
goto v_resetjp_679_;
}
v_resetjp_679_:
{
lean_object* v___x_682_; lean_object* v___x_684_; 
v___x_682_ = lean_alloc_ctor(0, 11, 0);
lean_ctor_set(v___x_682_, 0, v_a_486_);
lean_ctor_set(v___x_682_, 1, v_a_507_);
lean_ctor_set(v___x_682_, 2, v_a_528_);
lean_ctor_set(v___x_682_, 3, v_a_549_);
lean_ctor_set(v___x_682_, 4, v_a_570_);
lean_ctor_set(v___x_682_, 5, v_a_591_);
lean_ctor_set(v___x_682_, 6, v_a_612_);
lean_ctor_set(v___x_682_, 7, v_a_633_);
lean_ctor_set(v___x_682_, 8, v_a_654_);
lean_ctor_set(v___x_682_, 9, v_a_675_);
lean_ctor_set(v___x_682_, 10, v_a_678_);
if (v_isShared_681_ == 0)
{
lean_ctor_set(v___x_680_, 0, v___x_682_);
v___x_684_ = v___x_680_;
goto v_reusejp_683_;
}
else
{
lean_object* v_reuseFailAlloc_685_; 
v_reuseFailAlloc_685_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_685_, 0, v___x_682_);
v___x_684_ = v_reuseFailAlloc_685_;
goto v_reusejp_683_;
}
v_reusejp_683_:
{
return v___x_684_;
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
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4TreeMain_readRequest_spec__1(lean_object* v_init_689_, lean_object* v_x_690_){
_start:
{
if (lean_obj_tag(v_x_690_) == 0)
{
lean_object* v_k_691_; lean_object* v_v_692_; lean_object* v_l_693_; lean_object* v_r_694_; lean_object* v___x_695_; lean_object* v___x_696_; lean_object* v___x_697_; 
v_k_691_ = lean_ctor_get(v_x_690_, 1);
v_v_692_ = lean_ctor_get(v_x_690_, 2);
v_l_693_ = lean_ctor_get(v_x_690_, 3);
v_r_694_ = lean_ctor_get(v_x_690_, 4);
v___x_695_ = lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4TreeMain_readRequest_spec__1(v_init_689_, v_r_694_);
lean_inc(v_v_692_);
lean_inc(v_k_691_);
v___x_696_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_696_, 0, v_k_691_);
lean_ctor_set(v___x_696_, 1, v_v_692_);
v___x_697_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_697_, 0, v___x_696_);
lean_ctor_set(v___x_697_, 1, v___x_695_);
v_init_689_ = v___x_697_;
v_x_690_ = v_l_693_;
goto _start;
}
else
{
return v_init_689_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4TreeMain_readRequest_spec__1___boxed(lean_object* v_init_699_, lean_object* v_x_700_){
_start:
{
lean_object* v_res_701_; 
v_res_701_ = lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4TreeMain_readRequest_spec__1(v_init_699_, v_x_700_);
lean_dec(v_x_700_);
return v_res_701_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00F4TreeMain_readRequest_spec__0(lean_object* v_a_702_, lean_object* v_x_703_){
_start:
{
if (lean_obj_tag(v_x_703_) == 0)
{
uint8_t v___x_704_; 
v___x_704_ = 0;
return v___x_704_;
}
else
{
lean_object* v_head_705_; lean_object* v_tail_706_; uint8_t v___x_707_; 
v_head_705_ = lean_ctor_get(v_x_703_, 0);
v_tail_706_ = lean_ctor_get(v_x_703_, 1);
v___x_707_ = lean_string_dec_eq(v_a_702_, v_head_705_);
if (v___x_707_ == 0)
{
v_x_703_ = v_tail_706_;
goto _start;
}
else
{
return v___x_707_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00F4TreeMain_readRequest_spec__0___boxed(lean_object* v_a_709_, lean_object* v_x_710_){
_start:
{
uint8_t v_res_711_; lean_object* v_r_712_; 
v_res_711_ = lp_agiBlueprint_List_elem___at___00F4TreeMain_readRequest_spec__0(v_a_709_, v_x_710_);
lean_dec(v_x_710_);
lean_dec_ref(v_a_709_);
v_r_712_ = lean_box(v_res_711_);
return v_r_712_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2(lean_object* v_x_746_){
_start:
{
if (lean_obj_tag(v_x_746_) == 0)
{
uint8_t v___x_747_; 
v___x_747_ = 0;
return v___x_747_;
}
else
{
lean_object* v_head_748_; lean_object* v_tail_749_; lean_object* v_fst_750_; lean_object* v_allowed_751_; uint8_t v___x_752_; 
v_head_748_ = lean_ctor_get(v_x_746_, 0);
v_tail_749_ = lean_ctor_get(v_x_746_, 1);
v_fst_750_ = lean_ctor_get(v_head_748_, 0);
v_allowed_751_ = ((lean_object*)(lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___closed__10));
v___x_752_ = lp_agiBlueprint_List_elem___at___00F4TreeMain_readRequest_spec__0(v_fst_750_, v_allowed_751_);
if (v___x_752_ == 0)
{
uint8_t v___x_753_; 
v___x_753_ = 1;
return v___x_753_;
}
else
{
v_x_746_ = v_tail_749_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2___boxed(lean_object* v_x_755_){
_start:
{
uint8_t v_res_756_; lean_object* v_r_757_; 
v_res_756_ = lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2(v_x_755_);
lean_dec(v_x_755_);
v_r_757_ = lean_box(v_res_756_);
return v_r_757_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_readRequest___closed__0(void){
_start:
{
lean_object* v___x_758_; lean_object* v___x_759_; 
v___x_758_ = lean_unsigned_to_nat(1u);
v___x_759_ = l_Lean_JsonNumber_fromNat(v___x_758_);
return v___x_759_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_readRequest___closed__1(void){
_start:
{
lean_object* v___x_760_; lean_object* v___x_761_; 
v___x_760_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_readRequest___closed__0, &lp_agiBlueprint_F4TreeMain_readRequest___closed__0_once, _init_lp_agiBlueprint_F4TreeMain_readRequest___closed__0);
v___x_761_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_761_, 0, v___x_760_);
return v___x_761_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_readRequest___closed__2(void){
_start:
{
lean_object* v___x_762_; lean_object* v___x_763_; lean_object* v___x_764_; 
v___x_762_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_readRequest___closed__1, &lp_agiBlueprint_F4TreeMain_readRequest___closed__1_once, _init_lp_agiBlueprint_F4TreeMain_readRequest___closed__1);
v___x_763_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__52));
v___x_764_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_764_, 0, v___x_763_);
lean_ctor_set(v___x_764_, 1, v___x_762_);
return v___x_764_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_readRequest___closed__3(void){
_start:
{
lean_object* v___x_765_; lean_object* v___x_766_; lean_object* v___x_767_; 
v___x_765_ = lean_box(0);
v___x_766_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_readRequest___closed__2, &lp_agiBlueprint_F4TreeMain_readRequest___closed__2_once, _init_lp_agiBlueprint_F4TreeMain_readRequest___closed__2);
v___x_767_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_767_, 0, v___x_766_);
lean_ctor_set(v___x_767_, 1, v___x_765_);
return v___x_767_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_readRequest___closed__4(void){
_start:
{
lean_object* v___x_768_; lean_object* v___x_769_; 
v___x_768_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_readRequest___closed__3, &lp_agiBlueprint_F4TreeMain_readRequest___closed__3_once, _init_lp_agiBlueprint_F4TreeMain_readRequest___closed__3);
v___x_769_ = l_Lean_Json_mkObj(v___x_768_);
return v___x_769_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_readRequest(lean_object* v_j_773_){
_start:
{
lean_object* v___x_774_; 
lean_inc(v_j_773_);
v___x_774_ = l_Lean_Json_getObj_x3f(v_j_773_);
if (lean_obj_tag(v___x_774_) == 0)
{
lean_object* v_a_775_; lean_object* v___x_777_; uint8_t v_isShared_778_; uint8_t v_isSharedCheck_782_; 
lean_dec(v_j_773_);
v_a_775_ = lean_ctor_get(v___x_774_, 0);
v_isSharedCheck_782_ = !lean_is_exclusive(v___x_774_);
if (v_isSharedCheck_782_ == 0)
{
v___x_777_ = v___x_774_;
v_isShared_778_ = v_isSharedCheck_782_;
goto v_resetjp_776_;
}
else
{
lean_inc(v_a_775_);
lean_dec(v___x_774_);
v___x_777_ = lean_box(0);
v_isShared_778_ = v_isSharedCheck_782_;
goto v_resetjp_776_;
}
v_resetjp_776_:
{
lean_object* v___x_780_; 
if (v_isShared_778_ == 0)
{
v___x_780_ = v___x_777_;
goto v_reusejp_779_;
}
else
{
lean_object* v_reuseFailAlloc_781_; 
v_reuseFailAlloc_781_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_781_, 0, v_a_775_);
v___x_780_ = v_reuseFailAlloc_781_;
goto v_reusejp_779_;
}
v_reusejp_779_:
{
return v___x_780_;
}
}
}
else
{
lean_object* v_a_783_; lean_object* v___x_784_; lean_object* v___x_785_; uint8_t v___x_786_; 
v_a_783_ = lean_ctor_get(v___x_774_, 0);
lean_inc(v_a_783_);
lean_dec_ref_known(v___x_774_, 1);
v___x_784_ = lean_box(0);
v___x_785_ = lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4TreeMain_readRequest_spec__1(v___x_784_, v_a_783_);
lean_dec(v_a_783_);
v___x_786_ = lp_agiBlueprint_List_any___at___00F4TreeMain_readRequest_spec__2(v___x_785_);
lean_dec(v___x_785_);
if (v___x_786_ == 0)
{
lean_object* v___x_787_; lean_object* v___x_788_; lean_object* v___x_789_; 
v___x_787_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_readRequest___closed__4, &lp_agiBlueprint_F4TreeMain_readRequest___closed__4_once, _init_lp_agiBlueprint_F4TreeMain_readRequest___closed__4);
v___x_788_ = l_Lean_Json_mergeObj(v___x_787_, v_j_773_);
v___x_789_ = lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson(v___x_788_);
return v___x_789_;
}
else
{
lean_object* v___x_790_; 
lean_dec(v_j_773_);
v___x_790_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readRequest___closed__6));
return v___x_790_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_readTree___lam__0(lean_object* v_a_791_, lean_object* v_a_792_, lean_object* v_defaultAction_793_, lean_object* v_r_794_){
_start:
{
if (lean_obj_tag(v_r_794_) == 0)
{
lean_dec(v_defaultAction_793_);
lean_inc_ref(v_a_791_);
return v_a_791_;
}
else
{
lean_object* v_val_795_; lean_object* v___x_797_; uint8_t v_isShared_798_; uint8_t v_isSharedCheck_805_; 
v_val_795_ = lean_ctor_get(v_r_794_, 0);
v_isSharedCheck_805_ = !lean_is_exclusive(v_r_794_);
if (v_isSharedCheck_805_ == 0)
{
v___x_797_ = v_r_794_;
v_isShared_798_ = v_isSharedCheck_805_;
goto v_resetjp_796_;
}
else
{
lean_inc(v_val_795_);
lean_dec(v_r_794_);
v___x_797_ = lean_box(0);
v_isShared_798_ = v_isSharedCheck_805_;
goto v_resetjp_796_;
}
v_resetjp_796_:
{
lean_object* v___x_799_; uint8_t v___x_800_; 
v___x_799_ = lean_array_get_size(v_a_792_);
v___x_800_ = lean_nat_dec_lt(v_val_795_, v___x_799_);
if (v___x_800_ == 0)
{
lean_object* v___x_802_; 
lean_dec(v_val_795_);
if (v_isShared_798_ == 0)
{
lean_ctor_set_tag(v___x_797_, 0);
lean_ctor_set(v___x_797_, 0, v_defaultAction_793_);
v___x_802_ = v___x_797_;
goto v_reusejp_801_;
}
else
{
lean_object* v_reuseFailAlloc_803_; 
v_reuseFailAlloc_803_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_803_, 0, v_defaultAction_793_);
v___x_802_ = v_reuseFailAlloc_803_;
goto v_reusejp_801_;
}
v_reusejp_801_:
{
return v___x_802_;
}
}
else
{
lean_object* v___x_804_; 
lean_del_object(v___x_797_);
lean_dec(v_defaultAction_793_);
v___x_804_ = lean_array_fget_borrowed(v_a_792_, v_val_795_);
lean_dec(v_val_795_);
lean_inc(v___x_804_);
return v___x_804_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_readTree___lam__0___boxed(lean_object* v_a_806_, lean_object* v_a_807_, lean_object* v_defaultAction_808_, lean_object* v_r_809_){
_start:
{
lean_object* v_res_810_; 
v_res_810_ = lp_agiBlueprint_F4TreeMain_readTree___lam__0(v_a_806_, v_a_807_, v_defaultAction_808_, v_r_809_);
lean_dec_ref(v_a_807_);
lean_dec_ref(v_a_806_);
return v_res_810_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0_spec__0_spec__1(size_t v_sz_811_, size_t v_i_812_, lean_object* v_bs_813_){
_start:
{
uint8_t v___x_814_; 
v___x_814_ = lean_usize_dec_lt(v_i_812_, v_sz_811_);
if (v___x_814_ == 0)
{
lean_object* v___x_815_; 
v___x_815_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_815_, 0, v_bs_813_);
return v___x_815_;
}
else
{
lean_object* v_v_816_; lean_object* v___x_817_; lean_object* v_bs_x27_818_; size_t v___x_819_; size_t v___x_820_; lean_object* v___x_821_; 
v_v_816_ = lean_array_uget(v_bs_813_, v_i_812_);
v___x_817_ = lean_unsigned_to_nat(0u);
v_bs_x27_818_ = lean_array_uset(v_bs_813_, v_i_812_, v___x_817_);
v___x_819_ = ((size_t)1ULL);
v___x_820_ = lean_usize_add(v_i_812_, v___x_819_);
v___x_821_ = lean_array_uset(v_bs_x27_818_, v_i_812_, v_v_816_);
v_i_812_ = v___x_820_;
v_bs_813_ = v___x_821_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0_spec__0_spec__1___boxed(lean_object* v_sz_823_, lean_object* v_i_824_, lean_object* v_bs_825_){
_start:
{
size_t v_sz_boxed_826_; size_t v_i_boxed_827_; lean_object* v_res_828_; 
v_sz_boxed_826_ = lean_unbox_usize(v_sz_823_);
lean_dec(v_sz_823_);
v_i_boxed_827_ = lean_unbox_usize(v_i_824_);
lean_dec(v_i_824_);
v_res_828_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0_spec__0_spec__1(v_sz_boxed_826_, v_i_boxed_827_, v_bs_825_);
return v_res_828_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0_spec__0(lean_object* v_x_829_){
_start:
{
if (lean_obj_tag(v_x_829_) == 4)
{
lean_object* v_elems_830_; size_t v_sz_831_; size_t v___x_832_; lean_object* v___x_833_; 
v_elems_830_ = lean_ctor_get(v_x_829_, 0);
lean_inc_ref(v_elems_830_);
lean_dec_ref_known(v_x_829_, 1);
v_sz_831_ = lean_array_size(v_elems_830_);
v___x_832_ = ((size_t)0ULL);
v___x_833_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0_spec__0_spec__1(v_sz_831_, v___x_832_, v_elems_830_);
return v___x_833_;
}
else
{
lean_object* v___x_834_; lean_object* v___x_835_; lean_object* v___x_836_; lean_object* v___x_837_; lean_object* v___x_838_; lean_object* v___x_839_; lean_object* v___x_840_; 
v___x_834_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_835_ = lean_unsigned_to_nat(80u);
v___x_836_ = l_Lean_Json_pretty(v_x_829_, v___x_835_);
v___x_837_ = lean_string_append(v___x_834_, v___x_836_);
lean_dec_ref(v___x_836_);
v___x_838_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_839_ = lean_string_append(v___x_837_, v___x_838_);
v___x_840_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_840_, 0, v___x_839_);
return v___x_840_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0(lean_object* v_j_841_, lean_object* v_k_842_){
_start:
{
lean_object* v___x_843_; lean_object* v___x_844_; 
v___x_843_ = l_Lean_Json_getObjValD(v_j_841_, v_k_842_);
v___x_844_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0_spec__0(v___x_843_);
return v___x_844_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0___boxed(lean_object* v_j_845_, lean_object* v_k_846_){
_start:
{
lean_object* v_res_847_; 
v_res_847_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0(v_j_845_, v_k_846_);
lean_dec_ref(v_k_846_);
return v_res_847_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_readTree(lean_object* v_m_866_, lean_object* v_x_867_, lean_object* v_x_868_){
_start:
{
lean_object* v___x_871_; lean_object* v___x_872_; 
v___x_871_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__2));
lean_inc(v_x_868_);
v___x_872_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4(v_x_868_, v___x_871_);
if (lean_obj_tag(v___x_872_) == 1)
{
lean_object* v_a_873_; lean_object* v___x_875_; uint8_t v_isShared_876_; uint8_t v_isSharedCheck_901_; 
v_a_873_ = lean_ctor_get(v___x_872_, 0);
v_isSharedCheck_901_ = !lean_is_exclusive(v___x_872_);
if (v_isSharedCheck_901_ == 0)
{
v___x_875_ = v___x_872_;
v_isShared_876_ = v_isSharedCheck_901_;
goto v_resetjp_874_;
}
else
{
lean_inc(v_a_873_);
lean_dec(v___x_872_);
v___x_875_ = lean_box(0);
v_isShared_876_ = v_isSharedCheck_901_;
goto v_resetjp_874_;
}
v_resetjp_874_:
{
lean_object* v___y_878_; lean_object* v___x_889_; 
v___x_889_ = l_Lean_Json_getObj_x3f(v_x_868_);
if (lean_obj_tag(v___x_889_) == 0)
{
lean_object* v_a_890_; lean_object* v___x_892_; uint8_t v_isShared_893_; uint8_t v_isSharedCheck_897_; 
lean_del_object(v___x_875_);
lean_dec(v_a_873_);
lean_dec_ref(v_m_866_);
v_a_890_ = lean_ctor_get(v___x_889_, 0);
v_isSharedCheck_897_ = !lean_is_exclusive(v___x_889_);
if (v_isSharedCheck_897_ == 0)
{
v___x_892_ = v___x_889_;
v_isShared_893_ = v_isSharedCheck_897_;
goto v_resetjp_891_;
}
else
{
lean_inc(v_a_890_);
lean_dec(v___x_889_);
v___x_892_ = lean_box(0);
v_isShared_893_ = v_isSharedCheck_897_;
goto v_resetjp_891_;
}
v_resetjp_891_:
{
lean_object* v___x_895_; 
if (v_isShared_893_ == 0)
{
v___x_895_ = v___x_892_;
goto v_reusejp_894_;
}
else
{
lean_object* v_reuseFailAlloc_896_; 
v_reuseFailAlloc_896_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_896_, 0, v_a_890_);
v___x_895_ = v_reuseFailAlloc_896_;
goto v_reusejp_894_;
}
v_reusejp_894_:
{
return v___x_895_;
}
}
}
else
{
lean_object* v_a_898_; 
v_a_898_ = lean_ctor_get(v___x_889_, 0);
lean_inc(v_a_898_);
lean_dec_ref_known(v___x_889_, 1);
if (lean_obj_tag(v_a_898_) == 0)
{
lean_object* v_size_899_; 
v_size_899_ = lean_ctor_get(v_a_898_, 0);
lean_inc(v_size_899_);
lean_dec_ref_known(v_a_898_, 5);
v___y_878_ = v_size_899_;
goto v___jp_877_;
}
else
{
lean_object* v___x_900_; 
v___x_900_ = lean_unsigned_to_nat(0u);
v___y_878_ = v___x_900_;
goto v___jp_877_;
}
}
v___jp_877_:
{
lean_object* v___x_879_; uint8_t v___x_880_; 
v___x_879_ = lean_unsigned_to_nat(1u);
v___x_880_ = lean_nat_dec_eq(v___y_878_, v___x_879_);
lean_dec(v___y_878_);
if (v___x_880_ == 0)
{
lean_object* v___x_881_; 
lean_del_object(v___x_875_);
lean_dec(v_a_873_);
lean_dec_ref(v_m_866_);
v___x_881_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__4));
return v___x_881_;
}
else
{
lean_object* v___x_882_; uint8_t v___x_883_; 
v___x_882_ = lp_agiBlueprint_F4Grounding_actions___redArg(v_m_866_);
lean_dec_ref(v_m_866_);
v___x_883_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_a_873_, v___x_882_);
lean_dec(v___x_882_);
if (v___x_883_ == 0)
{
lean_object* v___x_884_; 
lean_del_object(v___x_875_);
lean_dec(v_a_873_);
v___x_884_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__6));
return v___x_884_;
}
else
{
lean_object* v___x_885_; lean_object* v___x_887_; 
v___x_885_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_885_, 0, v_a_873_);
if (v_isShared_876_ == 0)
{
lean_ctor_set(v___x_875_, 0, v___x_885_);
v___x_887_ = v___x_875_;
goto v_reusejp_886_;
}
else
{
lean_object* v_reuseFailAlloc_888_; 
v_reuseFailAlloc_888_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_888_, 0, v___x_885_);
v___x_887_ = v_reuseFailAlloc_888_;
goto v_reusejp_886_;
}
v_reusejp_886_:
{
return v___x_887_;
}
}
}
}
}
}
else
{
lean_object* v___x_902_; lean_object* v___x_903_; 
lean_dec_ref(v___x_872_);
v___x_902_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__7));
lean_inc(v_x_868_);
v___x_903_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4(v_x_868_, v___x_902_);
if (lean_obj_tag(v___x_903_) == 0)
{
lean_object* v_a_904_; lean_object* v___x_906_; uint8_t v_isShared_907_; uint8_t v_isSharedCheck_911_; 
lean_dec(v_x_868_);
lean_dec_ref(v_m_866_);
v_a_904_ = lean_ctor_get(v___x_903_, 0);
v_isSharedCheck_911_ = !lean_is_exclusive(v___x_903_);
if (v_isSharedCheck_911_ == 0)
{
v___x_906_ = v___x_903_;
v_isShared_907_ = v_isSharedCheck_911_;
goto v_resetjp_905_;
}
else
{
lean_inc(v_a_904_);
lean_dec(v___x_903_);
v___x_906_ = lean_box(0);
v_isShared_907_ = v_isSharedCheck_911_;
goto v_resetjp_905_;
}
v_resetjp_905_:
{
lean_object* v___x_909_; 
if (v_isShared_907_ == 0)
{
v___x_909_ = v___x_906_;
goto v_reusejp_908_;
}
else
{
lean_object* v_reuseFailAlloc_910_; 
v_reuseFailAlloc_910_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_910_, 0, v_a_904_);
v___x_909_ = v_reuseFailAlloc_910_;
goto v_reusejp_908_;
}
v_reusejp_908_:
{
return v___x_909_;
}
}
}
else
{
lean_object* v_a_912_; lean_object* v___x_913_; lean_object* v___x_914_; 
v_a_912_ = lean_ctor_get(v___x_903_, 0);
lean_inc(v_a_912_);
lean_dec_ref_known(v___x_903_, 1);
v___x_913_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__8));
lean_inc(v_x_868_);
v___x_914_ = l_Lean_Json_getObjVal_x3f(v_x_868_, v___x_913_);
if (lean_obj_tag(v___x_914_) == 0)
{
lean_object* v_a_915_; lean_object* v___x_917_; uint8_t v_isShared_918_; uint8_t v_isSharedCheck_922_; 
lean_dec(v_a_912_);
lean_dec(v_x_868_);
lean_dec_ref(v_m_866_);
v_a_915_ = lean_ctor_get(v___x_914_, 0);
v_isSharedCheck_922_ = !lean_is_exclusive(v___x_914_);
if (v_isSharedCheck_922_ == 0)
{
v___x_917_ = v___x_914_;
v_isShared_918_ = v_isSharedCheck_922_;
goto v_resetjp_916_;
}
else
{
lean_inc(v_a_915_);
lean_dec(v___x_914_);
v___x_917_ = lean_box(0);
v_isShared_918_ = v_isSharedCheck_922_;
goto v_resetjp_916_;
}
v_resetjp_916_:
{
lean_object* v___x_920_; 
if (v_isShared_918_ == 0)
{
v___x_920_ = v___x_917_;
goto v_reusejp_919_;
}
else
{
lean_object* v_reuseFailAlloc_921_; 
v_reuseFailAlloc_921_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_921_, 0, v_a_915_);
v___x_920_ = v_reuseFailAlloc_921_;
goto v_reusejp_919_;
}
v_reusejp_919_:
{
return v___x_920_;
}
}
}
else
{
lean_object* v_a_923_; lean_object* v___x_924_; lean_object* v___x_925_; 
v_a_923_ = lean_ctor_get(v___x_914_, 0);
lean_inc(v_a_923_);
lean_dec_ref_known(v___x_914_, 1);
v___x_924_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__17));
lean_inc(v_x_868_);
v___x_925_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_readTree_spec__0(v_x_868_, v___x_924_);
if (lean_obj_tag(v___x_925_) == 0)
{
lean_object* v_a_926_; lean_object* v___x_928_; uint8_t v_isShared_929_; uint8_t v_isSharedCheck_933_; 
lean_dec(v_a_923_);
lean_dec(v_a_912_);
lean_dec(v_x_868_);
lean_dec_ref(v_m_866_);
v_a_926_ = lean_ctor_get(v___x_925_, 0);
v_isSharedCheck_933_ = !lean_is_exclusive(v___x_925_);
if (v_isSharedCheck_933_ == 0)
{
v___x_928_ = v___x_925_;
v_isShared_929_ = v_isSharedCheck_933_;
goto v_resetjp_927_;
}
else
{
lean_inc(v_a_926_);
lean_dec(v___x_925_);
v___x_928_ = lean_box(0);
v_isShared_929_ = v_isSharedCheck_933_;
goto v_resetjp_927_;
}
v_resetjp_927_:
{
lean_object* v___x_931_; 
if (v_isShared_929_ == 0)
{
v___x_931_ = v___x_928_;
goto v_reusejp_930_;
}
else
{
lean_object* v_reuseFailAlloc_932_; 
v_reuseFailAlloc_932_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_932_, 0, v_a_926_);
v___x_931_ = v_reuseFailAlloc_932_;
goto v_reusejp_930_;
}
v_reusejp_930_:
{
return v___x_931_;
}
}
}
else
{
lean_object* v_a_934_; lean_object* v___y_936_; lean_object* v___x_975_; 
v_a_934_ = lean_ctor_get(v___x_925_, 0);
lean_inc(v_a_934_);
lean_dec_ref_known(v___x_925_, 1);
v___x_975_ = l_Lean_Json_getObj_x3f(v_x_868_);
if (lean_obj_tag(v___x_975_) == 0)
{
lean_object* v_a_976_; lean_object* v___x_978_; uint8_t v_isShared_979_; uint8_t v_isSharedCheck_983_; 
lean_dec(v_a_934_);
lean_dec(v_a_923_);
lean_dec(v_a_912_);
lean_dec_ref(v_m_866_);
v_a_976_ = lean_ctor_get(v___x_975_, 0);
v_isSharedCheck_983_ = !lean_is_exclusive(v___x_975_);
if (v_isSharedCheck_983_ == 0)
{
v___x_978_ = v___x_975_;
v_isShared_979_ = v_isSharedCheck_983_;
goto v_resetjp_977_;
}
else
{
lean_inc(v_a_976_);
lean_dec(v___x_975_);
v___x_978_ = lean_box(0);
v_isShared_979_ = v_isSharedCheck_983_;
goto v_resetjp_977_;
}
v_resetjp_977_:
{
lean_object* v___x_981_; 
if (v_isShared_979_ == 0)
{
v___x_981_ = v___x_978_;
goto v_reusejp_980_;
}
else
{
lean_object* v_reuseFailAlloc_982_; 
v_reuseFailAlloc_982_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_982_, 0, v_a_976_);
v___x_981_ = v_reuseFailAlloc_982_;
goto v_reusejp_980_;
}
v_reusejp_980_:
{
return v___x_981_;
}
}
}
else
{
lean_object* v_a_984_; 
v_a_984_ = lean_ctor_get(v___x_975_, 0);
lean_inc(v_a_984_);
lean_dec_ref_known(v___x_975_, 1);
if (lean_obj_tag(v_a_984_) == 0)
{
lean_object* v_size_985_; 
v_size_985_ = lean_ctor_get(v_a_984_, 0);
lean_inc(v_size_985_);
lean_dec_ref_known(v_a_984_, 5);
v___y_936_ = v_size_985_;
goto v___jp_935_;
}
else
{
lean_object* v___x_986_; 
v___x_986_ = lean_unsigned_to_nat(0u);
v___y_936_ = v___x_986_;
goto v___jp_935_;
}
}
v___jp_935_:
{
lean_object* v___x_937_; uint8_t v___x_938_; 
v___x_937_ = lean_unsigned_to_nat(3u);
v___x_938_ = lean_nat_dec_eq(v___y_936_, v___x_937_);
lean_dec(v___y_936_);
if (v___x_938_ == 0)
{
lean_dec(v_a_934_);
lean_dec(v_a_923_);
lean_dec(v_a_912_);
lean_dec_ref(v_m_866_);
goto v___jp_869_;
}
else
{
lean_object* v_defaultAction_939_; lean_object* v_queryCount_940_; lean_object* v_replyCount_941_; lean_object* v___x_942_; lean_object* v___x_943_; lean_object* v___x_944_; uint8_t v___x_945_; 
v_defaultAction_939_ = lean_ctor_get(v_m_866_, 1);
lean_inc(v_defaultAction_939_);
v_queryCount_940_ = lean_ctor_get(v_m_866_, 5);
v_replyCount_941_ = lean_ctor_get(v_m_866_, 7);
v___x_942_ = lean_array_get_size(v_a_934_);
v___x_943_ = lean_unsigned_to_nat(1u);
v___x_944_ = lean_nat_add(v_replyCount_941_, v___x_943_);
v___x_945_ = lean_nat_dec_eq(v___x_942_, v___x_944_);
lean_dec(v___x_944_);
if (v___x_945_ == 0)
{
lean_dec(v_defaultAction_939_);
lean_dec(v_a_934_);
lean_dec(v_a_923_);
lean_dec(v_a_912_);
lean_dec_ref(v_m_866_);
goto v___jp_869_;
}
else
{
lean_object* v_zero_946_; uint8_t v_isZero_947_; 
v_zero_946_ = lean_unsigned_to_nat(0u);
v_isZero_947_ = lean_nat_dec_eq(v_x_867_, v_zero_946_);
if (v_isZero_947_ == 1)
{
lean_object* v___x_948_; 
lean_dec(v_defaultAction_939_);
lean_dec(v_a_934_);
lean_dec(v_a_923_);
lean_dec(v_a_912_);
lean_dec_ref(v_m_866_);
v___x_948_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__10));
return v___x_948_;
}
else
{
uint8_t v___x_949_; 
v___x_949_ = lean_nat_dec_lt(v_a_912_, v_queryCount_940_);
if (v___x_949_ == 0)
{
lean_object* v___x_950_; 
lean_dec(v_defaultAction_939_);
lean_dec(v_a_934_);
lean_dec(v_a_923_);
lean_dec(v_a_912_);
lean_dec_ref(v_m_866_);
v___x_950_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__12));
return v___x_950_;
}
else
{
lean_object* v_n_951_; lean_object* v___x_952_; 
v_n_951_ = lean_nat_sub(v_x_867_, v___x_943_);
lean_inc_ref(v_m_866_);
v___x_952_ = lp_agiBlueprint_F4TreeMain_readTree(v_m_866_, v_n_951_, v_a_923_);
if (lean_obj_tag(v___x_952_) == 0)
{
lean_dec(v_n_951_);
lean_dec(v_defaultAction_939_);
lean_dec(v_a_934_);
lean_dec(v_a_912_);
lean_dec_ref(v_m_866_);
return v___x_952_;
}
else
{
lean_object* v_a_953_; size_t v_sz_954_; size_t v___x_955_; lean_object* v___x_956_; 
v_a_953_ = lean_ctor_get(v___x_952_, 0);
lean_inc(v_a_953_);
lean_dec_ref_known(v___x_952_, 1);
v_sz_954_ = lean_array_size(v_a_934_);
v___x_955_ = ((size_t)0ULL);
v___x_956_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00F4TreeMain_readTree_spec__1(v_m_866_, v_n_951_, v_sz_954_, v___x_955_, v_a_934_);
lean_dec(v_n_951_);
if (lean_obj_tag(v___x_956_) == 0)
{
lean_object* v_a_957_; lean_object* v___x_959_; uint8_t v_isShared_960_; uint8_t v_isSharedCheck_964_; 
lean_dec(v_a_953_);
lean_dec(v_defaultAction_939_);
lean_dec(v_a_912_);
v_a_957_ = lean_ctor_get(v___x_956_, 0);
v_isSharedCheck_964_ = !lean_is_exclusive(v___x_956_);
if (v_isSharedCheck_964_ == 0)
{
v___x_959_ = v___x_956_;
v_isShared_960_ = v_isSharedCheck_964_;
goto v_resetjp_958_;
}
else
{
lean_inc(v_a_957_);
lean_dec(v___x_956_);
v___x_959_ = lean_box(0);
v_isShared_960_ = v_isSharedCheck_964_;
goto v_resetjp_958_;
}
v_resetjp_958_:
{
lean_object* v___x_962_; 
if (v_isShared_960_ == 0)
{
v___x_962_ = v___x_959_;
goto v_reusejp_961_;
}
else
{
lean_object* v_reuseFailAlloc_963_; 
v_reuseFailAlloc_963_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_963_, 0, v_a_957_);
v___x_962_ = v_reuseFailAlloc_963_;
goto v_reusejp_961_;
}
v_reusejp_961_:
{
return v___x_962_;
}
}
}
else
{
lean_object* v_a_965_; lean_object* v___x_967_; uint8_t v_isShared_968_; uint8_t v_isSharedCheck_974_; 
v_a_965_ = lean_ctor_get(v___x_956_, 0);
v_isSharedCheck_974_ = !lean_is_exclusive(v___x_956_);
if (v_isSharedCheck_974_ == 0)
{
v___x_967_ = v___x_956_;
v_isShared_968_ = v_isSharedCheck_974_;
goto v_resetjp_966_;
}
else
{
lean_inc(v_a_965_);
lean_dec(v___x_956_);
v___x_967_ = lean_box(0);
v_isShared_968_ = v_isSharedCheck_974_;
goto v_resetjp_966_;
}
v_resetjp_966_:
{
lean_object* v___f_969_; lean_object* v___x_970_; lean_object* v___x_972_; 
v___f_969_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4TreeMain_readTree___lam__0___boxed), 4, 3);
lean_closure_set(v___f_969_, 0, v_a_953_);
lean_closure_set(v___f_969_, 1, v_a_965_);
lean_closure_set(v___f_969_, 2, v_defaultAction_939_);
v___x_970_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_970_, 0, v_a_912_);
lean_ctor_set(v___x_970_, 1, v___f_969_);
if (v_isShared_968_ == 0)
{
lean_ctor_set(v___x_967_, 0, v___x_970_);
v___x_972_ = v___x_967_;
goto v_reusejp_971_;
}
else
{
lean_object* v_reuseFailAlloc_973_; 
v_reuseFailAlloc_973_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_973_, 0, v___x_970_);
v___x_972_ = v_reuseFailAlloc_973_;
goto v_reusejp_971_;
}
v_reusejp_971_:
{
return v___x_972_;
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
v___jp_869_:
{
lean_object* v___x_870_; 
v___x_870_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__1));
return v___x_870_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00F4TreeMain_readTree_spec__1(lean_object* v_m_987_, lean_object* v_n_988_, size_t v_sz_989_, size_t v_i_990_, lean_object* v_bs_991_){
_start:
{
uint8_t v___x_992_; 
v___x_992_ = lean_usize_dec_lt(v_i_990_, v_sz_989_);
if (v___x_992_ == 0)
{
lean_object* v___x_993_; 
lean_dec_ref(v_m_987_);
v___x_993_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_993_, 0, v_bs_991_);
return v___x_993_;
}
else
{
lean_object* v_v_994_; lean_object* v___x_995_; 
v_v_994_ = lean_array_uget_borrowed(v_bs_991_, v_i_990_);
lean_inc(v_v_994_);
lean_inc_ref(v_m_987_);
v___x_995_ = lp_agiBlueprint_F4TreeMain_readTree(v_m_987_, v_n_988_, v_v_994_);
if (lean_obj_tag(v___x_995_) == 0)
{
lean_object* v_a_996_; lean_object* v___x_998_; uint8_t v_isShared_999_; uint8_t v_isSharedCheck_1003_; 
lean_dec_ref(v_bs_991_);
lean_dec_ref(v_m_987_);
v_a_996_ = lean_ctor_get(v___x_995_, 0);
v_isSharedCheck_1003_ = !lean_is_exclusive(v___x_995_);
if (v_isSharedCheck_1003_ == 0)
{
v___x_998_ = v___x_995_;
v_isShared_999_ = v_isSharedCheck_1003_;
goto v_resetjp_997_;
}
else
{
lean_inc(v_a_996_);
lean_dec(v___x_995_);
v___x_998_ = lean_box(0);
v_isShared_999_ = v_isSharedCheck_1003_;
goto v_resetjp_997_;
}
v_resetjp_997_:
{
lean_object* v___x_1001_; 
if (v_isShared_999_ == 0)
{
v___x_1001_ = v___x_998_;
goto v_reusejp_1000_;
}
else
{
lean_object* v_reuseFailAlloc_1002_; 
v_reuseFailAlloc_1002_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1002_, 0, v_a_996_);
v___x_1001_ = v_reuseFailAlloc_1002_;
goto v_reusejp_1000_;
}
v_reusejp_1000_:
{
return v___x_1001_;
}
}
}
else
{
lean_object* v_a_1004_; lean_object* v___x_1005_; lean_object* v_bs_x27_1006_; size_t v___x_1007_; size_t v___x_1008_; lean_object* v___x_1009_; 
v_a_1004_ = lean_ctor_get(v___x_995_, 0);
lean_inc(v_a_1004_);
lean_dec_ref_known(v___x_995_, 1);
v___x_1005_ = lean_unsigned_to_nat(0u);
v_bs_x27_1006_ = lean_array_uset(v_bs_991_, v_i_990_, v___x_1005_);
v___x_1007_ = ((size_t)1ULL);
v___x_1008_ = lean_usize_add(v_i_990_, v___x_1007_);
v___x_1009_ = lean_array_uset(v_bs_x27_1006_, v_i_990_, v_a_1004_);
v_i_990_ = v___x_1008_;
v_bs_991_ = v___x_1009_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00F4TreeMain_readTree_spec__1___boxed(lean_object* v_m_1011_, lean_object* v_n_1012_, lean_object* v_sz_1013_, lean_object* v_i_1014_, lean_object* v_bs_1015_){
_start:
{
size_t v_sz_boxed_1016_; size_t v_i_boxed_1017_; lean_object* v_res_1018_; 
v_sz_boxed_1016_ = lean_unbox_usize(v_sz_1013_);
lean_dec(v_sz_1013_);
v_i_boxed_1017_ = lean_unbox_usize(v_i_1014_);
lean_dec(v_i_1014_);
v_res_1018_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00F4TreeMain_readTree_spec__1(v_m_1011_, v_n_1012_, v_sz_boxed_1016_, v_i_boxed_1017_, v_bs_1015_);
lean_dec(v_n_1012_);
return v_res_1018_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_readTree___boxed(lean_object* v_m_1019_, lean_object* v_x_1020_, lean_object* v_x_1021_){
_start:
{
lean_object* v_res_1022_; 
v_res_1022_ = lp_agiBlueprint_F4TreeMain_readTree(v_m_1019_, v_x_1020_, v_x_1021_);
lean_dec(v_x_1020_);
return v_res_1022_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_render___redArg(lean_object* v_k_1023_, lean_object* v_x_1024_){
_start:
{
if (lean_obj_tag(v_x_1024_) == 0)
{
lean_object* v_a_1025_; lean_object* v___x_1027_; uint8_t v_isShared_1028_; uint8_t v_isSharedCheck_1038_; 
lean_dec(v_k_1023_);
v_a_1025_ = lean_ctor_get(v_x_1024_, 0);
v_isSharedCheck_1038_ = !lean_is_exclusive(v_x_1024_);
if (v_isSharedCheck_1038_ == 0)
{
v___x_1027_ = v_x_1024_;
v_isShared_1028_ = v_isSharedCheck_1038_;
goto v_resetjp_1026_;
}
else
{
lean_inc(v_a_1025_);
lean_dec(v_x_1024_);
v___x_1027_ = lean_box(0);
v_isShared_1028_ = v_isSharedCheck_1038_;
goto v_resetjp_1026_;
}
v_resetjp_1026_:
{
lean_object* v___x_1029_; lean_object* v___x_1030_; lean_object* v___x_1032_; 
v___x_1029_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__2));
v___x_1030_ = l_Lean_JsonNumber_fromNat(v_a_1025_);
if (v_isShared_1028_ == 0)
{
lean_ctor_set_tag(v___x_1027_, 2);
lean_ctor_set(v___x_1027_, 0, v___x_1030_);
v___x_1032_ = v___x_1027_;
goto v_reusejp_1031_;
}
else
{
lean_object* v_reuseFailAlloc_1037_; 
v_reuseFailAlloc_1037_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1037_, 0, v___x_1030_);
v___x_1032_ = v_reuseFailAlloc_1037_;
goto v_reusejp_1031_;
}
v_reusejp_1031_:
{
lean_object* v___x_1033_; lean_object* v___x_1034_; lean_object* v___x_1035_; lean_object* v___x_1036_; 
v___x_1033_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1033_, 0, v___x_1029_);
lean_ctor_set(v___x_1033_, 1, v___x_1032_);
v___x_1034_ = lean_box(0);
v___x_1035_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1035_, 0, v___x_1033_);
lean_ctor_set(v___x_1035_, 1, v___x_1034_);
v___x_1036_ = l_Lean_Json_mkObj(v___x_1035_);
lean_dec_ref_known(v___x_1035_, 2);
return v___x_1036_;
}
}
}
else
{
lean_object* v_q_1039_; lean_object* v_next_1040_; lean_object* v___x_1042_; uint8_t v_isShared_1043_; uint8_t v_isSharedCheck_1067_; 
v_q_1039_ = lean_ctor_get(v_x_1024_, 0);
v_next_1040_ = lean_ctor_get(v_x_1024_, 1);
v_isSharedCheck_1067_ = !lean_is_exclusive(v_x_1024_);
if (v_isSharedCheck_1067_ == 0)
{
v___x_1042_ = v_x_1024_;
v_isShared_1043_ = v_isSharedCheck_1067_;
goto v_resetjp_1041_;
}
else
{
lean_inc(v_next_1040_);
lean_inc(v_q_1039_);
lean_dec(v_x_1024_);
v___x_1042_ = lean_box(0);
v_isShared_1043_ = v_isSharedCheck_1067_;
goto v_resetjp_1041_;
}
v_resetjp_1041_:
{
lean_object* v___f_1044_; lean_object* v___x_1045_; lean_object* v___x_1046_; lean_object* v___x_1047_; lean_object* v___x_1049_; 
lean_inc(v_k_1023_);
lean_inc_ref(v_next_1040_);
v___f_1044_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4TreeMain_render___redArg___lam__0), 3, 2);
lean_closure_set(v___f_1044_, 0, v_next_1040_);
lean_closure_set(v___f_1044_, 1, v_k_1023_);
v___x_1045_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__7));
v___x_1046_ = l_Lean_JsonNumber_fromNat(v_q_1039_);
v___x_1047_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_1047_, 0, v___x_1046_);
if (v_isShared_1043_ == 0)
{
lean_ctor_set_tag(v___x_1042_, 0);
lean_ctor_set(v___x_1042_, 1, v___x_1047_);
lean_ctor_set(v___x_1042_, 0, v___x_1045_);
v___x_1049_ = v___x_1042_;
goto v_reusejp_1048_;
}
else
{
lean_object* v_reuseFailAlloc_1066_; 
v_reuseFailAlloc_1066_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1066_, 0, v___x_1045_);
lean_ctor_set(v_reuseFailAlloc_1066_, 1, v___x_1047_);
v___x_1049_ = v_reuseFailAlloc_1066_;
goto v_reusejp_1048_;
}
v_reusejp_1048_:
{
lean_object* v___x_1050_; lean_object* v___x_1051_; lean_object* v___x_1052_; lean_object* v___x_1053_; lean_object* v___x_1054_; lean_object* v___x_1055_; lean_object* v___x_1056_; lean_object* v___x_1057_; lean_object* v___x_1058_; lean_object* v___x_1059_; lean_object* v___x_1060_; lean_object* v___x_1061_; lean_object* v___x_1062_; lean_object* v___x_1063_; lean_object* v___x_1064_; lean_object* v___x_1065_; 
v___x_1050_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_readTree___closed__8));
v___x_1051_ = lean_box(0);
v___x_1052_ = lean_apply_1(v_next_1040_, v___x_1051_);
lean_inc(v_k_1023_);
v___x_1053_ = lp_agiBlueprint_F4TreeMain_render___redArg(v_k_1023_, v___x_1052_);
v___x_1054_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1054_, 0, v___x_1050_);
lean_ctor_set(v___x_1054_, 1, v___x_1053_);
v___x_1055_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__17));
v___x_1056_ = lean_unsigned_to_nat(1u);
v___x_1057_ = lean_nat_add(v_k_1023_, v___x_1056_);
lean_dec(v_k_1023_);
v___x_1058_ = l_Array_ofFn___redArg(v___x_1057_, v___f_1044_);
v___x_1059_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_1059_, 0, v___x_1058_);
v___x_1060_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1060_, 0, v___x_1055_);
lean_ctor_set(v___x_1060_, 1, v___x_1059_);
v___x_1061_ = lean_box(0);
v___x_1062_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1062_, 0, v___x_1060_);
lean_ctor_set(v___x_1062_, 1, v___x_1061_);
v___x_1063_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1063_, 0, v___x_1054_);
lean_ctor_set(v___x_1063_, 1, v___x_1062_);
v___x_1064_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1064_, 0, v___x_1049_);
lean_ctor_set(v___x_1064_, 1, v___x_1063_);
v___x_1065_ = l_Lean_Json_mkObj(v___x_1064_);
lean_dec_ref_known(v___x_1064_, 2);
return v___x_1065_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_render___redArg___lam__0(lean_object* v_next_1068_, lean_object* v_k_1069_, lean_object* v_r_1070_){
_start:
{
lean_object* v___x_1071_; lean_object* v___x_1072_; lean_object* v___x_1073_; 
v___x_1071_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1071_, 0, v_r_1070_);
v___x_1072_ = lean_apply_1(v_next_1068_, v___x_1071_);
v___x_1073_ = lp_agiBlueprint_F4TreeMain_render___redArg(v_k_1069_, v___x_1072_);
return v___x_1073_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_render(lean_object* v_n_1074_, lean_object* v_k_1075_, lean_object* v_x_1076_){
_start:
{
lean_object* v___x_1077_; 
v___x_1077_ = lp_agiBlueprint_F4TreeMain_render___redArg(v_k_1075_, v_x_1076_);
return v___x_1077_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_render___boxed(lean_object* v_n_1078_, lean_object* v_k_1079_, lean_object* v_x_1080_){
_start:
{
lean_object* v_res_1081_; 
v_res_1081_ = lp_agiBlueprint_F4TreeMain_render(v_n_1078_, v_k_1079_, v_x_1080_);
lean_dec(v_n_1078_);
return v_res_1081_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__0(lean_object* v_prices_1082_, lean_object* v_q_1083_){
_start:
{
lean_object* v___x_1084_; 
v___x_1084_ = lean_array_fget_borrowed(v_prices_1082_, v_q_1083_);
lean_inc(v___x_1084_);
return v___x_1084_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__0___boxed(lean_object* v_prices_1085_, lean_object* v_q_1086_){
_start:
{
lean_object* v_res_1087_; 
v_res_1087_ = lp_agiBlueprint_F4TreeMain_model___lam__0(v_prices_1085_, v_q_1086_);
lean_dec(v_q_1086_);
lean_dec_ref(v_prices_1085_);
return v_res_1087_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__1(lean_object* v___x_1088_, lean_object* v_losses_1089_, lean_object* v___x_1090_, lean_object* v_w_1091_, lean_object* v_x_1092_, lean_object* v_a_1093_){
_start:
{
lean_object* v___x_1094_; lean_object* v___x_1095_; 
v___x_1094_ = lean_array_get_borrowed(v___x_1088_, v_losses_1089_, v_w_1091_);
v___x_1095_ = lean_array_get_borrowed(v___x_1090_, v___x_1094_, v_a_1093_);
lean_inc(v___x_1095_);
return v___x_1095_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__1___boxed(lean_object* v___x_1096_, lean_object* v_losses_1097_, lean_object* v___x_1098_, lean_object* v_w_1099_, lean_object* v_x_1100_, lean_object* v_a_1101_){
_start:
{
lean_object* v_res_1102_; 
v_res_1102_ = lp_agiBlueprint_F4TreeMain_model___lam__1(v___x_1096_, v_losses_1097_, v___x_1098_, v_w_1099_, v_x_1100_, v_a_1101_);
lean_dec(v_a_1101_);
lean_dec(v_w_1099_);
lean_dec(v___x_1098_);
lean_dec_ref(v_losses_1097_);
lean_dec_ref(v___x_1096_);
return v_res_1102_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__2(lean_object* v___x_1103_, lean_object* v_expected_1104_, lean_object* v___x_1105_, lean_object* v_w_1106_, lean_object* v_x_1107_, lean_object* v_i_1108_){
_start:
{
lean_object* v___x_1109_; lean_object* v___x_1110_; 
v___x_1109_ = lean_array_get_borrowed(v___x_1103_, v_expected_1104_, v_w_1106_);
v___x_1110_ = lean_array_get_borrowed(v___x_1105_, v___x_1109_, v_i_1108_);
lean_inc(v___x_1110_);
return v___x_1110_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__2___boxed(lean_object* v___x_1111_, lean_object* v_expected_1112_, lean_object* v___x_1113_, lean_object* v_w_1114_, lean_object* v_x_1115_, lean_object* v_i_1116_){
_start:
{
lean_object* v_res_1117_; 
v_res_1117_ = lp_agiBlueprint_F4TreeMain_model___lam__2(v___x_1111_, v_expected_1112_, v___x_1113_, v_w_1114_, v_x_1115_, v_i_1116_);
lean_dec(v_i_1116_);
lean_dec(v_x_1115_);
lean_dec(v_w_1114_);
lean_dec(v___x_1113_);
lean_dec_ref(v_expected_1112_);
lean_dec_ref(v___x_1111_);
return v_res_1117_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__3(lean_object* v_replyCount_1118_, lean_object* v___x_1119_, lean_object* v___x_1120_, lean_object* v_replies_1121_, lean_object* v___x_1122_, lean_object* v_w_1123_, lean_object* v_q_1124_){
_start:
{
lean_object* v___x_1125_; lean_object* v___x_1126_; lean_object* v___x_1127_; lean_object* v___x_1128_; 
v___x_1125_ = lean_nat_add(v_replyCount_1118_, v___x_1119_);
v___x_1126_ = lean_array_get_borrowed(v___x_1120_, v_replies_1121_, v_w_1123_);
v___x_1127_ = lean_array_get_borrowed(v___x_1122_, v___x_1126_, v_q_1124_);
v___x_1128_ = lean_nat_mod(v___x_1127_, v___x_1125_);
lean_dec(v___x_1125_);
return v___x_1128_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model___lam__3___boxed(lean_object* v_replyCount_1129_, lean_object* v___x_1130_, lean_object* v___x_1131_, lean_object* v_replies_1132_, lean_object* v___x_1133_, lean_object* v_w_1134_, lean_object* v_q_1135_){
_start:
{
lean_object* v_res_1136_; 
v_res_1136_ = lp_agiBlueprint_F4TreeMain_model___lam__3(v_replyCount_1129_, v___x_1130_, v___x_1131_, v_replies_1132_, v___x_1133_, v_w_1134_, v_q_1135_);
lean_dec(v_q_1135_);
lean_dec(v_w_1134_);
lean_dec(v___x_1133_);
lean_dec_ref(v_replies_1132_);
lean_dec_ref(v___x_1131_);
lean_dec(v___x_1130_);
lean_dec(v_replyCount_1129_);
return v_res_1136_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4TreeMain_model_spec__0(lean_object* v_a_1137_, lean_object* v_a_1138_){
_start:
{
if (lean_obj_tag(v_a_1137_) == 0)
{
lean_object* v___x_1139_; 
v___x_1139_ = l_List_reverse___redArg(v_a_1138_);
return v___x_1139_;
}
else
{
lean_object* v_head_1140_; lean_object* v_tail_1141_; lean_object* v___x_1143_; uint8_t v_isShared_1144_; uint8_t v_isSharedCheck_1151_; 
v_head_1140_ = lean_ctor_get(v_a_1137_, 0);
v_tail_1141_ = lean_ctor_get(v_a_1137_, 1);
v_isSharedCheck_1151_ = !lean_is_exclusive(v_a_1137_);
if (v_isSharedCheck_1151_ == 0)
{
v___x_1143_ = v_a_1137_;
v_isShared_1144_ = v_isSharedCheck_1151_;
goto v_resetjp_1142_;
}
else
{
lean_inc(v_tail_1141_);
lean_inc(v_head_1140_);
lean_dec(v_a_1137_);
v___x_1143_ = lean_box(0);
v_isShared_1144_ = v_isSharedCheck_1151_;
goto v_resetjp_1142_;
}
v_resetjp_1142_:
{
lean_object* v___x_1145_; lean_object* v___x_1146_; lean_object* v___x_1148_; 
v___x_1145_ = lean_unsigned_to_nat(1u);
v___x_1146_ = lean_nat_add(v_head_1140_, v___x_1145_);
lean_dec(v_head_1140_);
if (v_isShared_1144_ == 0)
{
lean_ctor_set(v___x_1143_, 1, v_a_1138_);
lean_ctor_set(v___x_1143_, 0, v___x_1146_);
v___x_1148_ = v___x_1143_;
goto v_reusejp_1147_;
}
else
{
lean_object* v_reuseFailAlloc_1150_; 
v_reuseFailAlloc_1150_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1150_, 0, v___x_1146_);
lean_ctor_set(v_reuseFailAlloc_1150_, 1, v_a_1138_);
v___x_1148_ = v_reuseFailAlloc_1150_;
goto v_reusejp_1147_;
}
v_reusejp_1147_:
{
v_a_1137_ = v_tail_1141_;
v_a_1138_ = v___x_1148_;
goto _start;
}
}
}
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_model___closed__0(void){
_start:
{
lean_object* v___x_1152_; 
v___x_1152_ = l_Array_instInhabited(lean_box(0));
return v___x_1152_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_model(lean_object* v_x_1155_){
_start:
{
lean_object* v_expected_1156_; lean_object* v_losses_1157_; lean_object* v_replies_1158_; lean_object* v_prices_1159_; lean_object* v_replyCount_1160_; lean_object* v___x_1161_; lean_object* v___x_1162_; lean_object* v___f_1163_; lean_object* v___f_1164_; lean_object* v___f_1165_; lean_object* v___x_1166_; lean_object* v___x_1167_; lean_object* v___y_1169_; lean_object* v___x_1179_; uint8_t v___x_1180_; 
v_expected_1156_ = lean_ctor_get(v_x_1155_, 0);
lean_inc_ref_n(v_expected_1156_, 2);
v_losses_1157_ = lean_ctor_get(v_x_1155_, 1);
lean_inc_ref_n(v_losses_1157_, 2);
v_replies_1158_ = lean_ctor_get(v_x_1155_, 2);
lean_inc_ref(v_replies_1158_);
v_prices_1159_ = lean_ctor_get(v_x_1155_, 3);
lean_inc_ref_n(v_prices_1159_, 2);
v_replyCount_1160_ = lean_ctor_get(v_x_1155_, 9);
lean_inc(v_replyCount_1160_);
lean_dec_ref(v_x_1155_);
v___x_1161_ = lean_unsigned_to_nat(0u);
v___x_1162_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_model___closed__0, &lp_agiBlueprint_F4TreeMain_model___closed__0_once, _init_lp_agiBlueprint_F4TreeMain_model___closed__0);
v___f_1163_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4TreeMain_model___lam__0___boxed), 2, 1);
lean_closure_set(v___f_1163_, 0, v_prices_1159_);
v___f_1164_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4TreeMain_model___lam__1___boxed), 6, 3);
lean_closure_set(v___f_1164_, 0, v___x_1162_);
lean_closure_set(v___f_1164_, 1, v_losses_1157_);
lean_closure_set(v___f_1164_, 2, v___x_1161_);
v___f_1165_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4TreeMain_model___lam__2___boxed), 6, 3);
lean_closure_set(v___f_1165_, 0, v___x_1162_);
lean_closure_set(v___f_1165_, 1, v_expected_1156_);
lean_closure_set(v___f_1165_, 2, v___x_1161_);
v___x_1166_ = lean_array_get_size(v_expected_1156_);
lean_dec_ref(v_expected_1156_);
v___x_1167_ = l_List_range(v___x_1166_);
v___x_1179_ = lean_array_get_size(v_losses_1157_);
v___x_1180_ = lean_nat_dec_lt(v___x_1161_, v___x_1179_);
if (v___x_1180_ == 0)
{
lean_object* v___x_1181_; 
lean_dec_ref(v_losses_1157_);
v___x_1181_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_model___closed__1));
v___y_1169_ = v___x_1181_;
goto v___jp_1168_;
}
else
{
lean_object* v___x_1182_; 
v___x_1182_ = lean_array_fget(v_losses_1157_, v___x_1161_);
lean_dec_ref(v_losses_1157_);
v___y_1169_ = v___x_1182_;
goto v___jp_1168_;
}
v___jp_1168_:
{
lean_object* v___x_1170_; lean_object* v___x_1171_; lean_object* v___f_1172_; lean_object* v___x_1173_; lean_object* v___x_1174_; lean_object* v___x_1175_; lean_object* v___x_1176_; lean_object* v___x_1177_; lean_object* v___x_1178_; 
v___x_1170_ = lean_array_get_size(v___y_1169_);
lean_dec_ref(v___y_1169_);
v___x_1171_ = lean_unsigned_to_nat(1u);
lean_inc(v_replyCount_1160_);
v___f_1172_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4TreeMain_model___lam__3___boxed), 7, 5);
lean_closure_set(v___f_1172_, 0, v_replyCount_1160_);
lean_closure_set(v___f_1172_, 1, v___x_1171_);
lean_closure_set(v___f_1172_, 2, v___x_1162_);
lean_closure_set(v___f_1172_, 3, v_replies_1158_);
lean_closure_set(v___f_1172_, 4, v___x_1161_);
v___x_1173_ = lean_nat_sub(v___x_1170_, v___x_1171_);
v___x_1174_ = l_List_range(v___x_1173_);
v___x_1175_ = lean_box(0);
v___x_1176_ = lp_agiBlueprint_List_mapTR_loop___at___00F4TreeMain_model_spec__0(v___x_1174_, v___x_1175_);
v___x_1177_ = lean_array_get_size(v_prices_1159_);
lean_dec_ref(v_prices_1159_);
v___x_1178_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v___x_1178_, 0, v___x_1167_);
lean_ctor_set(v___x_1178_, 1, v___x_1161_);
lean_ctor_set(v___x_1178_, 2, v___x_1176_);
lean_ctor_set(v___x_1178_, 3, v___f_1165_);
lean_ctor_set(v___x_1178_, 4, v___f_1164_);
lean_ctor_set(v___x_1178_, 5, v___x_1177_);
lean_ctor_set(v___x_1178_, 6, v___f_1163_);
lean_ctor_set(v___x_1178_, 7, v_replyCount_1160_);
lean_ctor_set(v___x_1178_, 8, v___f_1172_);
return v___x_1178_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Option_toJson___at___00F4TreeMain_evaluate_spec__5(lean_object* v_x_1183_){
_start:
{
if (lean_obj_tag(v_x_1183_) == 0)
{
lean_object* v___x_1184_; 
v___x_1184_ = lean_box(0);
return v___x_1184_;
}
else
{
lean_object* v_val_1185_; lean_object* v___x_1187_; uint8_t v_isShared_1188_; uint8_t v_isSharedCheck_1193_; 
v_val_1185_ = lean_ctor_get(v_x_1183_, 0);
v_isSharedCheck_1193_ = !lean_is_exclusive(v_x_1183_);
if (v_isSharedCheck_1193_ == 0)
{
v___x_1187_ = v_x_1183_;
v_isShared_1188_ = v_isSharedCheck_1193_;
goto v_resetjp_1186_;
}
else
{
lean_inc(v_val_1185_);
lean_dec(v_x_1183_);
v___x_1187_ = lean_box(0);
v_isShared_1188_ = v_isSharedCheck_1193_;
goto v_resetjp_1186_;
}
v_resetjp_1186_:
{
lean_object* v___x_1189_; lean_object* v___x_1191_; 
v___x_1189_ = l_Lean_JsonNumber_fromNat(v_val_1185_);
if (v_isShared_1188_ == 0)
{
lean_ctor_set_tag(v___x_1187_, 2);
lean_ctor_set(v___x_1187_, 0, v___x_1189_);
v___x_1191_ = v___x_1187_;
goto v_reusejp_1190_;
}
else
{
lean_object* v_reuseFailAlloc_1192_; 
v_reuseFailAlloc_1192_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1192_, 0, v___x_1189_);
v___x_1191_ = v_reuseFailAlloc_1192_;
goto v_reusejp_1190_;
}
v_reusejp_1190_:
{
return v___x_1191_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13___redArg___lam__0(lean_object* v_p_1194_, lean_object* v_x_1195_){
_start:
{
lean_object* v_eraseCap_1196_; lean_object* v___x_1197_; 
v_eraseCap_1196_ = lean_ctor_get(v_p_1194_, 4);
lean_inc(v_eraseCap_1196_);
v___x_1197_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1197_, 0, v_eraseCap_1196_);
return v___x_1197_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13___redArg___lam__0___boxed(lean_object* v_p_1198_, lean_object* v_x_1199_){
_start:
{
lean_object* v_res_1200_; 
v_res_1200_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13___redArg___lam__0(v_p_1198_, v_x_1199_);
lean_dec(v_x_1199_);
lean_dec_ref(v_p_1198_);
return v_res_1200_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13___redArg(lean_object* v_m_1201_, lean_object* v_p_1202_, lean_object* v_t_1203_, lean_object* v_x_1204_, lean_object* v_x_1205_){
_start:
{
if (lean_obj_tag(v_x_1205_) == 0)
{
lean_dec_ref(v_t_1203_);
lean_dec_ref(v_p_1202_);
lean_dec_ref(v_m_1201_);
return v_x_1204_;
}
else
{
lean_object* v_head_1206_; lean_object* v_tail_1207_; lean_object* v___f_1208_; lean_object* v___x_1209_; uint8_t v___x_1210_; 
v_head_1206_ = lean_ctor_get(v_x_1205_, 0);
lean_inc(v_head_1206_);
v_tail_1207_ = lean_ctor_get(v_x_1205_, 1);
lean_inc(v_tail_1207_);
lean_dec_ref_known(v_x_1205_, 2);
lean_inc_ref_n(v_p_1202_, 2);
v___f_1208_ = lean_alloc_closure((void*)(lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13___redArg___lam__0___boxed), 2, 1);
lean_closure_set(v___f_1208_, 0, v_p_1202_);
lean_inc_ref(v_t_1203_);
lean_inc_ref(v_m_1201_);
v___x_1209_ = lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg(v_m_1201_, v_p_1202_, v_head_1206_, v_t_1203_, v___f_1208_);
v___x_1210_ = lean_nat_dec_le(v_x_1204_, v___x_1209_);
if (v___x_1210_ == 0)
{
lean_dec(v___x_1209_);
v_x_1205_ = v_tail_1207_;
goto _start;
}
else
{
lean_dec(v_x_1204_);
v_x_1204_ = v___x_1209_;
v_x_1205_ = v_tail_1207_;
goto _start;
}
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___redArg(lean_object* v_m_1213_, lean_object* v_w_1214_, lean_object* v_epoch_1215_, lean_object* v_x_1216_){
_start:
{
if (lean_obj_tag(v_x_1216_) == 0)
{
uint8_t v___x_1217_; 
lean_dec(v_epoch_1215_);
lean_dec(v_w_1214_);
lean_dec_ref(v_m_1213_);
v___x_1217_ = 0;
return v___x_1217_;
}
else
{
lean_object* v_head_1218_; lean_object* v_snd_1219_; 
v_head_1218_ = lean_ctor_get(v_x_1216_, 0);
v_snd_1219_ = lean_ctor_get(v_head_1218_, 1);
if (lean_obj_tag(v_snd_1219_) == 0)
{
lean_object* v_tail_1220_; 
v_tail_1220_ = lean_ctor_get(v_x_1216_, 1);
lean_inc(v_tail_1220_);
lean_dec_ref_known(v_x_1216_, 2);
v_x_1216_ = v_tail_1220_;
goto _start;
}
else
{
lean_object* v_tail_1222_; lean_object* v_fst_1223_; lean_object* v_val_1224_; lean_object* v_expected_1225_; lean_object* v___x_1226_; uint8_t v___x_1227_; 
lean_inc_ref(v_snd_1219_);
lean_inc(v_head_1218_);
v_tail_1222_ = lean_ctor_get(v_x_1216_, 1);
lean_inc(v_tail_1222_);
lean_dec_ref_known(v_x_1216_, 2);
v_fst_1223_ = lean_ctor_get(v_head_1218_, 0);
lean_inc(v_fst_1223_);
lean_dec(v_head_1218_);
v_val_1224_ = lean_ctor_get(v_snd_1219_, 0);
lean_inc(v_val_1224_);
lean_dec_ref_known(v_snd_1219_, 1);
v_expected_1225_ = lean_ctor_get(v_m_1213_, 3);
lean_inc(v_expected_1225_);
lean_inc(v_epoch_1215_);
lean_inc(v_w_1214_);
v___x_1226_ = lean_apply_3(v_expected_1225_, v_w_1214_, v_epoch_1215_, v_fst_1223_);
v___x_1227_ = lean_nat_dec_eq(v_val_1224_, v___x_1226_);
lean_dec(v___x_1226_);
lean_dec(v_val_1224_);
if (v___x_1227_ == 0)
{
uint8_t v___x_1228_; 
lean_dec(v_tail_1222_);
lean_dec(v_epoch_1215_);
lean_dec(v_w_1214_);
lean_dec_ref(v_m_1213_);
v___x_1228_ = 1;
return v___x_1228_;
}
else
{
v_x_1216_ = v_tail_1222_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___redArg___boxed(lean_object* v_m_1230_, lean_object* v_w_1231_, lean_object* v_epoch_1232_, lean_object* v_x_1233_){
_start:
{
uint8_t v_res_1234_; lean_object* v_r_1235_; 
v_res_1234_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___redArg(v_m_1230_, v_w_1231_, v_epoch_1232_, v_x_1233_);
v_r_1235_ = lean_box(v_res_1234_);
return v_r_1235_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__5___redArg(lean_object* v_m_1236_, lean_object* v___x_1237_, lean_object* v_w_1238_, lean_object* v_a_1239_, lean_object* v_a_1240_){
_start:
{
if (lean_obj_tag(v_a_1239_) == 0)
{
lean_object* v___x_1241_; 
lean_dec(v_w_1238_);
lean_dec(v___x_1237_);
lean_dec_ref(v_m_1236_);
v___x_1241_ = l_List_reverse___redArg(v_a_1240_);
return v___x_1241_;
}
else
{
lean_object* v_head_1242_; lean_object* v_tail_1243_; lean_object* v___x_1245_; uint8_t v_isShared_1246_; uint8_t v_isSharedCheck_1253_; 
v_head_1242_ = lean_ctor_get(v_a_1239_, 0);
v_tail_1243_ = lean_ctor_get(v_a_1239_, 1);
v_isSharedCheck_1253_ = !lean_is_exclusive(v_a_1239_);
if (v_isSharedCheck_1253_ == 0)
{
v___x_1245_ = v_a_1239_;
v_isShared_1246_ = v_isSharedCheck_1253_;
goto v_resetjp_1244_;
}
else
{
lean_inc(v_tail_1243_);
lean_inc(v_head_1242_);
lean_dec(v_a_1239_);
v___x_1245_ = lean_box(0);
v_isShared_1246_ = v_isSharedCheck_1253_;
goto v_resetjp_1244_;
}
v_resetjp_1244_:
{
uint8_t v___x_1247_; 
lean_inc(v_head_1242_);
lean_inc(v___x_1237_);
lean_inc(v_w_1238_);
lean_inc_ref(v_m_1236_);
v___x_1247_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___redArg(v_m_1236_, v_w_1238_, v___x_1237_, v_head_1242_);
if (v___x_1247_ == 0)
{
lean_del_object(v___x_1245_);
lean_dec(v_head_1242_);
v_a_1239_ = v_tail_1243_;
goto _start;
}
else
{
lean_object* v___x_1250_; 
if (v_isShared_1246_ == 0)
{
lean_ctor_set(v___x_1245_, 1, v_a_1240_);
v___x_1250_ = v___x_1245_;
goto v_reusejp_1249_;
}
else
{
lean_object* v_reuseFailAlloc_1252_; 
v_reuseFailAlloc_1252_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1252_, 0, v_head_1242_);
lean_ctor_set(v_reuseFailAlloc_1252_, 1, v_a_1240_);
v___x_1250_ = v_reuseFailAlloc_1252_;
goto v_reusejp_1249_;
}
v_reusejp_1249_:
{
v_a_1239_ = v_tail_1243_;
v_a_1240_ = v___x_1250_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2___redArg(lean_object* v_m_1254_, lean_object* v_p_1255_, lean_object* v_w_1256_){
_start:
{
lean_object* v_epoch_1257_; lean_object* v_groups_1258_; lean_object* v___x_1259_; lean_object* v___x_1260_; lean_object* v___x_1261_; 
v_epoch_1257_ = lean_ctor_get(v_p_1255_, 0);
lean_inc(v_epoch_1257_);
v_groups_1258_ = lean_ctor_get(v_p_1255_, 2);
lean_inc(v_groups_1258_);
lean_dec_ref(v_p_1255_);
v___x_1259_ = lean_box(0);
v___x_1260_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__5___redArg(v_m_1254_, v_epoch_1257_, v_w_1256_, v_groups_1258_, v___x_1259_);
v___x_1261_ = l_List_lengthTR___redArg(v___x_1260_);
lean_dec(v___x_1260_);
return v___x_1261_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__3___redArg(lean_object* v_m_1262_, lean_object* v_p_1263_, lean_object* v_a_1264_, lean_object* v_a_1265_){
_start:
{
if (lean_obj_tag(v_a_1264_) == 0)
{
lean_object* v___x_1266_; 
lean_dec_ref(v_p_1263_);
lean_dec_ref(v_m_1262_);
v___x_1266_ = l_List_reverse___redArg(v_a_1265_);
return v___x_1266_;
}
else
{
lean_object* v_head_1267_; lean_object* v_tail_1268_; lean_object* v___x_1270_; uint8_t v_isShared_1271_; uint8_t v_isSharedCheck_1280_; 
v_head_1267_ = lean_ctor_get(v_a_1264_, 0);
v_tail_1268_ = lean_ctor_get(v_a_1264_, 1);
v_isSharedCheck_1280_ = !lean_is_exclusive(v_a_1264_);
if (v_isSharedCheck_1280_ == 0)
{
v___x_1270_ = v_a_1264_;
v_isShared_1271_ = v_isSharedCheck_1280_;
goto v_resetjp_1269_;
}
else
{
lean_inc(v_tail_1268_);
lean_inc(v_head_1267_);
lean_dec(v_a_1264_);
v___x_1270_ = lean_box(0);
v_isShared_1271_ = v_isSharedCheck_1280_;
goto v_resetjp_1269_;
}
v_resetjp_1269_:
{
lean_object* v_faultCap_1272_; lean_object* v___x_1273_; uint8_t v___x_1274_; 
v_faultCap_1272_ = lean_ctor_get(v_p_1263_, 3);
lean_inc(v_head_1267_);
lean_inc_ref(v_p_1263_);
lean_inc_ref(v_m_1262_);
v___x_1273_ = lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2___redArg(v_m_1262_, v_p_1263_, v_head_1267_);
v___x_1274_ = lean_nat_dec_le(v___x_1273_, v_faultCap_1272_);
lean_dec(v___x_1273_);
if (v___x_1274_ == 0)
{
lean_del_object(v___x_1270_);
lean_dec(v_head_1267_);
v_a_1264_ = v_tail_1268_;
goto _start;
}
else
{
lean_object* v___x_1277_; 
if (v_isShared_1271_ == 0)
{
lean_ctor_set(v___x_1270_, 1, v_a_1265_);
v___x_1277_ = v___x_1270_;
goto v_reusejp_1276_;
}
else
{
lean_object* v_reuseFailAlloc_1279_; 
v_reuseFailAlloc_1279_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1279_, 0, v_head_1267_);
lean_ctor_set(v_reuseFailAlloc_1279_, 1, v_a_1265_);
v___x_1277_ = v_reuseFailAlloc_1279_;
goto v_reusejp_1276_;
}
v_reusejp_1276_:
{
v_a_1264_ = v_tail_1268_;
v_a_1265_ = v___x_1277_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2___redArg(lean_object* v_m_1281_, lean_object* v_p_1282_){
_start:
{
lean_object* v_worlds_1283_; lean_object* v___x_1284_; lean_object* v___x_1285_; 
v_worlds_1283_ = lean_ctor_get(v_m_1281_, 0);
lean_inc(v_worlds_1283_);
v___x_1284_ = lean_box(0);
v___x_1285_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__3___redArg(v_m_1281_, v_p_1282_, v_worlds_1283_, v___x_1284_);
return v___x_1285_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8___redArg(lean_object* v_m_1286_, lean_object* v_p_1287_, lean_object* v_t_1288_){
_start:
{
lean_object* v___x_1289_; lean_object* v___x_1290_; lean_object* v___x_1291_; 
v___x_1289_ = lean_unsigned_to_nat(0u);
lean_inc_ref(v_p_1287_);
lean_inc_ref(v_m_1286_);
v___x_1290_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2___redArg(v_m_1286_, v_p_1287_);
v___x_1291_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13___redArg(v_m_1286_, v_p_1287_, v_t_1288_, v___x_1289_, v___x_1290_);
return v___x_1291_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__12(lean_object* v_x_1292_, lean_object* v_as_1293_, size_t v_i_1294_, size_t v_stop_1295_){
_start:
{
uint8_t v___x_1296_; 
v___x_1296_ = lean_usize_dec_eq(v_i_1294_, v_stop_1295_);
if (v___x_1296_ == 0)
{
lean_object* v_replyCount_1297_; lean_object* v___x_1298_; uint8_t v___x_1299_; 
v_replyCount_1297_ = lean_ctor_get(v_x_1292_, 9);
v___x_1298_ = lean_array_uget_borrowed(v_as_1293_, v_i_1294_);
v___x_1299_ = lean_nat_dec_lt(v_replyCount_1297_, v___x_1298_);
if (v___x_1299_ == 0)
{
size_t v___x_1300_; size_t v___x_1301_; 
v___x_1300_ = ((size_t)1ULL);
v___x_1301_ = lean_usize_add(v_i_1294_, v___x_1300_);
v_i_1294_ = v___x_1301_;
goto _start;
}
else
{
return v___x_1299_;
}
}
else
{
uint8_t v___x_1303_; 
v___x_1303_ = 0;
return v___x_1303_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__12___boxed(lean_object* v_x_1304_, lean_object* v_as_1305_, lean_object* v_i_1306_, lean_object* v_stop_1307_){
_start:
{
size_t v_i_boxed_1308_; size_t v_stop_boxed_1309_; uint8_t v_res_1310_; lean_object* v_r_1311_; 
v_i_boxed_1308_ = lean_unbox_usize(v_i_1306_);
lean_dec(v_i_1306_);
v_stop_boxed_1309_ = lean_unbox_usize(v_stop_1307_);
lean_dec(v_stop_1307_);
v_res_1310_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__12(v_x_1304_, v_as_1305_, v_i_boxed_1308_, v_stop_boxed_1309_);
lean_dec_ref(v_as_1305_);
lean_dec_ref(v_x_1304_);
v_r_1311_ = lean_box(v_res_1310_);
return v_r_1311_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__13(lean_object* v_x_1312_, lean_object* v___x_1313_, lean_object* v_n_1314_, uint8_t v___y_1315_, lean_object* v_as_1316_, size_t v_i_1317_, size_t v_stop_1318_){
_start:
{
uint8_t v___x_1319_; 
v___x_1319_ = lean_usize_dec_eq(v_i_1317_, v_stop_1318_);
if (v___x_1319_ == 0)
{
lean_object* v_prices_1320_; uint8_t v___x_1321_; uint8_t v___y_1323_; lean_object* v___x_1327_; lean_object* v___x_1328_; lean_object* v___x_1329_; uint8_t v___x_1330_; 
v_prices_1320_ = lean_ctor_get(v_x_1312_, 3);
v___x_1321_ = 1;
v___x_1327_ = lean_array_uget_borrowed(v_as_1316_, v_i_1317_);
v___x_1328_ = lean_array_get_size(v___x_1327_);
v___x_1329_ = lean_array_get_size(v_prices_1320_);
v___x_1330_ = lean_nat_dec_eq(v___x_1328_, v___x_1329_);
if (v___x_1330_ == 0)
{
uint8_t v___x_1331_; 
v___x_1331_ = lean_nat_dec_eq(v___x_1313_, v_n_1314_);
v___y_1323_ = v___x_1331_;
goto v___jp_1322_;
}
else
{
lean_object* v___x_1332_; uint8_t v___x_1333_; 
v___x_1332_ = lean_unsigned_to_nat(0u);
v___x_1333_ = lean_nat_dec_lt(v___x_1332_, v___x_1328_);
if (v___x_1333_ == 0)
{
v___y_1323_ = v___y_1315_;
goto v___jp_1322_;
}
else
{
if (v___x_1333_ == 0)
{
v___y_1323_ = v___y_1315_;
goto v___jp_1322_;
}
else
{
size_t v___x_1334_; size_t v___x_1335_; uint8_t v___x_1336_; 
v___x_1334_ = ((size_t)0ULL);
v___x_1335_ = lean_usize_of_nat(v___x_1328_);
v___x_1336_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__12(v_x_1312_, v___x_1327_, v___x_1334_, v___x_1335_);
v___y_1323_ = v___x_1336_;
goto v___jp_1322_;
}
}
}
v___jp_1322_:
{
if (v___y_1323_ == 0)
{
size_t v___x_1324_; size_t v___x_1325_; 
v___x_1324_ = ((size_t)1ULL);
v___x_1325_ = lean_usize_add(v_i_1317_, v___x_1324_);
v_i_1317_ = v___x_1325_;
goto _start;
}
else
{
return v___x_1321_;
}
}
}
else
{
uint8_t v___x_1337_; 
v___x_1337_ = 0;
return v___x_1337_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__13___boxed(lean_object* v_x_1338_, lean_object* v___x_1339_, lean_object* v_n_1340_, lean_object* v___y_1341_, lean_object* v_as_1342_, lean_object* v_i_1343_, lean_object* v_stop_1344_){
_start:
{
uint8_t v___y_4092__boxed_1345_; size_t v_i_boxed_1346_; size_t v_stop_boxed_1347_; uint8_t v_res_1348_; lean_object* v_r_1349_; 
v___y_4092__boxed_1345_ = lean_unbox(v___y_1341_);
v_i_boxed_1346_ = lean_unbox_usize(v_i_1343_);
lean_dec(v_i_1343_);
v_stop_boxed_1347_ = lean_unbox_usize(v_stop_1344_);
lean_dec(v_stop_1344_);
v_res_1348_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__13(v_x_1338_, v___x_1339_, v_n_1340_, v___y_4092__boxed_1345_, v_as_1342_, v_i_boxed_1346_, v_stop_boxed_1347_);
lean_dec_ref(v_as_1342_);
lean_dec(v_n_1340_);
lean_dec(v___x_1339_);
lean_dec_ref(v_x_1338_);
v_r_1349_ = lean_box(v_res_1348_);
return v_r_1349_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7_spec__11_spec__15(size_t v_sz_1350_, size_t v_i_1351_, lean_object* v_bs_1352_){
_start:
{
uint8_t v___x_1353_; 
v___x_1353_ = lean_usize_dec_lt(v_i_1351_, v_sz_1350_);
if (v___x_1353_ == 0)
{
return v_bs_1352_;
}
else
{
lean_object* v_v_1354_; lean_object* v___x_1355_; lean_object* v_bs_x27_1356_; lean_object* v___x_1357_; lean_object* v___x_1358_; size_t v___x_1359_; size_t v___x_1360_; lean_object* v___x_1361_; 
v_v_1354_ = lean_array_uget(v_bs_1352_, v_i_1351_);
v___x_1355_ = lean_unsigned_to_nat(0u);
v_bs_x27_1356_ = lean_array_uset(v_bs_1352_, v_i_1351_, v___x_1355_);
v___x_1357_ = l_Lean_JsonNumber_fromNat(v_v_1354_);
v___x_1358_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_1358_, 0, v___x_1357_);
v___x_1359_ = ((size_t)1ULL);
v___x_1360_ = lean_usize_add(v_i_1351_, v___x_1359_);
v___x_1361_ = lean_array_uset(v_bs_x27_1356_, v_i_1351_, v___x_1358_);
v_i_1351_ = v___x_1360_;
v_bs_1352_ = v___x_1361_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7_spec__11_spec__15___boxed(lean_object* v_sz_1363_, lean_object* v_i_1364_, lean_object* v_bs_1365_){
_start:
{
size_t v_sz_boxed_1366_; size_t v_i_boxed_1367_; lean_object* v_res_1368_; 
v_sz_boxed_1366_ = lean_unbox_usize(v_sz_1363_);
lean_dec(v_sz_1363_);
v_i_boxed_1367_ = lean_unbox_usize(v_i_1364_);
lean_dec(v_i_1364_);
v_res_1368_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7_spec__11_spec__15(v_sz_boxed_1366_, v_i_boxed_1367_, v_bs_1365_);
return v_res_1368_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_toJson___at___00Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7_spec__11(lean_object* v_a_1369_){
_start:
{
size_t v_sz_1370_; size_t v___x_1371_; lean_object* v___x_1372_; lean_object* v___x_1373_; 
v_sz_1370_ = lean_array_size(v_a_1369_);
v___x_1371_ = ((size_t)0ULL);
v___x_1372_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7_spec__11_spec__15(v_sz_1370_, v___x_1371_, v_a_1369_);
v___x_1373_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_1373_, 0, v___x_1372_);
return v___x_1373_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7(lean_object* v_a_1374_){
_start:
{
lean_object* v___x_1375_; lean_object* v___x_1376_; 
v___x_1375_ = lean_array_mk(v_a_1374_);
v___x_1376_ = lp_agiBlueprint_Lean_Array_toJson___at___00Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7_spec__11(v___x_1375_);
return v___x_1376_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9___redArg___lam__0(lean_object* v_p_1377_, lean_object* v_m_1378_, lean_object* v_q_1379_, lean_object* v_r_1380_){
_start:
{
lean_object* v_goal_1381_; lean_object* v___x_1382_; lean_object* v_ws_1383_; lean_object* v___x_1384_; lean_object* v___x_1385_; 
v_goal_1381_ = lean_ctor_get(v_p_1377_, 1);
lean_inc_n(v_goal_1381_, 2);
lean_inc_ref_n(v_m_1378_, 3);
v___x_1382_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2___redArg(v_m_1378_, v_p_1377_);
v_ws_1383_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_1378_, v___x_1382_, v_q_1379_, v_r_1380_);
lean_inc(v_ws_1383_);
v___x_1384_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_1378_, v_goal_1381_, v_ws_1383_);
v___x_1385_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_1378_, v_goal_1381_, v_ws_1383_, v___x_1384_);
return v___x_1385_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9___redArg___lam__0___boxed(lean_object* v_p_1386_, lean_object* v_m_1387_, lean_object* v_q_1388_, lean_object* v_r_1389_){
_start:
{
lean_object* v_res_1390_; 
v_res_1390_ = lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9___redArg___lam__0(v_p_1386_, v_m_1387_, v_q_1388_, v_r_1389_);
lean_dec(v_r_1389_);
return v_res_1390_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9___redArg(lean_object* v_m_1391_, lean_object* v_p_1392_, lean_object* v_q_1393_){
_start:
{
lean_object* v_replyCount_1394_; lean_object* v___f_1395_; lean_object* v___x_1396_; lean_object* v___x_1397_; lean_object* v___x_1398_; lean_object* v___x_1399_; lean_object* v___x_1400_; 
v_replyCount_1394_ = lean_ctor_get(v_m_1391_, 7);
lean_inc(v_replyCount_1394_);
v___f_1395_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9___redArg___lam__0___boxed), 4, 3);
lean_closure_set(v___f_1395_, 0, v_p_1392_);
lean_closure_set(v___f_1395_, 1, v_m_1391_);
lean_closure_set(v___f_1395_, 2, v_q_1393_);
v___x_1396_ = lean_unsigned_to_nat(0u);
v___x_1397_ = lean_unsigned_to_nat(1u);
v___x_1398_ = lean_nat_add(v_replyCount_1394_, v___x_1397_);
lean_dec(v_replyCount_1394_);
v___x_1399_ = l_List_ofFn___redArg(v___x_1398_, v___f_1395_);
v___x_1400_ = l_List_foldl___at___00List_max_x3f___at___00Std_Sat_CNF_Clause_maxLiteral_spec__1_spec__1(v___x_1396_, v___x_1399_);
lean_dec(v___x_1399_);
return v___x_1400_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5___redArg(lean_object* v_m_1401_, lean_object* v_p_1402_, lean_object* v_q_1403_){
_start:
{
lean_object* v___x_1404_; lean_object* v___x_1405_; lean_object* v___x_1406_; 
lean_inc(v_q_1403_);
lean_inc_ref(v_m_1401_);
v___x_1404_ = lp_agiBlueprint_F4Grounding_reserve___redArg(v_m_1401_, v_p_1402_, v_q_1403_);
v___x_1405_ = lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9___redArg(v_m_1401_, v_p_1402_, v_q_1403_);
v___x_1406_ = lean_nat_add(v___x_1404_, v___x_1405_);
lean_dec(v___x_1405_);
lean_dec(v___x_1404_);
return v___x_1406_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4TreeMain_evaluate_spec__6___redArg(lean_object* v_m_1407_, lean_object* v_p_1408_){
_start:
{
lean_object* v_goal_1409_; lean_object* v___x_1410_; lean_object* v___x_1411_; lean_object* v___x_1412_; 
v_goal_1409_ = lean_ctor_get(v_p_1408_, 1);
lean_inc_n(v_goal_1409_, 2);
lean_inc_ref_n(v_m_1407_, 2);
v___x_1410_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2___redArg(v_m_1407_, v_p_1408_);
lean_inc(v___x_1410_);
v___x_1411_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_1407_, v_goal_1409_, v___x_1410_);
v___x_1412_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_1407_, v_goal_1409_, v___x_1410_, v___x_1411_);
return v___x_1412_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4TreeMain_evaluate_spec__4___redArg(lean_object* v_m_1413_, lean_object* v_p_1414_, lean_object* v_x_1415_){
_start:
{
if (lean_obj_tag(v_x_1415_) == 0)
{
lean_object* v___x_1416_; 
v___x_1416_ = lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4TreeMain_evaluate_spec__6___redArg(v_m_1413_, v_p_1414_);
return v___x_1416_;
}
else
{
lean_object* v_val_1417_; lean_object* v___x_1418_; 
v_val_1417_ = lean_ctor_get(v_x_1415_, 0);
lean_inc(v_val_1417_);
lean_dec_ref_known(v_x_1415_, 1);
v___x_1418_ = lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5___redArg(v_m_1413_, v_p_1414_, v_val_1417_);
return v___x_1418_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__6___redArg(lean_object* v_m_1419_, lean_object* v_p_1420_, lean_object* v_x_1421_, lean_object* v_x_1422_){
_start:
{
if (lean_obj_tag(v_x_1422_) == 0)
{
lean_dec_ref(v_p_1420_);
lean_dec_ref(v_m_1419_);
return v_x_1421_;
}
else
{
lean_object* v_head_1423_; lean_object* v_tail_1424_; lean_object* v___x_1425_; lean_object* v___x_1426_; uint8_t v___x_1427_; 
v_head_1423_ = lean_ctor_get(v_x_1422_, 0);
lean_inc_n(v_head_1423_, 2);
v_tail_1424_ = lean_ctor_get(v_x_1422_, 1);
lean_inc(v_tail_1424_);
lean_dec_ref_known(v_x_1422_, 2);
lean_inc_ref_n(v_p_1420_, 2);
lean_inc_ref_n(v_m_1419_, 2);
v___x_1425_ = lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5___redArg(v_m_1419_, v_p_1420_, v_head_1423_);
lean_inc(v_x_1421_);
v___x_1426_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4TreeMain_evaluate_spec__4___redArg(v_m_1419_, v_p_1420_, v_x_1421_);
v___x_1427_ = lean_nat_dec_lt(v___x_1425_, v___x_1426_);
lean_dec(v___x_1426_);
lean_dec(v___x_1425_);
if (v___x_1427_ == 0)
{
lean_dec(v_head_1423_);
v_x_1422_ = v_tail_1424_;
goto _start;
}
else
{
lean_object* v___x_1429_; 
lean_dec(v_x_1421_);
v___x_1429_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1429_, 0, v_head_1423_);
v_x_1421_ = v___x_1429_;
v_x_1422_ = v_tail_1424_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___redArg(lean_object* v_m_1431_, lean_object* v_p_1432_, lean_object* v_budget_1433_){
_start:
{
lean_object* v___x_1434_; lean_object* v___x_1435_; lean_object* v___x_1436_; 
v___x_1434_ = lean_box(0);
lean_inc_ref(v_m_1431_);
v___x_1435_ = lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(v_m_1431_, v_p_1432_, v_budget_1433_);
v___x_1436_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__6___redArg(v_m_1431_, v_p_1432_, v___x_1434_, v___x_1435_);
return v___x_1436_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___redArg___boxed(lean_object* v_m_1437_, lean_object* v_p_1438_, lean_object* v_budget_1439_){
_start:
{
lean_object* v_res_1440_; 
v_res_1440_ = lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___redArg(v_m_1437_, v_p_1438_, v_budget_1439_);
lean_dec(v_budget_1439_);
return v_res_1440_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg___lam__0(lean_object* v_m_1441_, lean_object* v_ws_1442_, lean_object* v_val_1443_, lean_object* v_goal_1444_, lean_object* v_r_1445_){
_start:
{
lean_object* v___x_1446_; lean_object* v___x_1447_; 
lean_inc_ref(v_m_1441_);
v___x_1446_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_1441_, v_ws_1442_, v_val_1443_, v_r_1445_);
v___x_1447_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_1441_, v_goal_1444_, v___x_1446_);
return v___x_1447_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg___lam__0___boxed(lean_object* v_m_1448_, lean_object* v_ws_1449_, lean_object* v_val_1450_, lean_object* v_goal_1451_, lean_object* v_r_1452_){
_start:
{
lean_object* v_res_1453_; 
v_res_1453_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg___lam__0(v_m_1448_, v_ws_1449_, v_val_1450_, v_goal_1451_, v_r_1452_);
lean_dec(v_r_1452_);
return v_res_1453_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg(lean_object* v_m_1454_, lean_object* v_p_1455_, lean_object* v_b_1456_){
_start:
{
lean_object* v_goal_1457_; lean_object* v_eraseCap_1458_; lean_object* v_ws_1459_; lean_object* v_fallback_1460_; lean_object* v___x_1461_; 
v_goal_1457_ = lean_ctor_get(v_p_1455_, 1);
lean_inc_n(v_goal_1457_, 2);
v_eraseCap_1458_ = lean_ctor_get(v_p_1455_, 4);
lean_inc(v_eraseCap_1458_);
lean_inc_ref(v_p_1455_);
lean_inc_ref_n(v_m_1454_, 3);
v_ws_1459_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2___redArg(v_m_1454_, v_p_1455_);
lean_inc(v_ws_1459_);
v_fallback_1460_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_1454_, v_goal_1457_, v_ws_1459_);
v___x_1461_ = lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___redArg(v_m_1454_, v_p_1455_, v_b_1456_);
if (lean_obj_tag(v___x_1461_) == 0)
{
lean_object* v___x_1462_; 
lean_dec(v_ws_1459_);
lean_dec(v_eraseCap_1458_);
lean_dec(v_goal_1457_);
lean_dec_ref(v_m_1454_);
v___x_1462_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1462_, 0, v_fallback_1460_);
return v___x_1462_;
}
else
{
lean_object* v_val_1463_; lean_object* v___f_1464_; lean_object* v___x_1465_; lean_object* v___x_1466_; lean_object* v___x_1467_; 
v_val_1463_ = lean_ctor_get(v___x_1461_, 0);
lean_inc_n(v_val_1463_, 2);
lean_dec_ref_known(v___x_1461_, 1);
v___f_1464_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg___lam__0___boxed), 5, 4);
lean_closure_set(v___f_1464_, 0, v_m_1454_);
lean_closure_set(v___f_1464_, 1, v_ws_1459_);
lean_closure_set(v___f_1464_, 2, v_val_1463_);
lean_closure_set(v___f_1464_, 3, v_goal_1457_);
v___x_1465_ = lean_unsigned_to_nat(1u);
v___x_1466_ = lean_nat_add(v_eraseCap_1458_, v___x_1465_);
lean_dec(v_eraseCap_1458_);
v___x_1467_ = lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg(v_val_1463_, v_fallback_1460_, v___f_1464_, v___x_1466_);
lean_dec(v___x_1466_);
return v___x_1467_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg___boxed(lean_object* v_m_1468_, lean_object* v_p_1469_, lean_object* v_b_1470_){
_start:
{
lean_object* v_res_1471_; 
v_res_1471_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg(v_m_1468_, v_p_1469_, v_b_1470_);
lean_dec(v_b_1470_);
return v_res_1471_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__0(lean_object* v_sensors_1472_, lean_object* v_x_1473_){
_start:
{
if (lean_obj_tag(v_x_1473_) == 0)
{
uint8_t v___x_1474_; 
v___x_1474_ = 0;
return v___x_1474_;
}
else
{
lean_object* v_head_1475_; lean_object* v_tail_1476_; lean_object* v_fst_1477_; uint8_t v___x_1478_; 
v_head_1475_ = lean_ctor_get(v_x_1473_, 0);
v_tail_1476_ = lean_ctor_get(v_x_1473_, 1);
v_fst_1477_ = lean_ctor_get(v_head_1475_, 0);
v___x_1478_ = lean_nat_dec_le(v_sensors_1472_, v_fst_1477_);
if (v___x_1478_ == 0)
{
v_x_1473_ = v_tail_1476_;
goto _start;
}
else
{
return v___x_1478_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__0___boxed(lean_object* v_sensors_1480_, lean_object* v_x_1481_){
_start:
{
uint8_t v_res_1482_; lean_object* v_r_1483_; 
v_res_1482_ = lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__0(v_sensors_1480_, v_x_1481_);
lean_dec(v_x_1481_);
lean_dec(v_sensors_1480_);
v_r_1483_ = lean_box(v_res_1482_);
return v_r_1483_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__1(lean_object* v_sensors_1484_, lean_object* v_x_1485_){
_start:
{
if (lean_obj_tag(v_x_1485_) == 0)
{
uint8_t v___x_1486_; 
v___x_1486_ = 0;
return v___x_1486_;
}
else
{
lean_object* v_head_1487_; lean_object* v_tail_1488_; uint8_t v___x_1489_; 
v_head_1487_ = lean_ctor_get(v_x_1485_, 0);
v_tail_1488_ = lean_ctor_get(v_x_1485_, 1);
v___x_1489_ = lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__0(v_sensors_1484_, v_head_1487_);
if (v___x_1489_ == 0)
{
v_x_1485_ = v_tail_1488_;
goto _start;
}
else
{
return v___x_1489_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__1___boxed(lean_object* v_sensors_1491_, lean_object* v_x_1492_){
_start:
{
uint8_t v_res_1493_; lean_object* v_r_1494_; 
v_res_1493_ = lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__1(v_sensors_1491_, v_x_1492_);
lean_dec(v_x_1492_);
lean_dec(v_sensors_1491_);
v_r_1494_ = lean_box(v_res_1493_);
return v_r_1494_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23___redArg(lean_object* v_a_1495_, lean_object* v_x_1496_){
_start:
{
if (lean_obj_tag(v_x_1496_) == 0)
{
uint8_t v___x_1497_; 
v___x_1497_ = 0;
return v___x_1497_;
}
else
{
lean_object* v_head_1498_; lean_object* v_tail_1499_; uint8_t v___x_1500_; 
v_head_1498_ = lean_ctor_get(v_x_1496_, 0);
v_tail_1499_ = lean_ctor_get(v_x_1496_, 1);
v___x_1500_ = lean_nat_dec_eq(v_a_1495_, v_head_1498_);
if (v___x_1500_ == 0)
{
v_x_1496_ = v_tail_1499_;
goto _start;
}
else
{
return v___x_1500_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23___redArg___boxed(lean_object* v_a_1502_, lean_object* v_x_1503_){
_start:
{
uint8_t v_res_1504_; lean_object* v_r_1505_; 
v_res_1504_ = lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23___redArg(v_a_1502_, v_x_1503_);
lean_dec(v_x_1503_);
lean_dec(v_a_1502_);
v_r_1505_ = lean_box(v_res_1504_);
return v_r_1505_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17___redArg(lean_object* v_m_1506_, lean_object* v_p_1507_, lean_object* v_x_1508_, lean_object* v_x_1509_, lean_object* v_x_1510_){
_start:
{
if (lean_obj_tag(v_x_1508_) == 0)
{
lean_object* v_a_1511_; lean_object* v___x_1512_; uint8_t v___x_1513_; 
v_a_1511_ = lean_ctor_get(v_x_1508_, 0);
lean_inc(v_a_1511_);
lean_dec_ref_known(v_x_1508_, 1);
v___x_1512_ = lp_agiBlueprint_F4Grounding_actions___redArg(v_m_1506_);
lean_dec_ref(v_m_1506_);
v___x_1513_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_a_1511_, v___x_1512_);
lean_dec(v___x_1512_);
lean_dec(v_a_1511_);
return v___x_1513_;
}
else
{
lean_object* v_q_1514_; lean_object* v_next_1515_; lean_object* v_queryPrice_1516_; lean_object* v_replyCount_1517_; uint8_t v___y_1519_; lean_object* v___x_1524_; uint8_t v___x_1525_; 
v_q_1514_ = lean_ctor_get(v_x_1508_, 0);
lean_inc(v_q_1514_);
v_next_1515_ = lean_ctor_get(v_x_1508_, 1);
lean_inc_ref(v_next_1515_);
lean_dec_ref_known(v_x_1508_, 2);
v_queryPrice_1516_ = lean_ctor_get(v_m_1506_, 6);
v_replyCount_1517_ = lean_ctor_get(v_m_1506_, 7);
lean_inc_ref(v_m_1506_);
v___x_1524_ = lp_agiBlueprint_F4Grounding_legalQueries___redArg(v_m_1506_, v_p_1507_);
v___x_1525_ = lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23___redArg(v_q_1514_, v___x_1524_);
lean_dec(v___x_1524_);
if (v___x_1525_ == 0)
{
v___y_1519_ = v___x_1525_;
goto v___jp_1518_;
}
else
{
lean_object* v___x_1526_; uint8_t v___x_1527_; 
lean_inc_ref(v_queryPrice_1516_);
lean_inc(v_q_1514_);
v___x_1526_ = lean_apply_1(v_queryPrice_1516_, v_q_1514_);
v___x_1527_ = lean_nat_dec_le(v___x_1526_, v_x_1509_);
lean_dec(v___x_1526_);
v___y_1519_ = v___x_1527_;
goto v___jp_1518_;
}
v___jp_1518_:
{
if (v___y_1519_ == 0)
{
lean_dec_ref(v_next_1515_);
lean_dec(v_q_1514_);
lean_dec_ref(v_m_1506_);
return v___y_1519_;
}
else
{
lean_object* v___x_1520_; uint8_t v___x_1521_; 
v___x_1520_ = lean_unsigned_to_nat(0u);
v___x_1521_ = lean_nat_dec_lt(v___x_1520_, v_x_1510_);
if (v___x_1521_ == 0)
{
lean_dec_ref(v_next_1515_);
lean_dec(v_q_1514_);
lean_dec_ref(v_m_1506_);
return v___x_1521_;
}
else
{
lean_object* v___x_1522_; uint8_t v___x_1523_; 
v___x_1522_ = lp_agiBlueprint_F4Grounding_Adaptive_branches(v_replyCount_1517_);
v___x_1523_ = lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22___redArg(v_next_1515_, v_m_1506_, v_q_1514_, v_x_1509_, v_x_1510_, v_p_1507_, v___x_1522_);
return v___x_1523_;
}
}
}
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22___redArg(lean_object* v_next_1528_, lean_object* v_m_1529_, lean_object* v_q_1530_, lean_object* v_x_1531_, lean_object* v_x_1532_, lean_object* v_p_1533_, lean_object* v_x_1534_){
_start:
{
if (lean_obj_tag(v_x_1534_) == 0)
{
uint8_t v___x_1535_; 
lean_dec(v_q_1530_);
lean_dec_ref(v_m_1529_);
lean_dec_ref(v_next_1528_);
v___x_1535_ = 1;
return v___x_1535_;
}
else
{
lean_object* v_head_1536_; lean_object* v_tail_1537_; lean_object* v_queryPrice_1538_; lean_object* v___x_1539_; lean_object* v___x_1540_; lean_object* v___x_1541_; lean_object* v___x_1542_; lean_object* v___x_1543_; uint8_t v___x_1544_; 
v_head_1536_ = lean_ctor_get(v_x_1534_, 0);
lean_inc(v_head_1536_);
v_tail_1537_ = lean_ctor_get(v_x_1534_, 1);
lean_inc(v_tail_1537_);
lean_dec_ref_known(v_x_1534_, 2);
v_queryPrice_1538_ = lean_ctor_get(v_m_1529_, 6);
lean_inc_ref(v_next_1528_);
v___x_1539_ = lean_apply_1(v_next_1528_, v_head_1536_);
lean_inc_ref(v_queryPrice_1538_);
lean_inc(v_q_1530_);
v___x_1540_ = lean_apply_1(v_queryPrice_1538_, v_q_1530_);
v___x_1541_ = lean_nat_sub(v_x_1531_, v___x_1540_);
lean_dec(v___x_1540_);
v___x_1542_ = lean_unsigned_to_nat(1u);
v___x_1543_ = lean_nat_sub(v_x_1532_, v___x_1542_);
lean_inc_ref(v_m_1529_);
v___x_1544_ = lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17___redArg(v_m_1529_, v_p_1533_, v___x_1539_, v___x_1541_, v___x_1543_);
lean_dec(v___x_1543_);
lean_dec(v___x_1541_);
if (v___x_1544_ == 0)
{
lean_dec(v_tail_1537_);
lean_dec(v_q_1530_);
lean_dec_ref(v_m_1529_);
lean_dec_ref(v_next_1528_);
return v___x_1544_;
}
else
{
v_x_1534_ = v_tail_1537_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22___redArg___boxed(lean_object* v_next_1546_, lean_object* v_m_1547_, lean_object* v_q_1548_, lean_object* v_x_1549_, lean_object* v_x_1550_, lean_object* v_p_1551_, lean_object* v_x_1552_){
_start:
{
uint8_t v_res_1553_; lean_object* v_r_1554_; 
v_res_1553_ = lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22___redArg(v_next_1546_, v_m_1547_, v_q_1548_, v_x_1549_, v_x_1550_, v_p_1551_, v_x_1552_);
lean_dec_ref(v_p_1551_);
lean_dec(v_x_1550_);
lean_dec(v_x_1549_);
v_r_1554_ = lean_box(v_res_1553_);
return v_r_1554_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17___redArg___boxed(lean_object* v_m_1555_, lean_object* v_p_1556_, lean_object* v_x_1557_, lean_object* v_x_1558_, lean_object* v_x_1559_){
_start:
{
uint8_t v_res_1560_; lean_object* v_r_1561_; 
v_res_1560_ = lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17___redArg(v_m_1555_, v_p_1556_, v_x_1557_, v_x_1558_, v_x_1559_);
lean_dec(v_x_1559_);
lean_dec(v_x_1558_);
lean_dec_ref(v_p_1556_);
v_r_1561_ = lean_box(v_res_1560_);
return v_r_1561_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11___redArg(lean_object* v_m_1562_, lean_object* v_p_1563_, lean_object* v_budget_1564_, lean_object* v_t_1565_){
_start:
{
lean_object* v_eraseCap_1566_; lean_object* v___x_1567_; lean_object* v___x_1568_; uint8_t v___x_1569_; 
v_eraseCap_1566_ = lean_ctor_get(v_p_1563_, 4);
v___x_1567_ = lean_unsigned_to_nat(1u);
v___x_1568_ = lean_nat_add(v_eraseCap_1566_, v___x_1567_);
lean_inc_ref(v_t_1565_);
lean_inc_ref(v_m_1562_);
v___x_1569_ = lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17___redArg(v_m_1562_, v_p_1563_, v_t_1565_, v_budget_1564_, v___x_1568_);
lean_dec(v___x_1568_);
if (v___x_1569_ == 0)
{
lean_dec_ref(v_t_1565_);
lean_dec_ref(v_p_1563_);
lean_dec_ref(v_m_1562_);
return v___x_1569_;
}
else
{
lean_object* v___x_1570_; lean_object* v___x_1571_; lean_object* v___x_1572_; uint8_t v___x_1573_; 
lean_inc_ref_n(v_p_1563_, 2);
lean_inc_ref_n(v_m_1562_, 2);
v___x_1570_ = lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8___redArg(v_m_1562_, v_p_1563_, v_t_1565_);
v___x_1571_ = lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___redArg(v_m_1562_, v_p_1563_, v_budget_1564_);
v___x_1572_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4TreeMain_evaluate_spec__4___redArg(v_m_1562_, v_p_1563_, v___x_1571_);
v___x_1573_ = lean_nat_dec_le(v___x_1570_, v___x_1572_);
lean_dec(v___x_1572_);
lean_dec(v___x_1570_);
return v___x_1573_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11___redArg___boxed(lean_object* v_m_1574_, lean_object* v_p_1575_, lean_object* v_budget_1576_, lean_object* v_t_1577_){
_start:
{
uint8_t v_res_1578_; lean_object* v_r_1579_; 
v_res_1578_ = lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11___redArg(v_m_1574_, v_p_1575_, v_budget_1576_, v_t_1577_);
lean_dec(v_budget_1576_);
v_r_1579_ = lean_box(v_res_1578_);
return v_r_1579_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__14(lean_object* v_na_1580_, lean_object* v___x_1581_, lean_object* v_n_1582_, uint8_t v___y_1583_, lean_object* v_as_1584_, size_t v_i_1585_, size_t v_stop_1586_){
_start:
{
uint8_t v___x_1587_; 
v___x_1587_ = lean_usize_dec_eq(v_i_1585_, v_stop_1586_);
if (v___x_1587_ == 0)
{
uint8_t v___x_1588_; uint8_t v___y_1590_; lean_object* v___x_1594_; lean_object* v___x_1595_; uint8_t v___x_1596_; 
v___x_1588_ = 1;
v___x_1594_ = lean_array_uget_borrowed(v_as_1584_, v_i_1585_);
v___x_1595_ = lean_array_get_size(v___x_1594_);
v___x_1596_ = lean_nat_dec_eq(v___x_1595_, v_na_1580_);
if (v___x_1596_ == 0)
{
uint8_t v___x_1597_; 
v___x_1597_ = lean_nat_dec_eq(v___x_1581_, v_n_1582_);
v___y_1590_ = v___x_1597_;
goto v___jp_1589_;
}
else
{
v___y_1590_ = v___y_1583_;
goto v___jp_1589_;
}
v___jp_1589_:
{
if (v___y_1590_ == 0)
{
size_t v___x_1591_; size_t v___x_1592_; 
v___x_1591_ = ((size_t)1ULL);
v___x_1592_ = lean_usize_add(v_i_1585_, v___x_1591_);
v_i_1585_ = v___x_1592_;
goto _start;
}
else
{
return v___x_1588_;
}
}
}
else
{
uint8_t v___x_1598_; 
v___x_1598_ = 0;
return v___x_1598_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__14___boxed(lean_object* v_na_1599_, lean_object* v___x_1600_, lean_object* v_n_1601_, lean_object* v___y_1602_, lean_object* v_as_1603_, lean_object* v_i_1604_, lean_object* v_stop_1605_){
_start:
{
uint8_t v___y_4372__boxed_1606_; size_t v_i_boxed_1607_; size_t v_stop_boxed_1608_; uint8_t v_res_1609_; lean_object* v_r_1610_; 
v___y_4372__boxed_1606_ = lean_unbox(v___y_1602_);
v_i_boxed_1607_ = lean_unbox_usize(v_i_1604_);
lean_dec(v_i_1604_);
v_stop_boxed_1608_ = lean_unbox_usize(v_stop_1605_);
lean_dec(v_stop_1605_);
v_res_1609_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__14(v_na_1599_, v___x_1600_, v_n_1601_, v___y_4372__boxed_1606_, v_as_1603_, v_i_boxed_1607_, v_stop_boxed_1608_);
lean_dec_ref(v_as_1603_);
lean_dec(v_n_1601_);
lean_dec(v___x_1600_);
lean_dec(v_na_1599_);
v_r_1610_ = lean_box(v_res_1609_);
return v_r_1610_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10___redArg(lean_object* v_m_1611_, lean_object* v_p_1612_, lean_object* v_b_1613_, lean_object* v_t_1614_){
_start:
{
uint8_t v___x_1615_; 
lean_inc_ref(v_t_1614_);
lean_inc_ref(v_p_1612_);
lean_inc_ref(v_m_1611_);
v___x_1615_ = lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11___redArg(v_m_1611_, v_p_1612_, v_b_1613_, v_t_1614_);
if (v___x_1615_ == 0)
{
lean_object* v___x_1616_; 
lean_dec_ref(v_t_1614_);
v___x_1616_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg(v_m_1611_, v_p_1612_, v_b_1613_);
return v___x_1616_;
}
else
{
lean_dec_ref(v_p_1612_);
lean_dec_ref(v_m_1611_);
return v_t_1614_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10___redArg___boxed(lean_object* v_m_1617_, lean_object* v_p_1618_, lean_object* v_b_1619_, lean_object* v_t_1620_){
_start:
{
lean_object* v_res_1621_; 
v_res_1621_ = lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10___redArg(v_m_1617_, v_p_1618_, v_b_1619_, v_t_1620_);
lean_dec(v_b_1619_);
return v_res_1621_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_evaluate(lean_object* v_x_1633_){
_start:
{
lean_object* v___y_1639_; lean_object* v___y_1640_; lean_object* v___y_1641_; lean_object* v___y_1642_; lean_object* v___y_1643_; lean_object* v___y_1644_; lean_object* v___y_1645_; lean_object* v___y_1646_; lean_object* v___y_1672_; uint8_t v___y_1673_; lean_object* v___y_1674_; lean_object* v___y_1675_; lean_object* v___y_1676_; lean_object* v___y_1677_; lean_object* v___y_1678_; lean_object* v_expected_1697_; lean_object* v_losses_1698_; lean_object* v_replies_1699_; lean_object* v_groups_1700_; lean_object* v_legal_1701_; lean_object* v_cap_1702_; lean_object* v_erase_1703_; lean_object* v_budget_1704_; lean_object* v_plan_1705_; lean_object* v___y_1707_; lean_object* v___y_1708_; lean_object* v___y_1709_; lean_object* v___y_1710_; lean_object* v___y_1711_; lean_object* v___y_1712_; uint8_t v___y_1713_; lean_object* v___x_1717_; lean_object* v_n_1718_; lean_object* v___x_1719_; lean_object* v___y_1721_; lean_object* v___y_1737_; lean_object* v___y_1738_; uint8_t v___y_1739_; lean_object* v___y_1745_; lean_object* v___y_1746_; lean_object* v___y_1747_; lean_object* v___y_1748_; uint8_t v___y_1749_; lean_object* v___y_1755_; uint8_t v___y_1756_; lean_object* v___y_1768_; lean_object* v___x_1772_; uint8_t v___x_1773_; 
v_expected_1697_ = lean_ctor_get(v_x_1633_, 0);
v_losses_1698_ = lean_ctor_get(v_x_1633_, 1);
v_replies_1699_ = lean_ctor_get(v_x_1633_, 2);
v_groups_1700_ = lean_ctor_get(v_x_1633_, 4);
lean_inc(v_groups_1700_);
v_legal_1701_ = lean_ctor_get(v_x_1633_, 5);
lean_inc(v_legal_1701_);
v_cap_1702_ = lean_ctor_get(v_x_1633_, 6);
lean_inc(v_cap_1702_);
v_erase_1703_ = lean_ctor_get(v_x_1633_, 7);
lean_inc(v_erase_1703_);
v_budget_1704_ = lean_ctor_get(v_x_1633_, 8);
lean_inc(v_budget_1704_);
v_plan_1705_ = lean_ctor_get(v_x_1633_, 10);
lean_inc(v_plan_1705_);
v___x_1717_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_model___closed__0, &lp_agiBlueprint_F4TreeMain_model___closed__0_once, _init_lp_agiBlueprint_F4TreeMain_model___closed__0);
v_n_1718_ = lean_array_get_size(v_expected_1697_);
v___x_1719_ = lean_unsigned_to_nat(0u);
v___x_1772_ = lean_array_get_size(v_losses_1698_);
v___x_1773_ = lean_nat_dec_lt(v___x_1719_, v___x_1772_);
if (v___x_1773_ == 0)
{
lean_object* v___x_1774_; 
v___x_1774_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_model___closed__1));
v___y_1768_ = v___x_1774_;
goto v___jp_1767_;
}
else
{
lean_object* v___x_1775_; 
v___x_1775_ = lean_array_fget_borrowed(v_losses_1698_, v___x_1719_);
lean_inc(v___x_1775_);
v___y_1768_ = v___x_1775_;
goto v___jp_1767_;
}
v___jp_1634_:
{
lean_object* v___x_1635_; 
v___x_1635_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_evaluate___closed__1));
return v___x_1635_;
}
v___jp_1636_:
{
lean_object* v___x_1637_; 
v___x_1637_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_evaluate___closed__3));
return v___x_1637_;
}
v___jp_1638_:
{
lean_object* v_replyCount_1647_; lean_object* v___x_1648_; lean_object* v___x_1649_; lean_object* v___x_1650_; lean_object* v___x_1651_; lean_object* v___x_1652_; lean_object* v___x_1653_; lean_object* v___x_1654_; lean_object* v___x_1655_; lean_object* v___x_1656_; lean_object* v___x_1657_; lean_object* v___x_1658_; lean_object* v___x_1659_; lean_object* v___x_1660_; lean_object* v___x_1661_; lean_object* v___x_1662_; lean_object* v___x_1663_; lean_object* v___x_1664_; lean_object* v___x_1665_; lean_object* v___x_1666_; lean_object* v___x_1667_; lean_object* v___x_1668_; lean_object* v___x_1669_; lean_object* v___x_1670_; 
v_replyCount_1647_ = lean_ctor_get(v___y_1642_, 7);
lean_inc(v_replyCount_1647_);
v___x_1648_ = lp_agiBlueprint_Lean_Option_toJson___at___00F4TreeMain_evaluate_spec__5(v___y_1646_);
lean_inc_ref(v___y_1644_);
v___x_1649_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1649_, 0, v___y_1644_);
lean_ctor_set(v___x_1649_, 1, v___x_1648_);
v___x_1650_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_evaluate___closed__4));
v___x_1651_ = lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4TreeMain_evaluate_spec__6___redArg(v___y_1642_, v___y_1645_);
v___x_1652_ = l_Lean_JsonNumber_fromNat(v___x_1651_);
v___x_1653_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_1653_, 0, v___x_1652_);
v___x_1654_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1654_, 0, v___x_1650_);
lean_ctor_set(v___x_1654_, 1, v___x_1653_);
v___x_1655_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_evaluate___closed__5));
v___x_1656_ = lp_agiBlueprint_Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7(v___y_1643_);
v___x_1657_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1657_, 0, v___x_1655_);
lean_ctor_set(v___x_1657_, 1, v___x_1656_);
v___x_1658_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__57));
lean_inc_ref(v___y_1640_);
v___x_1659_ = lp_agiBlueprint_F4TreeMain_render___redArg(v_replyCount_1647_, v___y_1640_);
v___x_1660_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1660_, 0, v___x_1658_);
lean_ctor_set(v___x_1660_, 1, v___x_1659_);
v___x_1661_ = lean_box(0);
v___x_1662_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1662_, 0, v___x_1660_);
lean_ctor_set(v___x_1662_, 1, v___x_1661_);
v___x_1663_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1663_, 0, v___x_1657_);
lean_ctor_set(v___x_1663_, 1, v___x_1662_);
v___x_1664_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1664_, 0, v___x_1654_);
lean_ctor_set(v___x_1664_, 1, v___x_1663_);
v___x_1665_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1665_, 0, v___x_1649_);
lean_ctor_set(v___x_1665_, 1, v___x_1664_);
v___x_1666_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1666_, 0, v___y_1639_);
lean_ctor_set(v___x_1666_, 1, v___x_1665_);
v___x_1667_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1667_, 0, v___y_1641_);
lean_ctor_set(v___x_1667_, 1, v___x_1666_);
v___x_1668_ = l_Lean_Json_mkObj(v___x_1667_);
lean_dec_ref_known(v___x_1667_, 2);
v___x_1669_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1669_, 0, v___y_1640_);
lean_ctor_set(v___x_1669_, 1, v___x_1668_);
v___x_1670_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1670_, 0, v___x_1669_);
return v___x_1670_;
}
v___jp_1671_:
{
lean_object* v___x_1679_; lean_object* v___x_1680_; lean_object* v___x_1681_; lean_object* v___x_1682_; lean_object* v___x_1683_; lean_object* v___x_1684_; lean_object* v___x_1685_; lean_object* v___x_1686_; 
v___x_1679_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_evaluate___closed__6));
v___x_1680_ = lean_alloc_ctor(1, 0, 1);
lean_ctor_set_uint8(v___x_1680_, 0, v___y_1673_);
v___x_1681_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1681_, 0, v___x_1679_);
lean_ctor_set(v___x_1681_, 1, v___x_1680_);
v___x_1682_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_evaluate___closed__7));
v___x_1683_ = l_Lean_JsonNumber_fromNat(v___y_1674_);
v___x_1684_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_1684_, 0, v___x_1683_);
v___x_1685_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1685_, 0, v___x_1682_);
lean_ctor_set(v___x_1685_, 1, v___x_1684_);
v___x_1686_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_evaluate___closed__8));
if (lean_obj_tag(v___y_1672_) == 0)
{
lean_object* v___x_1687_; 
v___x_1687_ = lean_box(0);
v___y_1639_ = v___x_1685_;
v___y_1640_ = v___y_1678_;
v___y_1641_ = v___x_1681_;
v___y_1642_ = v___y_1675_;
v___y_1643_ = v___y_1676_;
v___y_1644_ = v___x_1686_;
v___y_1645_ = v___y_1677_;
v___y_1646_ = v___x_1687_;
goto v___jp_1638_;
}
else
{
lean_object* v_val_1688_; lean_object* v___x_1690_; uint8_t v_isShared_1691_; uint8_t v_isSharedCheck_1696_; 
v_val_1688_ = lean_ctor_get(v___y_1672_, 0);
v_isSharedCheck_1696_ = !lean_is_exclusive(v___y_1672_);
if (v_isSharedCheck_1696_ == 0)
{
v___x_1690_ = v___y_1672_;
v_isShared_1691_ = v_isSharedCheck_1696_;
goto v_resetjp_1689_;
}
else
{
lean_inc(v_val_1688_);
lean_dec(v___y_1672_);
v___x_1690_ = lean_box(0);
v_isShared_1691_ = v_isSharedCheck_1696_;
goto v_resetjp_1689_;
}
v_resetjp_1689_:
{
lean_object* v___x_1692_; lean_object* v___x_1694_; 
lean_inc_ref(v___y_1677_);
lean_inc_ref(v___y_1675_);
v___x_1692_ = lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8___redArg(v___y_1675_, v___y_1677_, v_val_1688_);
if (v_isShared_1691_ == 0)
{
lean_ctor_set(v___x_1690_, 0, v___x_1692_);
v___x_1694_ = v___x_1690_;
goto v_reusejp_1693_;
}
else
{
lean_object* v_reuseFailAlloc_1695_; 
v_reuseFailAlloc_1695_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1695_, 0, v___x_1692_);
v___x_1694_ = v_reuseFailAlloc_1695_;
goto v_reusejp_1693_;
}
v_reusejp_1693_:
{
v___y_1639_ = v___x_1685_;
v___y_1640_ = v___y_1678_;
v___y_1641_ = v___x_1681_;
v___y_1642_ = v___y_1675_;
v___y_1643_ = v___y_1676_;
v___y_1644_ = v___x_1686_;
v___y_1645_ = v___y_1677_;
v___y_1646_ = v___x_1694_;
goto v___jp_1638_;
}
}
}
}
v___jp_1706_:
{
if (lean_obj_tag(v___y_1709_) == 0)
{
lean_object* v___x_1714_; 
lean_dec_ref_known(v___y_1709_, 1);
lean_inc_ref(v___y_1712_);
lean_inc_ref(v___y_1710_);
v___x_1714_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg(v___y_1710_, v___y_1712_, v_budget_1704_);
lean_dec(v_budget_1704_);
v___y_1672_ = v___y_1707_;
v___y_1673_ = v___y_1713_;
v___y_1674_ = v___y_1708_;
v___y_1675_ = v___y_1710_;
v___y_1676_ = v___y_1711_;
v___y_1677_ = v___y_1712_;
v___y_1678_ = v___x_1714_;
goto v___jp_1671_;
}
else
{
lean_object* v_a_1715_; lean_object* v___x_1716_; 
v_a_1715_ = lean_ctor_get(v___y_1709_, 0);
lean_inc(v_a_1715_);
lean_dec_ref_known(v___y_1709_, 1);
lean_inc_ref(v___y_1712_);
lean_inc_ref(v___y_1710_);
v___x_1716_ = lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10___redArg(v___y_1710_, v___y_1712_, v_budget_1704_, v_a_1715_);
lean_dec(v_budget_1704_);
v___y_1672_ = v___y_1707_;
v___y_1673_ = v___y_1713_;
v___y_1674_ = v___y_1708_;
v___y_1675_ = v___y_1710_;
v___y_1676_ = v___y_1711_;
v___y_1677_ = v___y_1712_;
v___y_1678_ = v___x_1716_;
goto v___jp_1671_;
}
}
v___jp_1720_:
{
uint8_t v___x_1722_; 
v___x_1722_ = lp_agiBlueprint_List_any___at___00F4TreeMain_evaluate_spec__1(v___y_1721_, v_groups_1700_);
lean_dec(v___y_1721_);
if (v___x_1722_ == 0)
{
lean_object* v_m_1723_; lean_object* v___x_1724_; lean_object* v_p_1725_; lean_object* v_ws_1726_; lean_object* v_chosen_1727_; lean_object* v_cert_1728_; lean_object* v___x_1729_; lean_object* v___x_1730_; lean_object* v_proposal_1731_; 
v_m_1723_ = lp_agiBlueprint_F4TreeMain_model(v_x_1633_);
v___x_1724_ = lean_box(0);
lean_inc(v_erase_1703_);
v_p_1725_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_p_1725_, 0, v___x_1719_);
lean_ctor_set(v_p_1725_, 1, v___x_1724_);
lean_ctor_set(v_p_1725_, 2, v_groups_1700_);
lean_ctor_set(v_p_1725_, 3, v_cap_1702_);
lean_ctor_set(v_p_1725_, 4, v_erase_1703_);
lean_ctor_set(v_p_1725_, 5, v_legal_1701_);
lean_inc_ref_n(v_p_1725_, 3);
lean_inc_ref_n(v_m_1723_, 4);
v_ws_1726_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2___redArg(v_m_1723_, v_p_1725_);
v_chosen_1727_ = lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___redArg(v_m_1723_, v_p_1725_, v_budget_1704_);
v_cert_1728_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4TreeMain_evaluate_spec__4___redArg(v_m_1723_, v_p_1725_, v_chosen_1727_);
v___x_1729_ = lean_unsigned_to_nat(1u);
v___x_1730_ = lean_nat_add(v_erase_1703_, v___x_1729_);
lean_dec(v_erase_1703_);
v_proposal_1731_ = lp_agiBlueprint_F4TreeMain_readTree(v_m_1723_, v___x_1730_, v_plan_1705_);
lean_dec(v___x_1730_);
if (lean_obj_tag(v_proposal_1731_) == 0)
{
lean_object* v___x_1732_; 
v___x_1732_ = lean_box(0);
v___y_1707_ = v___x_1732_;
v___y_1708_ = v_cert_1728_;
v___y_1709_ = v_proposal_1731_;
v___y_1710_ = v_m_1723_;
v___y_1711_ = v_ws_1726_;
v___y_1712_ = v_p_1725_;
v___y_1713_ = v___x_1722_;
goto v___jp_1706_;
}
else
{
lean_object* v_a_1733_; lean_object* v___x_1734_; uint8_t v___x_1735_; 
v_a_1733_ = lean_ctor_get(v_proposal_1731_, 0);
lean_inc_n(v_a_1733_, 2);
v___x_1734_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1734_, 0, v_a_1733_);
lean_inc_ref(v_p_1725_);
lean_inc_ref(v_m_1723_);
v___x_1735_ = lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11___redArg(v_m_1723_, v_p_1725_, v_budget_1704_, v_a_1733_);
v___y_1707_ = v___x_1734_;
v___y_1708_ = v_cert_1728_;
v___y_1709_ = v_proposal_1731_;
v___y_1710_ = v_m_1723_;
v___y_1711_ = v_ws_1726_;
v___y_1712_ = v_p_1725_;
v___y_1713_ = v___x_1735_;
goto v___jp_1706_;
}
}
else
{
lean_dec(v_plan_1705_);
lean_dec(v_budget_1704_);
lean_dec(v_erase_1703_);
lean_dec(v_cap_1702_);
lean_dec(v_legal_1701_);
lean_dec(v_groups_1700_);
lean_dec_ref(v_x_1633_);
goto v___jp_1636_;
}
}
v___jp_1736_:
{
uint8_t v___x_1740_; 
v___x_1740_ = lean_nat_dec_lt(v___x_1719_, v___y_1737_);
if (v___x_1740_ == 0)
{
lean_dec(v___y_1737_);
v___y_1721_ = v___y_1738_;
goto v___jp_1720_;
}
else
{
if (v___x_1740_ == 0)
{
lean_dec(v___y_1737_);
v___y_1721_ = v___y_1738_;
goto v___jp_1720_;
}
else
{
size_t v___x_1741_; size_t v___x_1742_; uint8_t v___x_1743_; 
v___x_1741_ = ((size_t)0ULL);
v___x_1742_ = lean_usize_of_nat(v___y_1737_);
v___x_1743_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__13(v_x_1633_, v___y_1737_, v_n_1718_, v___y_1739_, v_replies_1699_, v___x_1741_, v___x_1742_);
lean_dec(v___y_1737_);
if (v___x_1743_ == 0)
{
v___y_1721_ = v___y_1738_;
goto v___jp_1720_;
}
else
{
lean_dec(v___y_1738_);
lean_dec(v_plan_1705_);
lean_dec(v_budget_1704_);
lean_dec(v_erase_1703_);
lean_dec(v_cap_1702_);
lean_dec(v_legal_1701_);
lean_dec(v_groups_1700_);
lean_dec_ref(v_x_1633_);
goto v___jp_1636_;
}
}
}
}
v___jp_1744_:
{
uint8_t v___x_1750_; 
v___x_1750_ = lean_nat_dec_lt(v___x_1719_, v___y_1746_);
if (v___x_1750_ == 0)
{
lean_dec(v___y_1748_);
lean_dec(v___y_1746_);
v___y_1737_ = v___y_1745_;
v___y_1738_ = v___y_1747_;
v___y_1739_ = v___y_1749_;
goto v___jp_1736_;
}
else
{
if (v___x_1750_ == 0)
{
lean_dec(v___y_1748_);
lean_dec(v___y_1746_);
v___y_1737_ = v___y_1745_;
v___y_1738_ = v___y_1747_;
v___y_1739_ = v___y_1749_;
goto v___jp_1736_;
}
else
{
size_t v___x_1751_; size_t v___x_1752_; uint8_t v___x_1753_; 
v___x_1751_ = ((size_t)0ULL);
v___x_1752_ = lean_usize_of_nat(v___y_1746_);
lean_dec(v___y_1746_);
v___x_1753_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__14(v___y_1748_, v___y_1745_, v_n_1718_, v___y_1749_, v_losses_1698_, v___x_1751_, v___x_1752_);
lean_dec(v___y_1748_);
if (v___x_1753_ == 0)
{
v___y_1737_ = v___y_1745_;
v___y_1738_ = v___y_1747_;
v___y_1739_ = v___x_1753_;
goto v___jp_1736_;
}
else
{
lean_dec(v___y_1747_);
lean_dec(v___y_1745_);
lean_dec(v_plan_1705_);
lean_dec(v_budget_1704_);
lean_dec(v_erase_1703_);
lean_dec(v_cap_1702_);
lean_dec(v_legal_1701_);
lean_dec(v_groups_1700_);
lean_dec_ref(v_x_1633_);
goto v___jp_1636_;
}
}
}
}
v___jp_1754_:
{
if (v___y_1756_ == 0)
{
lean_object* v___x_1757_; uint8_t v___x_1758_; 
v___x_1757_ = lean_array_get_size(v_losses_1698_);
v___x_1758_ = lean_nat_dec_eq(v___x_1757_, v_n_1718_);
if (v___x_1758_ == 0)
{
lean_dec(v___y_1755_);
lean_dec(v_plan_1705_);
lean_dec(v_budget_1704_);
lean_dec(v_erase_1703_);
lean_dec(v_cap_1702_);
lean_dec(v_legal_1701_);
lean_dec(v_groups_1700_);
lean_dec_ref(v_x_1633_);
goto v___jp_1634_;
}
else
{
lean_object* v___x_1759_; uint8_t v___x_1760_; 
v___x_1759_ = lean_array_get_size(v_replies_1699_);
v___x_1760_ = lean_nat_dec_eq(v___x_1759_, v_n_1718_);
if (v___x_1760_ == 0)
{
lean_dec(v___y_1755_);
lean_dec(v_plan_1705_);
lean_dec(v_budget_1704_);
lean_dec(v_erase_1703_);
lean_dec(v_cap_1702_);
lean_dec(v_legal_1701_);
lean_dec(v_groups_1700_);
lean_dec_ref(v_x_1633_);
goto v___jp_1634_;
}
else
{
lean_object* v___x_1761_; lean_object* v_sensors_1762_; uint8_t v___x_1763_; 
v___x_1761_ = lean_array_get_borrowed(v___x_1717_, v_expected_1697_, v___x_1719_);
v_sensors_1762_ = lean_array_get_size(v___x_1761_);
v___x_1763_ = lean_nat_dec_lt(v___x_1719_, v_n_1718_);
if (v___x_1763_ == 0)
{
v___y_1745_ = v___x_1759_;
v___y_1746_ = v___x_1757_;
v___y_1747_ = v_sensors_1762_;
v___y_1748_ = v___y_1755_;
v___y_1749_ = v___y_1756_;
goto v___jp_1744_;
}
else
{
if (v___x_1763_ == 0)
{
v___y_1745_ = v___x_1759_;
v___y_1746_ = v___x_1757_;
v___y_1747_ = v_sensors_1762_;
v___y_1748_ = v___y_1755_;
v___y_1749_ = v___y_1756_;
goto v___jp_1744_;
}
else
{
size_t v___x_1764_; size_t v___x_1765_; uint8_t v___x_1766_; 
v___x_1764_ = ((size_t)0ULL);
v___x_1765_ = lean_usize_of_nat(v_n_1718_);
v___x_1766_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_evaluate_spec__14(v_sensors_1762_, v___x_1759_, v_n_1718_, v___y_1756_, v_expected_1697_, v___x_1764_, v___x_1765_);
if (v___x_1766_ == 0)
{
v___y_1745_ = v___x_1759_;
v___y_1746_ = v___x_1757_;
v___y_1747_ = v_sensors_1762_;
v___y_1748_ = v___y_1755_;
v___y_1749_ = v___x_1766_;
goto v___jp_1744_;
}
else
{
lean_dec(v___y_1755_);
lean_dec(v_plan_1705_);
lean_dec(v_budget_1704_);
lean_dec(v_erase_1703_);
lean_dec(v_cap_1702_);
lean_dec(v_legal_1701_);
lean_dec(v_groups_1700_);
lean_dec_ref(v_x_1633_);
goto v___jp_1636_;
}
}
}
}
}
}
else
{
lean_dec(v___y_1755_);
lean_dec(v_plan_1705_);
lean_dec(v_budget_1704_);
lean_dec(v_erase_1703_);
lean_dec(v_cap_1702_);
lean_dec(v_legal_1701_);
lean_dec(v_groups_1700_);
lean_dec_ref(v_x_1633_);
goto v___jp_1634_;
}
}
v___jp_1767_:
{
lean_object* v_na_1769_; uint8_t v___x_1770_; 
v_na_1769_ = lean_array_get_size(v___y_1768_);
lean_dec_ref(v___y_1768_);
v___x_1770_ = lean_nat_dec_eq(v_n_1718_, v___x_1719_);
if (v___x_1770_ == 0)
{
uint8_t v___x_1771_; 
v___x_1771_ = lean_nat_dec_eq(v_na_1769_, v___x_1719_);
v___y_1755_ = v_na_1769_;
v___y_1756_ = v___x_1771_;
goto v___jp_1754_;
}
else
{
v___y_1755_ = v_na_1769_;
v___y_1756_ = v___x_1770_;
goto v___jp_1754_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2(lean_object* v_W_1776_, lean_object* v_A_1777_, lean_object* v_G_1778_, lean_object* v_m_1779_, lean_object* v_p_1780_){
_start:
{
lean_object* v___x_1781_; 
v___x_1781_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2___redArg(v_m_1779_, v_p_1780_);
return v___x_1781_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3(lean_object* v_W_1782_, lean_object* v_A_1783_, lean_object* v_G_1784_, lean_object* v_m_1785_, lean_object* v_p_1786_, lean_object* v_budget_1787_){
_start:
{
lean_object* v___x_1788_; 
v___x_1788_ = lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___redArg(v_m_1785_, v_p_1786_, v_budget_1787_);
return v___x_1788_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3___boxed(lean_object* v_W_1789_, lean_object* v_A_1790_, lean_object* v_G_1791_, lean_object* v_m_1792_, lean_object* v_p_1793_, lean_object* v_budget_1794_){
_start:
{
lean_object* v_res_1795_; 
v_res_1795_ = lp_agiBlueprint_F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3(v_W_1789_, v_A_1790_, v_G_1791_, v_m_1792_, v_p_1793_, v_budget_1794_);
lean_dec(v_budget_1794_);
return v_res_1795_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4TreeMain_evaluate_spec__4(lean_object* v_W_1796_, lean_object* v_A_1797_, lean_object* v_G_1798_, lean_object* v_m_1799_, lean_object* v_p_1800_, lean_object* v_x_1801_){
_start:
{
lean_object* v___x_1802_; 
v___x_1802_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4TreeMain_evaluate_spec__4___redArg(v_m_1799_, v_p_1800_, v_x_1801_);
return v___x_1802_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4TreeMain_evaluate_spec__6(lean_object* v_W_1803_, lean_object* v_A_1804_, lean_object* v_G_1805_, lean_object* v_m_1806_, lean_object* v_p_1807_){
_start:
{
lean_object* v___x_1808_; 
v___x_1808_ = lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4TreeMain_evaluate_spec__6___redArg(v_m_1806_, v_p_1807_);
return v___x_1808_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8(lean_object* v_W_1809_, lean_object* v_A_1810_, lean_object* v_G_1811_, lean_object* v_m_1812_, lean_object* v_p_1813_, lean_object* v_t_1814_){
_start:
{
lean_object* v___x_1815_; 
v___x_1815_ = lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8___redArg(v_m_1812_, v_p_1813_, v_t_1814_);
return v___x_1815_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9(lean_object* v_W_1816_, lean_object* v_A_1817_, lean_object* v_G_1818_, lean_object* v_m_1819_, lean_object* v_p_1820_, lean_object* v_b_1821_){
_start:
{
lean_object* v___x_1822_; 
v___x_1822_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___redArg(v_m_1819_, v_p_1820_, v_b_1821_);
return v___x_1822_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9___boxed(lean_object* v_W_1823_, lean_object* v_A_1824_, lean_object* v_G_1825_, lean_object* v_m_1826_, lean_object* v_p_1827_, lean_object* v_b_1828_){
_start:
{
lean_object* v_res_1829_; 
v_res_1829_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___at___00F4TreeMain_evaluate_spec__9(v_W_1823_, v_A_1824_, v_G_1825_, v_m_1826_, v_p_1827_, v_b_1828_);
lean_dec(v_b_1828_);
return v_res_1829_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10(lean_object* v_W_1830_, lean_object* v_G_1831_, lean_object* v_m_1832_, lean_object* v_p_1833_, lean_object* v_b_1834_, lean_object* v_t_1835_){
_start:
{
lean_object* v___x_1836_; 
v___x_1836_ = lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10___redArg(v_m_1832_, v_p_1833_, v_b_1834_, v_t_1835_);
return v___x_1836_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10___boxed(lean_object* v_W_1837_, lean_object* v_G_1838_, lean_object* v_m_1839_, lean_object* v_p_1840_, lean_object* v_b_1841_, lean_object* v_t_1842_){
_start:
{
lean_object* v_res_1843_; 
v_res_1843_ = lp_agiBlueprint_F4Grounding_Adaptive_selected___at___00F4TreeMain_evaluate_spec__10(v_W_1837_, v_G_1838_, v_m_1839_, v_p_1840_, v_b_1841_, v_t_1842_);
lean_dec(v_b_1841_);
return v_res_1843_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11(lean_object* v_W_1844_, lean_object* v_G_1845_, lean_object* v_m_1846_, lean_object* v_p_1847_, lean_object* v_budget_1848_, lean_object* v_t_1849_){
_start:
{
uint8_t v___x_1850_; 
v___x_1850_ = lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11___redArg(v_m_1846_, v_p_1847_, v_budget_1848_, v_t_1849_);
return v___x_1850_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11___boxed(lean_object* v_W_1851_, lean_object* v_G_1852_, lean_object* v_m_1853_, lean_object* v_p_1854_, lean_object* v_budget_1855_, lean_object* v_t_1856_){
_start:
{
uint8_t v_res_1857_; lean_object* v_r_1858_; 
v_res_1857_ = lp_agiBlueprint_F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11(v_W_1851_, v_G_1852_, v_m_1853_, v_p_1854_, v_budget_1855_, v_t_1856_);
lean_dec(v_budget_1855_);
v_r_1858_ = lean_box(v_res_1857_);
return v_r_1858_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2(lean_object* v_W_1859_, lean_object* v_A_1860_, lean_object* v_G_1861_, lean_object* v_m_1862_, lean_object* v_p_1863_, lean_object* v_w_1864_){
_start:
{
lean_object* v___x_1865_; 
v___x_1865_ = lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2___redArg(v_m_1862_, v_p_1863_, v_w_1864_);
return v___x_1865_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__3(lean_object* v_W_1866_, lean_object* v_A_1867_, lean_object* v_G_1868_, lean_object* v_m_1869_, lean_object* v_p_1870_, lean_object* v_a_1871_, lean_object* v_a_1872_){
_start:
{
lean_object* v___x_1873_; 
v___x_1873_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__3___redArg(v_m_1869_, v_p_1870_, v_a_1871_, v_a_1872_);
return v___x_1873_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5(lean_object* v_W_1874_, lean_object* v_A_1875_, lean_object* v_G_1876_, lean_object* v_m_1877_, lean_object* v_p_1878_, lean_object* v_q_1879_){
_start:
{
lean_object* v___x_1880_; 
v___x_1880_ = lp_agiBlueprint_F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5___redArg(v_m_1877_, v_p_1878_, v_q_1879_);
return v___x_1880_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__6(lean_object* v_W_1881_, lean_object* v_A_1882_, lean_object* v_G_1883_, lean_object* v_m_1884_, lean_object* v_p_1885_, lean_object* v_x_1886_, lean_object* v_x_1887_){
_start:
{
lean_object* v___x_1888_; 
v___x_1888_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__6___redArg(v_m_1884_, v_p_1885_, v_x_1886_, v_x_1887_);
return v___x_1888_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13(lean_object* v_W_1889_, lean_object* v_A_1890_, lean_object* v_G_1891_, lean_object* v_m_1892_, lean_object* v_p_1893_, lean_object* v_t_1894_, lean_object* v_x_1895_, lean_object* v_x_1896_){
_start:
{
lean_object* v___x_1897_; 
v___x_1897_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_Adaptive_treeRisk___at___00F4TreeMain_evaluate_spec__8_spec__13___redArg(v_m_1892_, v_p_1893_, v_t_1894_, v_x_1895_, v_x_1896_);
return v___x_1897_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17(lean_object* v_W_1898_, lean_object* v_S_1899_, lean_object* v_G_1900_, lean_object* v_m_1901_, lean_object* v_p_1902_, lean_object* v_x_1903_, lean_object* v_x_1904_, lean_object* v_x_1905_){
_start:
{
uint8_t v___x_1906_; 
v___x_1906_ = lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17___redArg(v_m_1901_, v_p_1902_, v_x_1903_, v_x_1904_, v_x_1905_);
return v___x_1906_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17___boxed(lean_object* v_W_1907_, lean_object* v_S_1908_, lean_object* v_G_1909_, lean_object* v_m_1910_, lean_object* v_p_1911_, lean_object* v_x_1912_, lean_object* v_x_1913_, lean_object* v_x_1914_){
_start:
{
uint8_t v_res_1915_; lean_object* v_r_1916_; 
v_res_1915_ = lp_agiBlueprint_F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17(v_W_1907_, v_S_1908_, v_G_1909_, v_m_1910_, v_p_1911_, v_x_1912_, v_x_1913_, v_x_1914_);
lean_dec(v_x_1914_);
lean_dec(v_x_1913_);
lean_dec_ref(v_p_1911_);
v_r_1916_ = lean_box(v_res_1915_);
return v_r_1916_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4___redArg(lean_object* v_m_1917_, lean_object* v_epoch_1918_, lean_object* v_w_1919_, lean_object* v_rs_1920_){
_start:
{
uint8_t v___x_1921_; 
v___x_1921_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___redArg(v_m_1917_, v_w_1919_, v_epoch_1918_, v_rs_1920_);
return v___x_1921_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4___redArg___boxed(lean_object* v_m_1922_, lean_object* v_epoch_1923_, lean_object* v_w_1924_, lean_object* v_rs_1925_){
_start:
{
uint8_t v_res_1926_; lean_object* v_r_1927_; 
v_res_1926_ = lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4___redArg(v_m_1922_, v_epoch_1923_, v_w_1924_, v_rs_1925_);
v_r_1927_ = lean_box(v_res_1926_);
return v_r_1927_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4(lean_object* v_W_1928_, lean_object* v_A_1929_, lean_object* v_G_1930_, lean_object* v_m_1931_, lean_object* v_epoch_1932_, lean_object* v_w_1933_, lean_object* v_rs_1934_){
_start:
{
uint8_t v___x_1935_; 
v___x_1935_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___redArg(v_m_1931_, v_w_1933_, v_epoch_1932_, v_rs_1934_);
return v___x_1935_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4___boxed(lean_object* v_W_1936_, lean_object* v_A_1937_, lean_object* v_G_1938_, lean_object* v_m_1939_, lean_object* v_epoch_1940_, lean_object* v_w_1941_, lean_object* v_rs_1942_){
_start:
{
uint8_t v_res_1943_; lean_object* v_r_1944_; 
v_res_1943_ = lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4(v_W_1936_, v_A_1937_, v_G_1938_, v_m_1939_, v_epoch_1940_, v_w_1941_, v_rs_1942_);
v_r_1944_ = lean_box(v_res_1943_);
return v_r_1944_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__5(lean_object* v_W_1945_, lean_object* v_A_1946_, lean_object* v_G_1947_, lean_object* v_m_1948_, lean_object* v___x_1949_, lean_object* v_w_1950_, lean_object* v_a_1951_, lean_object* v_a_1952_){
_start:
{
lean_object* v___x_1953_; 
v___x_1953_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__5___redArg(v_m_1948_, v___x_1949_, v_w_1950_, v_a_1951_, v_a_1952_);
return v___x_1953_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9(lean_object* v_W_1954_, lean_object* v_A_1955_, lean_object* v_G_1956_, lean_object* v_m_1957_, lean_object* v_p_1958_, lean_object* v_q_1959_){
_start:
{
lean_object* v___x_1960_; 
v___x_1960_ = lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4Grounding_choose___at___00F4TreeMain_evaluate_spec__3_spec__5_spec__9___redArg(v_m_1957_, v_p_1958_, v_q_1959_);
return v___x_1960_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22(lean_object* v_next_1961_, lean_object* v_W_1962_, lean_object* v_S_1963_, lean_object* v_G_1964_, lean_object* v_m_1965_, lean_object* v_q_1966_, lean_object* v_x_1967_, lean_object* v_x_1968_, lean_object* v_p_1969_, lean_object* v_x_1970_){
_start:
{
uint8_t v___x_1971_; 
v___x_1971_ = lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22___redArg(v_next_1961_, v_m_1965_, v_q_1966_, v_x_1967_, v_x_1968_, v_p_1969_, v_x_1970_);
return v___x_1971_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22___boxed(lean_object* v_next_1972_, lean_object* v_W_1973_, lean_object* v_S_1974_, lean_object* v_G_1975_, lean_object* v_m_1976_, lean_object* v_q_1977_, lean_object* v_x_1978_, lean_object* v_x_1979_, lean_object* v_p_1980_, lean_object* v_x_1981_){
_start:
{
uint8_t v_res_1982_; lean_object* v_r_1983_; 
v_res_1982_ = lp_agiBlueprint_List_all___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__22(v_next_1972_, v_W_1973_, v_S_1974_, v_G_1975_, v_m_1976_, v_q_1977_, v_x_1978_, v_x_1979_, v_p_1980_, v_x_1981_);
lean_dec_ref(v_p_1980_);
lean_dec(v_x_1979_);
lean_dec(v_x_1978_);
v_r_1983_ = lean_box(v_res_1982_);
return v_r_1983_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23(lean_object* v___x_1984_, lean_object* v_a_1985_, lean_object* v_x_1986_){
_start:
{
uint8_t v___x_1987_; 
v___x_1987_ = lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23___redArg(v_a_1985_, v_x_1986_);
return v___x_1987_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23___boxed(lean_object* v___x_1988_, lean_object* v_a_1989_, lean_object* v_x_1990_){
_start:
{
uint8_t v_res_1991_; lean_object* v_r_1992_; 
v_res_1991_ = lp_agiBlueprint_List_elem___at___00F4Grounding_Adaptive_safe___at___00F4Grounding_Adaptive_accepted___at___00F4TreeMain_evaluate_spec__11_spec__17_spec__23(v___x_1988_, v_a_1989_, v_x_1990_);
lean_dec(v_x_1990_);
lean_dec(v_a_1989_);
lean_dec(v___x_1988_);
v_r_1992_ = lean_box(v_res_1991_);
return v_r_1992_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16(lean_object* v_W_1993_, lean_object* v_A_1994_, lean_object* v_G_1995_, lean_object* v_m_1996_, lean_object* v_w_1997_, lean_object* v_epoch_1998_, lean_object* v_x_1999_){
_start:
{
uint8_t v___x_2000_; 
v___x_2000_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___redArg(v_m_1996_, v_w_1997_, v_epoch_1998_, v_x_1999_);
return v___x_2000_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16___boxed(lean_object* v_W_2001_, lean_object* v_A_2002_, lean_object* v_G_2003_, lean_object* v_m_2004_, lean_object* v_w_2005_, lean_object* v_epoch_2006_, lean_object* v_x_2007_){
_start:
{
uint8_t v_res_2008_; lean_object* v_r_2009_; 
v_res_2008_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4TreeMain_evaluate_spec__2_spec__2_spec__4_spec__16(v_W_2001_, v_A_2002_, v_G_2003_, v_m_2004_, v_w_2005_, v_epoch_2006_, v_x_2007_);
v_r_2009_ = lean_box(v_res_2008_);
return v_r_2009_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0_spec__1_spec__2(size_t v_sz_2010_, size_t v_i_2011_, lean_object* v_bs_2012_){
_start:
{
uint8_t v___x_2013_; 
v___x_2013_ = lean_usize_dec_lt(v_i_2011_, v_sz_2010_);
if (v___x_2013_ == 0)
{
lean_object* v___x_2014_; 
v___x_2014_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2014_, 0, v_bs_2012_);
return v___x_2014_;
}
else
{
lean_object* v_v_2015_; lean_object* v___x_2016_; 
v_v_2015_ = lean_array_uget_borrowed(v_bs_2012_, v_i_2011_);
v___x_2016_ = l_Lean_Json_getBool_x3f(v_v_2015_);
if (lean_obj_tag(v___x_2016_) == 0)
{
lean_object* v_a_2017_; lean_object* v___x_2019_; uint8_t v_isShared_2020_; uint8_t v_isSharedCheck_2024_; 
lean_dec_ref(v_bs_2012_);
v_a_2017_ = lean_ctor_get(v___x_2016_, 0);
v_isSharedCheck_2024_ = !lean_is_exclusive(v___x_2016_);
if (v_isSharedCheck_2024_ == 0)
{
v___x_2019_ = v___x_2016_;
v_isShared_2020_ = v_isSharedCheck_2024_;
goto v_resetjp_2018_;
}
else
{
lean_inc(v_a_2017_);
lean_dec(v___x_2016_);
v___x_2019_ = lean_box(0);
v_isShared_2020_ = v_isSharedCheck_2024_;
goto v_resetjp_2018_;
}
v_resetjp_2018_:
{
lean_object* v___x_2022_; 
if (v_isShared_2020_ == 0)
{
v___x_2022_ = v___x_2019_;
goto v_reusejp_2021_;
}
else
{
lean_object* v_reuseFailAlloc_2023_; 
v_reuseFailAlloc_2023_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2023_, 0, v_a_2017_);
v___x_2022_ = v_reuseFailAlloc_2023_;
goto v_reusejp_2021_;
}
v_reusejp_2021_:
{
return v___x_2022_;
}
}
}
else
{
lean_object* v_a_2025_; lean_object* v___x_2026_; lean_object* v_bs_x27_2027_; size_t v___x_2028_; size_t v___x_2029_; lean_object* v___x_2030_; 
v_a_2025_ = lean_ctor_get(v___x_2016_, 0);
lean_inc(v_a_2025_);
lean_dec_ref_known(v___x_2016_, 1);
v___x_2026_ = lean_unsigned_to_nat(0u);
v_bs_x27_2027_ = lean_array_uset(v_bs_2012_, v_i_2011_, v___x_2026_);
v___x_2028_ = ((size_t)1ULL);
v___x_2029_ = lean_usize_add(v_i_2011_, v___x_2028_);
v___x_2030_ = lean_array_uset(v_bs_x27_2027_, v_i_2011_, v_a_2025_);
v_i_2011_ = v___x_2029_;
v_bs_2012_ = v___x_2030_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0_spec__1_spec__2___boxed(lean_object* v_sz_2032_, lean_object* v_i_2033_, lean_object* v_bs_2034_){
_start:
{
size_t v_sz_boxed_2035_; size_t v_i_boxed_2036_; lean_object* v_res_2037_; 
v_sz_boxed_2035_ = lean_unbox_usize(v_sz_2032_);
lean_dec(v_sz_2032_);
v_i_boxed_2036_ = lean_unbox_usize(v_i_2033_);
lean_dec(v_i_2033_);
v_res_2037_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0_spec__1_spec__2(v_sz_boxed_2035_, v_i_boxed_2036_, v_bs_2034_);
return v_res_2037_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0_spec__1(lean_object* v_x_2038_){
_start:
{
if (lean_obj_tag(v_x_2038_) == 4)
{
lean_object* v_elems_2039_; size_t v_sz_2040_; size_t v___x_2041_; lean_object* v___x_2042_; 
v_elems_2039_ = lean_ctor_get(v_x_2038_, 0);
lean_inc_ref(v_elems_2039_);
lean_dec_ref_known(v_x_2038_, 1);
v_sz_2040_ = lean_array_size(v_elems_2039_);
v___x_2041_ = ((size_t)0ULL);
v___x_2042_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0_spec__1_spec__2(v_sz_2040_, v___x_2041_, v_elems_2039_);
return v___x_2042_;
}
else
{
lean_object* v___x_2043_; lean_object* v___x_2044_; lean_object* v___x_2045_; lean_object* v___x_2046_; lean_object* v___x_2047_; lean_object* v___x_2048_; lean_object* v___x_2049_; 
v___x_2043_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_2044_ = lean_unsigned_to_nat(80u);
v___x_2045_ = l_Lean_Json_pretty(v_x_2038_, v___x_2044_);
v___x_2046_ = lean_string_append(v___x_2043_, v___x_2045_);
lean_dec_ref(v___x_2045_);
v___x_2047_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_2048_ = lean_string_append(v___x_2046_, v___x_2047_);
v___x_2049_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2049_, 0, v___x_2048_);
return v___x_2049_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0(lean_object* v_j_2050_){
_start:
{
lean_object* v___x_2051_; 
v___x_2051_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0_spec__1(v_j_2050_);
if (lean_obj_tag(v___x_2051_) == 0)
{
lean_object* v_a_2052_; lean_object* v___x_2054_; uint8_t v_isShared_2055_; uint8_t v_isSharedCheck_2059_; 
v_a_2052_ = lean_ctor_get(v___x_2051_, 0);
v_isSharedCheck_2059_ = !lean_is_exclusive(v___x_2051_);
if (v_isSharedCheck_2059_ == 0)
{
v___x_2054_ = v___x_2051_;
v_isShared_2055_ = v_isSharedCheck_2059_;
goto v_resetjp_2053_;
}
else
{
lean_inc(v_a_2052_);
lean_dec(v___x_2051_);
v___x_2054_ = lean_box(0);
v_isShared_2055_ = v_isSharedCheck_2059_;
goto v_resetjp_2053_;
}
v_resetjp_2053_:
{
lean_object* v___x_2057_; 
if (v_isShared_2055_ == 0)
{
v___x_2057_ = v___x_2054_;
goto v_reusejp_2056_;
}
else
{
lean_object* v_reuseFailAlloc_2058_; 
v_reuseFailAlloc_2058_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2058_, 0, v_a_2052_);
v___x_2057_ = v_reuseFailAlloc_2058_;
goto v_reusejp_2056_;
}
v_reusejp_2056_:
{
return v___x_2057_;
}
}
}
else
{
lean_object* v_a_2060_; lean_object* v___x_2062_; uint8_t v_isShared_2063_; uint8_t v_isSharedCheck_2068_; 
v_a_2060_ = lean_ctor_get(v___x_2051_, 0);
v_isSharedCheck_2068_ = !lean_is_exclusive(v___x_2051_);
if (v_isSharedCheck_2068_ == 0)
{
v___x_2062_ = v___x_2051_;
v_isShared_2063_ = v_isSharedCheck_2068_;
goto v_resetjp_2061_;
}
else
{
lean_inc(v_a_2060_);
lean_dec(v___x_2051_);
v___x_2062_ = lean_box(0);
v_isShared_2063_ = v_isSharedCheck_2068_;
goto v_resetjp_2061_;
}
v_resetjp_2061_:
{
lean_object* v___x_2064_; lean_object* v___x_2066_; 
v___x_2064_ = lean_array_to_list(v_a_2060_);
if (v_isShared_2063_ == 0)
{
lean_ctor_set(v___x_2062_, 0, v___x_2064_);
v___x_2066_ = v___x_2062_;
goto v_reusejp_2065_;
}
else
{
lean_object* v_reuseFailAlloc_2067_; 
v_reuseFailAlloc_2067_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2067_, 0, v___x_2064_);
v___x_2066_ = v_reuseFailAlloc_2067_;
goto v_reusejp_2065_;
}
v_reusejp_2065_:
{
return v___x_2066_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0(lean_object* v_j_2069_, lean_object* v_k_2070_){
_start:
{
lean_object* v___x_2071_; lean_object* v___x_2072_; 
v___x_2071_ = l_Lean_Json_getObjValD(v_j_2069_, v_k_2070_);
v___x_2072_ = lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0_spec__0(v___x_2071_);
return v___x_2072_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0___boxed(lean_object* v_j_2073_, lean_object* v_k_2074_){
_start:
{
lean_object* v_res_2075_; 
v_res_2075_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0(v_j_2073_, v_k_2074_);
lean_dec_ref(v_k_2074_);
return v_res_2075_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__3(void){
_start:
{
uint8_t v___x_2081_; lean_object* v___x_2082_; lean_object* v___x_2083_; 
v___x_2081_ = 1;
v___x_2082_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__2));
v___x_2083_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_2082_, v___x_2081_);
return v___x_2083_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__4(void){
_start:
{
lean_object* v___x_2084_; lean_object* v___x_2085_; lean_object* v___x_2086_; 
v___x_2084_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__5));
v___x_2085_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__3, &lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__3_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__3);
v___x_2086_ = lean_string_append(v___x_2085_, v___x_2084_);
return v___x_2086_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__6(void){
_start:
{
uint8_t v___x_2089_; lean_object* v___x_2090_; lean_object* v___x_2091_; 
v___x_2089_ = 1;
v___x_2090_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__5));
v___x_2091_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_2090_, v___x_2089_);
return v___x_2091_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__7(void){
_start:
{
lean_object* v___x_2092_; lean_object* v___x_2093_; lean_object* v___x_2094_; 
v___x_2092_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__6, &lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__6_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__6);
v___x_2093_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__4, &lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__4_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__4);
v___x_2094_ = lean_string_append(v___x_2093_, v___x_2092_);
return v___x_2094_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__8(void){
_start:
{
lean_object* v___x_2095_; lean_object* v___x_2096_; lean_object* v___x_2097_; 
v___x_2095_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_2096_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__7, &lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__7_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__7);
v___x_2097_ = lean_string_append(v___x_2096_, v___x_2095_);
return v___x_2097_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__11(void){
_start:
{
uint8_t v___x_2101_; lean_object* v___x_2102_; lean_object* v___x_2103_; 
v___x_2101_ = 1;
v___x_2102_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__10));
v___x_2103_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_2102_, v___x_2101_);
return v___x_2103_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__12(void){
_start:
{
lean_object* v___x_2104_; lean_object* v___x_2105_; lean_object* v___x_2106_; 
v___x_2104_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__11, &lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__11_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__11);
v___x_2105_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__4, &lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__4_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__4);
v___x_2106_ = lean_string_append(v___x_2105_, v___x_2104_);
return v___x_2106_;
}
}
static lean_object* _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__13(void){
_start:
{
lean_object* v___x_2107_; lean_object* v___x_2108_; lean_object* v___x_2109_; 
v___x_2107_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonRequest_fromJson___closed__10));
v___x_2108_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__12, &lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__12_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__12);
v___x_2109_ = lean_string_append(v___x_2108_, v___x_2107_);
return v___x_2109_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson(lean_object* v_json_2110_){
_start:
{
lean_object* v___x_2111_; lean_object* v___x_2112_; 
v___x_2111_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__0));
lean_inc(v_json_2110_);
v___x_2112_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonInstrument_fromJson_spec__0(v_json_2110_, v___x_2111_);
if (lean_obj_tag(v___x_2112_) == 0)
{
lean_object* v_a_2113_; lean_object* v___x_2115_; uint8_t v_isShared_2116_; uint8_t v_isSharedCheck_2122_; 
lean_dec(v_json_2110_);
v_a_2113_ = lean_ctor_get(v___x_2112_, 0);
v_isSharedCheck_2122_ = !lean_is_exclusive(v___x_2112_);
if (v_isSharedCheck_2122_ == 0)
{
v___x_2115_ = v___x_2112_;
v_isShared_2116_ = v_isSharedCheck_2122_;
goto v_resetjp_2114_;
}
else
{
lean_inc(v_a_2113_);
lean_dec(v___x_2112_);
v___x_2115_ = lean_box(0);
v_isShared_2116_ = v_isSharedCheck_2122_;
goto v_resetjp_2114_;
}
v_resetjp_2114_:
{
lean_object* v___x_2117_; lean_object* v___x_2118_; lean_object* v___x_2120_; 
v___x_2117_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__8, &lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__8_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__8);
v___x_2118_ = lean_string_append(v___x_2117_, v_a_2113_);
lean_dec(v_a_2113_);
if (v_isShared_2116_ == 0)
{
lean_ctor_set(v___x_2115_, 0, v___x_2118_);
v___x_2120_ = v___x_2115_;
goto v_reusejp_2119_;
}
else
{
lean_object* v_reuseFailAlloc_2121_; 
v_reuseFailAlloc_2121_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2121_, 0, v___x_2118_);
v___x_2120_ = v_reuseFailAlloc_2121_;
goto v_reusejp_2119_;
}
v_reusejp_2119_:
{
return v___x_2120_;
}
}
}
else
{
if (lean_obj_tag(v___x_2112_) == 0)
{
lean_object* v_a_2123_; lean_object* v___x_2125_; uint8_t v_isShared_2126_; uint8_t v_isSharedCheck_2130_; 
lean_dec(v_json_2110_);
v_a_2123_ = lean_ctor_get(v___x_2112_, 0);
v_isSharedCheck_2130_ = !lean_is_exclusive(v___x_2112_);
if (v_isSharedCheck_2130_ == 0)
{
v___x_2125_ = v___x_2112_;
v_isShared_2126_ = v_isSharedCheck_2130_;
goto v_resetjp_2124_;
}
else
{
lean_inc(v_a_2123_);
lean_dec(v___x_2112_);
v___x_2125_ = lean_box(0);
v_isShared_2126_ = v_isSharedCheck_2130_;
goto v_resetjp_2124_;
}
v_resetjp_2124_:
{
lean_object* v___x_2128_; 
if (v_isShared_2126_ == 0)
{
lean_ctor_set_tag(v___x_2125_, 0);
v___x_2128_ = v___x_2125_;
goto v_reusejp_2127_;
}
else
{
lean_object* v_reuseFailAlloc_2129_; 
v_reuseFailAlloc_2129_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2129_, 0, v_a_2123_);
v___x_2128_ = v_reuseFailAlloc_2129_;
goto v_reusejp_2127_;
}
v_reusejp_2127_:
{
return v___x_2128_;
}
}
}
else
{
lean_object* v_a_2131_; lean_object* v___x_2132_; lean_object* v___x_2133_; 
v_a_2131_ = lean_ctor_get(v___x_2112_, 0);
lean_inc(v_a_2131_);
lean_dec_ref_known(v___x_2112_, 1);
v___x_2132_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__9));
v___x_2133_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__4(v_json_2110_, v___x_2132_);
if (lean_obj_tag(v___x_2133_) == 0)
{
lean_object* v_a_2134_; lean_object* v___x_2136_; uint8_t v_isShared_2137_; uint8_t v_isSharedCheck_2143_; 
lean_dec(v_a_2131_);
v_a_2134_ = lean_ctor_get(v___x_2133_, 0);
v_isSharedCheck_2143_ = !lean_is_exclusive(v___x_2133_);
if (v_isSharedCheck_2143_ == 0)
{
v___x_2136_ = v___x_2133_;
v_isShared_2137_ = v_isSharedCheck_2143_;
goto v_resetjp_2135_;
}
else
{
lean_inc(v_a_2134_);
lean_dec(v___x_2133_);
v___x_2136_ = lean_box(0);
v_isShared_2137_ = v_isSharedCheck_2143_;
goto v_resetjp_2135_;
}
v_resetjp_2135_:
{
lean_object* v___x_2138_; lean_object* v___x_2139_; lean_object* v___x_2141_; 
v___x_2138_ = lean_obj_once(&lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__13, &lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__13_once, _init_lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson___closed__13);
v___x_2139_ = lean_string_append(v___x_2138_, v_a_2134_);
lean_dec(v_a_2134_);
if (v_isShared_2137_ == 0)
{
lean_ctor_set(v___x_2136_, 0, v___x_2139_);
v___x_2141_ = v___x_2136_;
goto v_reusejp_2140_;
}
else
{
lean_object* v_reuseFailAlloc_2142_; 
v_reuseFailAlloc_2142_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2142_, 0, v___x_2139_);
v___x_2141_ = v_reuseFailAlloc_2142_;
goto v_reusejp_2140_;
}
v_reusejp_2140_:
{
return v___x_2141_;
}
}
}
else
{
if (lean_obj_tag(v___x_2133_) == 0)
{
lean_object* v_a_2144_; lean_object* v___x_2146_; uint8_t v_isShared_2147_; uint8_t v_isSharedCheck_2151_; 
lean_dec(v_a_2131_);
v_a_2144_ = lean_ctor_get(v___x_2133_, 0);
v_isSharedCheck_2151_ = !lean_is_exclusive(v___x_2133_);
if (v_isSharedCheck_2151_ == 0)
{
v___x_2146_ = v___x_2133_;
v_isShared_2147_ = v_isSharedCheck_2151_;
goto v_resetjp_2145_;
}
else
{
lean_inc(v_a_2144_);
lean_dec(v___x_2133_);
v___x_2146_ = lean_box(0);
v_isShared_2147_ = v_isSharedCheck_2151_;
goto v_resetjp_2145_;
}
v_resetjp_2145_:
{
lean_object* v___x_2149_; 
if (v_isShared_2147_ == 0)
{
lean_ctor_set_tag(v___x_2146_, 0);
v___x_2149_ = v___x_2146_;
goto v_reusejp_2148_;
}
else
{
lean_object* v_reuseFailAlloc_2150_; 
v_reuseFailAlloc_2150_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2150_, 0, v_a_2144_);
v___x_2149_ = v_reuseFailAlloc_2150_;
goto v_reusejp_2148_;
}
v_reusejp_2148_:
{
return v___x_2149_;
}
}
}
else
{
lean_object* v_a_2152_; lean_object* v___x_2154_; uint8_t v_isShared_2155_; uint8_t v_isSharedCheck_2160_; 
v_a_2152_ = lean_ctor_get(v___x_2133_, 0);
v_isSharedCheck_2160_ = !lean_is_exclusive(v___x_2133_);
if (v_isSharedCheck_2160_ == 0)
{
v___x_2154_ = v___x_2133_;
v_isShared_2155_ = v_isSharedCheck_2160_;
goto v_resetjp_2153_;
}
else
{
lean_inc(v_a_2152_);
lean_dec(v___x_2133_);
v___x_2154_ = lean_box(0);
v_isShared_2155_ = v_isSharedCheck_2160_;
goto v_resetjp_2153_;
}
v_resetjp_2153_:
{
lean_object* v___x_2156_; lean_object* v___x_2158_; 
v___x_2156_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2156_, 0, v_a_2131_);
lean_ctor_set(v___x_2156_, 1, v_a_2152_);
if (v_isShared_2155_ == 0)
{
lean_ctor_set(v___x_2154_, 0, v___x_2156_);
v___x_2158_ = v___x_2154_;
goto v_reusejp_2157_;
}
else
{
lean_object* v_reuseFailAlloc_2159_; 
v_reuseFailAlloc_2159_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2159_, 0, v___x_2156_);
v___x_2158_ = v_reuseFailAlloc_2159_;
goto v_reusejp_2157_;
}
v_reusejp_2157_:
{
return v___x_2158_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_auditLine___lam__0(lean_object* v_replyCount_2163_, lean_object* v_a_2164_, lean_object* v_q_2165_){
_start:
{
lean_object* v_tape_2167_; lean_object* v_payload_2168_; lean_object* v___x_2173_; uint8_t v___x_2174_; 
v___x_2173_ = lean_array_get_size(v_a_2164_);
v___x_2174_ = lean_nat_dec_lt(v_q_2165_, v___x_2173_);
if (v___x_2174_ == 0)
{
lean_object* v___x_2175_; lean_object* v___x_2176_; 
v___x_2175_ = lean_box(0);
v___x_2176_ = lean_unsigned_to_nat(0u);
v_tape_2167_ = v___x_2175_;
v_payload_2168_ = v___x_2176_;
goto v___jp_2166_;
}
else
{
lean_object* v___x_2177_; lean_object* v_tape_2178_; lean_object* v_payload_2179_; 
v___x_2177_ = lean_array_fget_borrowed(v_a_2164_, v_q_2165_);
v_tape_2178_ = lean_ctor_get(v___x_2177_, 0);
v_payload_2179_ = lean_ctor_get(v___x_2177_, 1);
lean_inc(v_payload_2179_);
lean_inc(v_tape_2178_);
v_tape_2167_ = v_tape_2178_;
v_payload_2168_ = v_payload_2179_;
goto v___jp_2166_;
}
v___jp_2166_:
{
lean_object* v___x_2169_; lean_object* v___x_2170_; lean_object* v___x_2171_; lean_object* v___x_2172_; 
v___x_2169_ = lean_unsigned_to_nat(1u);
v___x_2170_ = lean_nat_add(v_replyCount_2163_, v___x_2169_);
v___x_2171_ = lean_nat_mod(v_payload_2168_, v___x_2170_);
lean_dec(v___x_2170_);
lean_dec(v_payload_2168_);
v___x_2172_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2172_, 0, v_tape_2167_);
lean_ctor_set(v___x_2172_, 1, v___x_2171_);
return v___x_2172_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_auditLine___lam__0___boxed(lean_object* v_replyCount_2180_, lean_object* v_a_2181_, lean_object* v_q_2182_){
_start:
{
lean_object* v_res_2183_; 
v_res_2183_ = lp_agiBlueprint_F4TreeMain_auditLine___lam__0(v_replyCount_2180_, v_a_2181_, v_q_2182_);
lean_dec(v_q_2182_);
lean_dec_ref(v_a_2181_);
lean_dec(v_replyCount_2180_);
return v_res_2183_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0_spec__0_spec__1(size_t v_sz_2184_, size_t v_i_2185_, lean_object* v_bs_2186_){
_start:
{
uint8_t v___x_2187_; 
v___x_2187_ = lean_usize_dec_lt(v_i_2185_, v_sz_2184_);
if (v___x_2187_ == 0)
{
lean_object* v___x_2188_; 
v___x_2188_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2188_, 0, v_bs_2186_);
return v___x_2188_;
}
else
{
lean_object* v_v_2189_; lean_object* v___x_2190_; 
v_v_2189_ = lean_array_uget_borrowed(v_bs_2186_, v_i_2185_);
lean_inc(v_v_2189_);
v___x_2190_ = lp_agiBlueprint_F4TreeMain_instFromJsonInstrument_fromJson(v_v_2189_);
if (lean_obj_tag(v___x_2190_) == 0)
{
lean_object* v_a_2191_; lean_object* v___x_2193_; uint8_t v_isShared_2194_; uint8_t v_isSharedCheck_2198_; 
lean_dec_ref(v_bs_2186_);
v_a_2191_ = lean_ctor_get(v___x_2190_, 0);
v_isSharedCheck_2198_ = !lean_is_exclusive(v___x_2190_);
if (v_isSharedCheck_2198_ == 0)
{
v___x_2193_ = v___x_2190_;
v_isShared_2194_ = v_isSharedCheck_2198_;
goto v_resetjp_2192_;
}
else
{
lean_inc(v_a_2191_);
lean_dec(v___x_2190_);
v___x_2193_ = lean_box(0);
v_isShared_2194_ = v_isSharedCheck_2198_;
goto v_resetjp_2192_;
}
v_resetjp_2192_:
{
lean_object* v___x_2196_; 
if (v_isShared_2194_ == 0)
{
v___x_2196_ = v___x_2193_;
goto v_reusejp_2195_;
}
else
{
lean_object* v_reuseFailAlloc_2197_; 
v_reuseFailAlloc_2197_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2197_, 0, v_a_2191_);
v___x_2196_ = v_reuseFailAlloc_2197_;
goto v_reusejp_2195_;
}
v_reusejp_2195_:
{
return v___x_2196_;
}
}
}
else
{
lean_object* v_a_2199_; lean_object* v___x_2200_; lean_object* v_bs_x27_2201_; size_t v___x_2202_; size_t v___x_2203_; lean_object* v___x_2204_; 
v_a_2199_ = lean_ctor_get(v___x_2190_, 0);
lean_inc(v_a_2199_);
lean_dec_ref_known(v___x_2190_, 1);
v___x_2200_ = lean_unsigned_to_nat(0u);
v_bs_x27_2201_ = lean_array_uset(v_bs_2186_, v_i_2185_, v___x_2200_);
v___x_2202_ = ((size_t)1ULL);
v___x_2203_ = lean_usize_add(v_i_2185_, v___x_2202_);
v___x_2204_ = lean_array_uset(v_bs_x27_2201_, v_i_2185_, v_a_2199_);
v_i_2185_ = v___x_2203_;
v_bs_2186_ = v___x_2204_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0_spec__0_spec__1___boxed(lean_object* v_sz_2206_, lean_object* v_i_2207_, lean_object* v_bs_2208_){
_start:
{
size_t v_sz_boxed_2209_; size_t v_i_boxed_2210_; lean_object* v_res_2211_; 
v_sz_boxed_2209_ = lean_unbox_usize(v_sz_2206_);
lean_dec(v_sz_2206_);
v_i_boxed_2210_ = lean_unbox_usize(v_i_2207_);
lean_dec(v_i_2207_);
v_res_2211_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0_spec__0_spec__1(v_sz_boxed_2209_, v_i_boxed_2210_, v_bs_2208_);
return v_res_2211_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0_spec__0(lean_object* v_x_2212_){
_start:
{
if (lean_obj_tag(v_x_2212_) == 4)
{
lean_object* v_elems_2213_; size_t v_sz_2214_; size_t v___x_2215_; lean_object* v___x_2216_; 
v_elems_2213_ = lean_ctor_get(v_x_2212_, 0);
lean_inc_ref(v_elems_2213_);
lean_dec_ref_known(v_x_2212_, 1);
v_sz_2214_ = lean_array_size(v_elems_2213_);
v___x_2215_ = ((size_t)0ULL);
v___x_2216_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0_spec__0_spec__1(v_sz_2214_, v___x_2215_, v_elems_2213_);
return v___x_2216_;
}
else
{
lean_object* v___x_2217_; lean_object* v___x_2218_; lean_object* v___x_2219_; lean_object* v___x_2220_; lean_object* v___x_2221_; lean_object* v___x_2222_; lean_object* v___x_2223_; 
v___x_2217_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__0));
v___x_2218_ = lean_unsigned_to_nat(80u);
v___x_2219_ = l_Lean_Json_pretty(v_x_2212_, v___x_2218_);
v___x_2220_ = lean_string_append(v___x_2217_, v___x_2219_);
lean_dec_ref(v___x_2219_);
v___x_2221_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_instFromJsonRequest_fromJson_spec__1_spec__2___closed__1));
v___x_2222_ = lean_string_append(v___x_2220_, v___x_2221_);
v___x_2223_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2223_, 0, v___x_2222_);
return v___x_2223_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0(lean_object* v_j_2224_, lean_object* v_k_2225_){
_start:
{
lean_object* v___x_2226_; lean_object* v___x_2227_; 
v___x_2226_ = l_Lean_Json_getObjValD(v_j_2224_, v_k_2225_);
v___x_2227_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0_spec__0(v___x_2226_);
return v___x_2227_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0___boxed(lean_object* v_j_2228_, lean_object* v_k_2229_){
_start:
{
lean_object* v_res_2230_; 
v_res_2230_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0(v_j_2228_, v_k_2229_);
lean_dec_ref(v_k_2229_);
return v_res_2230_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4TreeMain_auditLine_spec__1(lean_object* v_a_2231_, lean_object* v_a_2232_){
_start:
{
if (lean_obj_tag(v_a_2231_) == 0)
{
lean_object* v___x_2233_; 
v___x_2233_ = l_List_reverse___redArg(v_a_2232_);
return v___x_2233_;
}
else
{
lean_object* v_head_2234_; lean_object* v_tail_2235_; lean_object* v___x_2237_; uint8_t v_isShared_2238_; uint8_t v_isSharedCheck_2243_; 
v_head_2234_ = lean_ctor_get(v_a_2231_, 0);
v_tail_2235_ = lean_ctor_get(v_a_2231_, 1);
v_isSharedCheck_2243_ = !lean_is_exclusive(v_a_2231_);
if (v_isSharedCheck_2243_ == 0)
{
v___x_2237_ = v_a_2231_;
v_isShared_2238_ = v_isSharedCheck_2243_;
goto v_resetjp_2236_;
}
else
{
lean_inc(v_tail_2235_);
lean_inc(v_head_2234_);
lean_dec(v_a_2231_);
v___x_2237_ = lean_box(0);
v_isShared_2238_ = v_isSharedCheck_2243_;
goto v_resetjp_2236_;
}
v_resetjp_2236_:
{
lean_object* v___x_2240_; 
if (v_isShared_2238_ == 0)
{
lean_ctor_set(v___x_2237_, 1, v_a_2232_);
v___x_2240_ = v___x_2237_;
goto v_reusejp_2239_;
}
else
{
lean_object* v_reuseFailAlloc_2242_; 
v_reuseFailAlloc_2242_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2242_, 0, v_head_2234_);
lean_ctor_set(v_reuseFailAlloc_2242_, 1, v_a_2232_);
v___x_2240_ = v_reuseFailAlloc_2242_;
goto v_reusejp_2239_;
}
v_reusejp_2239_:
{
v_a_2231_ = v_tail_2235_;
v_a_2232_ = v___x_2240_;
goto _start;
}
}
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_auditLine_spec__2(lean_object* v_a_2244_, lean_object* v_as_2245_, size_t v_i_2246_, size_t v_stop_2247_){
_start:
{
uint8_t v___x_2248_; 
v___x_2248_ = lean_usize_dec_eq(v_i_2246_, v_stop_2247_);
if (v___x_2248_ == 0)
{
lean_object* v_replyCount_2249_; lean_object* v___x_2250_; lean_object* v_payload_2251_; uint8_t v___x_2252_; 
v_replyCount_2249_ = lean_ctor_get(v_a_2244_, 9);
v___x_2250_ = lean_array_uget_borrowed(v_as_2245_, v_i_2246_);
v_payload_2251_ = lean_ctor_get(v___x_2250_, 1);
v___x_2252_ = lean_nat_dec_lt(v_replyCount_2249_, v_payload_2251_);
if (v___x_2252_ == 0)
{
size_t v___x_2253_; size_t v___x_2254_; 
v___x_2253_ = ((size_t)1ULL);
v___x_2254_ = lean_usize_add(v_i_2246_, v___x_2253_);
v_i_2246_ = v___x_2254_;
goto _start;
}
else
{
return v___x_2252_;
}
}
else
{
uint8_t v___x_2256_; 
v___x_2256_ = 0;
return v___x_2256_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_auditLine_spec__2___boxed(lean_object* v_a_2257_, lean_object* v_as_2258_, lean_object* v_i_2259_, lean_object* v_stop_2260_){
_start:
{
size_t v_i_boxed_2261_; size_t v_stop_boxed_2262_; uint8_t v_res_2263_; lean_object* v_r_2264_; 
v_i_boxed_2261_ = lean_unbox_usize(v_i_2259_);
lean_dec(v_i_2259_);
v_stop_boxed_2262_ = lean_unbox_usize(v_stop_2260_);
lean_dec(v_stop_2260_);
v_res_2263_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_auditLine_spec__2(v_a_2257_, v_as_2258_, v_i_boxed_2261_, v_stop_boxed_2262_);
lean_dec_ref(v_as_2258_);
lean_dec_ref(v_a_2257_);
v_r_2264_ = lean_box(v_res_2263_);
return v_r_2264_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_auditLine(lean_object* v_j_2274_){
_start:
{
lean_object* v___x_2277_; lean_object* v___x_2278_; 
v___x_2277_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_auditLine___closed__2));
lean_inc(v_j_2274_);
v___x_2278_ = l_Lean_Json_getObjVal_x3f(v_j_2274_, v___x_2277_);
if (lean_obj_tag(v___x_2278_) == 0)
{
lean_dec(v_j_2274_);
return v___x_2278_;
}
else
{
lean_object* v_a_2279_; lean_object* v___x_2281_; uint8_t v_isShared_2282_; uint8_t v_isSharedCheck_2372_; 
v_a_2279_ = lean_ctor_get(v___x_2278_, 0);
v_isSharedCheck_2372_ = !lean_is_exclusive(v___x_2278_);
if (v_isSharedCheck_2372_ == 0)
{
v___x_2281_ = v___x_2278_;
v_isShared_2282_ = v_isSharedCheck_2372_;
goto v_resetjp_2280_;
}
else
{
lean_inc(v_a_2279_);
lean_dec(v___x_2278_);
v___x_2281_ = lean_box(0);
v_isShared_2282_ = v_isSharedCheck_2372_;
goto v_resetjp_2280_;
}
v_resetjp_2280_:
{
lean_object* v___x_2283_; 
v___x_2283_ = lp_agiBlueprint_F4TreeMain_readRequest(v_a_2279_);
if (lean_obj_tag(v___x_2283_) == 0)
{
lean_object* v_a_2284_; lean_object* v___x_2286_; uint8_t v_isShared_2287_; uint8_t v_isSharedCheck_2291_; 
lean_del_object(v___x_2281_);
lean_dec(v_j_2274_);
v_a_2284_ = lean_ctor_get(v___x_2283_, 0);
v_isSharedCheck_2291_ = !lean_is_exclusive(v___x_2283_);
if (v_isSharedCheck_2291_ == 0)
{
v___x_2286_ = v___x_2283_;
v_isShared_2287_ = v_isSharedCheck_2291_;
goto v_resetjp_2285_;
}
else
{
lean_inc(v_a_2284_);
lean_dec(v___x_2283_);
v___x_2286_ = lean_box(0);
v_isShared_2287_ = v_isSharedCheck_2291_;
goto v_resetjp_2285_;
}
v_resetjp_2285_:
{
lean_object* v___x_2289_; 
if (v_isShared_2287_ == 0)
{
v___x_2289_ = v___x_2286_;
goto v_reusejp_2288_;
}
else
{
lean_object* v_reuseFailAlloc_2290_; 
v_reuseFailAlloc_2290_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2290_, 0, v_a_2284_);
v___x_2289_ = v_reuseFailAlloc_2290_;
goto v_reusejp_2288_;
}
v_reusejp_2288_:
{
return v___x_2289_;
}
}
}
else
{
lean_object* v_a_2292_; lean_object* v___x_2293_; 
v_a_2292_ = lean_ctor_get(v___x_2283_, 0);
lean_inc_n(v_a_2292_, 2);
lean_dec_ref_known(v___x_2283_, 1);
v___x_2293_ = lp_agiBlueprint_F4TreeMain_evaluate(v_a_2292_);
if (lean_obj_tag(v___x_2293_) == 0)
{
lean_object* v_a_2294_; lean_object* v___x_2296_; uint8_t v_isShared_2297_; uint8_t v_isSharedCheck_2301_; 
lean_dec(v_a_2292_);
lean_del_object(v___x_2281_);
lean_dec(v_j_2274_);
v_a_2294_ = lean_ctor_get(v___x_2293_, 0);
v_isSharedCheck_2301_ = !lean_is_exclusive(v___x_2293_);
if (v_isSharedCheck_2301_ == 0)
{
v___x_2296_ = v___x_2293_;
v_isShared_2297_ = v_isSharedCheck_2301_;
goto v_resetjp_2295_;
}
else
{
lean_inc(v_a_2294_);
lean_dec(v___x_2293_);
v___x_2296_ = lean_box(0);
v_isShared_2297_ = v_isSharedCheck_2301_;
goto v_resetjp_2295_;
}
v_resetjp_2295_:
{
lean_object* v___x_2299_; 
if (v_isShared_2297_ == 0)
{
v___x_2299_ = v___x_2296_;
goto v_reusejp_2298_;
}
else
{
lean_object* v_reuseFailAlloc_2300_; 
v_reuseFailAlloc_2300_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2300_, 0, v_a_2294_);
v___x_2299_ = v_reuseFailAlloc_2300_;
goto v_reusejp_2298_;
}
v_reusejp_2298_:
{
return v___x_2299_;
}
}
}
else
{
lean_object* v_a_2302_; lean_object* v_fst_2303_; lean_object* v_snd_2304_; lean_object* v___x_2306_; uint8_t v_isShared_2307_; uint8_t v_isSharedCheck_2371_; 
v_a_2302_ = lean_ctor_get(v___x_2293_, 0);
lean_inc(v_a_2302_);
lean_dec_ref_known(v___x_2293_, 1);
v_fst_2303_ = lean_ctor_get(v_a_2302_, 0);
v_snd_2304_ = lean_ctor_get(v_a_2302_, 1);
v_isSharedCheck_2371_ = !lean_is_exclusive(v_a_2302_);
if (v_isSharedCheck_2371_ == 0)
{
v___x_2306_ = v_a_2302_;
v_isShared_2307_ = v_isSharedCheck_2371_;
goto v_resetjp_2305_;
}
else
{
lean_inc(v_snd_2304_);
lean_inc(v_fst_2303_);
lean_dec(v_a_2302_);
v___x_2306_ = lean_box(0);
v_isShared_2307_ = v_isSharedCheck_2371_;
goto v_resetjp_2305_;
}
v_resetjp_2305_:
{
lean_object* v___x_2308_; lean_object* v___x_2309_; 
v___x_2308_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_auditLine___closed__3));
v___x_2309_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4TreeMain_auditLine_spec__0(v_j_2274_, v___x_2308_);
if (lean_obj_tag(v___x_2309_) == 0)
{
lean_object* v_a_2310_; lean_object* v___x_2312_; uint8_t v_isShared_2313_; uint8_t v_isSharedCheck_2317_; 
lean_del_object(v___x_2306_);
lean_dec(v_snd_2304_);
lean_dec(v_fst_2303_);
lean_dec(v_a_2292_);
lean_del_object(v___x_2281_);
v_a_2310_ = lean_ctor_get(v___x_2309_, 0);
v_isSharedCheck_2317_ = !lean_is_exclusive(v___x_2309_);
if (v_isSharedCheck_2317_ == 0)
{
v___x_2312_ = v___x_2309_;
v_isShared_2313_ = v_isSharedCheck_2317_;
goto v_resetjp_2311_;
}
else
{
lean_inc(v_a_2310_);
lean_dec(v___x_2309_);
v___x_2312_ = lean_box(0);
v_isShared_2313_ = v_isSharedCheck_2317_;
goto v_resetjp_2311_;
}
v_resetjp_2311_:
{
lean_object* v___x_2315_; 
if (v_isShared_2313_ == 0)
{
v___x_2315_ = v___x_2312_;
goto v_reusejp_2314_;
}
else
{
lean_object* v_reuseFailAlloc_2316_; 
v_reuseFailAlloc_2316_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2316_, 0, v_a_2310_);
v___x_2315_ = v_reuseFailAlloc_2316_;
goto v_reusejp_2314_;
}
v_reusejp_2314_:
{
return v___x_2315_;
}
}
}
else
{
lean_object* v_a_2318_; lean_object* v___x_2320_; uint8_t v_isShared_2321_; uint8_t v_isSharedCheck_2370_; 
v_a_2318_ = lean_ctor_get(v___x_2309_, 0);
v_isSharedCheck_2370_ = !lean_is_exclusive(v___x_2309_);
if (v_isSharedCheck_2370_ == 0)
{
v___x_2320_ = v___x_2309_;
v_isShared_2321_ = v_isSharedCheck_2370_;
goto v_resetjp_2319_;
}
else
{
lean_inc(v_a_2318_);
lean_dec(v___x_2309_);
v___x_2320_ = lean_box(0);
v_isShared_2321_ = v_isSharedCheck_2370_;
goto v_resetjp_2319_;
}
v_resetjp_2319_:
{
lean_object* v_prices_2322_; lean_object* v_replyCount_2323_; lean_object* v___x_2324_; lean_object* v___x_2325_; uint8_t v___x_2326_; 
v_prices_2322_ = lean_ctor_get(v_a_2292_, 3);
v_replyCount_2323_ = lean_ctor_get(v_a_2292_, 9);
v___x_2324_ = lean_array_get_size(v_a_2318_);
v___x_2325_ = lean_array_get_size(v_prices_2322_);
v___x_2326_ = lean_nat_dec_eq(v___x_2324_, v___x_2325_);
if (v___x_2326_ == 0)
{
lean_del_object(v___x_2320_);
lean_dec(v_a_2318_);
lean_del_object(v___x_2306_);
lean_dec(v_snd_2304_);
lean_dec(v_fst_2303_);
lean_dec(v_a_2292_);
lean_del_object(v___x_2281_);
goto v___jp_2275_;
}
else
{
lean_object* v___f_2327_; lean_object* v___x_2328_; lean_object* v___x_2365_; uint8_t v___x_2366_; 
lean_inc(v_a_2318_);
lean_inc(v_replyCount_2323_);
v___f_2327_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4TreeMain_auditLine___lam__0___boxed), 3, 2);
lean_closure_set(v___f_2327_, 0, v_replyCount_2323_);
lean_closure_set(v___f_2327_, 1, v_a_2318_);
lean_inc(v_a_2292_);
v___x_2328_ = lp_agiBlueprint_F4TreeMain_model(v_a_2292_);
v___x_2365_ = lean_unsigned_to_nat(0u);
v___x_2366_ = lean_nat_dec_lt(v___x_2365_, v___x_2324_);
if (v___x_2366_ == 0)
{
lean_dec(v_a_2318_);
lean_dec(v_a_2292_);
goto v___jp_2329_;
}
else
{
if (v___x_2366_ == 0)
{
lean_dec(v_a_2318_);
lean_dec(v_a_2292_);
goto v___jp_2329_;
}
else
{
size_t v___x_2367_; size_t v___x_2368_; uint8_t v___x_2369_; 
v___x_2367_ = ((size_t)0ULL);
v___x_2368_ = lean_usize_of_nat(v___x_2324_);
v___x_2369_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00F4TreeMain_auditLine_spec__2(v_a_2292_, v_a_2318_, v___x_2367_, v___x_2368_);
lean_dec(v_a_2318_);
lean_dec(v_a_2292_);
if (v___x_2369_ == 0)
{
goto v___jp_2329_;
}
else
{
lean_dec_ref(v___x_2328_);
lean_dec_ref(v___f_2327_);
lean_del_object(v___x_2320_);
lean_del_object(v___x_2306_);
lean_dec(v_snd_2304_);
lean_dec(v_fst_2303_);
lean_del_object(v___x_2281_);
goto v___jp_2275_;
}
}
}
v___jp_2329_:
{
lean_object* v___x_2330_; lean_object* v_action_2331_; lean_object* v_attempts_2332_; lean_object* v_spend_2333_; lean_object* v___x_2334_; lean_object* v___x_2335_; lean_object* v___x_2337_; 
lean_inc_ref(v___f_2327_);
lean_inc(v_fst_2303_);
lean_inc_ref(v___x_2328_);
v___x_2330_ = lp_agiBlueprint_F4Grounding_Adaptive_execute___redArg(v___x_2328_, v_fst_2303_, v___f_2327_);
v_action_2331_ = lean_ctor_get(v___x_2330_, 0);
lean_inc(v_action_2331_);
v_attempts_2332_ = lean_ctor_get(v___x_2330_, 1);
lean_inc(v_attempts_2332_);
v_spend_2333_ = lean_ctor_get(v___x_2330_, 2);
lean_inc(v_spend_2333_);
lean_dec_ref(v___x_2330_);
v___x_2334_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_auditLine___closed__4));
v___x_2335_ = l_Lean_JsonNumber_fromNat(v_action_2331_);
if (v_isShared_2282_ == 0)
{
lean_ctor_set_tag(v___x_2281_, 2);
lean_ctor_set(v___x_2281_, 0, v___x_2335_);
v___x_2337_ = v___x_2281_;
goto v_reusejp_2336_;
}
else
{
lean_object* v_reuseFailAlloc_2364_; 
v_reuseFailAlloc_2364_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2364_, 0, v___x_2335_);
v___x_2337_ = v_reuseFailAlloc_2364_;
goto v_reusejp_2336_;
}
v_reusejp_2336_:
{
lean_object* v___x_2339_; 
if (v_isShared_2307_ == 0)
{
lean_ctor_set(v___x_2306_, 1, v___x_2337_);
lean_ctor_set(v___x_2306_, 0, v___x_2334_);
v___x_2339_ = v___x_2306_;
goto v_reusejp_2338_;
}
else
{
lean_object* v_reuseFailAlloc_2363_; 
v_reuseFailAlloc_2363_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2363_, 0, v___x_2334_);
lean_ctor_set(v_reuseFailAlloc_2363_, 1, v___x_2337_);
v___x_2339_ = v_reuseFailAlloc_2363_;
goto v_reusejp_2338_;
}
v_reusejp_2338_:
{
lean_object* v___x_2340_; lean_object* v___x_2341_; lean_object* v___x_2342_; lean_object* v___x_2343_; lean_object* v___x_2344_; lean_object* v___x_2345_; lean_object* v___x_2346_; lean_object* v___x_2347_; lean_object* v___x_2348_; lean_object* v___x_2349_; lean_object* v___x_2350_; lean_object* v___x_2351_; lean_object* v___x_2352_; lean_object* v___x_2353_; lean_object* v___x_2354_; lean_object* v___x_2355_; lean_object* v___x_2356_; lean_object* v___x_2357_; lean_object* v___x_2358_; lean_object* v___x_2359_; lean_object* v___x_2361_; 
v___x_2340_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_auditLine___closed__5));
v___x_2341_ = l_Lean_JsonNumber_fromNat(v_spend_2333_);
v___x_2342_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_2342_, 0, v___x_2341_);
v___x_2343_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2343_, 0, v___x_2340_);
lean_ctor_set(v___x_2343_, 1, v___x_2342_);
v___x_2344_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_auditLine___closed__6));
v___x_2345_ = l_Lean_JsonNumber_fromNat(v_attempts_2332_);
v___x_2346_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_2346_, 0, v___x_2345_);
v___x_2347_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2347_, 0, v___x_2344_);
lean_ctor_set(v___x_2347_, 1, v___x_2346_);
v___x_2348_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_auditLine___closed__7));
v___x_2349_ = lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(v___x_2328_, v_fst_2303_, v___f_2327_);
v___x_2350_ = lean_box(0);
v___x_2351_ = lp_agiBlueprint_List_mapTR_loop___at___00F4TreeMain_auditLine_spec__1(v___x_2349_, v___x_2350_);
v___x_2352_ = lp_agiBlueprint_Lean_List_toJson___at___00F4TreeMain_evaluate_spec__7(v___x_2351_);
v___x_2353_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2353_, 0, v___x_2348_);
lean_ctor_set(v___x_2353_, 1, v___x_2352_);
v___x_2354_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2354_, 0, v___x_2353_);
lean_ctor_set(v___x_2354_, 1, v___x_2350_);
v___x_2355_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2355_, 0, v___x_2347_);
lean_ctor_set(v___x_2355_, 1, v___x_2354_);
v___x_2356_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2356_, 0, v___x_2343_);
lean_ctor_set(v___x_2356_, 1, v___x_2355_);
v___x_2357_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2357_, 0, v___x_2339_);
lean_ctor_set(v___x_2357_, 1, v___x_2356_);
v___x_2358_ = l_Lean_Json_mkObj(v___x_2357_);
lean_dec_ref_known(v___x_2357_, 2);
v___x_2359_ = l_Lean_Json_mergeObj(v_snd_2304_, v___x_2358_);
if (v_isShared_2321_ == 0)
{
lean_ctor_set(v___x_2320_, 0, v___x_2359_);
v___x_2361_ = v___x_2320_;
goto v_reusejp_2360_;
}
else
{
lean_object* v_reuseFailAlloc_2362_; 
v_reuseFailAlloc_2362_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2362_, 0, v___x_2359_);
v___x_2361_ = v_reuseFailAlloc_2362_;
goto v_reusejp_2360_;
}
v_reusejp_2360_:
{
return v___x_2361_;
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
v___jp_2275_:
{
lean_object* v___x_2276_; 
v___x_2276_ = ((lean_object*)(lp_agiBlueprint_F4TreeMain_auditLine___closed__1));
return v___x_2276_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0___redArg(lean_object* v_val_2373_, lean_object* v_val_2374_, uint8_t v_audit_2375_){
_start:
{
lean_object* v_getLine_2377_; lean_object* v___x_2378_; 
v_getLine_2377_ = lean_ctor_get(v_val_2373_, 3);
lean_inc_ref(v_getLine_2377_);
v___x_2378_ = lean_apply_1(v_getLine_2377_, lean_box(0));
if (lean_obj_tag(v___x_2378_) == 0)
{
lean_object* v_a_2379_; lean_object* v___x_2381_; uint8_t v_isShared_2382_; uint8_t v_isSharedCheck_2416_; 
v_a_2379_ = lean_ctor_get(v___x_2378_, 0);
v_isSharedCheck_2416_ = !lean_is_exclusive(v___x_2378_);
if (v_isSharedCheck_2416_ == 0)
{
v___x_2381_ = v___x_2378_;
v_isShared_2382_ = v_isSharedCheck_2416_;
goto v_resetjp_2380_;
}
else
{
lean_inc(v_a_2379_);
lean_dec(v___x_2378_);
v___x_2381_ = lean_box(0);
v_isShared_2382_ = v_isSharedCheck_2416_;
goto v_resetjp_2380_;
}
v_resetjp_2380_:
{
lean_object* v_a_2384_; lean_object* v_a_2391_; lean_object* v___y_2397_; lean_object* v___x_2400_; lean_object* v___x_2401_; uint8_t v___x_2402_; 
v___x_2400_ = lean_string_utf8_byte_size(v_a_2379_);
v___x_2401_ = lean_unsigned_to_nat(0u);
v___x_2402_ = lean_nat_dec_eq(v___x_2400_, v___x_2401_);
if (v___x_2402_ == 0)
{
lean_object* v___x_2403_; 
v___x_2403_ = l_Lean_Json_parse(v_a_2379_);
if (lean_obj_tag(v___x_2403_) == 0)
{
v___y_2397_ = v___x_2403_;
goto v___jp_2396_;
}
else
{
if (v_audit_2375_ == 0)
{
lean_object* v_a_2404_; lean_object* v___x_2405_; 
v_a_2404_ = lean_ctor_get(v___x_2403_, 0);
lean_inc(v_a_2404_);
lean_dec_ref_known(v___x_2403_, 1);
v___x_2405_ = lp_agiBlueprint_F4TreeMain_readRequest(v_a_2404_);
if (lean_obj_tag(v___x_2405_) == 0)
{
lean_object* v_a_2406_; 
lean_dec_ref(v_val_2374_);
lean_dec_ref(v_val_2373_);
v_a_2406_ = lean_ctor_get(v___x_2405_, 0);
lean_inc(v_a_2406_);
lean_dec_ref_known(v___x_2405_, 1);
v_a_2391_ = v_a_2406_;
goto v___jp_2390_;
}
else
{
lean_object* v_a_2407_; lean_object* v___x_2408_; 
v_a_2407_ = lean_ctor_get(v___x_2405_, 0);
lean_inc(v_a_2407_);
lean_dec_ref_known(v___x_2405_, 1);
v___x_2408_ = lp_agiBlueprint_F4TreeMain_evaluate(v_a_2407_);
if (lean_obj_tag(v___x_2408_) == 0)
{
lean_object* v_a_2409_; 
lean_dec_ref(v_val_2374_);
lean_dec_ref(v_val_2373_);
v_a_2409_ = lean_ctor_get(v___x_2408_, 0);
lean_inc(v_a_2409_);
lean_dec_ref_known(v___x_2408_, 1);
v_a_2391_ = v_a_2409_;
goto v___jp_2390_;
}
else
{
lean_object* v_a_2410_; lean_object* v_snd_2411_; 
lean_del_object(v___x_2381_);
v_a_2410_ = lean_ctor_get(v___x_2408_, 0);
lean_inc(v_a_2410_);
lean_dec_ref_known(v___x_2408_, 1);
v_snd_2411_ = lean_ctor_get(v_a_2410_, 1);
lean_inc(v_snd_2411_);
lean_dec(v_a_2410_);
v_a_2384_ = v_snd_2411_;
goto v___jp_2383_;
}
}
}
else
{
lean_object* v_a_2412_; lean_object* v___x_2413_; 
v_a_2412_ = lean_ctor_get(v___x_2403_, 0);
lean_inc(v_a_2412_);
lean_dec_ref_known(v___x_2403_, 1);
v___x_2413_ = lp_agiBlueprint_F4TreeMain_auditLine(v_a_2412_);
v___y_2397_ = v___x_2413_;
goto v___jp_2396_;
}
}
}
else
{
lean_object* v___x_2414_; lean_object* v___x_2415_; 
lean_del_object(v___x_2381_);
lean_dec(v_a_2379_);
lean_dec_ref(v_val_2374_);
lean_dec_ref(v_val_2373_);
v___x_2414_ = lean_box(0);
v___x_2415_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2415_, 0, v___x_2414_);
return v___x_2415_;
}
v___jp_2383_:
{
lean_object* v___x_2385_; lean_object* v___x_2386_; 
v___x_2385_ = l_Lean_Json_compress(v_a_2384_);
lean_inc_ref(v_val_2374_);
v___x_2386_ = l_IO_FS_Stream_putStrLn(v_val_2374_, v___x_2385_);
if (lean_obj_tag(v___x_2386_) == 0)
{
lean_object* v_flush_2387_; lean_object* v___x_2388_; 
lean_dec_ref_known(v___x_2386_, 1);
v_flush_2387_ = lean_ctor_get(v_val_2374_, 0);
lean_inc_ref(v_flush_2387_);
v___x_2388_ = lean_apply_1(v_flush_2387_, lean_box(0));
if (lean_obj_tag(v___x_2388_) == 0)
{
lean_dec_ref_known(v___x_2388_, 1);
goto _start;
}
else
{
lean_dec_ref(v_val_2374_);
lean_dec_ref(v_val_2373_);
return v___x_2388_;
}
}
else
{
lean_dec_ref(v_val_2374_);
lean_dec_ref(v_val_2373_);
return v___x_2386_;
}
}
v___jp_2390_:
{
lean_object* v___x_2392_; lean_object* v___x_2394_; 
v___x_2392_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_2392_, 0, v_a_2391_);
if (v_isShared_2382_ == 0)
{
lean_ctor_set_tag(v___x_2381_, 1);
lean_ctor_set(v___x_2381_, 0, v___x_2392_);
v___x_2394_ = v___x_2381_;
goto v_reusejp_2393_;
}
else
{
lean_object* v_reuseFailAlloc_2395_; 
v_reuseFailAlloc_2395_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2395_, 0, v___x_2392_);
v___x_2394_ = v_reuseFailAlloc_2395_;
goto v_reusejp_2393_;
}
v_reusejp_2393_:
{
return v___x_2394_;
}
}
v___jp_2396_:
{
if (lean_obj_tag(v___y_2397_) == 0)
{
lean_object* v_a_2398_; 
lean_dec_ref(v_val_2374_);
lean_dec_ref(v_val_2373_);
v_a_2398_ = lean_ctor_get(v___y_2397_, 0);
lean_inc(v_a_2398_);
lean_dec_ref_known(v___y_2397_, 1);
v_a_2391_ = v_a_2398_;
goto v___jp_2390_;
}
else
{
lean_object* v_a_2399_; 
lean_del_object(v___x_2381_);
v_a_2399_ = lean_ctor_get(v___y_2397_, 0);
lean_inc(v_a_2399_);
lean_dec_ref_known(v___y_2397_, 1);
v_a_2384_ = v_a_2399_;
goto v___jp_2383_;
}
}
}
}
else
{
lean_object* v_a_2417_; lean_object* v___x_2419_; uint8_t v_isShared_2420_; uint8_t v_isSharedCheck_2424_; 
lean_dec_ref(v_val_2374_);
lean_dec_ref(v_val_2373_);
v_a_2417_ = lean_ctor_get(v___x_2378_, 0);
v_isSharedCheck_2424_ = !lean_is_exclusive(v___x_2378_);
if (v_isSharedCheck_2424_ == 0)
{
v___x_2419_ = v___x_2378_;
v_isShared_2420_ = v_isSharedCheck_2424_;
goto v_resetjp_2418_;
}
else
{
lean_inc(v_a_2417_);
lean_dec(v___x_2378_);
v___x_2419_ = lean_box(0);
v_isShared_2420_ = v_isSharedCheck_2424_;
goto v_resetjp_2418_;
}
v_resetjp_2418_:
{
lean_object* v___x_2422_; 
if (v_isShared_2420_ == 0)
{
v___x_2422_ = v___x_2419_;
goto v_reusejp_2421_;
}
else
{
lean_object* v_reuseFailAlloc_2423_; 
v_reuseFailAlloc_2423_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2423_, 0, v_a_2417_);
v___x_2422_ = v_reuseFailAlloc_2423_;
goto v_reusejp_2421_;
}
v_reusejp_2421_:
{
return v___x_2422_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0___redArg___boxed(lean_object* v_val_2425_, lean_object* v_val_2426_, lean_object* v_audit_2427_, lean_object* v___y_2428_){
_start:
{
uint8_t v_audit_boxed_2429_; lean_object* v_res_2430_; 
v_audit_boxed_2429_ = lean_unbox(v_audit_2427_);
v_res_2430_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0___redArg(v_val_2425_, v_val_2426_, v_audit_boxed_2429_);
return v_res_2430_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_service(uint8_t v_audit_2431_){
_start:
{
lean_object* v___x_2433_; lean_object* v___x_2434_; lean_object* v___x_2435_; 
v___x_2433_ = lean_get_stdin();
v___x_2434_ = lean_get_stdout();
v___x_2435_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0___redArg(v___x_2433_, v___x_2434_, v_audit_2431_);
if (lean_obj_tag(v___x_2435_) == 0)
{
lean_object* v___x_2437_; uint8_t v_isShared_2438_; uint8_t v_isSharedCheck_2443_; 
v_isSharedCheck_2443_ = !lean_is_exclusive(v___x_2435_);
if (v_isSharedCheck_2443_ == 0)
{
lean_object* v_unused_2444_; 
v_unused_2444_ = lean_ctor_get(v___x_2435_, 0);
lean_dec(v_unused_2444_);
v___x_2437_ = v___x_2435_;
v_isShared_2438_ = v_isSharedCheck_2443_;
goto v_resetjp_2436_;
}
else
{
lean_dec(v___x_2435_);
v___x_2437_ = lean_box(0);
v_isShared_2438_ = v_isSharedCheck_2443_;
goto v_resetjp_2436_;
}
v_resetjp_2436_:
{
lean_object* v___x_2439_; lean_object* v___x_2441_; 
v___x_2439_ = lean_box(0);
if (v_isShared_2438_ == 0)
{
lean_ctor_set(v___x_2437_, 0, v___x_2439_);
v___x_2441_ = v___x_2437_;
goto v_reusejp_2440_;
}
else
{
lean_object* v_reuseFailAlloc_2442_; 
v_reuseFailAlloc_2442_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2442_, 0, v___x_2439_);
v___x_2441_ = v_reuseFailAlloc_2442_;
goto v_reusejp_2440_;
}
v_reusejp_2440_:
{
return v___x_2441_;
}
}
}
else
{
return v___x_2435_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4TreeMain_service___boxed(lean_object* v_audit_2445_, lean_object* v_a_2446_){
_start:
{
uint8_t v_audit_boxed_2447_; lean_object* v_res_2448_; 
v_audit_boxed_2447_ = lean_unbox(v_audit_2445_);
v_res_2448_ = lp_agiBlueprint_F4TreeMain_service(v_audit_boxed_2447_);
return v_res_2448_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0(lean_object* v_val_2449_, lean_object* v_val_2450_, uint8_t v_audit_2451_, lean_object* v_inst_2452_, lean_object* v_a_2453_){
_start:
{
lean_object* v___x_2455_; 
v___x_2455_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0___redArg(v_val_2449_, v_val_2450_, v_audit_2451_);
return v___x_2455_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0___boxed(lean_object* v_val_2456_, lean_object* v_val_2457_, lean_object* v_audit_2458_, lean_object* v_inst_2459_, lean_object* v_a_2460_, lean_object* v___y_2461_){
_start:
{
uint8_t v_audit_boxed_2462_; lean_object* v_res_2463_; 
v_audit_boxed_2462_ = lean_unbox(v_audit_2458_);
v_res_2463_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00F4TreeMain_service_spec__0(v_val_2456_, v_val_2457_, v_audit_boxed_2462_, v_inst_2459_, v_a_2460_);
return v_res_2463_;
}
}
LEAN_EXPORT lean_object* _lean_main(lean_object* v_args_2468_){
_start:
{
if (lean_obj_tag(v_args_2468_) == 0)
{
uint8_t v___x_2473_; lean_object* v___x_2474_; 
v___x_2473_ = 0;
v___x_2474_ = lp_agiBlueprint_F4TreeMain_service(v___x_2473_);
return v___x_2474_;
}
else
{
lean_object* v_head_2475_; lean_object* v_tail_2476_; lean_object* v___x_2477_; uint8_t v___x_2478_; 
v_head_2475_ = lean_ctor_get(v_args_2468_, 0);
lean_inc(v_head_2475_);
v_tail_2476_ = lean_ctor_get(v_args_2468_, 1);
lean_inc(v_tail_2476_);
lean_dec_ref_known(v_args_2468_, 2);
v___x_2477_ = ((lean_object*)(lp_agiBlueprint_main___closed__2));
v___x_2478_ = lean_string_dec_eq(v_head_2475_, v___x_2477_);
lean_dec(v_head_2475_);
if (v___x_2478_ == 0)
{
lean_dec(v_tail_2476_);
goto v___jp_2470_;
}
else
{
if (lean_obj_tag(v_tail_2476_) == 0)
{
lean_object* v___x_2479_; 
v___x_2479_ = lp_agiBlueprint_F4TreeMain_service(v___x_2478_);
return v___x_2479_;
}
else
{
lean_dec(v_tail_2476_);
goto v___jp_2470_;
}
}
}
v___jp_2470_:
{
lean_object* v___x_2471_; lean_object* v___x_2472_; 
v___x_2471_ = ((lean_object*)(lp_agiBlueprint_main___closed__1));
v___x_2472_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2472_, 0, v___x_2471_);
return v___x_2472_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object* v_args_2480_, lean_object* v_a_2481_){
_start:
{
lean_object* v_res_2482_; 
v_res_2482_ = _lean_main(v_args_2480_);
return v_res_2482_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F4Tree(uint8_t builtin);
lean_object* initialize_Lean_Data_Json(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F4TreeMain(uint8_t builtin) {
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
res = initialize_agiBlueprint_F4Tree(builtin);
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
  res = initialize_agiBlueprint_F4TreeMain(1 /* builtin */);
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
