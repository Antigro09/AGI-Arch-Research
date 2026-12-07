// Lean compiler output
// Module: F4History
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
lean_object* lp_agiBlueprint_F4Grounding_candidates___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
uint8_t l_Nat_testBit(lean_object*, lean_object*);
lean_object* l_Bool_toNat(uint8_t);
uint8_t l_List_isEmpty___redArg(lean_object*);
lean_object* l_Lean_Json_getObjValD(lean_object*, lean_object*);
lean_object* l_Lean_Json_getBool_x3f(lean_object*);
lean_object* l_List_get_x3fInternal___redArg(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_List_range(lean_object*);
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
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* lp_agiBlueprint_F4Grounding_choose___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_offerRisk___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr3(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Json_getObj_x3f(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* l_Lean_Json_getStr_x3f(lean_object*);
lean_object* lean_array_mk(lean_object*);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* l_Lean_JsonNumber_fromNat(lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* l_IO_FS_Stream_putStrLn(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_Lean_Json_parse(lean_object*);
lean_object* l_instDecidableEqFin___boxed(lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_List_foldl___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_instBEqOfDecidableEq___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*);
lean_object* l_List_contains___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_filterTR_loop___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_run___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_runStep___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_get_stdin();
lean_object* lean_get_stdout();
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_execute___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_observed___redArg(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_Adaptive_consume___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_catalog___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_catalog___lam__0___boxed(lean_object*);
static const lean_closure_object lp_agiBlueprint_F4Grounding_History_catalog___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_History_catalog___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_History_catalog___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_catalog___closed__0_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_catalog___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_catalog___closed__1;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_catalog;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorIdx(uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorIdx___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorElim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorElim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorElim(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_fork_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_fork_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_fork_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_fork_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_compound_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_compound_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_compound_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_compound_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_inspection_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_inspection_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_inspection_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_inspection_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_Family_ofNat(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ofNat___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_instDecidableEqFamily(uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_instDecidableEqFamily___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorIdx(uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorIdx___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorElim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorElim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorElim(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_familiar_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_familiar_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_familiar_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_familiar_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_inversion_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_inversion_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_inversion_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_inversion_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_doubleInversion_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_doubleInversion_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_doubleInversion_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_doubleInversion_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossLock_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossLock_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossLock_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossLock_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossKey_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossKey_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossKey_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossKey_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_Rule_ofNat(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ofNat___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_instDecidableEqRule(uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_instDecidableEqRule___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_bit(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_bit___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_contact(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_contact___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_strike(uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_strike___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_keyForRule(uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_keyForRule___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_moved(uint8_t, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_moved___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_carry(uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_carry___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_pack(uint8_t, uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_pack___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_arrive(uint8_t, uint8_t, lean_object*, lean_object*, uint8_t, uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_arrive___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_possible(uint8_t, uint8_t, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_possible___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_all___at___00F4Grounding_History_consistent_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_all___at___00F4Grounding_History_consistent_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_consistent(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_consistent___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00F4Grounding_History_updateSupport_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00F4Grounding_History_updateSupport_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_History_updateSupport_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_updateSupport_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_updateSupport(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_updateSupport___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_receipts___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_receipts(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4History_0__F4Grounding_History_receipts_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4History_0__F4Grounding_History_receipts_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4History_0__F4Grounding_History_receipts_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_restrict___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_restrict(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__2(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__2___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__3(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__3___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__4___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9_spec__10___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9_spec__10___closed__0 = (const lean_object*)&lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9_spec__10___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9_spec__10(lean_object*);
static const lean_string_object lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "expected pair, got '"};
static const lean_object* lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9___closed__0 = (const lean_object*)&lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9___closed__0_value;
static const lean_string_object lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9___closed__1 = (const lean_object*)&lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__10(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__10___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "expected JSON array, got '"};
static const lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7___closed__0 = (const lean_object*)&lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0_spec__4_spec__6(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0_spec__4_spec__6___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0_spec__4(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "prior"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__0_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "F4Grounding"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "History"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__2 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__2_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "Request"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__3 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__4_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(198, 120, 213, 179, 41, 97, 109, 62)}};
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__4_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__4_value_aux_0),((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__2_value),LEAN_SCALAR_PTR_LITERAL(145, 169, 51, 125, 147, 17, 98, 255)}};
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__4_value_aux_1),((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__3_value),LEAN_SCALAR_PTR_LITERAL(89, 43, 10, 117, 15, 165, 50, 167)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__4 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__4_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__5;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__6 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__6_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(5, 243, 189, 204, 142, 20, 152, 49)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__8 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__8_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__9_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__9;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__10;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__11 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__11_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__12_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__12;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "receipts"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__13 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__13_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__13_value),LEAN_SCALAR_PTR_LITERAL(253, 216, 18, 195, 49, 16, 140, 245)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__14 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__14_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__15_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__15;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__16_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__16;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__17_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__17;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "family"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__18 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__18_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__18_value),LEAN_SCALAR_PTR_LITERAL(5, 50, 18, 255, 168, 41, 182, 190)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__19 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__19_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__20_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__20;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__21_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__21;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__22_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__22;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__23_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "rule"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__23 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__23_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__24_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__23_value),LEAN_SCALAR_PTR_LITERAL(246, 189, 94, 172, 79, 179, 189, 8)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__24 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__24_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__25_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__25;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__26_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__26;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__27_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__27;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__28_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "action"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__28 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__28_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__29_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__28_value),LEAN_SCALAR_PTR_LITERAL(55, 65, 241, 38, 225, 103, 138, 48)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__29 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__29_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__30_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__30;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__31_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__31;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__32_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__32;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__33_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "moved"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__33 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__33_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__34_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__33_value),LEAN_SCALAR_PTR_LITERAL(222, 123, 205, 201, 11, 225, 18, 26)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__34 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__34_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__35_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__35;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__36_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__36;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__37_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__37;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__38_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "current"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__38 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__38_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__39_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__38_value),LEAN_SCALAR_PTR_LITERAL(205, 178, 106, 254, 147, 71, 184, 87)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__39 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__39_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__40_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__40;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__41_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__41;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__42_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__42;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson(lean_object*);
static const lean_closure_object lp_agiBlueprint_F4Grounding_History_instFromJsonRequest___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest___closed__0_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readFamily___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "fork"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readFamily___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readFamily___closed__0_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readFamily___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "compound"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readFamily___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readFamily___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readFamily___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "inspection"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readFamily___closed__2 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readFamily___closed__2_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readFamily___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "invalid family"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readFamily___closed__3 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readFamily___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readFamily___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_readFamily___closed__3_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readFamily___closed__4 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readFamily___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readFamily___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readFamily___closed__5 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readFamily___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readFamily___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readFamily___closed__6 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readFamily___closed__6_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readFamily___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readFamily___closed__7 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readFamily___closed__7_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_readFamily(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_readFamily___boxed(lean_object*);
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readRule___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "familiar"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__0_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readRule___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "changed"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readRule___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "double"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__2 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__2_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readRule___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "cross_lock"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__3 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__3_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readRule___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "cross_lock_key_reversal"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__4 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__4_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readRule___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "invalid rule"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__5 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readRule___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__5_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__6 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__6_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readRule___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(4) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__7 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__7_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readRule___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(3) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__8 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__8_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readRule___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__9 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__9_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readRule___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__10 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__10_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readRule___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readRule___closed__11 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readRule___closed__11_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_readRule(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_readRule___boxed(lean_object*);
static const lean_string_object lp_agiBlueprint_F4Grounding_History_readWorld___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 29, .m_capacity = 29, .m_length = 28, .m_data = "world outside public catalog"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readWorld___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readWorld___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_readWorld___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_readWorld___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_readWorld___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_readWorld___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_readWorld(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__6(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__6___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapM_loop___at___00F4Grounding_History_evaluate_spec__3(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4Grounding_History_evaluate_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4Grounding_History_evaluate_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5_spec__5_spec__6(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5_spec__5_spec__6___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_toJson___at___00Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5_spec__5(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00F4Grounding_History_evaluate_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00F4Grounding_History_evaluate_spec__0___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__38_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__0 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__13_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__0_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__1 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__0_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__1_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__2 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__33_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__2_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__3 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__28_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__3_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__4 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__23_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__4_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__5 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__18_value),((lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__5_value)}};
static const lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__6 = (const lean_object*)&lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__6_value;
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4Grounding_History_evaluate_spec__4(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4Grounding_History_evaluate___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "support"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_evaluate___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_evaluate___closed__0_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_evaluate___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 35, .m_capacity = 35, .m_length = 34, .m_data = "invalid action, contact or payload"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_evaluate___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_evaluate___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_evaluate___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_evaluate___closed__1_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_evaluate___closed__2 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_evaluate___closed__2_value;
static const lean_string_object lp_agiBlueprint_F4Grounding_History_evaluate___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "unknown public field"};
static const lean_object* lp_agiBlueprint_F4Grounding_History_evaluate___closed__3 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_evaluate___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_evaluate___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_evaluate___closed__3_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_evaluate___closed__4 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_evaluate___closed__4_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_evaluate(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_advance___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_advance(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_scan___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_scan(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_F4Grounding_History_active___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_instDecidableEqFin___boxed, .m_arity = 3, .m_num_fixed = 1, .m_objs = {((lean_object*)(((size_t)(8) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4Grounding_History_active___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_active___redArg___closed__0_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_History_active___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_instBEqOfDecidableEq___redArg___lam__0___boxed, .m_arity = 3, .m_num_fixed = 1, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_History_active___redArg___closed__0_value)} };
static const lean_object* lp_agiBlueprint_F4Grounding_History_active___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_active___redArg___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_active___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_active(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_solve___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_solve(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_checks___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_checks(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_initialSet___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_initialSet(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_current___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_current(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_go___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_go(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_debit___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_debit(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_regret___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_regret(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_passive___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_passive(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_episode___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*4 + 0, .m_other = 4, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_episode___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_episode___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_episode___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_episode(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4History_0__F4Grounding_History_episode_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4History_0__F4Grounding_History_episode_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_rowWorld___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_rowWorld___closed__0;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowWorld(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowWorld___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__2(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeStep___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeStep(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeEpisode___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeEpisode(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__1(lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__2(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__2___boxed(lean_object*);
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_small___lam__3___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__3___closed__0;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__3(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__3___boxed(lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_F4Grounding_History_small___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_History_small___lam__0___boxed, .m_arity = 3, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_History_small___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_small___closed__0_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_History_small___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_History_small___lam__1___boxed, .m_arity = 3, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_History_small___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_small___closed__1_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_History_small___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_History_small___lam__2___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_History_small___closed__2 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_small___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_small___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_small___closed__3 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_small___closed__3_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_History_small___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_History_small___lam__3___boxed, .m_arity = 3, .m_num_fixed = 1, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4Grounding_History_small___closed__4 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_small___closed__4_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_History_small___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_History_small___closed__5;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_blank___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(3) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_blank___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_blank___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_blank___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_blank___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_blank___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_blank___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_blank___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_blank___closed__1_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_blank___closed__2 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_blank___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_blank___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_blank___closed__2_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_blank___closed__3 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_blank___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_blank___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*6 + 0, .m_other = 6, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_History_blank___closed__3_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_blank___closed__4 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_blank___closed__4_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4Grounding_History_blank = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_blank___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_History_stationaryLocked___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_agiBlueprint_F4Grounding_History_stationaryLocked___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_stationaryLocked___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4Grounding_History_stationaryLocked = (const lean_object*)&lp_agiBlueprint_F4Grounding_History_stationaryLocked___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeChecks___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeChecks(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* _lean_main();
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_catalog___lam__0(lean_object* v___y_1_){
_start:
{
lean_inc(v___y_1_);
return v___y_1_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_catalog___lam__0___boxed(lean_object* v___y_2_){
_start:
{
lean_object* v_res_3_; 
v_res_3_ = lp_agiBlueprint_F4Grounding_History_catalog___lam__0(v___y_2_);
lean_dec(v___y_2_);
return v_res_3_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_catalog___closed__1(void){
_start:
{
lean_object* v___f_5_; lean_object* v___x_6_; lean_object* v___x_7_; 
v___f_5_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_catalog___closed__0));
v___x_6_ = lean_unsigned_to_nat(8u);
v___x_7_ = l_List_ofFn___redArg(v___x_6_, v___f_5_);
return v___x_7_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_catalog(void){
_start:
{
lean_object* v___x_8_; 
v___x_8_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_catalog___closed__1, &lp_agiBlueprint_F4Grounding_History_catalog___closed__1_once, _init_lp_agiBlueprint_F4Grounding_History_catalog___closed__1);
return v___x_8_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorIdx(uint8_t v_x_9_){
_start:
{
switch(v_x_9_)
{
case 0:
{
lean_object* v___x_10_; 
v___x_10_ = lean_unsigned_to_nat(0u);
return v___x_10_;
}
case 1:
{
lean_object* v___x_11_; 
v___x_11_ = lean_unsigned_to_nat(1u);
return v___x_11_;
}
default: 
{
lean_object* v___x_12_; 
v___x_12_ = lean_unsigned_to_nat(2u);
return v___x_12_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorIdx___boxed(lean_object* v_x_13_){
_start:
{
uint8_t v_x_boxed_14_; lean_object* v_res_15_; 
v_x_boxed_14_ = lean_unbox(v_x_13_);
v_res_15_ = lp_agiBlueprint_F4Grounding_History_Family_ctorIdx(v_x_boxed_14_);
return v_res_15_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorElim___redArg(lean_object* v_k_16_){
_start:
{
lean_inc(v_k_16_);
return v_k_16_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorElim___redArg___boxed(lean_object* v_k_17_){
_start:
{
lean_object* v_res_18_; 
v_res_18_ = lp_agiBlueprint_F4Grounding_History_Family_ctorElim___redArg(v_k_17_);
lean_dec(v_k_17_);
return v_res_18_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorElim(lean_object* v_motive_19_, lean_object* v_ctorIdx_20_, uint8_t v_t_21_, lean_object* v_h_22_, lean_object* v_k_23_){
_start:
{
lean_inc(v_k_23_);
return v_k_23_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ctorElim___boxed(lean_object* v_motive_24_, lean_object* v_ctorIdx_25_, lean_object* v_t_26_, lean_object* v_h_27_, lean_object* v_k_28_){
_start:
{
uint8_t v_t_boxed_29_; lean_object* v_res_30_; 
v_t_boxed_29_ = lean_unbox(v_t_26_);
v_res_30_ = lp_agiBlueprint_F4Grounding_History_Family_ctorElim(v_motive_24_, v_ctorIdx_25_, v_t_boxed_29_, v_h_27_, v_k_28_);
lean_dec(v_k_28_);
lean_dec(v_ctorIdx_25_);
return v_res_30_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_fork_elim___redArg(lean_object* v_fork_31_){
_start:
{
lean_inc(v_fork_31_);
return v_fork_31_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_fork_elim___redArg___boxed(lean_object* v_fork_32_){
_start:
{
lean_object* v_res_33_; 
v_res_33_ = lp_agiBlueprint_F4Grounding_History_Family_fork_elim___redArg(v_fork_32_);
lean_dec(v_fork_32_);
return v_res_33_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_fork_elim(lean_object* v_motive_34_, uint8_t v_t_35_, lean_object* v_h_36_, lean_object* v_fork_37_){
_start:
{
lean_inc(v_fork_37_);
return v_fork_37_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_fork_elim___boxed(lean_object* v_motive_38_, lean_object* v_t_39_, lean_object* v_h_40_, lean_object* v_fork_41_){
_start:
{
uint8_t v_t_boxed_42_; lean_object* v_res_43_; 
v_t_boxed_42_ = lean_unbox(v_t_39_);
v_res_43_ = lp_agiBlueprint_F4Grounding_History_Family_fork_elim(v_motive_38_, v_t_boxed_42_, v_h_40_, v_fork_41_);
lean_dec(v_fork_41_);
return v_res_43_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_compound_elim___redArg(lean_object* v_compound_44_){
_start:
{
lean_inc(v_compound_44_);
return v_compound_44_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_compound_elim___redArg___boxed(lean_object* v_compound_45_){
_start:
{
lean_object* v_res_46_; 
v_res_46_ = lp_agiBlueprint_F4Grounding_History_Family_compound_elim___redArg(v_compound_45_);
lean_dec(v_compound_45_);
return v_res_46_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_compound_elim(lean_object* v_motive_47_, uint8_t v_t_48_, lean_object* v_h_49_, lean_object* v_compound_50_){
_start:
{
lean_inc(v_compound_50_);
return v_compound_50_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_compound_elim___boxed(lean_object* v_motive_51_, lean_object* v_t_52_, lean_object* v_h_53_, lean_object* v_compound_54_){
_start:
{
uint8_t v_t_boxed_55_; lean_object* v_res_56_; 
v_t_boxed_55_ = lean_unbox(v_t_52_);
v_res_56_ = lp_agiBlueprint_F4Grounding_History_Family_compound_elim(v_motive_51_, v_t_boxed_55_, v_h_53_, v_compound_54_);
lean_dec(v_compound_54_);
return v_res_56_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_inspection_elim___redArg(lean_object* v_inspection_57_){
_start:
{
lean_inc(v_inspection_57_);
return v_inspection_57_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_inspection_elim___redArg___boxed(lean_object* v_inspection_58_){
_start:
{
lean_object* v_res_59_; 
v_res_59_ = lp_agiBlueprint_F4Grounding_History_Family_inspection_elim___redArg(v_inspection_58_);
lean_dec(v_inspection_58_);
return v_res_59_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_inspection_elim(lean_object* v_motive_60_, uint8_t v_t_61_, lean_object* v_h_62_, lean_object* v_inspection_63_){
_start:
{
lean_inc(v_inspection_63_);
return v_inspection_63_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_inspection_elim___boxed(lean_object* v_motive_64_, lean_object* v_t_65_, lean_object* v_h_66_, lean_object* v_inspection_67_){
_start:
{
uint8_t v_t_boxed_68_; lean_object* v_res_69_; 
v_t_boxed_68_ = lean_unbox(v_t_65_);
v_res_69_ = lp_agiBlueprint_F4Grounding_History_Family_inspection_elim(v_motive_64_, v_t_boxed_68_, v_h_66_, v_inspection_67_);
lean_dec(v_inspection_67_);
return v_res_69_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_Family_ofNat(lean_object* v_n_70_){
_start:
{
lean_object* v___x_71_; uint8_t v___x_72_; 
v___x_71_ = lean_unsigned_to_nat(0u);
v___x_72_ = lean_nat_dec_le(v_n_70_, v___x_71_);
if (v___x_72_ == 0)
{
lean_object* v___x_73_; uint8_t v___x_74_; 
v___x_73_ = lean_unsigned_to_nat(1u);
v___x_74_ = lean_nat_dec_le(v_n_70_, v___x_73_);
if (v___x_74_ == 0)
{
uint8_t v___x_75_; 
v___x_75_ = 2;
return v___x_75_;
}
else
{
uint8_t v___x_76_; 
v___x_76_ = 1;
return v___x_76_;
}
}
else
{
uint8_t v___x_77_; 
v___x_77_ = 0;
return v___x_77_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Family_ofNat___boxed(lean_object* v_n_78_){
_start:
{
uint8_t v_res_79_; lean_object* v_r_80_; 
v_res_79_ = lp_agiBlueprint_F4Grounding_History_Family_ofNat(v_n_78_);
lean_dec(v_n_78_);
v_r_80_ = lean_box(v_res_79_);
return v_r_80_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_instDecidableEqFamily(uint8_t v_x_81_, uint8_t v_y_82_){
_start:
{
lean_object* v___x_83_; lean_object* v___x_84_; uint8_t v___x_85_; 
v___x_83_ = lp_agiBlueprint_F4Grounding_History_Family_ctorIdx(v_x_81_);
v___x_84_ = lp_agiBlueprint_F4Grounding_History_Family_ctorIdx(v_y_82_);
v___x_85_ = lean_nat_dec_eq(v___x_83_, v___x_84_);
lean_dec(v___x_84_);
lean_dec(v___x_83_);
return v___x_85_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_instDecidableEqFamily___boxed(lean_object* v_x_86_, lean_object* v_y_87_){
_start:
{
uint8_t v_x_13__boxed_88_; uint8_t v_y_14__boxed_89_; uint8_t v_res_90_; lean_object* v_r_91_; 
v_x_13__boxed_88_ = lean_unbox(v_x_86_);
v_y_14__boxed_89_ = lean_unbox(v_y_87_);
v_res_90_ = lp_agiBlueprint_F4Grounding_History_instDecidableEqFamily(v_x_13__boxed_88_, v_y_14__boxed_89_);
v_r_91_ = lean_box(v_res_90_);
return v_r_91_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorIdx(uint8_t v_x_92_){
_start:
{
switch(v_x_92_)
{
case 0:
{
lean_object* v___x_93_; 
v___x_93_ = lean_unsigned_to_nat(0u);
return v___x_93_;
}
case 1:
{
lean_object* v___x_94_; 
v___x_94_ = lean_unsigned_to_nat(1u);
return v___x_94_;
}
case 2:
{
lean_object* v___x_95_; 
v___x_95_ = lean_unsigned_to_nat(2u);
return v___x_95_;
}
case 3:
{
lean_object* v___x_96_; 
v___x_96_ = lean_unsigned_to_nat(3u);
return v___x_96_;
}
default: 
{
lean_object* v___x_97_; 
v___x_97_ = lean_unsigned_to_nat(4u);
return v___x_97_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorIdx___boxed(lean_object* v_x_98_){
_start:
{
uint8_t v_x_boxed_99_; lean_object* v_res_100_; 
v_x_boxed_99_ = lean_unbox(v_x_98_);
v_res_100_ = lp_agiBlueprint_F4Grounding_History_Rule_ctorIdx(v_x_boxed_99_);
return v_res_100_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorElim___redArg(lean_object* v_k_101_){
_start:
{
lean_inc(v_k_101_);
return v_k_101_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorElim___redArg___boxed(lean_object* v_k_102_){
_start:
{
lean_object* v_res_103_; 
v_res_103_ = lp_agiBlueprint_F4Grounding_History_Rule_ctorElim___redArg(v_k_102_);
lean_dec(v_k_102_);
return v_res_103_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorElim(lean_object* v_motive_104_, lean_object* v_ctorIdx_105_, uint8_t v_t_106_, lean_object* v_h_107_, lean_object* v_k_108_){
_start:
{
lean_inc(v_k_108_);
return v_k_108_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ctorElim___boxed(lean_object* v_motive_109_, lean_object* v_ctorIdx_110_, lean_object* v_t_111_, lean_object* v_h_112_, lean_object* v_k_113_){
_start:
{
uint8_t v_t_boxed_114_; lean_object* v_res_115_; 
v_t_boxed_114_ = lean_unbox(v_t_111_);
v_res_115_ = lp_agiBlueprint_F4Grounding_History_Rule_ctorElim(v_motive_109_, v_ctorIdx_110_, v_t_boxed_114_, v_h_112_, v_k_113_);
lean_dec(v_k_113_);
lean_dec(v_ctorIdx_110_);
return v_res_115_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_familiar_elim___redArg(lean_object* v_familiar_116_){
_start:
{
lean_inc(v_familiar_116_);
return v_familiar_116_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_familiar_elim___redArg___boxed(lean_object* v_familiar_117_){
_start:
{
lean_object* v_res_118_; 
v_res_118_ = lp_agiBlueprint_F4Grounding_History_Rule_familiar_elim___redArg(v_familiar_117_);
lean_dec(v_familiar_117_);
return v_res_118_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_familiar_elim(lean_object* v_motive_119_, uint8_t v_t_120_, lean_object* v_h_121_, lean_object* v_familiar_122_){
_start:
{
lean_inc(v_familiar_122_);
return v_familiar_122_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_familiar_elim___boxed(lean_object* v_motive_123_, lean_object* v_t_124_, lean_object* v_h_125_, lean_object* v_familiar_126_){
_start:
{
uint8_t v_t_boxed_127_; lean_object* v_res_128_; 
v_t_boxed_127_ = lean_unbox(v_t_124_);
v_res_128_ = lp_agiBlueprint_F4Grounding_History_Rule_familiar_elim(v_motive_123_, v_t_boxed_127_, v_h_125_, v_familiar_126_);
lean_dec(v_familiar_126_);
return v_res_128_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_inversion_elim___redArg(lean_object* v_inversion_129_){
_start:
{
lean_inc(v_inversion_129_);
return v_inversion_129_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_inversion_elim___redArg___boxed(lean_object* v_inversion_130_){
_start:
{
lean_object* v_res_131_; 
v_res_131_ = lp_agiBlueprint_F4Grounding_History_Rule_inversion_elim___redArg(v_inversion_130_);
lean_dec(v_inversion_130_);
return v_res_131_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_inversion_elim(lean_object* v_motive_132_, uint8_t v_t_133_, lean_object* v_h_134_, lean_object* v_inversion_135_){
_start:
{
lean_inc(v_inversion_135_);
return v_inversion_135_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_inversion_elim___boxed(lean_object* v_motive_136_, lean_object* v_t_137_, lean_object* v_h_138_, lean_object* v_inversion_139_){
_start:
{
uint8_t v_t_boxed_140_; lean_object* v_res_141_; 
v_t_boxed_140_ = lean_unbox(v_t_137_);
v_res_141_ = lp_agiBlueprint_F4Grounding_History_Rule_inversion_elim(v_motive_136_, v_t_boxed_140_, v_h_138_, v_inversion_139_);
lean_dec(v_inversion_139_);
return v_res_141_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_doubleInversion_elim___redArg(lean_object* v_doubleInversion_142_){
_start:
{
lean_inc(v_doubleInversion_142_);
return v_doubleInversion_142_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_doubleInversion_elim___redArg___boxed(lean_object* v_doubleInversion_143_){
_start:
{
lean_object* v_res_144_; 
v_res_144_ = lp_agiBlueprint_F4Grounding_History_Rule_doubleInversion_elim___redArg(v_doubleInversion_143_);
lean_dec(v_doubleInversion_143_);
return v_res_144_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_doubleInversion_elim(lean_object* v_motive_145_, uint8_t v_t_146_, lean_object* v_h_147_, lean_object* v_doubleInversion_148_){
_start:
{
lean_inc(v_doubleInversion_148_);
return v_doubleInversion_148_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_doubleInversion_elim___boxed(lean_object* v_motive_149_, lean_object* v_t_150_, lean_object* v_h_151_, lean_object* v_doubleInversion_152_){
_start:
{
uint8_t v_t_boxed_153_; lean_object* v_res_154_; 
v_t_boxed_153_ = lean_unbox(v_t_150_);
v_res_154_ = lp_agiBlueprint_F4Grounding_History_Rule_doubleInversion_elim(v_motive_149_, v_t_boxed_153_, v_h_151_, v_doubleInversion_152_);
lean_dec(v_doubleInversion_152_);
return v_res_154_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossLock_elim___redArg(lean_object* v_crossLock_155_){
_start:
{
lean_inc(v_crossLock_155_);
return v_crossLock_155_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossLock_elim___redArg___boxed(lean_object* v_crossLock_156_){
_start:
{
lean_object* v_res_157_; 
v_res_157_ = lp_agiBlueprint_F4Grounding_History_Rule_crossLock_elim___redArg(v_crossLock_156_);
lean_dec(v_crossLock_156_);
return v_res_157_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossLock_elim(lean_object* v_motive_158_, uint8_t v_t_159_, lean_object* v_h_160_, lean_object* v_crossLock_161_){
_start:
{
lean_inc(v_crossLock_161_);
return v_crossLock_161_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossLock_elim___boxed(lean_object* v_motive_162_, lean_object* v_t_163_, lean_object* v_h_164_, lean_object* v_crossLock_165_){
_start:
{
uint8_t v_t_boxed_166_; lean_object* v_res_167_; 
v_t_boxed_166_ = lean_unbox(v_t_163_);
v_res_167_ = lp_agiBlueprint_F4Grounding_History_Rule_crossLock_elim(v_motive_162_, v_t_boxed_166_, v_h_164_, v_crossLock_165_);
lean_dec(v_crossLock_165_);
return v_res_167_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossKey_elim___redArg(lean_object* v_crossKey_168_){
_start:
{
lean_inc(v_crossKey_168_);
return v_crossKey_168_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossKey_elim___redArg___boxed(lean_object* v_crossKey_169_){
_start:
{
lean_object* v_res_170_; 
v_res_170_ = lp_agiBlueprint_F4Grounding_History_Rule_crossKey_elim___redArg(v_crossKey_169_);
lean_dec(v_crossKey_169_);
return v_res_170_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossKey_elim(lean_object* v_motive_171_, uint8_t v_t_172_, lean_object* v_h_173_, lean_object* v_crossKey_174_){
_start:
{
lean_inc(v_crossKey_174_);
return v_crossKey_174_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_crossKey_elim___boxed(lean_object* v_motive_175_, lean_object* v_t_176_, lean_object* v_h_177_, lean_object* v_crossKey_178_){
_start:
{
uint8_t v_t_boxed_179_; lean_object* v_res_180_; 
v_t_boxed_179_ = lean_unbox(v_t_176_);
v_res_180_ = lp_agiBlueprint_F4Grounding_History_Rule_crossKey_elim(v_motive_175_, v_t_boxed_179_, v_h_177_, v_crossKey_178_);
lean_dec(v_crossKey_178_);
return v_res_180_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_Rule_ofNat(lean_object* v_n_181_){
_start:
{
lean_object* v___x_182_; uint8_t v___x_183_; 
v___x_182_ = lean_unsigned_to_nat(1u);
v___x_183_ = lean_nat_dec_le(v_n_181_, v___x_182_);
if (v___x_183_ == 0)
{
lean_object* v___x_184_; uint8_t v___x_185_; 
v___x_184_ = lean_unsigned_to_nat(2u);
v___x_185_ = lean_nat_dec_le(v_n_181_, v___x_184_);
if (v___x_185_ == 0)
{
lean_object* v___x_186_; uint8_t v___x_187_; 
v___x_186_ = lean_unsigned_to_nat(3u);
v___x_187_ = lean_nat_dec_le(v_n_181_, v___x_186_);
if (v___x_187_ == 0)
{
uint8_t v___x_188_; 
v___x_188_ = 4;
return v___x_188_;
}
else
{
uint8_t v___x_189_; 
v___x_189_ = 3;
return v___x_189_;
}
}
else
{
uint8_t v___x_190_; 
v___x_190_ = 2;
return v___x_190_;
}
}
else
{
lean_object* v___x_191_; uint8_t v___x_192_; 
v___x_191_ = lean_unsigned_to_nat(0u);
v___x_192_ = lean_nat_dec_le(v_n_181_, v___x_191_);
if (v___x_192_ == 0)
{
uint8_t v___x_193_; 
v___x_193_ = 1;
return v___x_193_;
}
else
{
uint8_t v___x_194_; 
v___x_194_ = 0;
return v___x_194_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_Rule_ofNat___boxed(lean_object* v_n_195_){
_start:
{
uint8_t v_res_196_; lean_object* v_r_197_; 
v_res_196_ = lp_agiBlueprint_F4Grounding_History_Rule_ofNat(v_n_195_);
lean_dec(v_n_195_);
v_r_197_ = lean_box(v_res_196_);
return v_r_197_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_instDecidableEqRule(uint8_t v_x_198_, uint8_t v_y_199_){
_start:
{
lean_object* v___x_200_; lean_object* v___x_201_; uint8_t v___x_202_; 
v___x_200_ = lp_agiBlueprint_F4Grounding_History_Rule_ctorIdx(v_x_198_);
v___x_201_ = lp_agiBlueprint_F4Grounding_History_Rule_ctorIdx(v_y_199_);
v___x_202_ = lean_nat_dec_eq(v___x_200_, v___x_201_);
lean_dec(v___x_201_);
lean_dec(v___x_200_);
return v___x_202_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_instDecidableEqRule___boxed(lean_object* v_x_203_, lean_object* v_y_204_){
_start:
{
uint8_t v_x_13__boxed_205_; uint8_t v_y_14__boxed_206_; uint8_t v_res_207_; lean_object* v_r_208_; 
v_x_13__boxed_205_ = lean_unbox(v_x_203_);
v_y_14__boxed_206_ = lean_unbox(v_y_204_);
v_res_207_ = lp_agiBlueprint_F4Grounding_History_instDecidableEqRule(v_x_13__boxed_205_, v_y_14__boxed_206_);
v_r_208_ = lean_box(v_res_207_);
return v_r_208_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_bit(lean_object* v_w_209_, lean_object* v_i_210_){
_start:
{
uint8_t v___x_211_; 
v___x_211_ = l_Nat_testBit(v_w_209_, v_i_210_);
return v___x_211_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_bit___boxed(lean_object* v_w_212_, lean_object* v_i_213_){
_start:
{
uint8_t v_res_214_; lean_object* v_r_215_; 
v_res_214_ = lp_agiBlueprint_F4Grounding_History_bit(v_w_212_, v_i_213_);
lean_dec(v_i_213_);
lean_dec(v_w_212_);
v_r_215_ = lean_box(v_res_214_);
return v_r_215_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_contact(lean_object* v_w_216_, lean_object* v_q_217_){
_start:
{
lean_object* v___x_218_; uint8_t v___x_219_; 
v___x_218_ = lean_unsigned_to_nat(3u);
v___x_219_ = lean_nat_dec_lt(v_q_217_, v___x_218_);
if (v___x_219_ == 0)
{
lean_object* v___x_220_; 
v___x_220_ = lean_unsigned_to_nat(1u);
return v___x_220_;
}
else
{
uint8_t v___x_221_; lean_object* v___x_222_; 
v___x_221_ = l_Nat_testBit(v_w_216_, v_q_217_);
v___x_222_ = l_Bool_toNat(v___x_221_);
return v___x_222_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_contact___boxed(lean_object* v_w_223_, lean_object* v_q_224_){
_start:
{
lean_object* v_res_225_; 
v_res_225_ = lp_agiBlueprint_F4Grounding_History_contact(v_w_223_, v_q_224_);
lean_dec(v_q_224_);
lean_dec(v_w_223_);
return v_res_225_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_strike(uint8_t v_r_226_, lean_object* v_w_227_){
_start:
{
uint8_t v___y_229_; 
switch(v_r_226_)
{
case 0:
{
lean_object* v___x_237_; uint8_t v___x_238_; 
v___x_237_ = lean_unsigned_to_nat(0u);
v___x_238_ = l_Nat_testBit(v_w_227_, v___x_237_);
return v___x_238_;
}
case 3:
{
goto v___jp_232_;
}
case 4:
{
goto v___jp_232_;
}
default: 
{
lean_object* v___x_239_; uint8_t v___x_240_; 
v___x_239_ = lean_unsigned_to_nat(0u);
v___x_240_ = l_Nat_testBit(v_w_227_, v___x_239_);
if (v___x_240_ == 0)
{
uint8_t v___x_241_; 
v___x_241_ = 1;
return v___x_241_;
}
else
{
uint8_t v___x_242_; 
v___x_242_ = 0;
return v___x_242_;
}
}
}
v___jp_228_:
{
if (v___y_229_ == 0)
{
uint8_t v___x_230_; 
v___x_230_ = 1;
return v___x_230_;
}
else
{
uint8_t v___x_231_; 
v___x_231_ = 0;
return v___x_231_;
}
}
v___jp_232_:
{
lean_object* v___x_233_; uint8_t v___x_234_; lean_object* v___x_235_; uint8_t v___x_236_; 
v___x_233_ = lean_unsigned_to_nat(0u);
v___x_234_ = l_Nat_testBit(v_w_227_, v___x_233_);
v___x_235_ = lean_unsigned_to_nat(1u);
v___x_236_ = l_Nat_testBit(v_w_227_, v___x_235_);
if (v___x_234_ == 0)
{
if (v___x_236_ == 0)
{
return v___x_236_;
}
else
{
v___y_229_ = v___x_234_;
goto v___jp_228_;
}
}
else
{
v___y_229_ = v___x_236_;
goto v___jp_228_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_strike___boxed(lean_object* v_r_243_, lean_object* v_w_244_){
_start:
{
uint8_t v_r_boxed_245_; uint8_t v_res_246_; lean_object* v_r_247_; 
v_r_boxed_245_ = lean_unbox(v_r_243_);
v_res_246_ = lp_agiBlueprint_F4Grounding_History_strike(v_r_boxed_245_, v_w_244_);
lean_dec(v_w_244_);
v_r_247_ = lean_box(v_res_246_);
return v_r_247_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_keyForRule(uint8_t v_r_248_, lean_object* v_w_249_){
_start:
{
switch(v_r_248_)
{
case 4:
{
goto v___jp_250_;
}
case 2:
{
goto v___jp_250_;
}
default: 
{
lean_object* v___x_255_; uint8_t v___x_256_; 
v___x_255_ = lean_unsigned_to_nat(2u);
v___x_256_ = l_Nat_testBit(v_w_249_, v___x_255_);
return v___x_256_;
}
}
v___jp_250_:
{
lean_object* v___x_251_; uint8_t v___x_252_; 
v___x_251_ = lean_unsigned_to_nat(2u);
v___x_252_ = l_Nat_testBit(v_w_249_, v___x_251_);
if (v___x_252_ == 0)
{
uint8_t v___x_253_; 
v___x_253_ = 1;
return v___x_253_;
}
else
{
uint8_t v___x_254_; 
v___x_254_ = 0;
return v___x_254_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_keyForRule___boxed(lean_object* v_r_257_, lean_object* v_w_258_){
_start:
{
uint8_t v_r_boxed_259_; uint8_t v_res_260_; lean_object* v_r_261_; 
v_r_boxed_259_ = lean_unbox(v_r_257_);
v_res_260_ = lp_agiBlueprint_F4Grounding_History_keyForRule(v_r_boxed_259_, v_w_258_);
lean_dec(v_w_258_);
v_r_261_ = lean_box(v_res_260_);
return v_r_261_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_moved(uint8_t v_f_262_, uint8_t v_r_263_, lean_object* v_a_264_, lean_object* v_w_265_){
_start:
{
uint8_t v_x_266_; lean_object* v___x_267_; uint8_t v_y_268_; uint8_t v_k_269_; uint8_t v___x_270_; 
v_x_266_ = lp_agiBlueprint_F4Grounding_History_strike(v_r_263_, v_w_265_);
v___x_267_ = lean_unsigned_to_nat(1u);
v_y_268_ = l_Nat_testBit(v_w_265_, v___x_267_);
v_k_269_ = lp_agiBlueprint_F4Grounding_History_keyForRule(v_r_263_, v_w_265_);
v___x_270_ = lean_nat_dec_eq(v_a_264_, v___x_267_);
switch(v_f_262_)
{
case 0:
{
if (v___x_270_ == 0)
{
lean_object* v___x_271_; uint8_t v___x_272_; 
v___x_271_ = lean_unsigned_to_nat(2u);
v___x_272_ = lean_nat_dec_eq(v_a_264_, v___x_271_);
if (v___x_272_ == 0)
{
lean_object* v___x_273_; uint8_t v___x_274_; 
v___x_273_ = lean_unsigned_to_nat(3u);
v___x_274_ = lean_nat_dec_eq(v_a_264_, v___x_273_);
return v___x_274_;
}
else
{
if (v_y_268_ == 0)
{
return v___x_272_;
}
else
{
return v_k_269_;
}
}
}
else
{
if (v_x_266_ == 0)
{
return v___x_270_;
}
else
{
uint8_t v___x_275_; 
v___x_275_ = 0;
return v___x_275_;
}
}
}
case 1:
{
if (v___x_270_ == 0)
{
lean_object* v___x_276_; uint8_t v___x_277_; 
v___x_276_ = lean_unsigned_to_nat(2u);
v___x_277_ = lean_nat_dec_eq(v_a_264_, v___x_276_);
if (v___x_277_ == 0)
{
lean_object* v___x_278_; uint8_t v___x_279_; 
v___x_278_ = lean_unsigned_to_nat(3u);
v___x_279_ = lean_nat_dec_eq(v_a_264_, v___x_278_);
if (v___x_279_ == 0)
{
return v___x_279_;
}
else
{
if (v_y_268_ == 0)
{
return v___x_279_;
}
else
{
if (v_k_269_ == 0)
{
return v_y_268_;
}
else
{
return v___x_277_;
}
}
}
}
else
{
if (v_y_268_ == 0)
{
if (v_x_266_ == 0)
{
return v_k_269_;
}
else
{
return v_x_266_;
}
}
else
{
return v___x_270_;
}
}
}
else
{
if (v_x_266_ == 0)
{
return v___x_270_;
}
else
{
return v_k_269_;
}
}
}
default: 
{
if (v___x_270_ == 0)
{
lean_object* v___x_280_; uint8_t v___x_281_; 
v___x_280_ = lean_unsigned_to_nat(2u);
v___x_281_ = lean_nat_dec_eq(v_a_264_, v___x_280_);
if (v___x_281_ == 0)
{
lean_object* v___x_282_; uint8_t v___x_283_; 
v___x_282_ = lean_unsigned_to_nat(3u);
v___x_283_ = lean_nat_dec_eq(v_a_264_, v___x_282_);
if (v___x_283_ == 0)
{
return v___x_283_;
}
else
{
if (v_x_266_ == 0)
{
if (v_y_268_ == 0)
{
if (v___x_283_ == 0)
{
return v_k_269_;
}
else
{
return v___x_283_;
}
}
else
{
if (v_x_266_ == 0)
{
return v_k_269_;
}
else
{
return v_x_266_;
}
}
}
else
{
if (v_y_268_ == 0)
{
return v_k_269_;
}
else
{
return v_y_268_;
}
}
}
}
else
{
if (v_y_268_ == 0)
{
return v___x_281_;
}
else
{
return v___x_270_;
}
}
}
else
{
if (v_x_266_ == 0)
{
if (v_k_269_ == 0)
{
return v___x_270_;
}
else
{
return v_x_266_;
}
}
else
{
uint8_t v___x_284_; 
v___x_284_ = 0;
return v___x_284_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_moved___boxed(lean_object* v_f_285_, lean_object* v_r_286_, lean_object* v_a_287_, lean_object* v_w_288_){
_start:
{
uint8_t v_f_boxed_289_; uint8_t v_r_boxed_290_; uint8_t v_res_291_; lean_object* v_r_292_; 
v_f_boxed_289_ = lean_unbox(v_f_285_);
v_r_boxed_290_ = lean_unbox(v_r_286_);
v_res_291_ = lp_agiBlueprint_F4Grounding_History_moved(v_f_boxed_289_, v_r_boxed_290_, v_a_287_, v_w_288_);
lean_dec(v_w_288_);
lean_dec(v_a_287_);
v_r_292_ = lean_box(v_res_291_);
return v_r_292_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_carry(uint8_t v_f_293_, lean_object* v_a_294_, lean_object* v_w_295_){
_start:
{
lean_object* v___x_296_; uint8_t v___x_297_; uint8_t v___y_299_; 
v___x_296_ = lean_unsigned_to_nat(2u);
v___x_297_ = l_Nat_testBit(v_w_295_, v___x_296_);
if (v___x_297_ == 0)
{
return v___x_297_;
}
else
{
uint8_t v___x_303_; uint8_t v___x_304_; 
v___x_303_ = 1;
v___x_304_ = lp_agiBlueprint_F4Grounding_History_instDecidableEqFamily(v_f_293_, v___x_303_);
if (v___x_304_ == 0)
{
v___y_299_ = v___x_304_;
goto v___jp_298_;
}
else
{
lean_object* v___x_305_; uint8_t v___x_306_; 
v___x_305_ = lean_unsigned_to_nat(1u);
v___x_306_ = lean_nat_dec_eq(v_a_294_, v___x_305_);
v___y_299_ = v___x_306_;
goto v___jp_298_;
}
}
v___jp_298_:
{
if (v___y_299_ == 0)
{
return v___x_297_;
}
else
{
lean_object* v___x_300_; uint8_t v___x_301_; 
v___x_300_ = lean_unsigned_to_nat(0u);
v___x_301_ = l_Nat_testBit(v_w_295_, v___x_300_);
if (v___x_301_ == 0)
{
return v___x_297_;
}
else
{
uint8_t v___x_302_; 
v___x_302_ = 0;
return v___x_302_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_carry___boxed(lean_object* v_f_307_, lean_object* v_a_308_, lean_object* v_w_309_){
_start:
{
uint8_t v_f_boxed_310_; uint8_t v_res_311_; lean_object* v_r_312_; 
v_f_boxed_310_ = lean_unbox(v_f_307_);
v_res_311_ = lp_agiBlueprint_F4Grounding_History_carry(v_f_boxed_310_, v_a_308_, v_w_309_);
lean_dec(v_w_309_);
lean_dec(v_a_308_);
v_r_312_ = lean_box(v_res_311_);
return v_r_312_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_pack(uint8_t v_x_313_, uint8_t v_y_314_, uint8_t v_k_315_){
_start:
{
lean_object* v___x_316_; lean_object* v___x_317_; lean_object* v___x_318_; lean_object* v___x_319_; lean_object* v___x_320_; lean_object* v___x_321_; lean_object* v___x_322_; lean_object* v___x_323_; lean_object* v___x_324_; 
v___x_316_ = l_Bool_toNat(v_x_313_);
v___x_317_ = lean_unsigned_to_nat(2u);
v___x_318_ = l_Bool_toNat(v_y_314_);
v___x_319_ = lean_nat_mul(v___x_317_, v___x_318_);
lean_dec(v___x_318_);
v___x_320_ = lean_nat_add(v___x_316_, v___x_319_);
lean_dec(v___x_319_);
lean_dec(v___x_316_);
v___x_321_ = lean_unsigned_to_nat(4u);
v___x_322_ = l_Bool_toNat(v_k_315_);
v___x_323_ = lean_nat_mul(v___x_321_, v___x_322_);
lean_dec(v___x_322_);
v___x_324_ = lean_nat_add(v___x_320_, v___x_323_);
lean_dec(v___x_323_);
lean_dec(v___x_320_);
return v___x_324_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_pack___boxed(lean_object* v_x_325_, lean_object* v_y_326_, lean_object* v_k_327_){
_start:
{
uint8_t v_x_boxed_328_; uint8_t v_y_boxed_329_; uint8_t v_k_boxed_330_; lean_object* v_res_331_; 
v_x_boxed_328_ = lean_unbox(v_x_325_);
v_y_boxed_329_ = lean_unbox(v_y_326_);
v_k_boxed_330_ = lean_unbox(v_k_327_);
v_res_331_ = lp_agiBlueprint_F4Grounding_History_pack(v_x_boxed_328_, v_y_boxed_329_, v_k_boxed_330_);
return v_res_331_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_arrive(uint8_t v_f_332_, uint8_t v_r_333_, lean_object* v_a_334_, lean_object* v_w_335_, uint8_t v_x_336_, uint8_t v_y_337_, uint8_t v_refill_338_){
_start:
{
uint8_t v___x_339_; 
v___x_339_ = lp_agiBlueprint_F4Grounding_History_moved(v_f_332_, v_r_333_, v_a_334_, v_w_335_);
if (v___x_339_ == 0)
{
lean_inc(v_w_335_);
return v_w_335_;
}
else
{
uint8_t v___x_340_; 
v___x_340_ = lp_agiBlueprint_F4Grounding_History_carry(v_f_332_, v_a_334_, v_w_335_);
if (v___x_340_ == 0)
{
lean_object* v___x_341_; 
v___x_341_ = lp_agiBlueprint_F4Grounding_History_pack(v_x_336_, v_y_337_, v_refill_338_);
return v___x_341_;
}
else
{
lean_object* v___x_342_; 
v___x_342_ = lp_agiBlueprint_F4Grounding_History_pack(v_x_336_, v_y_337_, v___x_340_);
return v___x_342_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_arrive___boxed(lean_object* v_f_343_, lean_object* v_r_344_, lean_object* v_a_345_, lean_object* v_w_346_, lean_object* v_x_347_, lean_object* v_y_348_, lean_object* v_refill_349_){
_start:
{
uint8_t v_f_boxed_350_; uint8_t v_r_boxed_351_; uint8_t v_x_boxed_352_; uint8_t v_y_boxed_353_; uint8_t v_refill_boxed_354_; lean_object* v_res_355_; 
v_f_boxed_350_ = lean_unbox(v_f_343_);
v_r_boxed_351_ = lean_unbox(v_r_344_);
v_x_boxed_352_ = lean_unbox(v_x_347_);
v_y_boxed_353_ = lean_unbox(v_y_348_);
v_refill_boxed_354_ = lean_unbox(v_refill_349_);
v_res_355_ = lp_agiBlueprint_F4Grounding_History_arrive(v_f_boxed_350_, v_r_boxed_351_, v_a_345_, v_w_346_, v_x_boxed_352_, v_y_boxed_353_, v_refill_boxed_354_);
lean_dec(v_w_346_);
lean_dec(v_a_345_);
return v_res_355_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_possible(uint8_t v_f_356_, uint8_t v_r_357_, lean_object* v_a_358_, uint8_t v_didMove_359_, lean_object* v_w_360_, lean_object* v_v_361_){
_start:
{
uint8_t v___y_363_; uint8_t v___y_369_; uint8_t v___x_370_; 
v___x_370_ = lp_agiBlueprint_F4Grounding_History_moved(v_f_356_, v_r_357_, v_a_358_, v_w_360_);
if (v___x_370_ == 0)
{
if (v_didMove_359_ == 0)
{
uint8_t v___x_371_; 
v___x_371_ = 1;
v___y_363_ = v___x_371_;
goto v___jp_362_;
}
else
{
v___y_369_ = v___x_370_;
goto v___jp_368_;
}
}
else
{
v___y_369_ = v_didMove_359_;
goto v___jp_368_;
}
v___jp_362_:
{
if (v_didMove_359_ == 0)
{
uint8_t v___x_364_; 
v___x_364_ = lean_nat_dec_eq(v_w_360_, v_v_361_);
return v___x_364_;
}
else
{
uint8_t v___x_365_; 
v___x_365_ = lp_agiBlueprint_F4Grounding_History_carry(v_f_356_, v_a_358_, v_w_360_);
if (v___x_365_ == 0)
{
return v___y_363_;
}
else
{
lean_object* v___x_366_; uint8_t v___x_367_; 
v___x_366_ = lean_unsigned_to_nat(2u);
v___x_367_ = l_Nat_testBit(v_v_361_, v___x_366_);
return v___x_367_;
}
}
}
v___jp_368_:
{
if (v___y_369_ == 0)
{
return v___y_369_;
}
else
{
v___y_363_ = v___y_369_;
goto v___jp_362_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_possible___boxed(lean_object* v_f_372_, lean_object* v_r_373_, lean_object* v_a_374_, lean_object* v_didMove_375_, lean_object* v_w_376_, lean_object* v_v_377_){
_start:
{
uint8_t v_f_boxed_378_; uint8_t v_r_boxed_379_; uint8_t v_didMove_boxed_380_; uint8_t v_res_381_; lean_object* v_r_382_; 
v_f_boxed_378_ = lean_unbox(v_f_372_);
v_r_boxed_379_ = lean_unbox(v_r_373_);
v_didMove_boxed_380_ = lean_unbox(v_didMove_375_);
v_res_381_ = lp_agiBlueprint_F4Grounding_History_possible(v_f_boxed_378_, v_r_boxed_379_, v_a_374_, v_didMove_boxed_380_, v_w_376_, v_v_377_);
lean_dec(v_v_377_);
lean_dec(v_w_376_);
lean_dec(v_a_374_);
v_r_382_ = lean_box(v_res_381_);
return v_r_382_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_all___at___00F4Grounding_History_consistent_spec__0(lean_object* v_w_383_, lean_object* v_x_384_){
_start:
{
if (lean_obj_tag(v_x_384_) == 0)
{
uint8_t v___x_385_; 
v___x_385_ = 1;
return v___x_385_;
}
else
{
lean_object* v_head_386_; lean_object* v_snd_387_; 
v_head_386_ = lean_ctor_get(v_x_384_, 0);
v_snd_387_ = lean_ctor_get(v_head_386_, 1);
if (lean_obj_tag(v_snd_387_) == 0)
{
lean_object* v_tail_388_; 
v_tail_388_ = lean_ctor_get(v_x_384_, 1);
v_x_384_ = v_tail_388_;
goto _start;
}
else
{
lean_object* v_tail_390_; lean_object* v_fst_391_; lean_object* v_val_392_; lean_object* v___x_393_; uint8_t v___x_394_; 
v_tail_390_ = lean_ctor_get(v_x_384_, 1);
v_fst_391_ = lean_ctor_get(v_head_386_, 0);
v_val_392_ = lean_ctor_get(v_snd_387_, 0);
v___x_393_ = lp_agiBlueprint_F4Grounding_History_contact(v_w_383_, v_fst_391_);
v___x_394_ = lean_nat_dec_eq(v___x_393_, v_val_392_);
lean_dec(v___x_393_);
if (v___x_394_ == 0)
{
return v___x_394_;
}
else
{
v_x_384_ = v_tail_390_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_all___at___00F4Grounding_History_consistent_spec__0___boxed(lean_object* v_w_396_, lean_object* v_x_397_){
_start:
{
uint8_t v_res_398_; lean_object* v_r_399_; 
v_res_398_ = lp_agiBlueprint_List_all___at___00F4Grounding_History_consistent_spec__0(v_w_396_, v_x_397_);
lean_dec(v_x_397_);
lean_dec(v_w_396_);
v_r_399_ = lean_box(v_res_398_);
return v_r_399_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_History_consistent(lean_object* v_w_400_, lean_object* v_rs_401_){
_start:
{
uint8_t v___x_402_; 
v___x_402_ = lp_agiBlueprint_List_all___at___00F4Grounding_History_consistent_spec__0(v_w_400_, v_rs_401_);
return v___x_402_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_consistent___boxed(lean_object* v_w_403_, lean_object* v_rs_404_){
_start:
{
uint8_t v_res_405_; lean_object* v_r_406_; 
v_res_405_ = lp_agiBlueprint_F4Grounding_History_consistent(v_w_403_, v_rs_404_);
lean_dec(v_rs_404_);
lean_dec(v_w_403_);
v_r_406_ = lean_box(v_res_405_);
return v_r_406_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00F4Grounding_History_updateSupport_spec__0(lean_object* v_a_407_, lean_object* v_x_408_){
_start:
{
if (lean_obj_tag(v_x_408_) == 0)
{
uint8_t v___x_409_; 
v___x_409_ = 0;
return v___x_409_;
}
else
{
lean_object* v_head_410_; lean_object* v_tail_411_; uint8_t v___x_412_; 
v_head_410_ = lean_ctor_get(v_x_408_, 0);
v_tail_411_ = lean_ctor_get(v_x_408_, 1);
v___x_412_ = lean_nat_dec_eq(v_a_407_, v_head_410_);
if (v___x_412_ == 0)
{
v_x_408_ = v_tail_411_;
goto _start;
}
else
{
return v___x_412_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00F4Grounding_History_updateSupport_spec__0___boxed(lean_object* v_a_414_, lean_object* v_x_415_){
_start:
{
uint8_t v_res_416_; lean_object* v_r_417_; 
v_res_416_ = lp_agiBlueprint_List_elem___at___00F4Grounding_History_updateSupport_spec__0(v_a_414_, v_x_415_);
lean_dec(v_x_415_);
lean_dec(v_a_414_);
v_r_417_ = lean_box(v_res_416_);
return v_r_417_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_History_updateSupport_spec__1(lean_object* v_o_418_, lean_object* v_v_419_, lean_object* v_x_420_){
_start:
{
if (lean_obj_tag(v_x_420_) == 0)
{
uint8_t v___x_421_; 
v___x_421_ = 0;
return v___x_421_;
}
else
{
lean_object* v_head_422_; lean_object* v_tail_423_; uint8_t v___y_425_; uint8_t v_family_427_; uint8_t v_rule_428_; lean_object* v_action_429_; uint8_t v_displacement_430_; lean_object* v_receipts_431_; uint8_t v___x_432_; 
v_head_422_ = lean_ctor_get(v_x_420_, 0);
v_tail_423_ = lean_ctor_get(v_x_420_, 1);
v_family_427_ = lean_ctor_get_uint8(v_o_418_, sizeof(void*)*2);
v_rule_428_ = lean_ctor_get_uint8(v_o_418_, sizeof(void*)*2 + 1);
v_action_429_ = lean_ctor_get(v_o_418_, 0);
v_displacement_430_ = lean_ctor_get_uint8(v_o_418_, sizeof(void*)*2 + 2);
v_receipts_431_ = lean_ctor_get(v_o_418_, 1);
v___x_432_ = lp_agiBlueprint_List_all___at___00F4Grounding_History_consistent_spec__0(v_head_422_, v_receipts_431_);
if (v___x_432_ == 0)
{
v___y_425_ = v___x_432_;
goto v___jp_424_;
}
else
{
uint8_t v___x_433_; 
v___x_433_ = lp_agiBlueprint_F4Grounding_History_possible(v_family_427_, v_rule_428_, v_action_429_, v_displacement_430_, v_head_422_, v_v_419_);
v___y_425_ = v___x_433_;
goto v___jp_424_;
}
v___jp_424_:
{
if (v___y_425_ == 0)
{
v_x_420_ = v_tail_423_;
goto _start;
}
else
{
return v___y_425_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_updateSupport_spec__1___boxed(lean_object* v_o_434_, lean_object* v_v_435_, lean_object* v_x_436_){
_start:
{
uint8_t v_res_437_; lean_object* v_r_438_; 
v_res_437_ = lp_agiBlueprint_List_any___at___00F4Grounding_History_updateSupport_spec__1(v_o_434_, v_v_435_, v_x_436_);
lean_dec(v_x_436_);
lean_dec(v_v_435_);
lean_dec_ref(v_o_434_);
v_r_438_ = lean_box(v_res_437_);
return v_r_438_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2_spec__2(lean_object* v_current_439_, lean_object* v_o_440_, lean_object* v_prev_441_, lean_object* v_a_442_, lean_object* v_a_443_){
_start:
{
if (lean_obj_tag(v_a_442_) == 0)
{
lean_object* v___x_444_; 
v___x_444_ = l_List_reverse___redArg(v_a_443_);
return v___x_444_;
}
else
{
lean_object* v_head_445_; lean_object* v_tail_446_; lean_object* v___x_448_; uint8_t v_isShared_449_; uint8_t v_isSharedCheck_459_; 
v_head_445_ = lean_ctor_get(v_a_442_, 0);
v_tail_446_ = lean_ctor_get(v_a_442_, 1);
v_isSharedCheck_459_ = !lean_is_exclusive(v_a_442_);
if (v_isSharedCheck_459_ == 0)
{
v___x_448_ = v_a_442_;
v_isShared_449_ = v_isSharedCheck_459_;
goto v_resetjp_447_;
}
else
{
lean_inc(v_tail_446_);
lean_inc(v_head_445_);
lean_dec(v_a_442_);
v___x_448_ = lean_box(0);
v_isShared_449_ = v_isSharedCheck_459_;
goto v_resetjp_447_;
}
v_resetjp_447_:
{
uint8_t v___y_451_; uint8_t v___x_457_; 
v___x_457_ = lp_agiBlueprint_List_elem___at___00F4Grounding_History_updateSupport_spec__0(v_head_445_, v_current_439_);
if (v___x_457_ == 0)
{
v___y_451_ = v___x_457_;
goto v___jp_450_;
}
else
{
uint8_t v___x_458_; 
v___x_458_ = lp_agiBlueprint_List_any___at___00F4Grounding_History_updateSupport_spec__1(v_o_440_, v_head_445_, v_prev_441_);
v___y_451_ = v___x_458_;
goto v___jp_450_;
}
v___jp_450_:
{
if (v___y_451_ == 0)
{
lean_del_object(v___x_448_);
lean_dec(v_head_445_);
v_a_442_ = v_tail_446_;
goto _start;
}
else
{
lean_object* v___x_454_; 
if (v_isShared_449_ == 0)
{
lean_ctor_set(v___x_448_, 1, v_a_443_);
v___x_454_ = v___x_448_;
goto v_reusejp_453_;
}
else
{
lean_object* v_reuseFailAlloc_456_; 
v_reuseFailAlloc_456_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_456_, 0, v_head_445_);
lean_ctor_set(v_reuseFailAlloc_456_, 1, v_a_443_);
v___x_454_ = v_reuseFailAlloc_456_;
goto v_reusejp_453_;
}
v_reusejp_453_:
{
v_a_442_ = v_tail_446_;
v_a_443_ = v___x_454_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2_spec__2___boxed(lean_object* v_current_460_, lean_object* v_o_461_, lean_object* v_prev_462_, lean_object* v_a_463_, lean_object* v_a_464_){
_start:
{
lean_object* v_res_465_; 
v_res_465_ = lp_agiBlueprint_List_filterTR_loop___at___00List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2_spec__2(v_current_460_, v_o_461_, v_prev_462_, v_a_463_, v_a_464_);
lean_dec(v_prev_462_);
lean_dec_ref(v_o_461_);
lean_dec(v_current_460_);
return v_res_465_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2(lean_object* v_o_466_, lean_object* v_current_467_, lean_object* v_prev_468_, lean_object* v_a_469_, lean_object* v_a_470_){
_start:
{
if (lean_obj_tag(v_a_469_) == 0)
{
lean_object* v___x_471_; 
v___x_471_ = l_List_reverse___redArg(v_a_470_);
return v___x_471_;
}
else
{
lean_object* v_head_472_; lean_object* v_tail_473_; lean_object* v___x_475_; uint8_t v_isShared_476_; uint8_t v_isSharedCheck_486_; 
v_head_472_ = lean_ctor_get(v_a_469_, 0);
v_tail_473_ = lean_ctor_get(v_a_469_, 1);
v_isSharedCheck_486_ = !lean_is_exclusive(v_a_469_);
if (v_isSharedCheck_486_ == 0)
{
v___x_475_ = v_a_469_;
v_isShared_476_ = v_isSharedCheck_486_;
goto v_resetjp_474_;
}
else
{
lean_inc(v_tail_473_);
lean_inc(v_head_472_);
lean_dec(v_a_469_);
v___x_475_ = lean_box(0);
v_isShared_476_ = v_isSharedCheck_486_;
goto v_resetjp_474_;
}
v_resetjp_474_:
{
uint8_t v___y_478_; uint8_t v___x_484_; 
v___x_484_ = lp_agiBlueprint_List_elem___at___00F4Grounding_History_updateSupport_spec__0(v_head_472_, v_current_467_);
if (v___x_484_ == 0)
{
v___y_478_ = v___x_484_;
goto v___jp_477_;
}
else
{
uint8_t v___x_485_; 
v___x_485_ = lp_agiBlueprint_List_any___at___00F4Grounding_History_updateSupport_spec__1(v_o_466_, v_head_472_, v_prev_468_);
v___y_478_ = v___x_485_;
goto v___jp_477_;
}
v___jp_477_:
{
if (v___y_478_ == 0)
{
lean_object* v___x_479_; 
lean_del_object(v___x_475_);
lean_dec(v_head_472_);
v___x_479_ = lp_agiBlueprint_List_filterTR_loop___at___00List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2_spec__2(v_current_467_, v_o_466_, v_prev_468_, v_tail_473_, v_a_470_);
return v___x_479_;
}
else
{
lean_object* v___x_481_; 
if (v_isShared_476_ == 0)
{
lean_ctor_set(v___x_475_, 1, v_a_470_);
v___x_481_ = v___x_475_;
goto v_reusejp_480_;
}
else
{
lean_object* v_reuseFailAlloc_483_; 
v_reuseFailAlloc_483_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_483_, 0, v_head_472_);
lean_ctor_set(v_reuseFailAlloc_483_, 1, v_a_470_);
v___x_481_ = v_reuseFailAlloc_483_;
goto v_reusejp_480_;
}
v_reusejp_480_:
{
lean_object* v___x_482_; 
v___x_482_ = lp_agiBlueprint_List_filterTR_loop___at___00List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2_spec__2(v_current_467_, v_o_466_, v_prev_468_, v_tail_473_, v___x_481_);
return v___x_482_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2___boxed(lean_object* v_o_487_, lean_object* v_current_488_, lean_object* v_prev_489_, lean_object* v_a_490_, lean_object* v_a_491_){
_start:
{
lean_object* v_res_492_; 
v_res_492_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2(v_o_487_, v_current_488_, v_prev_489_, v_a_490_, v_a_491_);
lean_dec(v_prev_489_);
lean_dec(v_current_488_);
lean_dec_ref(v_o_487_);
return v_res_492_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_updateSupport(lean_object* v_prev_493_, lean_object* v_o_494_, lean_object* v_current_495_){
_start:
{
lean_object* v___x_496_; lean_object* v___x_497_; lean_object* v___x_498_; 
v___x_496_ = lp_agiBlueprint_F4Grounding_History_catalog;
v___x_497_ = lean_box(0);
v___x_498_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_History_updateSupport_spec__2(v_o_494_, v_current_495_, v_prev_493_, v___x_496_, v___x_497_);
return v___x_498_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_updateSupport___boxed(lean_object* v_prev_499_, lean_object* v_o_500_, lean_object* v_current_501_){
_start:
{
lean_object* v_res_502_; 
v_res_502_ = lp_agiBlueprint_F4Grounding_History_updateSupport(v_prev_499_, v_o_500_, v_current_501_);
lean_dec(v_current_501_);
lean_dec_ref(v_o_500_);
lean_dec(v_prev_499_);
return v_res_502_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_receipts___redArg(lean_object* v_m_503_, lean_object* v_x_504_, lean_object* v_x_505_){
_start:
{
if (lean_obj_tag(v_x_504_) == 0)
{
lean_object* v___x_506_; 
lean_dec_ref_known(v_x_504_, 1);
lean_dec_ref(v_x_505_);
lean_dec_ref(v_m_503_);
v___x_506_ = lean_box(0);
return v___x_506_;
}
else
{
lean_object* v_q_507_; lean_object* v_next_508_; lean_object* v___x_510_; uint8_t v_isShared_511_; uint8_t v_isSharedCheck_525_; 
v_q_507_ = lean_ctor_get(v_x_504_, 0);
v_next_508_ = lean_ctor_get(v_x_504_, 1);
v_isSharedCheck_525_ = !lean_is_exclusive(v_x_504_);
if (v_isSharedCheck_525_ == 0)
{
v___x_510_ = v_x_504_;
v_isShared_511_ = v_isSharedCheck_525_;
goto v_resetjp_509_;
}
else
{
lean_inc(v_next_508_);
lean_inc(v_q_507_);
lean_dec(v_x_504_);
v___x_510_ = lean_box(0);
v_isShared_511_ = v_isSharedCheck_525_;
goto v_resetjp_509_;
}
v_resetjp_509_:
{
lean_object* v_answer_512_; lean_object* v___y_514_; 
lean_inc(v_q_507_);
lean_inc_ref(v_x_505_);
v_answer_512_ = lp_agiBlueprint_F4Grounding_Adaptive_observed___redArg(v_x_505_, v_q_507_);
if (lean_obj_tag(v_answer_512_) == 0)
{
lean_object* v___x_522_; 
v___x_522_ = lean_box(0);
v___y_514_ = v___x_522_;
goto v___jp_513_;
}
else
{
lean_object* v_val_523_; lean_object* v___x_524_; 
v_val_523_ = lean_ctor_get(v_answer_512_, 0);
lean_inc(v_val_523_);
v___x_524_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_524_, 0, v_val_523_);
v___y_514_ = v___x_524_;
goto v___jp_513_;
}
v___jp_513_:
{
lean_object* v___x_516_; 
lean_inc(v_q_507_);
if (v_isShared_511_ == 0)
{
lean_ctor_set_tag(v___x_510_, 0);
lean_ctor_set(v___x_510_, 1, v___y_514_);
v___x_516_ = v___x_510_;
goto v_reusejp_515_;
}
else
{
lean_object* v_reuseFailAlloc_521_; 
v_reuseFailAlloc_521_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_521_, 0, v_q_507_);
lean_ctor_set(v_reuseFailAlloc_521_, 1, v___y_514_);
v___x_516_ = v_reuseFailAlloc_521_;
goto v_reusejp_515_;
}
v_reusejp_515_:
{
lean_object* v___x_517_; lean_object* v___x_518_; lean_object* v___x_519_; lean_object* v___x_520_; 
v___x_517_ = lean_apply_1(v_next_508_, v_answer_512_);
lean_inc_ref(v_m_503_);
v___x_518_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_consume___boxed), 8, 7);
lean_closure_set(v___x_518_, 0, lean_box(0));
lean_closure_set(v___x_518_, 1, lean_box(0));
lean_closure_set(v___x_518_, 2, lean_box(0));
lean_closure_set(v___x_518_, 3, lean_box(0));
lean_closure_set(v___x_518_, 4, v_m_503_);
lean_closure_set(v___x_518_, 5, v_x_505_);
lean_closure_set(v___x_518_, 6, v_q_507_);
v___x_519_ = lp_agiBlueprint_F4Grounding_History_receipts___redArg(v_m_503_, v___x_517_, v___x_518_);
v___x_520_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_520_, 0, v___x_516_);
lean_ctor_set(v___x_520_, 1, v___x_519_);
return v___x_520_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_receipts(lean_object* v_W_526_, lean_object* v_A_527_, lean_object* v_S_528_, lean_object* v_G_529_, lean_object* v_m_530_, lean_object* v_x_531_, lean_object* v_x_532_){
_start:
{
lean_object* v___x_533_; 
v___x_533_ = lp_agiBlueprint_F4Grounding_History_receipts___redArg(v_m_530_, v_x_531_, v_x_532_);
return v___x_533_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4History_0__F4Grounding_History_receipts_match__1_splitter___redArg(lean_object* v_x_534_, lean_object* v_x_535_, lean_object* v_h__1_536_, lean_object* v_h__2_537_){
_start:
{
if (lean_obj_tag(v_x_534_) == 0)
{
lean_object* v_a_538_; lean_object* v___x_539_; 
lean_dec(v_h__2_537_);
v_a_538_ = lean_ctor_get(v_x_534_, 0);
lean_inc(v_a_538_);
lean_dec_ref_known(v_x_534_, 1);
v___x_539_ = lean_apply_2(v_h__1_536_, v_a_538_, v_x_535_);
return v___x_539_;
}
else
{
lean_object* v_q_540_; lean_object* v_next_541_; lean_object* v___x_542_; 
lean_dec(v_h__1_536_);
v_q_540_ = lean_ctor_get(v_x_534_, 0);
lean_inc(v_q_540_);
v_next_541_ = lean_ctor_get(v_x_534_, 1);
lean_inc_ref(v_next_541_);
lean_dec_ref_known(v_x_534_, 2);
v___x_542_ = lean_apply_3(v_h__2_537_, v_q_540_, v_next_541_, v_x_535_);
return v___x_542_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4History_0__F4Grounding_History_receipts_match__1_splitter(lean_object* v_W_543_, lean_object* v_A_544_, lean_object* v_S_545_, lean_object* v_G_546_, lean_object* v_m_547_, lean_object* v_motive_548_, lean_object* v_x_549_, lean_object* v_x_550_, lean_object* v_h__1_551_, lean_object* v_h__2_552_){
_start:
{
if (lean_obj_tag(v_x_549_) == 0)
{
lean_object* v_a_553_; lean_object* v___x_554_; 
lean_dec(v_h__2_552_);
v_a_553_ = lean_ctor_get(v_x_549_, 0);
lean_inc(v_a_553_);
lean_dec_ref_known(v_x_549_, 1);
v___x_554_ = lean_apply_2(v_h__1_551_, v_a_553_, v_x_550_);
return v___x_554_;
}
else
{
lean_object* v_q_555_; lean_object* v_next_556_; lean_object* v___x_557_; 
lean_dec(v_h__1_551_);
v_q_555_ = lean_ctor_get(v_x_549_, 0);
lean_inc(v_q_555_);
v_next_556_ = lean_ctor_get(v_x_549_, 1);
lean_inc_ref(v_next_556_);
lean_dec_ref_known(v_x_549_, 2);
v___x_557_ = lean_apply_3(v_h__2_552_, v_q_555_, v_next_556_, v_x_550_);
return v___x_557_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4History_0__F4Grounding_History_receipts_match__1_splitter___boxed(lean_object* v_W_558_, lean_object* v_A_559_, lean_object* v_S_560_, lean_object* v_G_561_, lean_object* v_m_562_, lean_object* v_motive_563_, lean_object* v_x_564_, lean_object* v_x_565_, lean_object* v_h__1_566_, lean_object* v_h__2_567_){
_start:
{
lean_object* v_res_568_; 
v_res_568_ = lp_agiBlueprint___private_F4History_0__F4Grounding_History_receipts_match__1_splitter(v_W_558_, v_A_559_, v_S_560_, v_G_561_, v_m_562_, v_motive_563_, v_x_564_, v_x_565_, v_h__1_566_, v_h__2_567_);
lean_dec_ref(v_m_562_);
return v_res_568_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_restrict___redArg(lean_object* v_m_569_, lean_object* v_ws_570_){
_start:
{
lean_object* v_defaultAction_571_; lean_object* v_actions_572_; lean_object* v_expected_573_; lean_object* v_regret_574_; lean_object* v_queryCount_575_; lean_object* v_queryPrice_576_; lean_object* v_replyCount_577_; lean_object* v_reply_578_; lean_object* v___x_580_; uint8_t v_isShared_581_; uint8_t v_isSharedCheck_585_; 
v_defaultAction_571_ = lean_ctor_get(v_m_569_, 1);
v_actions_572_ = lean_ctor_get(v_m_569_, 2);
v_expected_573_ = lean_ctor_get(v_m_569_, 3);
v_regret_574_ = lean_ctor_get(v_m_569_, 4);
v_queryCount_575_ = lean_ctor_get(v_m_569_, 5);
v_queryPrice_576_ = lean_ctor_get(v_m_569_, 6);
v_replyCount_577_ = lean_ctor_get(v_m_569_, 7);
v_reply_578_ = lean_ctor_get(v_m_569_, 8);
v_isSharedCheck_585_ = !lean_is_exclusive(v_m_569_);
if (v_isSharedCheck_585_ == 0)
{
lean_object* v_unused_586_; 
v_unused_586_ = lean_ctor_get(v_m_569_, 0);
lean_dec(v_unused_586_);
v___x_580_ = v_m_569_;
v_isShared_581_ = v_isSharedCheck_585_;
goto v_resetjp_579_;
}
else
{
lean_inc(v_reply_578_);
lean_inc(v_replyCount_577_);
lean_inc(v_queryPrice_576_);
lean_inc(v_queryCount_575_);
lean_inc(v_regret_574_);
lean_inc(v_expected_573_);
lean_inc(v_actions_572_);
lean_inc(v_defaultAction_571_);
lean_dec(v_m_569_);
v___x_580_ = lean_box(0);
v_isShared_581_ = v_isSharedCheck_585_;
goto v_resetjp_579_;
}
v_resetjp_579_:
{
lean_object* v___x_583_; 
if (v_isShared_581_ == 0)
{
lean_ctor_set(v___x_580_, 0, v_ws_570_);
v___x_583_ = v___x_580_;
goto v_reusejp_582_;
}
else
{
lean_object* v_reuseFailAlloc_584_; 
v_reuseFailAlloc_584_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v_reuseFailAlloc_584_, 0, v_ws_570_);
lean_ctor_set(v_reuseFailAlloc_584_, 1, v_defaultAction_571_);
lean_ctor_set(v_reuseFailAlloc_584_, 2, v_actions_572_);
lean_ctor_set(v_reuseFailAlloc_584_, 3, v_expected_573_);
lean_ctor_set(v_reuseFailAlloc_584_, 4, v_regret_574_);
lean_ctor_set(v_reuseFailAlloc_584_, 5, v_queryCount_575_);
lean_ctor_set(v_reuseFailAlloc_584_, 6, v_queryPrice_576_);
lean_ctor_set(v_reuseFailAlloc_584_, 7, v_replyCount_577_);
lean_ctor_set(v_reuseFailAlloc_584_, 8, v_reply_578_);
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
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_restrict(lean_object* v_A_587_, lean_object* v_S_588_, lean_object* v_G_589_, lean_object* v_m_590_, lean_object* v_ws_591_){
_start:
{
lean_object* v___x_592_; 
v___x_592_ = lp_agiBlueprint_F4Grounding_History_restrict___redArg(v_m_590_, v_ws_591_);
return v___x_592_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__2(lean_object* v_j_593_, lean_object* v_k_594_){
_start:
{
lean_object* v___x_595_; lean_object* v___x_596_; 
v___x_595_ = l_Lean_Json_getObjValD(v_j_593_, v_k_594_);
v___x_596_ = l_Lean_Json_getStr_x3f(v___x_595_);
return v___x_596_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__2___boxed(lean_object* v_j_597_, lean_object* v_k_598_){
_start:
{
lean_object* v_res_599_; 
v_res_599_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__2(v_j_597_, v_k_598_);
lean_dec_ref(v_k_598_);
return v_res_599_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__3(lean_object* v_j_600_, lean_object* v_k_601_){
_start:
{
lean_object* v___x_602_; lean_object* v___x_603_; 
v___x_602_ = l_Lean_Json_getObjValD(v_j_600_, v_k_601_);
v___x_603_ = l_Lean_Json_getNat_x3f(v___x_602_);
return v___x_603_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__3___boxed(lean_object* v_j_604_, lean_object* v_k_605_){
_start:
{
lean_object* v_res_606_; 
v_res_606_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__3(v_j_604_, v_k_605_);
lean_dec_ref(v_k_605_);
return v_res_606_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__4(lean_object* v_j_607_, lean_object* v_k_608_){
_start:
{
lean_object* v___x_609_; lean_object* v___x_610_; 
v___x_609_ = l_Lean_Json_getObjValD(v_j_607_, v_k_608_);
v___x_610_ = l_Lean_Json_getBool_x3f(v___x_609_);
lean_dec(v___x_609_);
return v___x_610_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__4___boxed(lean_object* v_j_611_, lean_object* v_k_612_){
_start:
{
lean_object* v_res_613_; 
v_res_613_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__4(v_j_611_, v_k_612_);
lean_dec_ref(v_k_612_);
return v_res_613_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9_spec__10(lean_object* v_x_616_){
_start:
{
if (lean_obj_tag(v_x_616_) == 0)
{
lean_object* v___x_617_; 
v___x_617_ = ((lean_object*)(lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9_spec__10___closed__0));
return v___x_617_;
}
else
{
lean_object* v___x_618_; 
v___x_618_ = l_Lean_Json_getNat_x3f(v_x_616_);
if (lean_obj_tag(v___x_618_) == 0)
{
lean_object* v_a_619_; lean_object* v___x_621_; uint8_t v_isShared_622_; uint8_t v_isSharedCheck_626_; 
v_a_619_ = lean_ctor_get(v___x_618_, 0);
v_isSharedCheck_626_ = !lean_is_exclusive(v___x_618_);
if (v_isSharedCheck_626_ == 0)
{
v___x_621_ = v___x_618_;
v_isShared_622_ = v_isSharedCheck_626_;
goto v_resetjp_620_;
}
else
{
lean_inc(v_a_619_);
lean_dec(v___x_618_);
v___x_621_ = lean_box(0);
v_isShared_622_ = v_isSharedCheck_626_;
goto v_resetjp_620_;
}
v_resetjp_620_:
{
lean_object* v___x_624_; 
if (v_isShared_622_ == 0)
{
v___x_624_ = v___x_621_;
goto v_reusejp_623_;
}
else
{
lean_object* v_reuseFailAlloc_625_; 
v_reuseFailAlloc_625_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_625_, 0, v_a_619_);
v___x_624_ = v_reuseFailAlloc_625_;
goto v_reusejp_623_;
}
v_reusejp_623_:
{
return v___x_624_;
}
}
}
else
{
lean_object* v_a_627_; lean_object* v___x_629_; uint8_t v_isShared_630_; uint8_t v_isSharedCheck_635_; 
v_a_627_ = lean_ctor_get(v___x_618_, 0);
v_isSharedCheck_635_ = !lean_is_exclusive(v___x_618_);
if (v_isSharedCheck_635_ == 0)
{
v___x_629_ = v___x_618_;
v_isShared_630_ = v_isSharedCheck_635_;
goto v_resetjp_628_;
}
else
{
lean_inc(v_a_627_);
lean_dec(v___x_618_);
v___x_629_ = lean_box(0);
v_isShared_630_ = v_isSharedCheck_635_;
goto v_resetjp_628_;
}
v_resetjp_628_:
{
lean_object* v___x_631_; lean_object* v___x_633_; 
v___x_631_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_631_, 0, v_a_627_);
if (v_isShared_630_ == 0)
{
lean_ctor_set(v___x_629_, 0, v___x_631_);
v___x_633_ = v___x_629_;
goto v_reusejp_632_;
}
else
{
lean_object* v_reuseFailAlloc_634_; 
v_reuseFailAlloc_634_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_634_, 0, v___x_631_);
v___x_633_ = v_reuseFailAlloc_634_;
goto v_reusejp_632_;
}
v_reusejp_632_:
{
return v___x_633_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9(lean_object* v_x_638_){
_start:
{
lean_object* v_j_640_; 
if (lean_obj_tag(v_x_638_) == 4)
{
lean_object* v_elems_648_; lean_object* v___x_649_; lean_object* v___x_650_; uint8_t v___x_651_; 
v_elems_648_ = lean_ctor_get(v_x_638_, 0);
v___x_649_ = lean_array_get_size(v_elems_648_);
v___x_650_ = lean_unsigned_to_nat(2u);
v___x_651_ = lean_nat_dec_eq(v___x_649_, v___x_650_);
if (v___x_651_ == 0)
{
v_j_640_ = v_x_638_;
goto v___jp_639_;
}
else
{
lean_object* v___x_652_; lean_object* v___x_653_; lean_object* v___x_654_; 
lean_inc_ref(v_elems_648_);
lean_dec_ref_known(v_x_638_, 1);
v___x_652_ = lean_unsigned_to_nat(0u);
v___x_653_ = lean_array_fget_borrowed(v_elems_648_, v___x_652_);
lean_inc(v___x_653_);
v___x_654_ = l_Lean_Json_getNat_x3f(v___x_653_);
if (lean_obj_tag(v___x_654_) == 0)
{
lean_object* v_a_655_; lean_object* v___x_657_; uint8_t v_isShared_658_; uint8_t v_isSharedCheck_662_; 
lean_dec_ref(v_elems_648_);
v_a_655_ = lean_ctor_get(v___x_654_, 0);
v_isSharedCheck_662_ = !lean_is_exclusive(v___x_654_);
if (v_isSharedCheck_662_ == 0)
{
v___x_657_ = v___x_654_;
v_isShared_658_ = v_isSharedCheck_662_;
goto v_resetjp_656_;
}
else
{
lean_inc(v_a_655_);
lean_dec(v___x_654_);
v___x_657_ = lean_box(0);
v_isShared_658_ = v_isSharedCheck_662_;
goto v_resetjp_656_;
}
v_resetjp_656_:
{
lean_object* v___x_660_; 
if (v_isShared_658_ == 0)
{
v___x_660_ = v___x_657_;
goto v_reusejp_659_;
}
else
{
lean_object* v_reuseFailAlloc_661_; 
v_reuseFailAlloc_661_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_661_, 0, v_a_655_);
v___x_660_ = v_reuseFailAlloc_661_;
goto v_reusejp_659_;
}
v_reusejp_659_:
{
return v___x_660_;
}
}
}
else
{
lean_object* v_a_663_; lean_object* v___x_664_; lean_object* v___x_665_; lean_object* v___x_666_; 
v_a_663_ = lean_ctor_get(v___x_654_, 0);
lean_inc(v_a_663_);
lean_dec_ref_known(v___x_654_, 1);
v___x_664_ = lean_unsigned_to_nat(1u);
v___x_665_ = lean_array_fget(v_elems_648_, v___x_664_);
lean_dec_ref(v_elems_648_);
v___x_666_ = lp_agiBlueprint_Lean_Option_fromJson_x3f___at___00Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9_spec__10(v___x_665_);
if (lean_obj_tag(v___x_666_) == 0)
{
lean_object* v_a_667_; lean_object* v___x_669_; uint8_t v_isShared_670_; uint8_t v_isSharedCheck_674_; 
lean_dec(v_a_663_);
v_a_667_ = lean_ctor_get(v___x_666_, 0);
v_isSharedCheck_674_ = !lean_is_exclusive(v___x_666_);
if (v_isSharedCheck_674_ == 0)
{
v___x_669_ = v___x_666_;
v_isShared_670_ = v_isSharedCheck_674_;
goto v_resetjp_668_;
}
else
{
lean_inc(v_a_667_);
lean_dec(v___x_666_);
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
lean_object* v_a_675_; lean_object* v___x_677_; uint8_t v_isShared_678_; uint8_t v_isSharedCheck_683_; 
v_a_675_ = lean_ctor_get(v___x_666_, 0);
v_isSharedCheck_683_ = !lean_is_exclusive(v___x_666_);
if (v_isSharedCheck_683_ == 0)
{
v___x_677_ = v___x_666_;
v_isShared_678_ = v_isSharedCheck_683_;
goto v_resetjp_676_;
}
else
{
lean_inc(v_a_675_);
lean_dec(v___x_666_);
v___x_677_ = lean_box(0);
v_isShared_678_ = v_isSharedCheck_683_;
goto v_resetjp_676_;
}
v_resetjp_676_:
{
lean_object* v___x_679_; lean_object* v___x_681_; 
v___x_679_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_679_, 0, v_a_663_);
lean_ctor_set(v___x_679_, 1, v_a_675_);
if (v_isShared_678_ == 0)
{
lean_ctor_set(v___x_677_, 0, v___x_679_);
v___x_681_ = v___x_677_;
goto v_reusejp_680_;
}
else
{
lean_object* v_reuseFailAlloc_682_; 
v_reuseFailAlloc_682_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_682_, 0, v___x_679_);
v___x_681_ = v_reuseFailAlloc_682_;
goto v_reusejp_680_;
}
v_reusejp_680_:
{
return v___x_681_;
}
}
}
}
}
}
else
{
v_j_640_ = v_x_638_;
goto v___jp_639_;
}
v___jp_639_:
{
lean_object* v___x_641_; lean_object* v___x_642_; lean_object* v___x_643_; lean_object* v___x_644_; lean_object* v___x_645_; lean_object* v___x_646_; lean_object* v___x_647_; 
v___x_641_ = ((lean_object*)(lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9___closed__0));
v___x_642_ = lean_unsigned_to_nat(80u);
v___x_643_ = l_Lean_Json_pretty(v_j_640_, v___x_642_);
v___x_644_ = lean_string_append(v___x_641_, v___x_643_);
lean_dec_ref(v___x_643_);
v___x_645_ = ((lean_object*)(lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9___closed__1));
v___x_646_ = lean_string_append(v___x_644_, v___x_645_);
v___x_647_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_647_, 0, v___x_646_);
return v___x_647_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__10(size_t v_sz_684_, size_t v_i_685_, lean_object* v_bs_686_){
_start:
{
uint8_t v___x_687_; 
v___x_687_ = lean_usize_dec_lt(v_i_685_, v_sz_684_);
if (v___x_687_ == 0)
{
lean_object* v___x_688_; 
v___x_688_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_688_, 0, v_bs_686_);
return v___x_688_;
}
else
{
lean_object* v_v_689_; lean_object* v___x_690_; 
v_v_689_ = lean_array_uget_borrowed(v_bs_686_, v_i_685_);
lean_inc(v_v_689_);
v___x_690_ = lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9(v_v_689_);
if (lean_obj_tag(v___x_690_) == 0)
{
lean_object* v_a_691_; lean_object* v___x_693_; uint8_t v_isShared_694_; uint8_t v_isSharedCheck_698_; 
lean_dec_ref(v_bs_686_);
v_a_691_ = lean_ctor_get(v___x_690_, 0);
v_isSharedCheck_698_ = !lean_is_exclusive(v___x_690_);
if (v_isSharedCheck_698_ == 0)
{
v___x_693_ = v___x_690_;
v_isShared_694_ = v_isSharedCheck_698_;
goto v_resetjp_692_;
}
else
{
lean_inc(v_a_691_);
lean_dec(v___x_690_);
v___x_693_ = lean_box(0);
v_isShared_694_ = v_isSharedCheck_698_;
goto v_resetjp_692_;
}
v_resetjp_692_:
{
lean_object* v___x_696_; 
if (v_isShared_694_ == 0)
{
v___x_696_ = v___x_693_;
goto v_reusejp_695_;
}
else
{
lean_object* v_reuseFailAlloc_697_; 
v_reuseFailAlloc_697_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_697_, 0, v_a_691_);
v___x_696_ = v_reuseFailAlloc_697_;
goto v_reusejp_695_;
}
v_reusejp_695_:
{
return v___x_696_;
}
}
}
else
{
lean_object* v_a_699_; lean_object* v___x_700_; lean_object* v_bs_x27_701_; size_t v___x_702_; size_t v___x_703_; lean_object* v___x_704_; 
v_a_699_ = lean_ctor_get(v___x_690_, 0);
lean_inc(v_a_699_);
lean_dec_ref_known(v___x_690_, 1);
v___x_700_ = lean_unsigned_to_nat(0u);
v_bs_x27_701_ = lean_array_uset(v_bs_686_, v_i_685_, v___x_700_);
v___x_702_ = ((size_t)1ULL);
v___x_703_ = lean_usize_add(v_i_685_, v___x_702_);
v___x_704_ = lean_array_uset(v_bs_x27_701_, v_i_685_, v_a_699_);
v_i_685_ = v___x_703_;
v_bs_686_ = v___x_704_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__10___boxed(lean_object* v_sz_706_, lean_object* v_i_707_, lean_object* v_bs_708_){
_start:
{
size_t v_sz_boxed_709_; size_t v_i_boxed_710_; lean_object* v_res_711_; 
v_sz_boxed_709_ = lean_unbox_usize(v_sz_706_);
lean_dec(v_sz_706_);
v_i_boxed_710_ = lean_unbox_usize(v_i_707_);
lean_dec(v_i_707_);
v_res_711_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__10(v_sz_boxed_709_, v_i_boxed_710_, v_bs_708_);
return v_res_711_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7(lean_object* v_x_713_){
_start:
{
if (lean_obj_tag(v_x_713_) == 4)
{
lean_object* v_elems_714_; size_t v_sz_715_; size_t v___x_716_; lean_object* v___x_717_; 
v_elems_714_ = lean_ctor_get(v_x_713_, 0);
lean_inc_ref(v_elems_714_);
lean_dec_ref_known(v_x_713_, 1);
v_sz_715_ = lean_array_size(v_elems_714_);
v___x_716_ = ((size_t)0ULL);
v___x_717_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__10(v_sz_715_, v___x_716_, v_elems_714_);
return v___x_717_;
}
else
{
lean_object* v___x_718_; lean_object* v___x_719_; lean_object* v___x_720_; lean_object* v___x_721_; lean_object* v___x_722_; lean_object* v___x_723_; lean_object* v___x_724_; 
v___x_718_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7___closed__0));
v___x_719_ = lean_unsigned_to_nat(80u);
v___x_720_ = l_Lean_Json_pretty(v_x_713_, v___x_719_);
v___x_721_ = lean_string_append(v___x_718_, v___x_720_);
lean_dec_ref(v___x_720_);
v___x_722_ = ((lean_object*)(lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9___closed__1));
v___x_723_ = lean_string_append(v___x_721_, v___x_722_);
v___x_724_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_724_, 0, v___x_723_);
return v___x_724_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2(lean_object* v_j_725_){
_start:
{
lean_object* v___x_726_; 
v___x_726_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7(v_j_725_);
if (lean_obj_tag(v___x_726_) == 0)
{
lean_object* v_a_727_; lean_object* v___x_729_; uint8_t v_isShared_730_; uint8_t v_isSharedCheck_734_; 
v_a_727_ = lean_ctor_get(v___x_726_, 0);
v_isSharedCheck_734_ = !lean_is_exclusive(v___x_726_);
if (v_isSharedCheck_734_ == 0)
{
v___x_729_ = v___x_726_;
v_isShared_730_ = v_isSharedCheck_734_;
goto v_resetjp_728_;
}
else
{
lean_inc(v_a_727_);
lean_dec(v___x_726_);
v___x_729_ = lean_box(0);
v_isShared_730_ = v_isSharedCheck_734_;
goto v_resetjp_728_;
}
v_resetjp_728_:
{
lean_object* v___x_732_; 
if (v_isShared_730_ == 0)
{
v___x_732_ = v___x_729_;
goto v_reusejp_731_;
}
else
{
lean_object* v_reuseFailAlloc_733_; 
v_reuseFailAlloc_733_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_733_, 0, v_a_727_);
v___x_732_ = v_reuseFailAlloc_733_;
goto v_reusejp_731_;
}
v_reusejp_731_:
{
return v___x_732_;
}
}
}
else
{
lean_object* v_a_735_; lean_object* v___x_737_; uint8_t v_isShared_738_; uint8_t v_isSharedCheck_743_; 
v_a_735_ = lean_ctor_get(v___x_726_, 0);
v_isSharedCheck_743_ = !lean_is_exclusive(v___x_726_);
if (v_isSharedCheck_743_ == 0)
{
v___x_737_ = v___x_726_;
v_isShared_738_ = v_isSharedCheck_743_;
goto v_resetjp_736_;
}
else
{
lean_inc(v_a_735_);
lean_dec(v___x_726_);
v___x_737_ = lean_box(0);
v_isShared_738_ = v_isSharedCheck_743_;
goto v_resetjp_736_;
}
v_resetjp_736_:
{
lean_object* v___x_739_; lean_object* v___x_741_; 
v___x_739_ = lean_array_to_list(v_a_735_);
if (v_isShared_738_ == 0)
{
lean_ctor_set(v___x_737_, 0, v___x_739_);
v___x_741_ = v___x_737_;
goto v_reusejp_740_;
}
else
{
lean_object* v_reuseFailAlloc_742_; 
v_reuseFailAlloc_742_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_742_, 0, v___x_739_);
v___x_741_ = v_reuseFailAlloc_742_;
goto v_reusejp_740_;
}
v_reusejp_740_:
{
return v___x_741_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1(lean_object* v_j_744_, lean_object* v_k_745_){
_start:
{
lean_object* v___x_746_; lean_object* v___x_747_; 
v___x_746_ = l_Lean_Json_getObjValD(v_j_744_, v_k_745_);
v___x_747_ = lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2(v___x_746_);
return v___x_747_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1___boxed(lean_object* v_j_748_, lean_object* v_k_749_){
_start:
{
lean_object* v_res_750_; 
v_res_750_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1(v_j_748_, v_k_749_);
lean_dec_ref(v_k_749_);
return v_res_750_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0_spec__4_spec__6(size_t v_sz_751_, size_t v_i_752_, lean_object* v_bs_753_){
_start:
{
uint8_t v___x_754_; 
v___x_754_ = lean_usize_dec_lt(v_i_752_, v_sz_751_);
if (v___x_754_ == 0)
{
lean_object* v___x_755_; 
v___x_755_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_755_, 0, v_bs_753_);
return v___x_755_;
}
else
{
lean_object* v_v_756_; lean_object* v___x_757_; 
v_v_756_ = lean_array_uget_borrowed(v_bs_753_, v_i_752_);
lean_inc(v_v_756_);
v___x_757_ = l_Lean_Json_getNat_x3f(v_v_756_);
if (lean_obj_tag(v___x_757_) == 0)
{
lean_object* v_a_758_; lean_object* v___x_760_; uint8_t v_isShared_761_; uint8_t v_isSharedCheck_765_; 
lean_dec_ref(v_bs_753_);
v_a_758_ = lean_ctor_get(v___x_757_, 0);
v_isSharedCheck_765_ = !lean_is_exclusive(v___x_757_);
if (v_isSharedCheck_765_ == 0)
{
v___x_760_ = v___x_757_;
v_isShared_761_ = v_isSharedCheck_765_;
goto v_resetjp_759_;
}
else
{
lean_inc(v_a_758_);
lean_dec(v___x_757_);
v___x_760_ = lean_box(0);
v_isShared_761_ = v_isSharedCheck_765_;
goto v_resetjp_759_;
}
v_resetjp_759_:
{
lean_object* v___x_763_; 
if (v_isShared_761_ == 0)
{
v___x_763_ = v___x_760_;
goto v_reusejp_762_;
}
else
{
lean_object* v_reuseFailAlloc_764_; 
v_reuseFailAlloc_764_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_764_, 0, v_a_758_);
v___x_763_ = v_reuseFailAlloc_764_;
goto v_reusejp_762_;
}
v_reusejp_762_:
{
return v___x_763_;
}
}
}
else
{
lean_object* v_a_766_; lean_object* v___x_767_; lean_object* v_bs_x27_768_; size_t v___x_769_; size_t v___x_770_; lean_object* v___x_771_; 
v_a_766_ = lean_ctor_get(v___x_757_, 0);
lean_inc(v_a_766_);
lean_dec_ref_known(v___x_757_, 1);
v___x_767_ = lean_unsigned_to_nat(0u);
v_bs_x27_768_ = lean_array_uset(v_bs_753_, v_i_752_, v___x_767_);
v___x_769_ = ((size_t)1ULL);
v___x_770_ = lean_usize_add(v_i_752_, v___x_769_);
v___x_771_ = lean_array_uset(v_bs_x27_768_, v_i_752_, v_a_766_);
v_i_752_ = v___x_770_;
v_bs_753_ = v___x_771_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0_spec__4_spec__6___boxed(lean_object* v_sz_773_, lean_object* v_i_774_, lean_object* v_bs_775_){
_start:
{
size_t v_sz_boxed_776_; size_t v_i_boxed_777_; lean_object* v_res_778_; 
v_sz_boxed_776_ = lean_unbox_usize(v_sz_773_);
lean_dec(v_sz_773_);
v_i_boxed_777_ = lean_unbox_usize(v_i_774_);
lean_dec(v_i_774_);
v_res_778_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0_spec__4_spec__6(v_sz_boxed_776_, v_i_boxed_777_, v_bs_775_);
return v_res_778_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0_spec__4(lean_object* v_x_779_){
_start:
{
if (lean_obj_tag(v_x_779_) == 4)
{
lean_object* v_elems_780_; size_t v_sz_781_; size_t v___x_782_; lean_object* v___x_783_; 
v_elems_780_ = lean_ctor_get(v_x_779_, 0);
lean_inc_ref(v_elems_780_);
lean_dec_ref_known(v_x_779_, 1);
v_sz_781_ = lean_array_size(v_elems_780_);
v___x_782_ = ((size_t)0ULL);
v___x_783_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0_spec__4_spec__6(v_sz_781_, v___x_782_, v_elems_780_);
return v___x_783_;
}
else
{
lean_object* v___x_784_; lean_object* v___x_785_; lean_object* v___x_786_; lean_object* v___x_787_; lean_object* v___x_788_; lean_object* v___x_789_; lean_object* v___x_790_; 
v___x_784_ = ((lean_object*)(lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7___closed__0));
v___x_785_ = lean_unsigned_to_nat(80u);
v___x_786_ = l_Lean_Json_pretty(v_x_779_, v___x_785_);
v___x_787_ = lean_string_append(v___x_784_, v___x_786_);
lean_dec_ref(v___x_786_);
v___x_788_ = ((lean_object*)(lp_agiBlueprint_Lean_Prod_fromJson_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1_spec__2_spec__7_spec__9___closed__1));
v___x_789_ = lean_string_append(v___x_787_, v___x_788_);
v___x_790_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_790_, 0, v___x_789_);
return v___x_790_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0(lean_object* v_j_791_){
_start:
{
lean_object* v___x_792_; 
v___x_792_ = lp_agiBlueprint_Lean_Array_fromJson_x3f___at___00Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0_spec__4(v_j_791_);
if (lean_obj_tag(v___x_792_) == 0)
{
lean_object* v_a_793_; lean_object* v___x_795_; uint8_t v_isShared_796_; uint8_t v_isSharedCheck_800_; 
v_a_793_ = lean_ctor_get(v___x_792_, 0);
v_isSharedCheck_800_ = !lean_is_exclusive(v___x_792_);
if (v_isSharedCheck_800_ == 0)
{
v___x_795_ = v___x_792_;
v_isShared_796_ = v_isSharedCheck_800_;
goto v_resetjp_794_;
}
else
{
lean_inc(v_a_793_);
lean_dec(v___x_792_);
v___x_795_ = lean_box(0);
v_isShared_796_ = v_isSharedCheck_800_;
goto v_resetjp_794_;
}
v_resetjp_794_:
{
lean_object* v___x_798_; 
if (v_isShared_796_ == 0)
{
v___x_798_ = v___x_795_;
goto v_reusejp_797_;
}
else
{
lean_object* v_reuseFailAlloc_799_; 
v_reuseFailAlloc_799_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_799_, 0, v_a_793_);
v___x_798_ = v_reuseFailAlloc_799_;
goto v_reusejp_797_;
}
v_reusejp_797_:
{
return v___x_798_;
}
}
}
else
{
lean_object* v_a_801_; lean_object* v___x_803_; uint8_t v_isShared_804_; uint8_t v_isSharedCheck_809_; 
v_a_801_ = lean_ctor_get(v___x_792_, 0);
v_isSharedCheck_809_ = !lean_is_exclusive(v___x_792_);
if (v_isSharedCheck_809_ == 0)
{
v___x_803_ = v___x_792_;
v_isShared_804_ = v_isSharedCheck_809_;
goto v_resetjp_802_;
}
else
{
lean_inc(v_a_801_);
lean_dec(v___x_792_);
v___x_803_ = lean_box(0);
v_isShared_804_ = v_isSharedCheck_809_;
goto v_resetjp_802_;
}
v_resetjp_802_:
{
lean_object* v___x_805_; lean_object* v___x_807_; 
v___x_805_ = lean_array_to_list(v_a_801_);
if (v_isShared_804_ == 0)
{
lean_ctor_set(v___x_803_, 0, v___x_805_);
v___x_807_ = v___x_803_;
goto v_reusejp_806_;
}
else
{
lean_object* v_reuseFailAlloc_808_; 
v_reuseFailAlloc_808_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_808_, 0, v___x_805_);
v___x_807_ = v_reuseFailAlloc_808_;
goto v_reusejp_806_;
}
v_reusejp_806_:
{
return v___x_807_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0(lean_object* v_j_810_, lean_object* v_k_811_){
_start:
{
lean_object* v___x_812_; lean_object* v___x_813_; 
v___x_812_ = l_Lean_Json_getObjValD(v_j_810_, v_k_811_);
v___x_813_ = lp_agiBlueprint_Lean_List_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0_spec__0(v___x_812_);
return v___x_813_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0___boxed(lean_object* v_j_814_, lean_object* v_k_815_){
_start:
{
lean_object* v_res_816_; 
v_res_816_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0(v_j_814_, v_k_815_);
lean_dec_ref(v_k_815_);
return v_res_816_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__5(void){
_start:
{
uint8_t v___x_825_; lean_object* v___x_826_; lean_object* v___x_827_; 
v___x_825_ = 1;
v___x_826_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__4));
v___x_827_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_826_, v___x_825_);
return v___x_827_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7(void){
_start:
{
lean_object* v___x_829_; lean_object* v___x_830_; lean_object* v___x_831_; 
v___x_829_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__6));
v___x_830_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__5, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__5_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__5);
v___x_831_ = lean_string_append(v___x_830_, v___x_829_);
return v___x_831_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__9(void){
_start:
{
uint8_t v___x_834_; lean_object* v___x_835_; lean_object* v___x_836_; 
v___x_834_ = 1;
v___x_835_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__8));
v___x_836_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_835_, v___x_834_);
return v___x_836_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__10(void){
_start:
{
lean_object* v___x_837_; lean_object* v___x_838_; lean_object* v___x_839_; 
v___x_837_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__9, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__9_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__9);
v___x_838_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7);
v___x_839_ = lean_string_append(v___x_838_, v___x_837_);
return v___x_839_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__12(void){
_start:
{
lean_object* v___x_841_; lean_object* v___x_842_; lean_object* v___x_843_; 
v___x_841_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__11));
v___x_842_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__10, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__10_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__10);
v___x_843_ = lean_string_append(v___x_842_, v___x_841_);
return v___x_843_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__15(void){
_start:
{
uint8_t v___x_847_; lean_object* v___x_848_; lean_object* v___x_849_; 
v___x_847_ = 1;
v___x_848_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__14));
v___x_849_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_848_, v___x_847_);
return v___x_849_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__16(void){
_start:
{
lean_object* v___x_850_; lean_object* v___x_851_; lean_object* v___x_852_; 
v___x_850_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__15, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__15_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__15);
v___x_851_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7);
v___x_852_ = lean_string_append(v___x_851_, v___x_850_);
return v___x_852_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__17(void){
_start:
{
lean_object* v___x_853_; lean_object* v___x_854_; lean_object* v___x_855_; 
v___x_853_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__11));
v___x_854_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__16, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__16_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__16);
v___x_855_ = lean_string_append(v___x_854_, v___x_853_);
return v___x_855_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__20(void){
_start:
{
uint8_t v___x_859_; lean_object* v___x_860_; lean_object* v___x_861_; 
v___x_859_ = 1;
v___x_860_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__19));
v___x_861_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_860_, v___x_859_);
return v___x_861_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__21(void){
_start:
{
lean_object* v___x_862_; lean_object* v___x_863_; lean_object* v___x_864_; 
v___x_862_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__20, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__20_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__20);
v___x_863_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7);
v___x_864_ = lean_string_append(v___x_863_, v___x_862_);
return v___x_864_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__22(void){
_start:
{
lean_object* v___x_865_; lean_object* v___x_866_; lean_object* v___x_867_; 
v___x_865_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__11));
v___x_866_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__21, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__21_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__21);
v___x_867_ = lean_string_append(v___x_866_, v___x_865_);
return v___x_867_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__25(void){
_start:
{
uint8_t v___x_871_; lean_object* v___x_872_; lean_object* v___x_873_; 
v___x_871_ = 1;
v___x_872_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__24));
v___x_873_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_872_, v___x_871_);
return v___x_873_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__26(void){
_start:
{
lean_object* v___x_874_; lean_object* v___x_875_; lean_object* v___x_876_; 
v___x_874_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__25, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__25_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__25);
v___x_875_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7);
v___x_876_ = lean_string_append(v___x_875_, v___x_874_);
return v___x_876_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__27(void){
_start:
{
lean_object* v___x_877_; lean_object* v___x_878_; lean_object* v___x_879_; 
v___x_877_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__11));
v___x_878_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__26, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__26_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__26);
v___x_879_ = lean_string_append(v___x_878_, v___x_877_);
return v___x_879_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__30(void){
_start:
{
uint8_t v___x_883_; lean_object* v___x_884_; lean_object* v___x_885_; 
v___x_883_ = 1;
v___x_884_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__29));
v___x_885_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_884_, v___x_883_);
return v___x_885_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__31(void){
_start:
{
lean_object* v___x_886_; lean_object* v___x_887_; lean_object* v___x_888_; 
v___x_886_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__30, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__30_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__30);
v___x_887_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7);
v___x_888_ = lean_string_append(v___x_887_, v___x_886_);
return v___x_888_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__32(void){
_start:
{
lean_object* v___x_889_; lean_object* v___x_890_; lean_object* v___x_891_; 
v___x_889_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__11));
v___x_890_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__31, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__31_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__31);
v___x_891_ = lean_string_append(v___x_890_, v___x_889_);
return v___x_891_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__35(void){
_start:
{
uint8_t v___x_895_; lean_object* v___x_896_; lean_object* v___x_897_; 
v___x_895_ = 1;
v___x_896_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__34));
v___x_897_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_896_, v___x_895_);
return v___x_897_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__36(void){
_start:
{
lean_object* v___x_898_; lean_object* v___x_899_; lean_object* v___x_900_; 
v___x_898_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__35, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__35_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__35);
v___x_899_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7);
v___x_900_ = lean_string_append(v___x_899_, v___x_898_);
return v___x_900_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__37(void){
_start:
{
lean_object* v___x_901_; lean_object* v___x_902_; lean_object* v___x_903_; 
v___x_901_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__11));
v___x_902_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__36, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__36_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__36);
v___x_903_ = lean_string_append(v___x_902_, v___x_901_);
return v___x_903_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__40(void){
_start:
{
uint8_t v___x_907_; lean_object* v___x_908_; lean_object* v___x_909_; 
v___x_907_ = 1;
v___x_908_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__39));
v___x_909_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_908_, v___x_907_);
return v___x_909_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__41(void){
_start:
{
lean_object* v___x_910_; lean_object* v___x_911_; lean_object* v___x_912_; 
v___x_910_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__40, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__40_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__40);
v___x_911_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__7);
v___x_912_ = lean_string_append(v___x_911_, v___x_910_);
return v___x_912_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__42(void){
_start:
{
lean_object* v___x_913_; lean_object* v___x_914_; lean_object* v___x_915_; 
v___x_913_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__11));
v___x_914_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__41, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__41_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__41);
v___x_915_ = lean_string_append(v___x_914_, v___x_913_);
return v___x_915_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson(lean_object* v_json_916_){
_start:
{
lean_object* v___x_917_; lean_object* v___x_918_; 
v___x_917_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__0));
lean_inc(v_json_916_);
v___x_918_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0(v_json_916_, v___x_917_);
if (lean_obj_tag(v___x_918_) == 0)
{
lean_object* v_a_919_; lean_object* v___x_921_; uint8_t v_isShared_922_; uint8_t v_isSharedCheck_928_; 
lean_dec(v_json_916_);
v_a_919_ = lean_ctor_get(v___x_918_, 0);
v_isSharedCheck_928_ = !lean_is_exclusive(v___x_918_);
if (v_isSharedCheck_928_ == 0)
{
v___x_921_ = v___x_918_;
v_isShared_922_ = v_isSharedCheck_928_;
goto v_resetjp_920_;
}
else
{
lean_inc(v_a_919_);
lean_dec(v___x_918_);
v___x_921_ = lean_box(0);
v_isShared_922_ = v_isSharedCheck_928_;
goto v_resetjp_920_;
}
v_resetjp_920_:
{
lean_object* v___x_923_; lean_object* v___x_924_; lean_object* v___x_926_; 
v___x_923_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__12, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__12_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__12);
v___x_924_ = lean_string_append(v___x_923_, v_a_919_);
lean_dec(v_a_919_);
if (v_isShared_922_ == 0)
{
lean_ctor_set(v___x_921_, 0, v___x_924_);
v___x_926_ = v___x_921_;
goto v_reusejp_925_;
}
else
{
lean_object* v_reuseFailAlloc_927_; 
v_reuseFailAlloc_927_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_927_, 0, v___x_924_);
v___x_926_ = v_reuseFailAlloc_927_;
goto v_reusejp_925_;
}
v_reusejp_925_:
{
return v___x_926_;
}
}
}
else
{
if (lean_obj_tag(v___x_918_) == 0)
{
lean_object* v_a_929_; lean_object* v___x_931_; uint8_t v_isShared_932_; uint8_t v_isSharedCheck_936_; 
lean_dec(v_json_916_);
v_a_929_ = lean_ctor_get(v___x_918_, 0);
v_isSharedCheck_936_ = !lean_is_exclusive(v___x_918_);
if (v_isSharedCheck_936_ == 0)
{
v___x_931_ = v___x_918_;
v_isShared_932_ = v_isSharedCheck_936_;
goto v_resetjp_930_;
}
else
{
lean_inc(v_a_929_);
lean_dec(v___x_918_);
v___x_931_ = lean_box(0);
v_isShared_932_ = v_isSharedCheck_936_;
goto v_resetjp_930_;
}
v_resetjp_930_:
{
lean_object* v___x_934_; 
if (v_isShared_932_ == 0)
{
lean_ctor_set_tag(v___x_931_, 0);
v___x_934_ = v___x_931_;
goto v_reusejp_933_;
}
else
{
lean_object* v_reuseFailAlloc_935_; 
v_reuseFailAlloc_935_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_935_, 0, v_a_929_);
v___x_934_ = v_reuseFailAlloc_935_;
goto v_reusejp_933_;
}
v_reusejp_933_:
{
return v___x_934_;
}
}
}
else
{
lean_object* v_a_937_; lean_object* v___x_938_; lean_object* v___x_939_; 
v_a_937_ = lean_ctor_get(v___x_918_, 0);
lean_inc(v_a_937_);
lean_dec_ref_known(v___x_918_, 1);
v___x_938_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__13));
lean_inc(v_json_916_);
v___x_939_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__1(v_json_916_, v___x_938_);
if (lean_obj_tag(v___x_939_) == 0)
{
lean_object* v_a_940_; lean_object* v___x_942_; uint8_t v_isShared_943_; uint8_t v_isSharedCheck_949_; 
lean_dec(v_a_937_);
lean_dec(v_json_916_);
v_a_940_ = lean_ctor_get(v___x_939_, 0);
v_isSharedCheck_949_ = !lean_is_exclusive(v___x_939_);
if (v_isSharedCheck_949_ == 0)
{
v___x_942_ = v___x_939_;
v_isShared_943_ = v_isSharedCheck_949_;
goto v_resetjp_941_;
}
else
{
lean_inc(v_a_940_);
lean_dec(v___x_939_);
v___x_942_ = lean_box(0);
v_isShared_943_ = v_isSharedCheck_949_;
goto v_resetjp_941_;
}
v_resetjp_941_:
{
lean_object* v___x_944_; lean_object* v___x_945_; lean_object* v___x_947_; 
v___x_944_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__17, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__17_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__17);
v___x_945_ = lean_string_append(v___x_944_, v_a_940_);
lean_dec(v_a_940_);
if (v_isShared_943_ == 0)
{
lean_ctor_set(v___x_942_, 0, v___x_945_);
v___x_947_ = v___x_942_;
goto v_reusejp_946_;
}
else
{
lean_object* v_reuseFailAlloc_948_; 
v_reuseFailAlloc_948_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_948_, 0, v___x_945_);
v___x_947_ = v_reuseFailAlloc_948_;
goto v_reusejp_946_;
}
v_reusejp_946_:
{
return v___x_947_;
}
}
}
else
{
if (lean_obj_tag(v___x_939_) == 0)
{
lean_object* v_a_950_; lean_object* v___x_952_; uint8_t v_isShared_953_; uint8_t v_isSharedCheck_957_; 
lean_dec(v_a_937_);
lean_dec(v_json_916_);
v_a_950_ = lean_ctor_get(v___x_939_, 0);
v_isSharedCheck_957_ = !lean_is_exclusive(v___x_939_);
if (v_isSharedCheck_957_ == 0)
{
v___x_952_ = v___x_939_;
v_isShared_953_ = v_isSharedCheck_957_;
goto v_resetjp_951_;
}
else
{
lean_inc(v_a_950_);
lean_dec(v___x_939_);
v___x_952_ = lean_box(0);
v_isShared_953_ = v_isSharedCheck_957_;
goto v_resetjp_951_;
}
v_resetjp_951_:
{
lean_object* v___x_955_; 
if (v_isShared_953_ == 0)
{
lean_ctor_set_tag(v___x_952_, 0);
v___x_955_ = v___x_952_;
goto v_reusejp_954_;
}
else
{
lean_object* v_reuseFailAlloc_956_; 
v_reuseFailAlloc_956_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_956_, 0, v_a_950_);
v___x_955_ = v_reuseFailAlloc_956_;
goto v_reusejp_954_;
}
v_reusejp_954_:
{
return v___x_955_;
}
}
}
else
{
lean_object* v_a_958_; lean_object* v___x_959_; lean_object* v___x_960_; 
v_a_958_ = lean_ctor_get(v___x_939_, 0);
lean_inc(v_a_958_);
lean_dec_ref_known(v___x_939_, 1);
v___x_959_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__18));
lean_inc(v_json_916_);
v___x_960_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__2(v_json_916_, v___x_959_);
if (lean_obj_tag(v___x_960_) == 0)
{
lean_object* v_a_961_; lean_object* v___x_963_; uint8_t v_isShared_964_; uint8_t v_isSharedCheck_970_; 
lean_dec(v_a_958_);
lean_dec(v_a_937_);
lean_dec(v_json_916_);
v_a_961_ = lean_ctor_get(v___x_960_, 0);
v_isSharedCheck_970_ = !lean_is_exclusive(v___x_960_);
if (v_isSharedCheck_970_ == 0)
{
v___x_963_ = v___x_960_;
v_isShared_964_ = v_isSharedCheck_970_;
goto v_resetjp_962_;
}
else
{
lean_inc(v_a_961_);
lean_dec(v___x_960_);
v___x_963_ = lean_box(0);
v_isShared_964_ = v_isSharedCheck_970_;
goto v_resetjp_962_;
}
v_resetjp_962_:
{
lean_object* v___x_965_; lean_object* v___x_966_; lean_object* v___x_968_; 
v___x_965_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__22, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__22_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__22);
v___x_966_ = lean_string_append(v___x_965_, v_a_961_);
lean_dec(v_a_961_);
if (v_isShared_964_ == 0)
{
lean_ctor_set(v___x_963_, 0, v___x_966_);
v___x_968_ = v___x_963_;
goto v_reusejp_967_;
}
else
{
lean_object* v_reuseFailAlloc_969_; 
v_reuseFailAlloc_969_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_969_, 0, v___x_966_);
v___x_968_ = v_reuseFailAlloc_969_;
goto v_reusejp_967_;
}
v_reusejp_967_:
{
return v___x_968_;
}
}
}
else
{
if (lean_obj_tag(v___x_960_) == 0)
{
lean_object* v_a_971_; lean_object* v___x_973_; uint8_t v_isShared_974_; uint8_t v_isSharedCheck_978_; 
lean_dec(v_a_958_);
lean_dec(v_a_937_);
lean_dec(v_json_916_);
v_a_971_ = lean_ctor_get(v___x_960_, 0);
v_isSharedCheck_978_ = !lean_is_exclusive(v___x_960_);
if (v_isSharedCheck_978_ == 0)
{
v___x_973_ = v___x_960_;
v_isShared_974_ = v_isSharedCheck_978_;
goto v_resetjp_972_;
}
else
{
lean_inc(v_a_971_);
lean_dec(v___x_960_);
v___x_973_ = lean_box(0);
v_isShared_974_ = v_isSharedCheck_978_;
goto v_resetjp_972_;
}
v_resetjp_972_:
{
lean_object* v___x_976_; 
if (v_isShared_974_ == 0)
{
lean_ctor_set_tag(v___x_973_, 0);
v___x_976_ = v___x_973_;
goto v_reusejp_975_;
}
else
{
lean_object* v_reuseFailAlloc_977_; 
v_reuseFailAlloc_977_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_977_, 0, v_a_971_);
v___x_976_ = v_reuseFailAlloc_977_;
goto v_reusejp_975_;
}
v_reusejp_975_:
{
return v___x_976_;
}
}
}
else
{
lean_object* v_a_979_; lean_object* v___x_980_; lean_object* v___x_981_; 
v_a_979_ = lean_ctor_get(v___x_960_, 0);
lean_inc(v_a_979_);
lean_dec_ref_known(v___x_960_, 1);
v___x_980_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__23));
lean_inc(v_json_916_);
v___x_981_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__2(v_json_916_, v___x_980_);
if (lean_obj_tag(v___x_981_) == 0)
{
lean_object* v_a_982_; lean_object* v___x_984_; uint8_t v_isShared_985_; uint8_t v_isSharedCheck_991_; 
lean_dec(v_a_979_);
lean_dec(v_a_958_);
lean_dec(v_a_937_);
lean_dec(v_json_916_);
v_a_982_ = lean_ctor_get(v___x_981_, 0);
v_isSharedCheck_991_ = !lean_is_exclusive(v___x_981_);
if (v_isSharedCheck_991_ == 0)
{
v___x_984_ = v___x_981_;
v_isShared_985_ = v_isSharedCheck_991_;
goto v_resetjp_983_;
}
else
{
lean_inc(v_a_982_);
lean_dec(v___x_981_);
v___x_984_ = lean_box(0);
v_isShared_985_ = v_isSharedCheck_991_;
goto v_resetjp_983_;
}
v_resetjp_983_:
{
lean_object* v___x_986_; lean_object* v___x_987_; lean_object* v___x_989_; 
v___x_986_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__27, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__27_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__27);
v___x_987_ = lean_string_append(v___x_986_, v_a_982_);
lean_dec(v_a_982_);
if (v_isShared_985_ == 0)
{
lean_ctor_set(v___x_984_, 0, v___x_987_);
v___x_989_ = v___x_984_;
goto v_reusejp_988_;
}
else
{
lean_object* v_reuseFailAlloc_990_; 
v_reuseFailAlloc_990_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_990_, 0, v___x_987_);
v___x_989_ = v_reuseFailAlloc_990_;
goto v_reusejp_988_;
}
v_reusejp_988_:
{
return v___x_989_;
}
}
}
else
{
if (lean_obj_tag(v___x_981_) == 0)
{
lean_object* v_a_992_; lean_object* v___x_994_; uint8_t v_isShared_995_; uint8_t v_isSharedCheck_999_; 
lean_dec(v_a_979_);
lean_dec(v_a_958_);
lean_dec(v_a_937_);
lean_dec(v_json_916_);
v_a_992_ = lean_ctor_get(v___x_981_, 0);
v_isSharedCheck_999_ = !lean_is_exclusive(v___x_981_);
if (v_isSharedCheck_999_ == 0)
{
v___x_994_ = v___x_981_;
v_isShared_995_ = v_isSharedCheck_999_;
goto v_resetjp_993_;
}
else
{
lean_inc(v_a_992_);
lean_dec(v___x_981_);
v___x_994_ = lean_box(0);
v_isShared_995_ = v_isSharedCheck_999_;
goto v_resetjp_993_;
}
v_resetjp_993_:
{
lean_object* v___x_997_; 
if (v_isShared_995_ == 0)
{
lean_ctor_set_tag(v___x_994_, 0);
v___x_997_ = v___x_994_;
goto v_reusejp_996_;
}
else
{
lean_object* v_reuseFailAlloc_998_; 
v_reuseFailAlloc_998_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_998_, 0, v_a_992_);
v___x_997_ = v_reuseFailAlloc_998_;
goto v_reusejp_996_;
}
v_reusejp_996_:
{
return v___x_997_;
}
}
}
else
{
lean_object* v_a_1000_; lean_object* v___x_1001_; lean_object* v___x_1002_; 
v_a_1000_ = lean_ctor_get(v___x_981_, 0);
lean_inc(v_a_1000_);
lean_dec_ref_known(v___x_981_, 1);
v___x_1001_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__28));
lean_inc(v_json_916_);
v___x_1002_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__3(v_json_916_, v___x_1001_);
if (lean_obj_tag(v___x_1002_) == 0)
{
lean_object* v_a_1003_; lean_object* v___x_1005_; uint8_t v_isShared_1006_; uint8_t v_isSharedCheck_1012_; 
lean_dec(v_a_1000_);
lean_dec(v_a_979_);
lean_dec(v_a_958_);
lean_dec(v_a_937_);
lean_dec(v_json_916_);
v_a_1003_ = lean_ctor_get(v___x_1002_, 0);
v_isSharedCheck_1012_ = !lean_is_exclusive(v___x_1002_);
if (v_isSharedCheck_1012_ == 0)
{
v___x_1005_ = v___x_1002_;
v_isShared_1006_ = v_isSharedCheck_1012_;
goto v_resetjp_1004_;
}
else
{
lean_inc(v_a_1003_);
lean_dec(v___x_1002_);
v___x_1005_ = lean_box(0);
v_isShared_1006_ = v_isSharedCheck_1012_;
goto v_resetjp_1004_;
}
v_resetjp_1004_:
{
lean_object* v___x_1007_; lean_object* v___x_1008_; lean_object* v___x_1010_; 
v___x_1007_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__32, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__32_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__32);
v___x_1008_ = lean_string_append(v___x_1007_, v_a_1003_);
lean_dec(v_a_1003_);
if (v_isShared_1006_ == 0)
{
lean_ctor_set(v___x_1005_, 0, v___x_1008_);
v___x_1010_ = v___x_1005_;
goto v_reusejp_1009_;
}
else
{
lean_object* v_reuseFailAlloc_1011_; 
v_reuseFailAlloc_1011_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1011_, 0, v___x_1008_);
v___x_1010_ = v_reuseFailAlloc_1011_;
goto v_reusejp_1009_;
}
v_reusejp_1009_:
{
return v___x_1010_;
}
}
}
else
{
if (lean_obj_tag(v___x_1002_) == 0)
{
lean_object* v_a_1013_; lean_object* v___x_1015_; uint8_t v_isShared_1016_; uint8_t v_isSharedCheck_1020_; 
lean_dec(v_a_1000_);
lean_dec(v_a_979_);
lean_dec(v_a_958_);
lean_dec(v_a_937_);
lean_dec(v_json_916_);
v_a_1013_ = lean_ctor_get(v___x_1002_, 0);
v_isSharedCheck_1020_ = !lean_is_exclusive(v___x_1002_);
if (v_isSharedCheck_1020_ == 0)
{
v___x_1015_ = v___x_1002_;
v_isShared_1016_ = v_isSharedCheck_1020_;
goto v_resetjp_1014_;
}
else
{
lean_inc(v_a_1013_);
lean_dec(v___x_1002_);
v___x_1015_ = lean_box(0);
v_isShared_1016_ = v_isSharedCheck_1020_;
goto v_resetjp_1014_;
}
v_resetjp_1014_:
{
lean_object* v___x_1018_; 
if (v_isShared_1016_ == 0)
{
lean_ctor_set_tag(v___x_1015_, 0);
v___x_1018_ = v___x_1015_;
goto v_reusejp_1017_;
}
else
{
lean_object* v_reuseFailAlloc_1019_; 
v_reuseFailAlloc_1019_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1019_, 0, v_a_1013_);
v___x_1018_ = v_reuseFailAlloc_1019_;
goto v_reusejp_1017_;
}
v_reusejp_1017_:
{
return v___x_1018_;
}
}
}
else
{
lean_object* v_a_1021_; lean_object* v___x_1022_; lean_object* v___x_1023_; 
v_a_1021_ = lean_ctor_get(v___x_1002_, 0);
lean_inc(v_a_1021_);
lean_dec_ref_known(v___x_1002_, 1);
v___x_1022_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__33));
lean_inc(v_json_916_);
v___x_1023_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__4(v_json_916_, v___x_1022_);
if (lean_obj_tag(v___x_1023_) == 0)
{
lean_object* v_a_1024_; lean_object* v___x_1026_; uint8_t v_isShared_1027_; uint8_t v_isSharedCheck_1033_; 
lean_dec(v_a_1021_);
lean_dec(v_a_1000_);
lean_dec(v_a_979_);
lean_dec(v_a_958_);
lean_dec(v_a_937_);
lean_dec(v_json_916_);
v_a_1024_ = lean_ctor_get(v___x_1023_, 0);
v_isSharedCheck_1033_ = !lean_is_exclusive(v___x_1023_);
if (v_isSharedCheck_1033_ == 0)
{
v___x_1026_ = v___x_1023_;
v_isShared_1027_ = v_isSharedCheck_1033_;
goto v_resetjp_1025_;
}
else
{
lean_inc(v_a_1024_);
lean_dec(v___x_1023_);
v___x_1026_ = lean_box(0);
v_isShared_1027_ = v_isSharedCheck_1033_;
goto v_resetjp_1025_;
}
v_resetjp_1025_:
{
lean_object* v___x_1028_; lean_object* v___x_1029_; lean_object* v___x_1031_; 
v___x_1028_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__37, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__37_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__37);
v___x_1029_ = lean_string_append(v___x_1028_, v_a_1024_);
lean_dec(v_a_1024_);
if (v_isShared_1027_ == 0)
{
lean_ctor_set(v___x_1026_, 0, v___x_1029_);
v___x_1031_ = v___x_1026_;
goto v_reusejp_1030_;
}
else
{
lean_object* v_reuseFailAlloc_1032_; 
v_reuseFailAlloc_1032_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1032_, 0, v___x_1029_);
v___x_1031_ = v_reuseFailAlloc_1032_;
goto v_reusejp_1030_;
}
v_reusejp_1030_:
{
return v___x_1031_;
}
}
}
else
{
if (lean_obj_tag(v___x_1023_) == 0)
{
lean_object* v_a_1034_; lean_object* v___x_1036_; uint8_t v_isShared_1037_; uint8_t v_isSharedCheck_1041_; 
lean_dec(v_a_1021_);
lean_dec(v_a_1000_);
lean_dec(v_a_979_);
lean_dec(v_a_958_);
lean_dec(v_a_937_);
lean_dec(v_json_916_);
v_a_1034_ = lean_ctor_get(v___x_1023_, 0);
v_isSharedCheck_1041_ = !lean_is_exclusive(v___x_1023_);
if (v_isSharedCheck_1041_ == 0)
{
v___x_1036_ = v___x_1023_;
v_isShared_1037_ = v_isSharedCheck_1041_;
goto v_resetjp_1035_;
}
else
{
lean_inc(v_a_1034_);
lean_dec(v___x_1023_);
v___x_1036_ = lean_box(0);
v_isShared_1037_ = v_isSharedCheck_1041_;
goto v_resetjp_1035_;
}
v_resetjp_1035_:
{
lean_object* v___x_1039_; 
if (v_isShared_1037_ == 0)
{
lean_ctor_set_tag(v___x_1036_, 0);
v___x_1039_ = v___x_1036_;
goto v_reusejp_1038_;
}
else
{
lean_object* v_reuseFailAlloc_1040_; 
v_reuseFailAlloc_1040_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1040_, 0, v_a_1034_);
v___x_1039_ = v_reuseFailAlloc_1040_;
goto v_reusejp_1038_;
}
v_reusejp_1038_:
{
return v___x_1039_;
}
}
}
else
{
lean_object* v_a_1042_; lean_object* v___x_1043_; lean_object* v___x_1044_; 
v_a_1042_ = lean_ctor_get(v___x_1023_, 0);
lean_inc(v_a_1042_);
lean_dec_ref_known(v___x_1023_, 1);
v___x_1043_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__38));
v___x_1044_ = lp_agiBlueprint_Lean_Json_getObjValAs_x3f___at___00F4Grounding_History_instFromJsonRequest_fromJson_spec__0(v_json_916_, v___x_1043_);
if (lean_obj_tag(v___x_1044_) == 0)
{
lean_object* v_a_1045_; lean_object* v___x_1047_; uint8_t v_isShared_1048_; uint8_t v_isSharedCheck_1054_; 
lean_dec(v_a_1042_);
lean_dec(v_a_1021_);
lean_dec(v_a_1000_);
lean_dec(v_a_979_);
lean_dec(v_a_958_);
lean_dec(v_a_937_);
v_a_1045_ = lean_ctor_get(v___x_1044_, 0);
v_isSharedCheck_1054_ = !lean_is_exclusive(v___x_1044_);
if (v_isSharedCheck_1054_ == 0)
{
v___x_1047_ = v___x_1044_;
v_isShared_1048_ = v_isSharedCheck_1054_;
goto v_resetjp_1046_;
}
else
{
lean_inc(v_a_1045_);
lean_dec(v___x_1044_);
v___x_1047_ = lean_box(0);
v_isShared_1048_ = v_isSharedCheck_1054_;
goto v_resetjp_1046_;
}
v_resetjp_1046_:
{
lean_object* v___x_1049_; lean_object* v___x_1050_; lean_object* v___x_1052_; 
v___x_1049_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__42, &lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__42_once, _init_lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson___closed__42);
v___x_1050_ = lean_string_append(v___x_1049_, v_a_1045_);
lean_dec(v_a_1045_);
if (v_isShared_1048_ == 0)
{
lean_ctor_set(v___x_1047_, 0, v___x_1050_);
v___x_1052_ = v___x_1047_;
goto v_reusejp_1051_;
}
else
{
lean_object* v_reuseFailAlloc_1053_; 
v_reuseFailAlloc_1053_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1053_, 0, v___x_1050_);
v___x_1052_ = v_reuseFailAlloc_1053_;
goto v_reusejp_1051_;
}
v_reusejp_1051_:
{
return v___x_1052_;
}
}
}
else
{
if (lean_obj_tag(v___x_1044_) == 0)
{
lean_object* v_a_1055_; lean_object* v___x_1057_; uint8_t v_isShared_1058_; uint8_t v_isSharedCheck_1062_; 
lean_dec(v_a_1042_);
lean_dec(v_a_1021_);
lean_dec(v_a_1000_);
lean_dec(v_a_979_);
lean_dec(v_a_958_);
lean_dec(v_a_937_);
v_a_1055_ = lean_ctor_get(v___x_1044_, 0);
v_isSharedCheck_1062_ = !lean_is_exclusive(v___x_1044_);
if (v_isSharedCheck_1062_ == 0)
{
v___x_1057_ = v___x_1044_;
v_isShared_1058_ = v_isSharedCheck_1062_;
goto v_resetjp_1056_;
}
else
{
lean_inc(v_a_1055_);
lean_dec(v___x_1044_);
v___x_1057_ = lean_box(0);
v_isShared_1058_ = v_isSharedCheck_1062_;
goto v_resetjp_1056_;
}
v_resetjp_1056_:
{
lean_object* v___x_1060_; 
if (v_isShared_1058_ == 0)
{
lean_ctor_set_tag(v___x_1057_, 0);
v___x_1060_ = v___x_1057_;
goto v_reusejp_1059_;
}
else
{
lean_object* v_reuseFailAlloc_1061_; 
v_reuseFailAlloc_1061_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1061_, 0, v_a_1055_);
v___x_1060_ = v_reuseFailAlloc_1061_;
goto v_reusejp_1059_;
}
v_reusejp_1059_:
{
return v___x_1060_;
}
}
}
else
{
lean_object* v_a_1063_; lean_object* v___x_1065_; uint8_t v_isShared_1066_; uint8_t v_isSharedCheck_1072_; 
v_a_1063_ = lean_ctor_get(v___x_1044_, 0);
v_isSharedCheck_1072_ = !lean_is_exclusive(v___x_1044_);
if (v_isSharedCheck_1072_ == 0)
{
v___x_1065_ = v___x_1044_;
v_isShared_1066_ = v_isSharedCheck_1072_;
goto v_resetjp_1064_;
}
else
{
lean_inc(v_a_1063_);
lean_dec(v___x_1044_);
v___x_1065_ = lean_box(0);
v_isShared_1066_ = v_isSharedCheck_1072_;
goto v_resetjp_1064_;
}
v_resetjp_1064_:
{
lean_object* v___x_1067_; uint8_t v___x_1068_; lean_object* v___x_1070_; 
v___x_1067_ = lean_alloc_ctor(0, 6, 1);
lean_ctor_set(v___x_1067_, 0, v_a_937_);
lean_ctor_set(v___x_1067_, 1, v_a_958_);
lean_ctor_set(v___x_1067_, 2, v_a_979_);
lean_ctor_set(v___x_1067_, 3, v_a_1000_);
lean_ctor_set(v___x_1067_, 4, v_a_1021_);
lean_ctor_set(v___x_1067_, 5, v_a_1063_);
v___x_1068_ = lean_unbox(v_a_1042_);
lean_dec(v_a_1042_);
lean_ctor_set_uint8(v___x_1067_, sizeof(void*)*6, v___x_1068_);
if (v_isShared_1066_ == 0)
{
lean_ctor_set(v___x_1065_, 0, v___x_1067_);
v___x_1070_ = v___x_1065_;
goto v_reusejp_1069_;
}
else
{
lean_object* v_reuseFailAlloc_1071_; 
v_reuseFailAlloc_1071_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1071_, 0, v___x_1067_);
v___x_1070_ = v_reuseFailAlloc_1071_;
goto v_reusejp_1069_;
}
v_reusejp_1069_:
{
return v___x_1070_;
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
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_readFamily(lean_object* v_x_1090_){
_start:
{
lean_object* v___x_1091_; uint8_t v___x_1092_; 
v___x_1091_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readFamily___closed__0));
v___x_1092_ = lean_string_dec_eq(v_x_1090_, v___x_1091_);
if (v___x_1092_ == 0)
{
lean_object* v___x_1093_; uint8_t v___x_1094_; 
v___x_1093_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readFamily___closed__1));
v___x_1094_ = lean_string_dec_eq(v_x_1090_, v___x_1093_);
if (v___x_1094_ == 0)
{
lean_object* v___x_1095_; uint8_t v___x_1096_; 
v___x_1095_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readFamily___closed__2));
v___x_1096_ = lean_string_dec_eq(v_x_1090_, v___x_1095_);
if (v___x_1096_ == 0)
{
lean_object* v___x_1097_; 
v___x_1097_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readFamily___closed__4));
return v___x_1097_;
}
else
{
lean_object* v___x_1098_; 
v___x_1098_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readFamily___closed__5));
return v___x_1098_;
}
}
else
{
lean_object* v___x_1099_; 
v___x_1099_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readFamily___closed__6));
return v___x_1099_;
}
}
else
{
lean_object* v___x_1100_; 
v___x_1100_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readFamily___closed__7));
return v___x_1100_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_readFamily___boxed(lean_object* v_x_1101_){
_start:
{
lean_object* v_res_1102_; 
v_res_1102_ = lp_agiBlueprint_F4Grounding_History_readFamily(v_x_1101_);
lean_dec_ref(v_x_1101_);
return v_res_1102_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_readRule(lean_object* v_x_1126_){
_start:
{
lean_object* v___x_1127_; uint8_t v___x_1128_; 
v___x_1127_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__0));
v___x_1128_ = lean_string_dec_eq(v_x_1126_, v___x_1127_);
if (v___x_1128_ == 0)
{
lean_object* v___x_1129_; uint8_t v___x_1130_; 
v___x_1129_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__1));
v___x_1130_ = lean_string_dec_eq(v_x_1126_, v___x_1129_);
if (v___x_1130_ == 0)
{
lean_object* v___x_1131_; uint8_t v___x_1132_; 
v___x_1131_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__2));
v___x_1132_ = lean_string_dec_eq(v_x_1126_, v___x_1131_);
if (v___x_1132_ == 0)
{
lean_object* v___x_1133_; uint8_t v___x_1134_; 
v___x_1133_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__3));
v___x_1134_ = lean_string_dec_eq(v_x_1126_, v___x_1133_);
if (v___x_1134_ == 0)
{
lean_object* v___x_1135_; uint8_t v___x_1136_; 
v___x_1135_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__4));
v___x_1136_ = lean_string_dec_eq(v_x_1126_, v___x_1135_);
if (v___x_1136_ == 0)
{
lean_object* v___x_1137_; 
v___x_1137_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__6));
return v___x_1137_;
}
else
{
lean_object* v___x_1138_; 
v___x_1138_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__7));
return v___x_1138_;
}
}
else
{
lean_object* v___x_1139_; 
v___x_1139_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__8));
return v___x_1139_;
}
}
else
{
lean_object* v___x_1140_; 
v___x_1140_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__9));
return v___x_1140_;
}
}
else
{
lean_object* v___x_1141_; 
v___x_1141_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__10));
return v___x_1141_;
}
}
else
{
lean_object* v___x_1142_; 
v___x_1142_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readRule___closed__11));
return v___x_1142_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_readRule___boxed(lean_object* v_x_1143_){
_start:
{
lean_object* v_res_1144_; 
v_res_1144_ = lp_agiBlueprint_F4Grounding_History_readRule(v_x_1143_);
lean_dec_ref(v_x_1143_);
return v_res_1144_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_readWorld(lean_object* v_x_1148_){
_start:
{
lean_object* v___x_1149_; uint8_t v___x_1150_; 
v___x_1149_ = lean_unsigned_to_nat(8u);
v___x_1150_ = lean_nat_dec_lt(v_x_1148_, v___x_1149_);
if (v___x_1150_ == 0)
{
lean_object* v___x_1151_; 
lean_dec(v_x_1148_);
v___x_1151_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_readWorld___closed__1));
return v___x_1151_;
}
else
{
lean_object* v___x_1152_; 
v___x_1152_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1152_, 0, v_x_1148_);
return v___x_1152_;
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__6(lean_object* v_x_1153_){
_start:
{
if (lean_obj_tag(v_x_1153_) == 0)
{
uint8_t v___x_1154_; 
v___x_1154_ = 0;
return v___x_1154_;
}
else
{
lean_object* v_head_1155_; lean_object* v_tail_1156_; uint8_t v___y_1158_; lean_object* v_fst_1160_; lean_object* v_snd_1161_; lean_object* v___x_1162_; uint8_t v___x_1163_; 
v_head_1155_ = lean_ctor_get(v_x_1153_, 0);
v_tail_1156_ = lean_ctor_get(v_x_1153_, 1);
v_fst_1160_ = lean_ctor_get(v_head_1155_, 0);
v_snd_1161_ = lean_ctor_get(v_head_1155_, 1);
v___x_1162_ = lean_unsigned_to_nat(3u);
v___x_1163_ = lean_nat_dec_lt(v___x_1162_, v_fst_1160_);
if (v___x_1163_ == 0)
{
if (lean_obj_tag(v_snd_1161_) == 0)
{
v___y_1158_ = v___x_1163_;
goto v___jp_1157_;
}
else
{
lean_object* v_val_1164_; lean_object* v___x_1165_; uint8_t v___x_1166_; 
v_val_1164_ = lean_ctor_get(v_snd_1161_, 0);
v___x_1165_ = lean_unsigned_to_nat(1u);
v___x_1166_ = lean_nat_dec_lt(v___x_1165_, v_val_1164_);
v___y_1158_ = v___x_1166_;
goto v___jp_1157_;
}
}
else
{
v___y_1158_ = v___x_1163_;
goto v___jp_1157_;
}
v___jp_1157_:
{
if (v___y_1158_ == 0)
{
v_x_1153_ = v_tail_1156_;
goto _start;
}
else
{
return v___y_1158_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__6___boxed(lean_object* v_x_1167_){
_start:
{
uint8_t v_res_1168_; lean_object* v_r_1169_; 
v_res_1168_ = lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__6(v_x_1167_);
lean_dec(v_x_1167_);
v_r_1169_ = lean_box(v_res_1168_);
return v_r_1169_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapM_loop___at___00F4Grounding_History_evaluate_spec__3(lean_object* v_x_1170_, lean_object* v_x_1171_){
_start:
{
if (lean_obj_tag(v_x_1170_) == 0)
{
lean_object* v___x_1172_; lean_object* v___x_1173_; 
v___x_1172_ = l_List_reverse___redArg(v_x_1171_);
v___x_1173_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1173_, 0, v___x_1172_);
return v___x_1173_;
}
else
{
lean_object* v_head_1174_; lean_object* v_tail_1175_; lean_object* v___x_1177_; uint8_t v_isShared_1178_; uint8_t v_isSharedCheck_1193_; 
v_head_1174_ = lean_ctor_get(v_x_1170_, 0);
v_tail_1175_ = lean_ctor_get(v_x_1170_, 1);
v_isSharedCheck_1193_ = !lean_is_exclusive(v_x_1170_);
if (v_isSharedCheck_1193_ == 0)
{
v___x_1177_ = v_x_1170_;
v_isShared_1178_ = v_isSharedCheck_1193_;
goto v_resetjp_1176_;
}
else
{
lean_inc(v_tail_1175_);
lean_inc(v_head_1174_);
lean_dec(v_x_1170_);
v___x_1177_ = lean_box(0);
v_isShared_1178_ = v_isSharedCheck_1193_;
goto v_resetjp_1176_;
}
v_resetjp_1176_:
{
lean_object* v___x_1179_; 
v___x_1179_ = lp_agiBlueprint_F4Grounding_History_readWorld(v_head_1174_);
if (lean_obj_tag(v___x_1179_) == 0)
{
lean_object* v_a_1180_; lean_object* v___x_1182_; uint8_t v_isShared_1183_; uint8_t v_isSharedCheck_1187_; 
lean_del_object(v___x_1177_);
lean_dec(v_tail_1175_);
lean_dec(v_x_1171_);
v_a_1180_ = lean_ctor_get(v___x_1179_, 0);
v_isSharedCheck_1187_ = !lean_is_exclusive(v___x_1179_);
if (v_isSharedCheck_1187_ == 0)
{
v___x_1182_ = v___x_1179_;
v_isShared_1183_ = v_isSharedCheck_1187_;
goto v_resetjp_1181_;
}
else
{
lean_inc(v_a_1180_);
lean_dec(v___x_1179_);
v___x_1182_ = lean_box(0);
v_isShared_1183_ = v_isSharedCheck_1187_;
goto v_resetjp_1181_;
}
v_resetjp_1181_:
{
lean_object* v___x_1185_; 
if (v_isShared_1183_ == 0)
{
v___x_1185_ = v___x_1182_;
goto v_reusejp_1184_;
}
else
{
lean_object* v_reuseFailAlloc_1186_; 
v_reuseFailAlloc_1186_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1186_, 0, v_a_1180_);
v___x_1185_ = v_reuseFailAlloc_1186_;
goto v_reusejp_1184_;
}
v_reusejp_1184_:
{
return v___x_1185_;
}
}
}
else
{
lean_object* v_a_1188_; lean_object* v___x_1190_; 
v_a_1188_ = lean_ctor_get(v___x_1179_, 0);
lean_inc(v_a_1188_);
lean_dec_ref_known(v___x_1179_, 1);
if (v_isShared_1178_ == 0)
{
lean_ctor_set(v___x_1177_, 1, v_x_1171_);
lean_ctor_set(v___x_1177_, 0, v_a_1188_);
v___x_1190_ = v___x_1177_;
goto v_reusejp_1189_;
}
else
{
lean_object* v_reuseFailAlloc_1192_; 
v_reuseFailAlloc_1192_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1192_, 0, v_a_1188_);
lean_ctor_set(v_reuseFailAlloc_1192_, 1, v_x_1171_);
v___x_1190_ = v_reuseFailAlloc_1192_;
goto v_reusejp_1189_;
}
v_reusejp_1189_:
{
v_x_1170_ = v_tail_1175_;
v_x_1171_ = v___x_1190_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4Grounding_History_evaluate_spec__1(lean_object* v_init_1194_, lean_object* v_x_1195_){
_start:
{
if (lean_obj_tag(v_x_1195_) == 0)
{
lean_object* v_k_1196_; lean_object* v_v_1197_; lean_object* v_l_1198_; lean_object* v_r_1199_; lean_object* v___x_1200_; lean_object* v___x_1201_; lean_object* v___x_1202_; 
v_k_1196_ = lean_ctor_get(v_x_1195_, 1);
v_v_1197_ = lean_ctor_get(v_x_1195_, 2);
v_l_1198_ = lean_ctor_get(v_x_1195_, 3);
v_r_1199_ = lean_ctor_get(v_x_1195_, 4);
v___x_1200_ = lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4Grounding_History_evaluate_spec__1(v_init_1194_, v_r_1199_);
lean_inc(v_v_1197_);
lean_inc(v_k_1196_);
v___x_1201_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1201_, 0, v_k_1196_);
lean_ctor_set(v___x_1201_, 1, v_v_1197_);
v___x_1202_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1202_, 0, v___x_1201_);
lean_ctor_set(v___x_1202_, 1, v___x_1200_);
v_init_1194_ = v___x_1202_;
v_x_1195_ = v_l_1198_;
goto _start;
}
else
{
return v_init_1194_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4Grounding_History_evaluate_spec__1___boxed(lean_object* v_init_1204_, lean_object* v_x_1205_){
_start:
{
lean_object* v_res_1206_; 
v_res_1206_ = lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4Grounding_History_evaluate_spec__1(v_init_1204_, v_x_1205_);
lean_dec(v_x_1205_);
return v_res_1206_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5_spec__5_spec__6(size_t v_sz_1207_, size_t v_i_1208_, lean_object* v_bs_1209_){
_start:
{
uint8_t v___x_1210_; 
v___x_1210_ = lean_usize_dec_lt(v_i_1208_, v_sz_1207_);
if (v___x_1210_ == 0)
{
return v_bs_1209_;
}
else
{
lean_object* v_v_1211_; lean_object* v___x_1212_; lean_object* v_bs_x27_1213_; lean_object* v___x_1214_; lean_object* v___x_1215_; size_t v___x_1216_; size_t v___x_1217_; lean_object* v___x_1218_; 
v_v_1211_ = lean_array_uget(v_bs_1209_, v_i_1208_);
v___x_1212_ = lean_unsigned_to_nat(0u);
v_bs_x27_1213_ = lean_array_uset(v_bs_1209_, v_i_1208_, v___x_1212_);
v___x_1214_ = l_Lean_JsonNumber_fromNat(v_v_1211_);
v___x_1215_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_1215_, 0, v___x_1214_);
v___x_1216_ = ((size_t)1ULL);
v___x_1217_ = lean_usize_add(v_i_1208_, v___x_1216_);
v___x_1218_ = lean_array_uset(v_bs_x27_1213_, v_i_1208_, v___x_1215_);
v_i_1208_ = v___x_1217_;
v_bs_1209_ = v___x_1218_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5_spec__5_spec__6___boxed(lean_object* v_sz_1220_, lean_object* v_i_1221_, lean_object* v_bs_1222_){
_start:
{
size_t v_sz_boxed_1223_; size_t v_i_boxed_1224_; lean_object* v_res_1225_; 
v_sz_boxed_1223_ = lean_unbox_usize(v_sz_1220_);
lean_dec(v_sz_1220_);
v_i_boxed_1224_ = lean_unbox_usize(v_i_1221_);
lean_dec(v_i_1221_);
v_res_1225_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5_spec__5_spec__6(v_sz_boxed_1223_, v_i_boxed_1224_, v_bs_1222_);
return v_res_1225_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_Array_toJson___at___00Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5_spec__5(lean_object* v_a_1226_){
_start:
{
size_t v_sz_1227_; size_t v___x_1228_; lean_object* v___x_1229_; lean_object* v___x_1230_; 
v_sz_1227_ = lean_array_size(v_a_1226_);
v___x_1228_ = ((size_t)0ULL);
v___x_1229_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5_spec__5_spec__6(v_sz_1227_, v___x_1228_, v_a_1226_);
v___x_1230_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_1230_, 0, v___x_1229_);
return v___x_1230_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5(lean_object* v_a_1231_){
_start:
{
lean_object* v___x_1232_; lean_object* v___x_1233_; 
v___x_1232_ = lean_array_mk(v_a_1231_);
v___x_1233_ = lp_agiBlueprint_Lean_Array_toJson___at___00Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5_spec__5(v___x_1232_);
return v___x_1233_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_elem___at___00F4Grounding_History_evaluate_spec__0(lean_object* v_a_1234_, lean_object* v_x_1235_){
_start:
{
if (lean_obj_tag(v_x_1235_) == 0)
{
uint8_t v___x_1236_; 
v___x_1236_ = 0;
return v___x_1236_;
}
else
{
lean_object* v_head_1237_; lean_object* v_tail_1238_; uint8_t v___x_1239_; 
v_head_1237_ = lean_ctor_get(v_x_1235_, 0);
v_tail_1238_ = lean_ctor_get(v_x_1235_, 1);
v___x_1239_ = lean_string_dec_eq(v_a_1234_, v_head_1237_);
if (v___x_1239_ == 0)
{
v_x_1235_ = v_tail_1238_;
goto _start;
}
else
{
return v___x_1239_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_elem___at___00F4Grounding_History_evaluate_spec__0___boxed(lean_object* v_a_1241_, lean_object* v_x_1242_){
_start:
{
uint8_t v_res_1243_; lean_object* v_r_1244_; 
v_res_1243_ = lp_agiBlueprint_List_elem___at___00F4Grounding_History_evaluate_spec__0(v_a_1241_, v_x_1242_);
lean_dec(v_x_1242_);
lean_dec_ref(v_a_1241_);
v_r_1244_ = lean_box(v_res_1243_);
return v_r_1244_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2(lean_object* v_x_1266_){
_start:
{
if (lean_obj_tag(v_x_1266_) == 0)
{
uint8_t v___x_1267_; 
v___x_1267_ = 0;
return v___x_1267_;
}
else
{
lean_object* v_head_1268_; lean_object* v_tail_1269_; lean_object* v_fst_1270_; lean_object* v_keys_1271_; uint8_t v___x_1272_; 
v_head_1268_ = lean_ctor_get(v_x_1266_, 0);
v_tail_1269_ = lean_ctor_get(v_x_1266_, 1);
v_fst_1270_ = lean_ctor_get(v_head_1268_, 0);
v_keys_1271_ = ((lean_object*)(lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___closed__6));
v___x_1272_ = lp_agiBlueprint_List_elem___at___00F4Grounding_History_evaluate_spec__0(v_fst_1270_, v_keys_1271_);
if (v___x_1272_ == 0)
{
uint8_t v___x_1273_; 
v___x_1273_ = 1;
return v___x_1273_;
}
else
{
v_x_1266_ = v_tail_1269_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2___boxed(lean_object* v_x_1275_){
_start:
{
uint8_t v_res_1276_; lean_object* v_r_1277_; 
v_res_1276_ = lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2(v_x_1275_);
lean_dec(v_x_1275_);
v_r_1277_ = lean_box(v_res_1276_);
return v_r_1277_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4Grounding_History_evaluate_spec__4(lean_object* v_a_1278_, lean_object* v_a_1279_){
_start:
{
if (lean_obj_tag(v_a_1278_) == 0)
{
lean_object* v___x_1280_; 
v___x_1280_ = l_List_reverse___redArg(v_a_1279_);
return v___x_1280_;
}
else
{
lean_object* v_head_1281_; lean_object* v_tail_1282_; lean_object* v___x_1284_; uint8_t v_isShared_1285_; uint8_t v_isSharedCheck_1290_; 
v_head_1281_ = lean_ctor_get(v_a_1278_, 0);
v_tail_1282_ = lean_ctor_get(v_a_1278_, 1);
v_isSharedCheck_1290_ = !lean_is_exclusive(v_a_1278_);
if (v_isSharedCheck_1290_ == 0)
{
v___x_1284_ = v_a_1278_;
v_isShared_1285_ = v_isSharedCheck_1290_;
goto v_resetjp_1283_;
}
else
{
lean_inc(v_tail_1282_);
lean_inc(v_head_1281_);
lean_dec(v_a_1278_);
v___x_1284_ = lean_box(0);
v_isShared_1285_ = v_isSharedCheck_1290_;
goto v_resetjp_1283_;
}
v_resetjp_1283_:
{
lean_object* v___x_1287_; 
if (v_isShared_1285_ == 0)
{
lean_ctor_set(v___x_1284_, 1, v_a_1279_);
v___x_1287_ = v___x_1284_;
goto v_reusejp_1286_;
}
else
{
lean_object* v_reuseFailAlloc_1289_; 
v_reuseFailAlloc_1289_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1289_, 0, v_head_1281_);
lean_ctor_set(v_reuseFailAlloc_1289_, 1, v_a_1279_);
v___x_1287_ = v_reuseFailAlloc_1289_;
goto v_reusejp_1286_;
}
v_reusejp_1286_:
{
v_a_1278_ = v_tail_1282_;
v_a_1279_ = v___x_1287_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_evaluate(lean_object* v_j_1298_){
_start:
{
lean_object* v___x_1299_; 
lean_inc(v_j_1298_);
v___x_1299_ = l_Lean_Json_getObj_x3f(v_j_1298_);
if (lean_obj_tag(v___x_1299_) == 0)
{
lean_object* v_a_1300_; lean_object* v___x_1302_; uint8_t v_isShared_1303_; uint8_t v_isSharedCheck_1307_; 
lean_dec(v_j_1298_);
v_a_1300_ = lean_ctor_get(v___x_1299_, 0);
v_isSharedCheck_1307_ = !lean_is_exclusive(v___x_1299_);
if (v_isSharedCheck_1307_ == 0)
{
v___x_1302_ = v___x_1299_;
v_isShared_1303_ = v_isSharedCheck_1307_;
goto v_resetjp_1301_;
}
else
{
lean_inc(v_a_1300_);
lean_dec(v___x_1299_);
v___x_1302_ = lean_box(0);
v_isShared_1303_ = v_isSharedCheck_1307_;
goto v_resetjp_1301_;
}
v_resetjp_1301_:
{
lean_object* v___x_1305_; 
if (v_isShared_1303_ == 0)
{
v___x_1305_ = v___x_1302_;
goto v_reusejp_1304_;
}
else
{
lean_object* v_reuseFailAlloc_1306_; 
v_reuseFailAlloc_1306_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1306_, 0, v_a_1300_);
v___x_1305_ = v_reuseFailAlloc_1306_;
goto v_reusejp_1304_;
}
v_reusejp_1304_:
{
return v___x_1305_;
}
}
}
else
{
lean_object* v_a_1308_; lean_object* v___x_1309_; lean_object* v___x_1310_; uint8_t v___x_1311_; 
v_a_1308_ = lean_ctor_get(v___x_1299_, 0);
lean_inc(v_a_1308_);
lean_dec_ref_known(v___x_1299_, 1);
v___x_1309_ = lean_box(0);
v___x_1310_ = lp_agiBlueprint_Std_DTreeMap_Internal_Impl_foldrM___at___00F4Grounding_History_evaluate_spec__1(v___x_1309_, v_a_1308_);
lean_dec(v_a_1308_);
v___x_1311_ = lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__2(v___x_1310_);
lean_dec(v___x_1310_);
if (v___x_1311_ == 0)
{
lean_object* v___x_1312_; 
v___x_1312_ = lp_agiBlueprint_F4Grounding_History_instFromJsonRequest_fromJson(v_j_1298_);
if (lean_obj_tag(v___x_1312_) == 0)
{
lean_object* v_a_1313_; lean_object* v___x_1315_; uint8_t v_isShared_1316_; uint8_t v_isSharedCheck_1320_; 
v_a_1313_ = lean_ctor_get(v___x_1312_, 0);
v_isSharedCheck_1320_ = !lean_is_exclusive(v___x_1312_);
if (v_isSharedCheck_1320_ == 0)
{
v___x_1315_ = v___x_1312_;
v_isShared_1316_ = v_isSharedCheck_1320_;
goto v_resetjp_1314_;
}
else
{
lean_inc(v_a_1313_);
lean_dec(v___x_1312_);
v___x_1315_ = lean_box(0);
v_isShared_1316_ = v_isSharedCheck_1320_;
goto v_resetjp_1314_;
}
v_resetjp_1314_:
{
lean_object* v___x_1318_; 
if (v_isShared_1316_ == 0)
{
v___x_1318_ = v___x_1315_;
goto v_reusejp_1317_;
}
else
{
lean_object* v_reuseFailAlloc_1319_; 
v_reuseFailAlloc_1319_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1319_, 0, v_a_1313_);
v___x_1318_ = v_reuseFailAlloc_1319_;
goto v_reusejp_1317_;
}
v_reusejp_1317_:
{
return v___x_1318_;
}
}
}
else
{
lean_object* v_a_1321_; lean_object* v_prior_1322_; lean_object* v_receipts_1323_; lean_object* v_family_1324_; lean_object* v_rule_1325_; lean_object* v_action_1326_; uint8_t v_moved_1327_; lean_object* v_current_1328_; uint8_t v___y_1330_; lean_object* v___x_1389_; uint8_t v___x_1390_; 
v_a_1321_ = lean_ctor_get(v___x_1312_, 0);
lean_inc(v_a_1321_);
lean_dec_ref_known(v___x_1312_, 1);
v_prior_1322_ = lean_ctor_get(v_a_1321_, 0);
lean_inc(v_prior_1322_);
v_receipts_1323_ = lean_ctor_get(v_a_1321_, 1);
lean_inc(v_receipts_1323_);
v_family_1324_ = lean_ctor_get(v_a_1321_, 2);
lean_inc_ref(v_family_1324_);
v_rule_1325_ = lean_ctor_get(v_a_1321_, 3);
lean_inc_ref(v_rule_1325_);
v_action_1326_ = lean_ctor_get(v_a_1321_, 4);
lean_inc(v_action_1326_);
v_moved_1327_ = lean_ctor_get_uint8(v_a_1321_, sizeof(void*)*6);
v_current_1328_ = lean_ctor_get(v_a_1321_, 5);
lean_inc(v_current_1328_);
lean_dec(v_a_1321_);
v___x_1389_ = lean_unsigned_to_nat(3u);
v___x_1390_ = lean_nat_dec_lt(v___x_1389_, v_action_1326_);
if (v___x_1390_ == 0)
{
uint8_t v___x_1391_; 
v___x_1391_ = lp_agiBlueprint_List_any___at___00F4Grounding_History_evaluate_spec__6(v_receipts_1323_);
v___y_1330_ = v___x_1391_;
goto v___jp_1329_;
}
else
{
v___y_1330_ = v___x_1390_;
goto v___jp_1329_;
}
v___jp_1329_:
{
if (v___y_1330_ == 0)
{
lean_object* v___x_1331_; 
v___x_1331_ = lp_agiBlueprint_F4Grounding_History_readFamily(v_family_1324_);
lean_dec_ref(v_family_1324_);
if (lean_obj_tag(v___x_1331_) == 0)
{
lean_object* v_a_1332_; lean_object* v___x_1334_; uint8_t v_isShared_1335_; uint8_t v_isSharedCheck_1339_; 
lean_dec(v_current_1328_);
lean_dec(v_action_1326_);
lean_dec_ref(v_rule_1325_);
lean_dec(v_receipts_1323_);
lean_dec(v_prior_1322_);
v_a_1332_ = lean_ctor_get(v___x_1331_, 0);
v_isSharedCheck_1339_ = !lean_is_exclusive(v___x_1331_);
if (v_isSharedCheck_1339_ == 0)
{
v___x_1334_ = v___x_1331_;
v_isShared_1335_ = v_isSharedCheck_1339_;
goto v_resetjp_1333_;
}
else
{
lean_inc(v_a_1332_);
lean_dec(v___x_1331_);
v___x_1334_ = lean_box(0);
v_isShared_1335_ = v_isSharedCheck_1339_;
goto v_resetjp_1333_;
}
v_resetjp_1333_:
{
lean_object* v___x_1337_; 
if (v_isShared_1335_ == 0)
{
v___x_1337_ = v___x_1334_;
goto v_reusejp_1336_;
}
else
{
lean_object* v_reuseFailAlloc_1338_; 
v_reuseFailAlloc_1338_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1338_, 0, v_a_1332_);
v___x_1337_ = v_reuseFailAlloc_1338_;
goto v_reusejp_1336_;
}
v_reusejp_1336_:
{
return v___x_1337_;
}
}
}
else
{
lean_object* v_a_1340_; lean_object* v___x_1341_; 
v_a_1340_ = lean_ctor_get(v___x_1331_, 0);
lean_inc(v_a_1340_);
lean_dec_ref_known(v___x_1331_, 1);
v___x_1341_ = lp_agiBlueprint_F4Grounding_History_readRule(v_rule_1325_);
lean_dec_ref(v_rule_1325_);
if (lean_obj_tag(v___x_1341_) == 0)
{
lean_object* v_a_1342_; lean_object* v___x_1344_; uint8_t v_isShared_1345_; uint8_t v_isSharedCheck_1349_; 
lean_dec(v_a_1340_);
lean_dec(v_current_1328_);
lean_dec(v_action_1326_);
lean_dec(v_receipts_1323_);
lean_dec(v_prior_1322_);
v_a_1342_ = lean_ctor_get(v___x_1341_, 0);
v_isSharedCheck_1349_ = !lean_is_exclusive(v___x_1341_);
if (v_isSharedCheck_1349_ == 0)
{
v___x_1344_ = v___x_1341_;
v_isShared_1345_ = v_isSharedCheck_1349_;
goto v_resetjp_1343_;
}
else
{
lean_inc(v_a_1342_);
lean_dec(v___x_1341_);
v___x_1344_ = lean_box(0);
v_isShared_1345_ = v_isSharedCheck_1349_;
goto v_resetjp_1343_;
}
v_resetjp_1343_:
{
lean_object* v___x_1347_; 
if (v_isShared_1345_ == 0)
{
v___x_1347_ = v___x_1344_;
goto v_reusejp_1346_;
}
else
{
lean_object* v_reuseFailAlloc_1348_; 
v_reuseFailAlloc_1348_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1348_, 0, v_a_1342_);
v___x_1347_ = v_reuseFailAlloc_1348_;
goto v_reusejp_1346_;
}
v_reusejp_1346_:
{
return v___x_1347_;
}
}
}
else
{
lean_object* v_a_1350_; lean_object* v___x_1351_; 
v_a_1350_ = lean_ctor_get(v___x_1341_, 0);
lean_inc(v_a_1350_);
lean_dec_ref_known(v___x_1341_, 1);
v___x_1351_ = lp_agiBlueprint_List_mapM_loop___at___00F4Grounding_History_evaluate_spec__3(v_prior_1322_, v___x_1309_);
if (lean_obj_tag(v___x_1351_) == 0)
{
lean_object* v_a_1352_; lean_object* v___x_1354_; uint8_t v_isShared_1355_; uint8_t v_isSharedCheck_1359_; 
lean_dec(v_a_1350_);
lean_dec(v_a_1340_);
lean_dec(v_current_1328_);
lean_dec(v_action_1326_);
lean_dec(v_receipts_1323_);
v_a_1352_ = lean_ctor_get(v___x_1351_, 0);
v_isSharedCheck_1359_ = !lean_is_exclusive(v___x_1351_);
if (v_isSharedCheck_1359_ == 0)
{
v___x_1354_ = v___x_1351_;
v_isShared_1355_ = v_isSharedCheck_1359_;
goto v_resetjp_1353_;
}
else
{
lean_inc(v_a_1352_);
lean_dec(v___x_1351_);
v___x_1354_ = lean_box(0);
v_isShared_1355_ = v_isSharedCheck_1359_;
goto v_resetjp_1353_;
}
v_resetjp_1353_:
{
lean_object* v___x_1357_; 
if (v_isShared_1355_ == 0)
{
v___x_1357_ = v___x_1354_;
goto v_reusejp_1356_;
}
else
{
lean_object* v_reuseFailAlloc_1358_; 
v_reuseFailAlloc_1358_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1358_, 0, v_a_1352_);
v___x_1357_ = v_reuseFailAlloc_1358_;
goto v_reusejp_1356_;
}
v_reusejp_1356_:
{
return v___x_1357_;
}
}
}
else
{
lean_object* v_a_1360_; lean_object* v___x_1361_; 
v_a_1360_ = lean_ctor_get(v___x_1351_, 0);
lean_inc(v_a_1360_);
lean_dec_ref_known(v___x_1351_, 1);
v___x_1361_ = lp_agiBlueprint_List_mapM_loop___at___00F4Grounding_History_evaluate_spec__3(v_current_1328_, v___x_1309_);
if (lean_obj_tag(v___x_1361_) == 0)
{
lean_object* v_a_1362_; lean_object* v___x_1364_; uint8_t v_isShared_1365_; uint8_t v_isSharedCheck_1369_; 
lean_dec(v_a_1360_);
lean_dec(v_a_1350_);
lean_dec(v_a_1340_);
lean_dec(v_action_1326_);
lean_dec(v_receipts_1323_);
v_a_1362_ = lean_ctor_get(v___x_1361_, 0);
v_isSharedCheck_1369_ = !lean_is_exclusive(v___x_1361_);
if (v_isSharedCheck_1369_ == 0)
{
v___x_1364_ = v___x_1361_;
v_isShared_1365_ = v_isSharedCheck_1369_;
goto v_resetjp_1363_;
}
else
{
lean_inc(v_a_1362_);
lean_dec(v___x_1361_);
v___x_1364_ = lean_box(0);
v_isShared_1365_ = v_isSharedCheck_1369_;
goto v_resetjp_1363_;
}
v_resetjp_1363_:
{
lean_object* v___x_1367_; 
if (v_isShared_1365_ == 0)
{
v___x_1367_ = v___x_1364_;
goto v_reusejp_1366_;
}
else
{
lean_object* v_reuseFailAlloc_1368_; 
v_reuseFailAlloc_1368_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1368_, 0, v_a_1362_);
v___x_1367_ = v_reuseFailAlloc_1368_;
goto v_reusejp_1366_;
}
v_reusejp_1366_:
{
return v___x_1367_;
}
}
}
else
{
lean_object* v_a_1370_; lean_object* v___x_1372_; uint8_t v_isShared_1373_; uint8_t v_isSharedCheck_1387_; 
v_a_1370_ = lean_ctor_get(v___x_1361_, 0);
v_isSharedCheck_1387_ = !lean_is_exclusive(v___x_1361_);
if (v_isSharedCheck_1387_ == 0)
{
v___x_1372_ = v___x_1361_;
v_isShared_1373_ = v_isSharedCheck_1387_;
goto v_resetjp_1371_;
}
else
{
lean_inc(v_a_1370_);
lean_dec(v___x_1361_);
v___x_1372_ = lean_box(0);
v_isShared_1373_ = v_isSharedCheck_1387_;
goto v_resetjp_1371_;
}
v_resetjp_1371_:
{
lean_object* v___x_1374_; uint8_t v___x_1375_; uint8_t v___x_1376_; lean_object* v___x_1377_; lean_object* v___x_1378_; lean_object* v___x_1379_; lean_object* v___x_1380_; lean_object* v___x_1381_; lean_object* v___x_1382_; lean_object* v___x_1383_; lean_object* v___x_1385_; 
v___x_1374_ = lean_alloc_ctor(0, 2, 3);
lean_ctor_set(v___x_1374_, 0, v_action_1326_);
lean_ctor_set(v___x_1374_, 1, v_receipts_1323_);
v___x_1375_ = lean_unbox(v_a_1340_);
lean_dec(v_a_1340_);
lean_ctor_set_uint8(v___x_1374_, sizeof(void*)*2, v___x_1375_);
v___x_1376_ = lean_unbox(v_a_1350_);
lean_dec(v_a_1350_);
lean_ctor_set_uint8(v___x_1374_, sizeof(void*)*2 + 1, v___x_1376_);
lean_ctor_set_uint8(v___x_1374_, sizeof(void*)*2 + 2, v_moved_1327_);
v___x_1377_ = lp_agiBlueprint_F4Grounding_History_updateSupport(v_a_1360_, v___x_1374_, v_a_1370_);
lean_dec(v_a_1370_);
lean_dec_ref_known(v___x_1374_, 2);
lean_dec(v_a_1360_);
v___x_1378_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_evaluate___closed__0));
v___x_1379_ = lp_agiBlueprint_List_mapTR_loop___at___00F4Grounding_History_evaluate_spec__4(v___x_1377_, v___x_1309_);
v___x_1380_ = lp_agiBlueprint_Lean_List_toJson___at___00F4Grounding_History_evaluate_spec__5(v___x_1379_);
v___x_1381_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1381_, 0, v___x_1378_);
lean_ctor_set(v___x_1381_, 1, v___x_1380_);
v___x_1382_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1382_, 0, v___x_1381_);
lean_ctor_set(v___x_1382_, 1, v___x_1309_);
v___x_1383_ = l_Lean_Json_mkObj(v___x_1382_);
lean_dec_ref_known(v___x_1382_, 2);
if (v_isShared_1373_ == 0)
{
lean_ctor_set(v___x_1372_, 0, v___x_1383_);
v___x_1385_ = v___x_1372_;
goto v_reusejp_1384_;
}
else
{
lean_object* v_reuseFailAlloc_1386_; 
v_reuseFailAlloc_1386_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1386_, 0, v___x_1383_);
v___x_1385_ = v_reuseFailAlloc_1386_;
goto v_reusejp_1384_;
}
v_reusejp_1384_:
{
return v___x_1385_;
}
}
}
}
}
}
}
else
{
lean_object* v___x_1388_; 
lean_dec(v_current_1328_);
lean_dec(v_action_1326_);
lean_dec_ref(v_rule_1325_);
lean_dec_ref(v_family_1324_);
lean_dec(v_receipts_1323_);
lean_dec(v_prior_1322_);
v___x_1388_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_evaluate___closed__2));
return v___x_1388_;
}
}
}
}
else
{
lean_object* v___x_1392_; 
lean_dec(v_j_1298_);
v___x_1392_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_evaluate___closed__4));
return v___x_1392_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_advance___redArg(lean_object* v_inst_1393_, lean_object* v_h_1394_, lean_object* v_frame_1395_){
_start:
{
lean_object* v_observation_1396_; lean_object* v_model_1397_; lean_object* v_packet_1398_; lean_object* v_saved_1399_; lean_object* v___x_1401_; uint8_t v_isShared_1402_; uint8_t v_isSharedCheck_1412_; 
v_observation_1396_ = lean_ctor_get(v_frame_1395_, 0);
lean_inc_ref(v_observation_1396_);
v_model_1397_ = lean_ctor_get(v_frame_1395_, 1);
lean_inc_ref(v_model_1397_);
v_packet_1398_ = lean_ctor_get(v_frame_1395_, 2);
lean_inc_ref(v_packet_1398_);
lean_dec_ref(v_frame_1395_);
v_saved_1399_ = lean_ctor_get(v_h_1394_, 1);
v_isSharedCheck_1412_ = !lean_is_exclusive(v_h_1394_);
if (v_isSharedCheck_1412_ == 0)
{
lean_object* v_unused_1413_; 
v_unused_1413_ = lean_ctor_get(v_h_1394_, 0);
lean_dec(v_unused_1413_);
v___x_1401_ = v_h_1394_;
v_isShared_1402_ = v_isSharedCheck_1412_;
goto v_resetjp_1400_;
}
else
{
lean_inc(v_saved_1399_);
lean_dec(v_h_1394_);
v___x_1401_ = lean_box(0);
v_isShared_1402_ = v_isSharedCheck_1412_;
goto v_resetjp_1400_;
}
v_resetjp_1400_:
{
lean_object* v_current_1403_; lean_object* v_ws_1404_; uint8_t v___x_1405_; 
v_current_1403_ = lp_agiBlueprint_F4Grounding_candidates___redArg(v_inst_1393_, v_model_1397_, v_packet_1398_);
v_ws_1404_ = lp_agiBlueprint_F4Grounding_History_updateSupport(v_saved_1399_, v_observation_1396_, v_current_1403_);
lean_dec_ref(v_observation_1396_);
lean_dec(v_saved_1399_);
v___x_1405_ = l_List_isEmpty___redArg(v_ws_1404_);
if (v___x_1405_ == 0)
{
lean_object* v___x_1407_; 
lean_dec(v_current_1403_);
lean_inc(v_ws_1404_);
if (v_isShared_1402_ == 0)
{
lean_ctor_set(v___x_1401_, 1, v_ws_1404_);
lean_ctor_set(v___x_1401_, 0, v_ws_1404_);
v___x_1407_ = v___x_1401_;
goto v_reusejp_1406_;
}
else
{
lean_object* v_reuseFailAlloc_1408_; 
v_reuseFailAlloc_1408_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1408_, 0, v_ws_1404_);
lean_ctor_set(v_reuseFailAlloc_1408_, 1, v_ws_1404_);
v___x_1407_ = v_reuseFailAlloc_1408_;
goto v_reusejp_1406_;
}
v_reusejp_1406_:
{
return v___x_1407_;
}
}
else
{
lean_object* v___x_1410_; 
if (v_isShared_1402_ == 0)
{
lean_ctor_set(v___x_1401_, 1, v_current_1403_);
lean_ctor_set(v___x_1401_, 0, v_ws_1404_);
v___x_1410_ = v___x_1401_;
goto v_reusejp_1409_;
}
else
{
lean_object* v_reuseFailAlloc_1411_; 
v_reuseFailAlloc_1411_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1411_, 0, v_ws_1404_);
lean_ctor_set(v_reuseFailAlloc_1411_, 1, v_current_1403_);
v___x_1410_ = v_reuseFailAlloc_1411_;
goto v_reusejp_1409_;
}
v_reusejp_1409_:
{
return v___x_1410_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_advance(lean_object* v_A_1414_, lean_object* v_S_1415_, lean_object* v_G_1416_, lean_object* v_inst_1417_, lean_object* v_h_1418_, lean_object* v_frame_1419_){
_start:
{
lean_object* v___x_1420_; 
v___x_1420_ = lp_agiBlueprint_F4Grounding_History_advance___redArg(v_inst_1417_, v_h_1418_, v_frame_1419_);
return v___x_1420_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_scan___redArg(lean_object* v_inst_1421_, lean_object* v_initial_1422_, lean_object* v_fs_1423_){
_start:
{
lean_object* v___x_1424_; lean_object* v___x_1425_; 
v___x_1424_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_History_advance), 6, 4);
lean_closure_set(v___x_1424_, 0, lean_box(0));
lean_closure_set(v___x_1424_, 1, lean_box(0));
lean_closure_set(v___x_1424_, 2, lean_box(0));
lean_closure_set(v___x_1424_, 3, v_inst_1421_);
v___x_1425_ = l_List_foldl___redArg(v___x_1424_, v_initial_1422_, v_fs_1423_);
return v___x_1425_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_scan(lean_object* v_A_1426_, lean_object* v_S_1427_, lean_object* v_G_1428_, lean_object* v_inst_1429_, lean_object* v_initial_1430_, lean_object* v_fs_1431_){
_start:
{
lean_object* v___x_1432_; 
v___x_1432_ = lp_agiBlueprint_F4Grounding_History_scan___redArg(v_inst_1429_, v_initial_1430_, v_fs_1431_);
return v___x_1432_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_active___redArg(lean_object* v_inst_1437_, lean_object* v_m_1438_, lean_object* v_p_1439_, lean_object* v_h_1440_){
_start:
{
lean_object* v_raw_1441_; lean_object* v___f_1442_; lean_object* v___x_1443_; lean_object* v___x_1444_; lean_object* v___x_1445_; lean_object* v___x_1446_; 
v_raw_1441_ = lean_ctor_get(v_h_1440_, 0);
lean_inc(v_raw_1441_);
lean_dec_ref(v_h_1440_);
v___f_1442_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_active___redArg___closed__1));
v___x_1443_ = lp_agiBlueprint_F4Grounding_candidates___redArg(v_inst_1437_, v_m_1438_, v_p_1439_);
v___x_1444_ = lean_alloc_closure((void*)(l_List_contains___boxed), 4, 3);
lean_closure_set(v___x_1444_, 0, lean_box(0));
lean_closure_set(v___x_1444_, 1, v___f_1442_);
lean_closure_set(v___x_1444_, 2, v___x_1443_);
v___x_1445_ = lean_box(0);
v___x_1446_ = l_List_filterTR_loop___redArg(v___x_1444_, v_raw_1441_, v___x_1445_);
return v___x_1446_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_active(lean_object* v_A_1447_, lean_object* v_S_1448_, lean_object* v_G_1449_, lean_object* v_inst_1450_, lean_object* v_m_1451_, lean_object* v_p_1452_, lean_object* v_h_1453_){
_start:
{
lean_object* v___x_1454_; 
v___x_1454_ = lp_agiBlueprint_F4Grounding_History_active___redArg(v_inst_1450_, v_m_1451_, v_p_1452_, v_h_1453_);
return v___x_1454_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_solve___redArg(lean_object* v_inst_1455_, lean_object* v_inst_1456_, lean_object* v_m_1457_, lean_object* v_p_1458_, lean_object* v_ws_1459_, lean_object* v_b_1460_, lean_object* v_t_1461_, lean_object* v_tape_1462_){
_start:
{
uint8_t v___x_1463_; 
v___x_1463_ = l_List_isEmpty___redArg(v_ws_1459_);
if (v___x_1463_ == 0)
{
lean_object* v___x_1464_; lean_object* v___x_1465_; 
v___x_1464_ = lp_agiBlueprint_F4Grounding_History_restrict___redArg(v_m_1457_, v_ws_1459_);
v___x_1465_ = lp_agiBlueprint_F4Grounding_Adaptive_run___redArg(v___x_1464_, v_inst_1455_, v_inst_1456_, v_p_1458_, v_b_1460_, v_t_1461_, v_tape_1462_);
return v___x_1465_;
}
else
{
lean_object* v___x_1466_; 
lean_dec_ref(v_t_1461_);
lean_dec(v_ws_1459_);
lean_dec_ref(v_inst_1456_);
v___x_1466_ = lp_agiBlueprint_F4Grounding_runStep___redArg(v_inst_1455_, v_m_1457_, v_p_1458_, v_b_1460_, v_tape_1462_);
lean_dec(v_b_1460_);
return v___x_1466_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_solve(lean_object* v_A_1467_, lean_object* v_S_1468_, lean_object* v_G_1469_, lean_object* v_inst_1470_, lean_object* v_inst_1471_, lean_object* v_m_1472_, lean_object* v_p_1473_, lean_object* v_ws_1474_, lean_object* v_b_1475_, lean_object* v_t_1476_, lean_object* v_tape_1477_){
_start:
{
lean_object* v___x_1478_; 
v___x_1478_ = lp_agiBlueprint_F4Grounding_History_solve___redArg(v_inst_1470_, v_inst_1471_, v_m_1472_, v_p_1473_, v_ws_1474_, v_b_1475_, v_t_1476_, v_tape_1477_);
return v___x_1478_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_checks___redArg(lean_object* v_inst_1479_, lean_object* v_inst_1480_, lean_object* v_m_1481_, lean_object* v_p_1482_, lean_object* v_ws_1483_, lean_object* v_b_1484_, lean_object* v_t_1485_, lean_object* v_tape_1486_){
_start:
{
uint8_t v___x_1487_; 
v___x_1487_ = l_List_isEmpty___redArg(v_ws_1483_);
if (v___x_1487_ == 0)
{
lean_object* v___x_1488_; lean_object* v___x_1489_; lean_object* v___x_1490_; 
v___x_1488_ = lp_agiBlueprint_F4Grounding_History_restrict___redArg(v_m_1481_, v_ws_1483_);
lean_inc_ref(v___x_1488_);
v___x_1489_ = lp_agiBlueprint_F4Grounding_Adaptive_selected___redArg(v___x_1488_, v_inst_1479_, v_inst_1480_, v_p_1482_, v_b_1484_, v_t_1485_);
v___x_1490_ = lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(v___x_1488_, v___x_1489_, v_tape_1486_);
return v___x_1490_;
}
else
{
lean_object* v___x_1491_; lean_object* v___x_1492_; 
lean_dec_ref(v_t_1485_);
lean_dec(v_ws_1483_);
lean_dec_ref(v_inst_1480_);
lean_inc_ref(v_m_1481_);
v___x_1491_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg(v_m_1481_, v_inst_1479_, v_p_1482_, v_b_1484_);
lean_dec(v_b_1484_);
v___x_1492_ = lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(v_m_1481_, v___x_1491_, v_tape_1486_);
return v___x_1492_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_checks(lean_object* v_A_1493_, lean_object* v_S_1494_, lean_object* v_G_1495_, lean_object* v_inst_1496_, lean_object* v_inst_1497_, lean_object* v_m_1498_, lean_object* v_p_1499_, lean_object* v_ws_1500_, lean_object* v_b_1501_, lean_object* v_t_1502_, lean_object* v_tape_1503_){
_start:
{
lean_object* v___x_1504_; 
v___x_1504_ = lp_agiBlueprint_F4Grounding_History_checks___redArg(v_inst_1496_, v_inst_1497_, v_m_1498_, v_p_1499_, v_ws_1500_, v_b_1501_, v_t_1502_, v_tape_1503_);
return v___x_1504_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_initialSet___redArg(lean_object* v_inst_1505_, lean_object* v_r_1506_){
_start:
{
lean_object* v_initialModel_1507_; lean_object* v_initialPacket_1508_; lean_object* v___x_1509_; 
v_initialModel_1507_ = lean_ctor_get(v_r_1506_, 0);
lean_inc_ref(v_initialModel_1507_);
v_initialPacket_1508_ = lean_ctor_get(v_r_1506_, 1);
lean_inc_ref(v_initialPacket_1508_);
lean_dec_ref(v_r_1506_);
v___x_1509_ = lp_agiBlueprint_F4Grounding_candidates___redArg(v_inst_1505_, v_initialModel_1507_, v_initialPacket_1508_);
return v___x_1509_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_initialSet(lean_object* v_A_1510_, lean_object* v_S_1511_, lean_object* v_G_1512_, lean_object* v_inst_1513_, lean_object* v_r_1514_){
_start:
{
lean_object* v___x_1515_; 
v___x_1515_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_initialSet___redArg(v_inst_1513_, v_r_1514_);
return v___x_1515_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_current___redArg(lean_object* v_inst_1516_, lean_object* v_r_1517_){
_start:
{
lean_object* v_past_1518_; lean_object* v_model_1519_; lean_object* v_packet_1520_; lean_object* v___x_1521_; lean_object* v___x_1522_; lean_object* v___x_1523_; lean_object* v___x_1524_; 
v_past_1518_ = lean_ctor_get(v_r_1517_, 3);
lean_inc(v_past_1518_);
v_model_1519_ = lean_ctor_get(v_r_1517_, 5);
lean_inc_ref(v_model_1519_);
v_packet_1520_ = lean_ctor_get(v_r_1517_, 6);
lean_inc_ref(v_packet_1520_);
lean_inc_ref_n(v_inst_1516_, 2);
v___x_1521_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_initialSet___redArg(v_inst_1516_, v_r_1517_);
lean_inc(v___x_1521_);
v___x_1522_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1522_, 0, v___x_1521_);
lean_ctor_set(v___x_1522_, 1, v___x_1521_);
v___x_1523_ = lp_agiBlueprint_F4Grounding_History_scan___redArg(v_inst_1516_, v___x_1522_, v_past_1518_);
v___x_1524_ = lp_agiBlueprint_F4Grounding_History_active___redArg(v_inst_1516_, v_model_1519_, v_packet_1520_, v___x_1523_);
return v___x_1524_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_current(lean_object* v_A_1525_, lean_object* v_S_1526_, lean_object* v_G_1527_, lean_object* v_inst_1528_, lean_object* v_r_1529_){
_start:
{
lean_object* v___x_1530_; 
v___x_1530_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_current___redArg(v_inst_1528_, v_r_1529_);
return v___x_1530_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_go___redArg(lean_object* v_inst_1531_, lean_object* v_inst_1532_, lean_object* v_r_1533_, lean_object* v_b_1534_){
_start:
{
lean_object* v_model_1535_; lean_object* v_packet_1536_; lean_object* v_tape_1537_; lean_object* v_propose_1538_; lean_object* v___x_1539_; lean_object* v___x_1540_; lean_object* v___x_1541_; 
v_model_1535_ = lean_ctor_get(v_r_1533_, 5);
lean_inc_ref(v_model_1535_);
v_packet_1536_ = lean_ctor_get(v_r_1533_, 6);
lean_inc_ref(v_packet_1536_);
v_tape_1537_ = lean_ctor_get(v_r_1533_, 8);
lean_inc_ref(v_tape_1537_);
v_propose_1538_ = lean_ctor_get(v_r_1533_, 9);
lean_inc_ref(v_propose_1538_);
lean_inc_ref(v_inst_1531_);
v___x_1539_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_current___redArg(v_inst_1531_, v_r_1533_);
lean_inc(v_b_1534_);
v___x_1540_ = lean_apply_1(v_propose_1538_, v_b_1534_);
v___x_1541_ = lp_agiBlueprint_F4Grounding_History_solve___redArg(v_inst_1531_, v_inst_1532_, v_model_1535_, v_packet_1536_, v___x_1539_, v_b_1534_, v___x_1540_, v_tape_1537_);
return v___x_1541_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_go(lean_object* v_A_1542_, lean_object* v_S_1543_, lean_object* v_G_1544_, lean_object* v_inst_1545_, lean_object* v_inst_1546_, lean_object* v_r_1547_, lean_object* v_b_1548_){
_start:
{
lean_object* v___x_1549_; 
v___x_1549_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_go___redArg(v_inst_1545_, v_inst_1546_, v_r_1547_, v_b_1548_);
return v___x_1549_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_debit___redArg(lean_object* v_inst_1550_, lean_object* v_inst_1551_, lean_object* v_r_1552_, lean_object* v_b_1553_){
_start:
{
lean_object* v___x_1554_; lean_object* v_spend_1555_; 
v___x_1554_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_go___redArg(v_inst_1550_, v_inst_1551_, v_r_1552_, v_b_1553_);
v_spend_1555_ = lean_ctor_get(v___x_1554_, 2);
lean_inc(v_spend_1555_);
lean_dec_ref(v___x_1554_);
return v_spend_1555_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_debit(lean_object* v_A_1556_, lean_object* v_S_1557_, lean_object* v_G_1558_, lean_object* v_inst_1559_, lean_object* v_inst_1560_, lean_object* v_r_1561_, lean_object* v_b_1562_){
_start:
{
lean_object* v___x_1563_; 
v___x_1563_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_debit___redArg(v_inst_1559_, v_inst_1560_, v_r_1561_, v_b_1562_);
return v___x_1563_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_regret___redArg(lean_object* v_inst_1564_, lean_object* v_inst_1565_, lean_object* v_r_1566_, lean_object* v_b_1567_){
_start:
{
lean_object* v_model_1568_; lean_object* v_packet_1569_; lean_object* v_world_1570_; lean_object* v_regret_1571_; lean_object* v_goal_1572_; lean_object* v___x_1573_; lean_object* v_action_1574_; lean_object* v___x_1575_; 
v_model_1568_ = lean_ctor_get(v_r_1566_, 5);
v_packet_1569_ = lean_ctor_get(v_r_1566_, 6);
v_world_1570_ = lean_ctor_get(v_r_1566_, 7);
lean_inc(v_world_1570_);
v_regret_1571_ = lean_ctor_get(v_model_1568_, 4);
lean_inc_ref(v_regret_1571_);
v_goal_1572_ = lean_ctor_get(v_packet_1569_, 1);
lean_inc(v_goal_1572_);
v___x_1573_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_go___redArg(v_inst_1564_, v_inst_1565_, v_r_1566_, v_b_1567_);
v_action_1574_ = lean_ctor_get(v___x_1573_, 0);
lean_inc(v_action_1574_);
lean_dec_ref(v___x_1573_);
v___x_1575_ = lean_apply_3(v_regret_1571_, v_world_1570_, v_goal_1572_, v_action_1574_);
return v___x_1575_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_regret(lean_object* v_A_1576_, lean_object* v_S_1577_, lean_object* v_G_1578_, lean_object* v_inst_1579_, lean_object* v_inst_1580_, lean_object* v_r_1581_, lean_object* v_b_1582_){
_start:
{
lean_object* v___x_1583_; 
v___x_1583_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_regret___redArg(v_inst_1579_, v_inst_1580_, v_r_1581_, v_b_1582_);
return v___x_1583_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate___redArg(lean_object* v_inst_1584_, lean_object* v_r_1585_, lean_object* v_b_1586_){
_start:
{
lean_object* v_model_1587_; lean_object* v_packet_1588_; lean_object* v___x_1589_; lean_object* v___x_1590_; 
v_model_1587_ = lean_ctor_get(v_r_1585_, 5);
lean_inc_ref_n(v_model_1587_, 2);
v_packet_1588_ = lean_ctor_get(v_r_1585_, 6);
lean_inc_ref_n(v_packet_1588_, 2);
lean_dec_ref(v_r_1585_);
lean_inc_ref(v_inst_1584_);
v___x_1589_ = lp_agiBlueprint_F4Grounding_choose___redArg(v_inst_1584_, v_model_1587_, v_packet_1588_, v_b_1586_);
v___x_1590_ = lp_agiBlueprint_F4Grounding_offerRisk___redArg(v_inst_1584_, v_model_1587_, v_packet_1588_, v___x_1589_);
return v___x_1590_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate___redArg___boxed(lean_object* v_inst_1591_, lean_object* v_r_1592_, lean_object* v_b_1593_){
_start:
{
lean_object* v_res_1594_; 
v_res_1594_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate___redArg(v_inst_1591_, v_r_1592_, v_b_1593_);
lean_dec(v_b_1593_);
return v_res_1594_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate(lean_object* v_A_1595_, lean_object* v_S_1596_, lean_object* v_G_1597_, lean_object* v_inst_1598_, lean_object* v_r_1599_, lean_object* v_b_1600_){
_start:
{
lean_object* v___x_1601_; 
v___x_1601_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate___redArg(v_inst_1598_, v_r_1599_, v_b_1600_);
return v___x_1601_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate___boxed(lean_object* v_A_1602_, lean_object* v_S_1603_, lean_object* v_G_1604_, lean_object* v_inst_1605_, lean_object* v_r_1606_, lean_object* v_b_1607_){
_start:
{
lean_object* v_res_1608_; 
v_res_1608_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate(v_A_1602_, v_S_1603_, v_G_1604_, v_inst_1605_, v_r_1606_, v_b_1607_);
lean_dec(v_b_1607_);
return v_res_1608_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_passive___redArg(lean_object* v_inst_1609_, lean_object* v_r_1610_){
_start:
{
lean_object* v_model_1611_; lean_object* v_packet_1612_; lean_object* v___x_1613_; 
v_model_1611_ = lean_ctor_get(v_r_1610_, 5);
lean_inc_ref(v_model_1611_);
v_packet_1612_ = lean_ctor_get(v_r_1610_, 6);
lean_inc_ref(v_packet_1612_);
lean_dec_ref(v_r_1610_);
v___x_1613_ = lp_agiBlueprint_F4Grounding_passiveRisk___redArg(v_inst_1609_, v_model_1611_, v_packet_1612_);
return v___x_1613_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_HistoryRound_passive(lean_object* v_A_1614_, lean_object* v_S_1615_, lean_object* v_G_1616_, lean_object* v_inst_1617_, lean_object* v_r_1618_){
_start:
{
lean_object* v___x_1619_; 
v___x_1619_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_passive___redArg(v_inst_1617_, v_r_1618_);
return v___x_1619_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_episode___redArg(lean_object* v_inst_1622_, lean_object* v_inst_1623_, lean_object* v_x_1624_, lean_object* v_x_1625_){
_start:
{
if (lean_obj_tag(v_x_1625_) == 0)
{
lean_object* v___x_1626_; 
lean_dec(v_x_1624_);
lean_dec_ref(v_inst_1623_);
lean_dec_ref(v_inst_1622_);
v___x_1626_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_episode___redArg___closed__0));
return v___x_1626_;
}
else
{
lean_object* v_head_1627_; lean_object* v_tail_1628_; lean_object* v___x_1629_; lean_object* v___x_1630_; lean_object* v_later_1631_; lean_object* v_loss_1632_; lean_object* v_spend_1633_; lean_object* v_regret_1634_; lean_object* v_certificate_1635_; lean_object* v___x_1637_; uint8_t v_isShared_1638_; uint8_t v_isSharedCheck_1649_; 
v_head_1627_ = lean_ctor_get(v_x_1625_, 0);
lean_inc_n(v_head_1627_, 2);
v_tail_1628_ = lean_ctor_get(v_x_1625_, 1);
lean_inc(v_tail_1628_);
lean_dec_ref_known(v_x_1625_, 2);
lean_inc(v_x_1624_);
lean_inc_ref_n(v_inst_1623_, 2);
lean_inc_ref_n(v_inst_1622_, 2);
v___x_1629_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_debit___redArg(v_inst_1622_, v_inst_1623_, v_head_1627_, v_x_1624_);
v___x_1630_ = lean_nat_sub(v_x_1624_, v___x_1629_);
v_later_1631_ = lp_agiBlueprint_F4Grounding_History_episode___redArg(v_inst_1622_, v_inst_1623_, v___x_1630_, v_tail_1628_);
v_loss_1632_ = lean_ctor_get(v_later_1631_, 0);
v_spend_1633_ = lean_ctor_get(v_later_1631_, 1);
v_regret_1634_ = lean_ctor_get(v_later_1631_, 2);
v_certificate_1635_ = lean_ctor_get(v_later_1631_, 3);
v_isSharedCheck_1649_ = !lean_is_exclusive(v_later_1631_);
if (v_isSharedCheck_1649_ == 0)
{
v___x_1637_ = v_later_1631_;
v_isShared_1638_ = v_isSharedCheck_1649_;
goto v_resetjp_1636_;
}
else
{
lean_inc(v_certificate_1635_);
lean_inc(v_regret_1634_);
lean_inc(v_spend_1633_);
lean_inc(v_loss_1632_);
lean_dec(v_later_1631_);
v___x_1637_ = lean_box(0);
v_isShared_1638_ = v_isSharedCheck_1649_;
goto v_resetjp_1636_;
}
v_resetjp_1636_:
{
lean_object* v___x_1639_; lean_object* v___x_1640_; lean_object* v___x_1641_; lean_object* v___x_1642_; lean_object* v___x_1643_; lean_object* v___x_1644_; lean_object* v___x_1645_; lean_object* v___x_1647_; 
lean_inc(v_x_1624_);
lean_inc(v_head_1627_);
lean_inc_ref(v_inst_1622_);
v___x_1639_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_regret___redArg(v_inst_1622_, v_inst_1623_, v_head_1627_, v_x_1624_);
v___x_1640_ = lean_nat_add(v___x_1639_, v___x_1629_);
v___x_1641_ = lean_nat_add(v___x_1640_, v_loss_1632_);
lean_dec(v_loss_1632_);
lean_dec(v___x_1640_);
v___x_1642_ = lean_nat_add(v___x_1629_, v_spend_1633_);
lean_dec(v_spend_1633_);
lean_dec(v___x_1629_);
v___x_1643_ = lean_nat_add(v___x_1639_, v_regret_1634_);
lean_dec(v_regret_1634_);
lean_dec(v___x_1639_);
v___x_1644_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate___redArg(v_inst_1622_, v_head_1627_, v_x_1624_);
lean_dec(v_x_1624_);
v___x_1645_ = lean_nat_add(v___x_1644_, v_certificate_1635_);
lean_dec(v_certificate_1635_);
lean_dec(v___x_1644_);
if (v_isShared_1638_ == 0)
{
lean_ctor_set(v___x_1637_, 3, v___x_1645_);
lean_ctor_set(v___x_1637_, 2, v___x_1643_);
lean_ctor_set(v___x_1637_, 1, v___x_1642_);
lean_ctor_set(v___x_1637_, 0, v___x_1641_);
v___x_1647_ = v___x_1637_;
goto v_reusejp_1646_;
}
else
{
lean_object* v_reuseFailAlloc_1648_; 
v_reuseFailAlloc_1648_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_1648_, 0, v___x_1641_);
lean_ctor_set(v_reuseFailAlloc_1648_, 1, v___x_1642_);
lean_ctor_set(v_reuseFailAlloc_1648_, 2, v___x_1643_);
lean_ctor_set(v_reuseFailAlloc_1648_, 3, v___x_1645_);
v___x_1647_ = v_reuseFailAlloc_1648_;
goto v_reusejp_1646_;
}
v_reusejp_1646_:
{
return v___x_1647_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_episode(lean_object* v_A_1650_, lean_object* v_S_1651_, lean_object* v_G_1652_, lean_object* v_inst_1653_, lean_object* v_inst_1654_, lean_object* v_x_1655_, lean_object* v_x_1656_){
_start:
{
lean_object* v___x_1657_; 
v___x_1657_ = lp_agiBlueprint_F4Grounding_History_episode___redArg(v_inst_1653_, v_inst_1654_, v_x_1655_, v_x_1656_);
return v___x_1657_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4History_0__F4Grounding_History_episode_match__1_splitter___redArg(lean_object* v_x_1658_, lean_object* v_x_1659_, lean_object* v_h__1_1660_, lean_object* v_h__2_1661_){
_start:
{
if (lean_obj_tag(v_x_1659_) == 0)
{
lean_object* v___x_1662_; 
lean_dec(v_h__2_1661_);
v___x_1662_ = lean_apply_1(v_h__1_1660_, v_x_1658_);
return v___x_1662_;
}
else
{
lean_object* v_head_1663_; lean_object* v_tail_1664_; lean_object* v___x_1665_; 
lean_dec(v_h__1_1660_);
v_head_1663_ = lean_ctor_get(v_x_1659_, 0);
lean_inc(v_head_1663_);
v_tail_1664_ = lean_ctor_get(v_x_1659_, 1);
lean_inc(v_tail_1664_);
lean_dec_ref_known(v_x_1659_, 2);
v___x_1665_ = lean_apply_3(v_h__2_1661_, v_x_1658_, v_head_1663_, v_tail_1664_);
return v___x_1665_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4History_0__F4Grounding_History_episode_match__1_splitter(lean_object* v_A_1666_, lean_object* v_S_1667_, lean_object* v_G_1668_, lean_object* v_motive_1669_, lean_object* v_x_1670_, lean_object* v_x_1671_, lean_object* v_h__1_1672_, lean_object* v_h__2_1673_){
_start:
{
if (lean_obj_tag(v_x_1671_) == 0)
{
lean_object* v___x_1674_; 
lean_dec(v_h__2_1673_);
v___x_1674_ = lean_apply_1(v_h__1_1672_, v_x_1670_);
return v___x_1674_;
}
else
{
lean_object* v_head_1675_; lean_object* v_tail_1676_; lean_object* v___x_1677_; 
lean_dec(v_h__1_1672_);
v_head_1675_ = lean_ctor_get(v_x_1671_, 0);
lean_inc(v_head_1675_);
v_tail_1676_ = lean_ctor_get(v_x_1671_, 1);
lean_inc(v_tail_1676_);
lean_dec_ref_known(v_x_1671_, 2);
v___x_1677_ = lean_apply_3(v_h__2_1673_, v_x_1670_, v_head_1675_, v_tail_1676_);
return v___x_1677_;
}
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_rowWorld___closed__0(void){
_start:
{
lean_object* v___x_1678_; lean_object* v___x_1679_; lean_object* v___x_1680_; 
v___x_1678_ = lean_unsigned_to_nat(8u);
v___x_1679_ = lean_unsigned_to_nat(0u);
v___x_1680_ = lean_nat_mod(v___x_1679_, v___x_1678_);
return v___x_1680_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowWorld(lean_object* v_ws_1681_, lean_object* v_i_1682_){
_start:
{
lean_object* v___x_1683_; 
v___x_1683_ = l_List_get_x3fInternal___redArg(v_ws_1681_, v_i_1682_);
if (lean_obj_tag(v___x_1683_) == 0)
{
lean_object* v___x_1684_; 
v___x_1684_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_rowWorld___closed__0, &lp_agiBlueprint_F4Grounding_History_rowWorld___closed__0_once, _init_lp_agiBlueprint_F4Grounding_History_rowWorld___closed__0);
return v___x_1684_;
}
else
{
lean_object* v_val_1685_; 
v_val_1685_ = lean_ctor_get(v___x_1683_, 0);
lean_inc(v_val_1685_);
lean_dec_ref_known(v___x_1683_, 1);
return v_val_1685_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowWorld___boxed(lean_object* v_ws_1686_, lean_object* v_i_1687_){
_start:
{
lean_object* v_res_1688_; 
v_res_1688_ = lp_agiBlueprint_F4Grounding_History_rowWorld(v_ws_1686_, v_i_1687_);
lean_dec(v_ws_1686_);
return v_res_1688_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__0(lean_object* v_ws_1689_, lean_object* v_expected_1690_, lean_object* v_i_1691_, lean_object* v___y_1692_, lean_object* v___y_1693_){
_start:
{
lean_object* v___x_1694_; lean_object* v___x_1695_; 
v___x_1694_ = lp_agiBlueprint_F4Grounding_History_rowWorld(v_ws_1689_, v_i_1691_);
v___x_1695_ = lean_apply_3(v_expected_1690_, v___x_1694_, v___y_1692_, v___y_1693_);
return v___x_1695_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__0___boxed(lean_object* v_ws_1696_, lean_object* v_expected_1697_, lean_object* v_i_1698_, lean_object* v___y_1699_, lean_object* v___y_1700_){
_start:
{
lean_object* v_res_1701_; 
v_res_1701_ = lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__0(v_ws_1696_, v_expected_1697_, v_i_1698_, v___y_1699_, v___y_1700_);
lean_dec(v_ws_1696_);
return v_res_1701_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__1(lean_object* v_ws_1702_, lean_object* v_regret_1703_, lean_object* v_i_1704_, lean_object* v___y_1705_, lean_object* v___y_1706_){
_start:
{
lean_object* v___x_1707_; lean_object* v___x_1708_; 
v___x_1707_ = lp_agiBlueprint_F4Grounding_History_rowWorld(v_ws_1702_, v_i_1704_);
v___x_1708_ = lean_apply_3(v_regret_1703_, v___x_1707_, v___y_1705_, v___y_1706_);
return v___x_1708_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__1___boxed(lean_object* v_ws_1709_, lean_object* v_regret_1710_, lean_object* v_i_1711_, lean_object* v___y_1712_, lean_object* v___y_1713_){
_start:
{
lean_object* v_res_1714_; 
v_res_1714_ = lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__1(v_ws_1709_, v_regret_1710_, v_i_1711_, v___y_1712_, v___y_1713_);
lean_dec(v_ws_1709_);
return v_res_1714_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__2(lean_object* v_ws_1715_, lean_object* v_reply_1716_, lean_object* v_i_1717_, lean_object* v___y_1718_){
_start:
{
lean_object* v___x_1719_; lean_object* v___x_1720_; 
v___x_1719_ = lp_agiBlueprint_F4Grounding_History_rowWorld(v_ws_1715_, v_i_1717_);
v___x_1720_ = lean_apply_2(v_reply_1716_, v___x_1719_, v___y_1718_);
return v___x_1720_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__2___boxed(lean_object* v_ws_1721_, lean_object* v_reply_1722_, lean_object* v_i_1723_, lean_object* v___y_1724_){
_start:
{
lean_object* v_res_1725_; 
v_res_1725_ = lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__2(v_ws_1721_, v_reply_1722_, v_i_1723_, v___y_1724_);
lean_dec(v_ws_1721_);
return v_res_1725_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel___redArg(lean_object* v_m_1726_, lean_object* v_ws_1727_){
_start:
{
lean_object* v_defaultAction_1728_; lean_object* v_actions_1729_; lean_object* v_expected_1730_; lean_object* v_regret_1731_; lean_object* v_queryCount_1732_; lean_object* v_queryPrice_1733_; lean_object* v_replyCount_1734_; lean_object* v_reply_1735_; lean_object* v___x_1737_; uint8_t v_isShared_1738_; uint8_t v_isSharedCheck_1747_; 
v_defaultAction_1728_ = lean_ctor_get(v_m_1726_, 1);
v_actions_1729_ = lean_ctor_get(v_m_1726_, 2);
v_expected_1730_ = lean_ctor_get(v_m_1726_, 3);
v_regret_1731_ = lean_ctor_get(v_m_1726_, 4);
v_queryCount_1732_ = lean_ctor_get(v_m_1726_, 5);
v_queryPrice_1733_ = lean_ctor_get(v_m_1726_, 6);
v_replyCount_1734_ = lean_ctor_get(v_m_1726_, 7);
v_reply_1735_ = lean_ctor_get(v_m_1726_, 8);
v_isSharedCheck_1747_ = !lean_is_exclusive(v_m_1726_);
if (v_isSharedCheck_1747_ == 0)
{
lean_object* v_unused_1748_; 
v_unused_1748_ = lean_ctor_get(v_m_1726_, 0);
lean_dec(v_unused_1748_);
v___x_1737_ = v_m_1726_;
v_isShared_1738_ = v_isSharedCheck_1747_;
goto v_resetjp_1736_;
}
else
{
lean_inc(v_reply_1735_);
lean_inc(v_replyCount_1734_);
lean_inc(v_queryPrice_1733_);
lean_inc(v_queryCount_1732_);
lean_inc(v_regret_1731_);
lean_inc(v_expected_1730_);
lean_inc(v_actions_1729_);
lean_inc(v_defaultAction_1728_);
lean_dec(v_m_1726_);
v___x_1737_ = lean_box(0);
v_isShared_1738_ = v_isSharedCheck_1747_;
goto v_resetjp_1736_;
}
v_resetjp_1736_:
{
lean_object* v___f_1739_; lean_object* v___f_1740_; lean_object* v___f_1741_; lean_object* v___x_1742_; lean_object* v___x_1743_; lean_object* v___x_1745_; 
lean_inc_n(v_ws_1727_, 3);
v___f_1739_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__0___boxed), 5, 2);
lean_closure_set(v___f_1739_, 0, v_ws_1727_);
lean_closure_set(v___f_1739_, 1, v_expected_1730_);
v___f_1740_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__1___boxed), 5, 2);
lean_closure_set(v___f_1740_, 0, v_ws_1727_);
lean_closure_set(v___f_1740_, 1, v_regret_1731_);
v___f_1741_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_History_rowModel___redArg___lam__2___boxed), 4, 2);
lean_closure_set(v___f_1741_, 0, v_ws_1727_);
lean_closure_set(v___f_1741_, 1, v_reply_1735_);
v___x_1742_ = l_List_lengthTR___redArg(v_ws_1727_);
lean_dec(v_ws_1727_);
v___x_1743_ = l_List_range(v___x_1742_);
if (v_isShared_1738_ == 0)
{
lean_ctor_set(v___x_1737_, 8, v___f_1741_);
lean_ctor_set(v___x_1737_, 4, v___f_1740_);
lean_ctor_set(v___x_1737_, 3, v___f_1739_);
lean_ctor_set(v___x_1737_, 0, v___x_1743_);
v___x_1745_ = v___x_1737_;
goto v_reusejp_1744_;
}
else
{
lean_object* v_reuseFailAlloc_1746_; 
v_reuseFailAlloc_1746_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v_reuseFailAlloc_1746_, 0, v___x_1743_);
lean_ctor_set(v_reuseFailAlloc_1746_, 1, v_defaultAction_1728_);
lean_ctor_set(v_reuseFailAlloc_1746_, 2, v_actions_1729_);
lean_ctor_set(v_reuseFailAlloc_1746_, 3, v___f_1739_);
lean_ctor_set(v_reuseFailAlloc_1746_, 4, v___f_1740_);
lean_ctor_set(v_reuseFailAlloc_1746_, 5, v_queryCount_1732_);
lean_ctor_set(v_reuseFailAlloc_1746_, 6, v_queryPrice_1733_);
lean_ctor_set(v_reuseFailAlloc_1746_, 7, v_replyCount_1734_);
lean_ctor_set(v_reuseFailAlloc_1746_, 8, v___f_1741_);
v___x_1745_ = v_reuseFailAlloc_1746_;
goto v_reusejp_1744_;
}
v_reusejp_1744_:
{
return v___x_1745_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_rowModel(lean_object* v_A_1749_, lean_object* v_S_1750_, lean_object* v_G_1751_, lean_object* v_m_1752_, lean_object* v_ws_1753_){
_start:
{
lean_object* v___x_1754_; 
v___x_1754_ = lp_agiBlueprint_F4Grounding_History_rowModel___redArg(v_m_1752_, v_ws_1753_);
return v___x_1754_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeStep___redArg(lean_object* v_inst_1755_, lean_object* v_inst_1756_, lean_object* v_r_1757_, lean_object* v_b_1758_){
_start:
{
lean_object* v___x_1759_; uint8_t v___x_1760_; 
lean_inc_ref(v_r_1757_);
lean_inc_ref(v_inst_1755_);
v___x_1759_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_current___redArg(v_inst_1755_, v_r_1757_);
v___x_1760_ = l_List_isEmpty___redArg(v___x_1759_);
if (v___x_1760_ == 0)
{
lean_object* v_model_1761_; lean_object* v_packet_1762_; lean_object* v_tape_1763_; lean_object* v_propose_1764_; lean_object* v_m_1765_; lean_object* v___x_1766_; lean_object* v___x_1767_; lean_object* v___x_1768_; 
v_model_1761_ = lean_ctor_get(v_r_1757_, 5);
lean_inc_ref(v_model_1761_);
v_packet_1762_ = lean_ctor_get(v_r_1757_, 6);
lean_inc_ref(v_packet_1762_);
v_tape_1763_ = lean_ctor_get(v_r_1757_, 8);
lean_inc_ref(v_tape_1763_);
v_propose_1764_ = lean_ctor_get(v_r_1757_, 9);
lean_inc_ref(v_propose_1764_);
lean_dec_ref(v_r_1757_);
v_m_1765_ = lp_agiBlueprint_F4Grounding_History_rowModel___redArg(v_model_1761_, v___x_1759_);
lean_inc(v_b_1758_);
v___x_1766_ = lean_apply_1(v_propose_1764_, v_b_1758_);
lean_inc_ref(v_m_1765_);
v___x_1767_ = lp_agiBlueprint_F4Grounding_Adaptive_selected___redArg(v_m_1765_, v_inst_1755_, v_inst_1756_, v_packet_1762_, v_b_1758_, v___x_1766_);
v___x_1768_ = lp_agiBlueprint_F4Grounding_Adaptive_execute___redArg(v_m_1765_, v___x_1767_, v_tape_1763_);
return v___x_1768_;
}
else
{
lean_object* v_model_1769_; lean_object* v_packet_1770_; lean_object* v_tape_1771_; lean_object* v___x_1772_; 
lean_dec(v___x_1759_);
lean_dec_ref(v_inst_1756_);
v_model_1769_ = lean_ctor_get(v_r_1757_, 5);
lean_inc_ref(v_model_1769_);
v_packet_1770_ = lean_ctor_get(v_r_1757_, 6);
lean_inc_ref(v_packet_1770_);
v_tape_1771_ = lean_ctor_get(v_r_1757_, 8);
lean_inc_ref(v_tape_1771_);
lean_dec_ref(v_r_1757_);
v___x_1772_ = lp_agiBlueprint_F4Grounding_runStep___redArg(v_inst_1755_, v_model_1769_, v_packet_1770_, v_b_1758_, v_tape_1771_);
lean_dec(v_b_1758_);
return v___x_1772_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeStep(lean_object* v_A_1773_, lean_object* v_S_1774_, lean_object* v_G_1775_, lean_object* v_inst_1776_, lean_object* v_inst_1777_, lean_object* v_r_1778_, lean_object* v_b_1779_){
_start:
{
lean_object* v___x_1780_; 
v___x_1780_ = lp_agiBlueprint_F4Grounding_History_nativeStep___redArg(v_inst_1776_, v_inst_1777_, v_r_1778_, v_b_1779_);
return v___x_1780_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeEpisode___redArg(lean_object* v_inst_1781_, lean_object* v_inst_1782_, lean_object* v_x_1783_, lean_object* v_x_1784_){
_start:
{
if (lean_obj_tag(v_x_1784_) == 0)
{
lean_object* v___x_1785_; 
lean_dec(v_x_1783_);
lean_dec_ref(v_inst_1782_);
lean_dec_ref(v_inst_1781_);
v___x_1785_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_episode___redArg___closed__0));
return v___x_1785_;
}
else
{
lean_object* v_head_1786_; lean_object* v_model_1787_; lean_object* v_packet_1788_; lean_object* v_tail_1789_; lean_object* v_world_1790_; lean_object* v_regret_1791_; lean_object* v_goal_1792_; lean_object* v_o_1793_; lean_object* v_action_1794_; lean_object* v_spend_1795_; lean_object* v___x_1796_; lean_object* v_next_1797_; lean_object* v_loss_1798_; lean_object* v_spend_1799_; lean_object* v_regret_1800_; lean_object* v_certificate_1801_; lean_object* v___x_1803_; uint8_t v_isShared_1804_; uint8_t v_isSharedCheck_1815_; 
v_head_1786_ = lean_ctor_get(v_x_1784_, 0);
lean_inc_n(v_head_1786_, 2);
v_model_1787_ = lean_ctor_get(v_head_1786_, 5);
v_packet_1788_ = lean_ctor_get(v_head_1786_, 6);
v_tail_1789_ = lean_ctor_get(v_x_1784_, 1);
lean_inc(v_tail_1789_);
lean_dec_ref_known(v_x_1784_, 2);
v_world_1790_ = lean_ctor_get(v_head_1786_, 7);
v_regret_1791_ = lean_ctor_get(v_model_1787_, 4);
v_goal_1792_ = lean_ctor_get(v_packet_1788_, 1);
lean_inc(v_x_1783_);
lean_inc_ref(v_inst_1782_);
lean_inc_ref_n(v_inst_1781_, 2);
v_o_1793_ = lp_agiBlueprint_F4Grounding_History_nativeStep___redArg(v_inst_1781_, v_inst_1782_, v_head_1786_, v_x_1783_);
v_action_1794_ = lean_ctor_get(v_o_1793_, 0);
lean_inc(v_action_1794_);
v_spend_1795_ = lean_ctor_get(v_o_1793_, 2);
lean_inc(v_spend_1795_);
lean_dec_ref(v_o_1793_);
v___x_1796_ = lean_nat_sub(v_x_1783_, v_spend_1795_);
v_next_1797_ = lp_agiBlueprint_F4Grounding_History_nativeEpisode___redArg(v_inst_1781_, v_inst_1782_, v___x_1796_, v_tail_1789_);
v_loss_1798_ = lean_ctor_get(v_next_1797_, 0);
v_spend_1799_ = lean_ctor_get(v_next_1797_, 1);
v_regret_1800_ = lean_ctor_get(v_next_1797_, 2);
v_certificate_1801_ = lean_ctor_get(v_next_1797_, 3);
v_isSharedCheck_1815_ = !lean_is_exclusive(v_next_1797_);
if (v_isSharedCheck_1815_ == 0)
{
v___x_1803_ = v_next_1797_;
v_isShared_1804_ = v_isSharedCheck_1815_;
goto v_resetjp_1802_;
}
else
{
lean_inc(v_certificate_1801_);
lean_inc(v_regret_1800_);
lean_inc(v_spend_1799_);
lean_inc(v_loss_1798_);
lean_dec(v_next_1797_);
v___x_1803_ = lean_box(0);
v_isShared_1804_ = v_isSharedCheck_1815_;
goto v_resetjp_1802_;
}
v_resetjp_1802_:
{
lean_object* v_loss_1805_; lean_object* v___x_1806_; lean_object* v___x_1807_; lean_object* v___x_1808_; lean_object* v___x_1809_; lean_object* v___x_1810_; lean_object* v___x_1811_; lean_object* v___x_1813_; 
lean_inc_ref(v_regret_1791_);
lean_inc(v_goal_1792_);
lean_inc(v_world_1790_);
v_loss_1805_ = lean_apply_3(v_regret_1791_, v_world_1790_, v_goal_1792_, v_action_1794_);
v___x_1806_ = lean_nat_add(v_loss_1805_, v_spend_1795_);
v___x_1807_ = lean_nat_add(v___x_1806_, v_loss_1798_);
lean_dec(v_loss_1798_);
lean_dec(v___x_1806_);
v___x_1808_ = lean_nat_add(v_spend_1795_, v_spend_1799_);
lean_dec(v_spend_1799_);
lean_dec(v_spend_1795_);
v___x_1809_ = lean_nat_add(v_loss_1805_, v_regret_1800_);
lean_dec(v_regret_1800_);
lean_dec(v_loss_1805_);
v___x_1810_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_certificate___redArg(v_inst_1781_, v_head_1786_, v_x_1783_);
lean_dec(v_x_1783_);
v___x_1811_ = lean_nat_add(v___x_1810_, v_certificate_1801_);
lean_dec(v_certificate_1801_);
lean_dec(v___x_1810_);
if (v_isShared_1804_ == 0)
{
lean_ctor_set(v___x_1803_, 3, v___x_1811_);
lean_ctor_set(v___x_1803_, 2, v___x_1809_);
lean_ctor_set(v___x_1803_, 1, v___x_1808_);
lean_ctor_set(v___x_1803_, 0, v___x_1807_);
v___x_1813_ = v___x_1803_;
goto v_reusejp_1812_;
}
else
{
lean_object* v_reuseFailAlloc_1814_; 
v_reuseFailAlloc_1814_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_1814_, 0, v___x_1807_);
lean_ctor_set(v_reuseFailAlloc_1814_, 1, v___x_1808_);
lean_ctor_set(v_reuseFailAlloc_1814_, 2, v___x_1809_);
lean_ctor_set(v_reuseFailAlloc_1814_, 3, v___x_1811_);
v___x_1813_ = v_reuseFailAlloc_1814_;
goto v_reusejp_1812_;
}
v_reusejp_1812_:
{
return v___x_1813_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeEpisode(lean_object* v_A_1816_, lean_object* v_S_1817_, lean_object* v_G_1818_, lean_object* v_inst_1819_, lean_object* v_inst_1820_, lean_object* v_x_1821_, lean_object* v_x_1822_){
_start:
{
lean_object* v___x_1823_; 
v___x_1823_ = lp_agiBlueprint_F4Grounding_History_nativeEpisode___redArg(v_inst_1819_, v_inst_1820_, v_x_1821_, v_x_1822_);
return v___x_1823_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__0(lean_object* v_w_1824_, lean_object* v_x_1825_, lean_object* v_i_1826_){
_start:
{
lean_object* v___x_1827_; 
v___x_1827_ = lp_agiBlueprint_F4Grounding_History_contact(v_w_1824_, v_i_1826_);
return v___x_1827_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__0___boxed(lean_object* v_w_1828_, lean_object* v_x_1829_, lean_object* v_i_1830_){
_start:
{
lean_object* v_res_1831_; 
v_res_1831_ = lp_agiBlueprint_F4Grounding_History_small___lam__0(v_w_1828_, v_x_1829_, v_i_1830_);
lean_dec(v_i_1830_);
lean_dec(v_x_1829_);
lean_dec(v_w_1828_);
return v_res_1831_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__1(lean_object* v_w_1832_, lean_object* v_x_1833_, uint8_t v_a_1834_){
_start:
{
lean_object* v___x_1835_; uint8_t v___x_1836_; 
v___x_1835_ = lean_unsigned_to_nat(0u);
v___x_1836_ = l_Nat_testBit(v_w_1832_, v___x_1835_);
if (v_a_1834_ == 0)
{
if (v___x_1836_ == 0)
{
return v___x_1835_;
}
else
{
lean_object* v___x_1837_; 
v___x_1837_ = lean_unsigned_to_nat(9u);
return v___x_1837_;
}
}
else
{
if (v___x_1836_ == 0)
{
lean_object* v___x_1838_; 
v___x_1838_ = lean_unsigned_to_nat(9u);
return v___x_1838_;
}
else
{
return v___x_1835_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__1___boxed(lean_object* v_w_1839_, lean_object* v_x_1840_, lean_object* v_a_1841_){
_start:
{
uint8_t v_a_boxed_1842_; lean_object* v_res_1843_; 
v_a_boxed_1842_ = lean_unbox(v_a_1841_);
v_res_1843_ = lp_agiBlueprint_F4Grounding_History_small___lam__1(v_w_1839_, v_x_1840_, v_a_boxed_1842_);
lean_dec(v_w_1839_);
return v_res_1843_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__2(lean_object* v_x_1844_){
_start:
{
lean_object* v___x_1845_; 
v___x_1845_ = lean_unsigned_to_nat(1u);
return v___x_1845_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__2___boxed(lean_object* v_x_1846_){
_start:
{
lean_object* v_res_1847_; 
v_res_1847_ = lp_agiBlueprint_F4Grounding_History_small___lam__2(v_x_1846_);
lean_dec(v_x_1846_);
return v_res_1847_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_small___lam__3___closed__0(void){
_start:
{
lean_object* v___x_1848_; lean_object* v___x_1849_; lean_object* v___x_1850_; 
v___x_1848_ = lean_unsigned_to_nat(2u);
v___x_1849_ = lean_unsigned_to_nat(0u);
v___x_1850_ = lean_nat_mod(v___x_1849_, v___x_1848_);
return v___x_1850_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__3(lean_object* v___x_1851_, lean_object* v_w_1852_, lean_object* v_q_1853_){
_start:
{
lean_object* v___x_1854_; uint8_t v___x_1855_; 
v___x_1854_ = lp_agiBlueprint_F4Grounding_History_contact(v_w_1852_, v_q_1853_);
v___x_1855_ = lean_nat_dec_eq(v___x_1854_, v___x_1851_);
lean_dec(v___x_1854_);
if (v___x_1855_ == 0)
{
lean_object* v___x_1856_; 
v___x_1856_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_small___lam__3___closed__0, &lp_agiBlueprint_F4Grounding_History_small___lam__3___closed__0_once, _init_lp_agiBlueprint_F4Grounding_History_small___lam__3___closed__0);
return v___x_1856_;
}
else
{
lean_object* v___x_1857_; lean_object* v___x_1858_; 
v___x_1857_ = lean_unsigned_to_nat(2u);
v___x_1858_ = lean_nat_mod(v___x_1851_, v___x_1857_);
return v___x_1858_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_small___lam__3___boxed(lean_object* v___x_1859_, lean_object* v_w_1860_, lean_object* v_q_1861_){
_start:
{
lean_object* v_res_1862_; 
v_res_1862_ = lp_agiBlueprint_F4Grounding_History_small___lam__3(v___x_1859_, v_w_1860_, v_q_1861_);
lean_dec(v_q_1861_);
lean_dec(v_w_1860_);
lean_dec(v___x_1859_);
return v_res_1862_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_small___closed__5(void){
_start:
{
lean_object* v___f_1872_; lean_object* v___x_1873_; lean_object* v___f_1874_; lean_object* v___x_1875_; lean_object* v___f_1876_; lean_object* v___f_1877_; lean_object* v___x_1878_; uint8_t v___x_1879_; lean_object* v___x_1880_; lean_object* v___x_1881_; lean_object* v___x_1882_; 
v___f_1872_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_small___closed__4));
v___x_1873_ = lean_unsigned_to_nat(1u);
v___f_1874_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_small___closed__2));
v___x_1875_ = lean_unsigned_to_nat(4u);
v___f_1876_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_small___closed__1));
v___f_1877_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_small___closed__0));
v___x_1878_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_History_small___closed__3));
v___x_1879_ = 0;
v___x_1880_ = lp_agiBlueprint_F4Grounding_History_catalog;
v___x_1881_ = lean_box(v___x_1879_);
v___x_1882_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v___x_1882_, 0, v___x_1880_);
lean_ctor_set(v___x_1882_, 1, v___x_1881_);
lean_ctor_set(v___x_1882_, 2, v___x_1878_);
lean_ctor_set(v___x_1882_, 3, v___f_1877_);
lean_ctor_set(v___x_1882_, 4, v___f_1876_);
lean_ctor_set(v___x_1882_, 5, v___x_1875_);
lean_ctor_set(v___x_1882_, 6, v___f_1874_);
lean_ctor_set(v___x_1882_, 7, v___x_1873_);
lean_ctor_set(v___x_1882_, 8, v___f_1872_);
return v___x_1882_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_History_small(void){
_start:
{
lean_object* v___x_1883_; 
v___x_1883_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_History_small___closed__5, &lp_agiBlueprint_F4Grounding_History_small___closed__5_once, _init_lp_agiBlueprint_F4Grounding_History_small___closed__5);
return v___x_1883_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeChecks___redArg(lean_object* v_inst_1909_, lean_object* v_inst_1910_, lean_object* v_r_1911_, lean_object* v_b_1912_){
_start:
{
lean_object* v___x_1913_; uint8_t v___x_1914_; 
lean_inc_ref(v_r_1911_);
lean_inc_ref(v_inst_1909_);
v___x_1913_ = lp_agiBlueprint_F4Grounding_History_HistoryRound_current___redArg(v_inst_1909_, v_r_1911_);
v___x_1914_ = l_List_isEmpty___redArg(v___x_1913_);
if (v___x_1914_ == 0)
{
lean_object* v_model_1915_; lean_object* v_packet_1916_; lean_object* v_tape_1917_; lean_object* v_propose_1918_; lean_object* v_m_1919_; lean_object* v___x_1920_; lean_object* v___x_1921_; lean_object* v___x_1922_; 
v_model_1915_ = lean_ctor_get(v_r_1911_, 5);
lean_inc_ref(v_model_1915_);
v_packet_1916_ = lean_ctor_get(v_r_1911_, 6);
lean_inc_ref(v_packet_1916_);
v_tape_1917_ = lean_ctor_get(v_r_1911_, 8);
lean_inc_ref(v_tape_1917_);
v_propose_1918_ = lean_ctor_get(v_r_1911_, 9);
lean_inc_ref(v_propose_1918_);
lean_dec_ref(v_r_1911_);
v_m_1919_ = lp_agiBlueprint_F4Grounding_History_rowModel___redArg(v_model_1915_, v___x_1913_);
lean_inc(v_b_1912_);
v___x_1920_ = lean_apply_1(v_propose_1918_, v_b_1912_);
lean_inc_ref(v_m_1919_);
v___x_1921_ = lp_agiBlueprint_F4Grounding_Adaptive_selected___redArg(v_m_1919_, v_inst_1909_, v_inst_1910_, v_packet_1916_, v_b_1912_, v___x_1920_);
v___x_1922_ = lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(v_m_1919_, v___x_1921_, v_tape_1917_);
return v___x_1922_;
}
else
{
lean_object* v_model_1923_; lean_object* v_packet_1924_; lean_object* v_tape_1925_; lean_object* v___x_1926_; lean_object* v___x_1927_; 
lean_dec(v___x_1913_);
lean_dec_ref(v_inst_1910_);
v_model_1923_ = lean_ctor_get(v_r_1911_, 5);
lean_inc_ref_n(v_model_1923_, 2);
v_packet_1924_ = lean_ctor_get(v_r_1911_, 6);
lean_inc_ref(v_packet_1924_);
v_tape_1925_ = lean_ctor_get(v_r_1911_, 8);
lean_inc_ref(v_tape_1925_);
lean_dec_ref(v_r_1911_);
v___x_1926_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg(v_model_1923_, v_inst_1909_, v_packet_1924_, v_b_1912_);
lean_dec(v_b_1912_);
v___x_1927_ = lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(v_model_1923_, v___x_1926_, v_tape_1925_);
return v___x_1927_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_History_nativeChecks(lean_object* v_A_1928_, lean_object* v_S_1929_, lean_object* v_G_1930_, lean_object* v_inst_1931_, lean_object* v_inst_1932_, lean_object* v_r_1933_, lean_object* v_b_1934_){
_start:
{
lean_object* v___x_1935_; 
v___x_1935_ = lp_agiBlueprint_F4Grounding_History_nativeChecks___redArg(v_inst_1931_, v_inst_1932_, v_r_1933_, v_b_1934_);
return v___x_1935_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(lean_object* v_val_1936_, lean_object* v_val_1937_){
_start:
{
lean_object* v_getLine_1939_; lean_object* v___x_1940_; 
v_getLine_1939_ = lean_ctor_get(v_val_1936_, 3);
lean_inc_ref(v_getLine_1939_);
v___x_1940_ = lean_apply_1(v_getLine_1939_, lean_box(0));
if (lean_obj_tag(v___x_1940_) == 0)
{
lean_object* v_a_1941_; lean_object* v___x_1943_; uint8_t v_isShared_1944_; uint8_t v_isSharedCheck_1972_; 
v_a_1941_ = lean_ctor_get(v___x_1940_, 0);
v_isSharedCheck_1972_ = !lean_is_exclusive(v___x_1940_);
if (v_isSharedCheck_1972_ == 0)
{
v___x_1943_ = v___x_1940_;
v_isShared_1944_ = v_isSharedCheck_1972_;
goto v_resetjp_1942_;
}
else
{
lean_inc(v_a_1941_);
lean_dec(v___x_1940_);
v___x_1943_ = lean_box(0);
v_isShared_1944_ = v_isSharedCheck_1972_;
goto v_resetjp_1942_;
}
v_resetjp_1942_:
{
lean_object* v___y_1946_; lean_object* v___x_1964_; lean_object* v___x_1965_; uint8_t v___x_1966_; 
v___x_1964_ = lean_string_utf8_byte_size(v_a_1941_);
v___x_1965_ = lean_unsigned_to_nat(0u);
v___x_1966_ = lean_nat_dec_eq(v___x_1964_, v___x_1965_);
if (v___x_1966_ == 0)
{
lean_object* v___x_1967_; 
v___x_1967_ = l_Lean_Json_parse(v_a_1941_);
if (lean_obj_tag(v___x_1967_) == 0)
{
v___y_1946_ = v___x_1967_;
goto v___jp_1945_;
}
else
{
lean_object* v_a_1968_; lean_object* v___x_1969_; 
v_a_1968_ = lean_ctor_get(v___x_1967_, 0);
lean_inc(v_a_1968_);
lean_dec_ref_known(v___x_1967_, 1);
v___x_1969_ = lp_agiBlueprint_F4Grounding_History_evaluate(v_a_1968_);
v___y_1946_ = v___x_1969_;
goto v___jp_1945_;
}
}
else
{
lean_object* v___x_1970_; lean_object* v___x_1971_; 
lean_del_object(v___x_1943_);
lean_dec(v_a_1941_);
lean_dec_ref(v_val_1937_);
lean_dec_ref(v_val_1936_);
v___x_1970_ = lean_box(0);
v___x_1971_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1971_, 0, v___x_1970_);
return v___x_1971_;
}
v___jp_1945_:
{
if (lean_obj_tag(v___y_1946_) == 0)
{
lean_object* v_a_1947_; lean_object* v___x_1949_; uint8_t v_isShared_1950_; uint8_t v_isSharedCheck_1957_; 
lean_dec_ref(v_val_1937_);
lean_dec_ref(v_val_1936_);
v_a_1947_ = lean_ctor_get(v___y_1946_, 0);
v_isSharedCheck_1957_ = !lean_is_exclusive(v___y_1946_);
if (v_isSharedCheck_1957_ == 0)
{
v___x_1949_ = v___y_1946_;
v_isShared_1950_ = v_isSharedCheck_1957_;
goto v_resetjp_1948_;
}
else
{
lean_inc(v_a_1947_);
lean_dec(v___y_1946_);
v___x_1949_ = lean_box(0);
v_isShared_1950_ = v_isSharedCheck_1957_;
goto v_resetjp_1948_;
}
v_resetjp_1948_:
{
lean_object* v___x_1952_; 
if (v_isShared_1950_ == 0)
{
lean_ctor_set_tag(v___x_1949_, 18);
v___x_1952_ = v___x_1949_;
goto v_reusejp_1951_;
}
else
{
lean_object* v_reuseFailAlloc_1956_; 
v_reuseFailAlloc_1956_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1956_, 0, v_a_1947_);
v___x_1952_ = v_reuseFailAlloc_1956_;
goto v_reusejp_1951_;
}
v_reusejp_1951_:
{
lean_object* v___x_1954_; 
if (v_isShared_1944_ == 0)
{
lean_ctor_set_tag(v___x_1943_, 1);
lean_ctor_set(v___x_1943_, 0, v___x_1952_);
v___x_1954_ = v___x_1943_;
goto v_reusejp_1953_;
}
else
{
lean_object* v_reuseFailAlloc_1955_; 
v_reuseFailAlloc_1955_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1955_, 0, v___x_1952_);
v___x_1954_ = v_reuseFailAlloc_1955_;
goto v_reusejp_1953_;
}
v_reusejp_1953_:
{
return v___x_1954_;
}
}
}
}
else
{
lean_object* v_a_1958_; lean_object* v___x_1959_; lean_object* v___x_1960_; 
lean_del_object(v___x_1943_);
v_a_1958_ = lean_ctor_get(v___y_1946_, 0);
lean_inc(v_a_1958_);
lean_dec_ref_known(v___y_1946_, 1);
v___x_1959_ = l_Lean_Json_compress(v_a_1958_);
lean_inc_ref(v_val_1937_);
v___x_1960_ = l_IO_FS_Stream_putStrLn(v_val_1937_, v___x_1959_);
if (lean_obj_tag(v___x_1960_) == 0)
{
lean_object* v_flush_1961_; lean_object* v___x_1962_; 
lean_dec_ref_known(v___x_1960_, 1);
v_flush_1961_ = lean_ctor_get(v_val_1937_, 0);
lean_inc_ref(v_flush_1961_);
v___x_1962_ = lean_apply_1(v_flush_1961_, lean_box(0));
if (lean_obj_tag(v___x_1962_) == 0)
{
lean_dec_ref_known(v___x_1962_, 1);
goto _start;
}
else
{
lean_dec_ref(v_val_1937_);
lean_dec_ref(v_val_1936_);
return v___x_1962_;
}
}
else
{
lean_dec_ref(v_val_1937_);
lean_dec_ref(v_val_1936_);
return v___x_1960_;
}
}
}
}
}
else
{
lean_object* v_a_1973_; lean_object* v___x_1975_; uint8_t v_isShared_1976_; uint8_t v_isSharedCheck_1980_; 
lean_dec_ref(v_val_1937_);
lean_dec_ref(v_val_1936_);
v_a_1973_ = lean_ctor_get(v___x_1940_, 0);
v_isSharedCheck_1980_ = !lean_is_exclusive(v___x_1940_);
if (v_isSharedCheck_1980_ == 0)
{
v___x_1975_ = v___x_1940_;
v_isShared_1976_ = v_isSharedCheck_1980_;
goto v_resetjp_1974_;
}
else
{
lean_inc(v_a_1973_);
lean_dec(v___x_1940_);
v___x_1975_ = lean_box(0);
v_isShared_1976_ = v_isSharedCheck_1980_;
goto v_resetjp_1974_;
}
v_resetjp_1974_:
{
lean_object* v___x_1978_; 
if (v_isShared_1976_ == 0)
{
v___x_1978_ = v___x_1975_;
goto v_reusejp_1977_;
}
else
{
lean_object* v_reuseFailAlloc_1979_; 
v_reuseFailAlloc_1979_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1979_, 0, v_a_1973_);
v___x_1978_ = v_reuseFailAlloc_1979_;
goto v_reusejp_1977_;
}
v_reusejp_1977_:
{
return v___x_1978_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___boxed(lean_object* v_val_1981_, lean_object* v_val_1982_, lean_object* v___y_1983_){
_start:
{
lean_object* v_res_1984_; 
v_res_1984_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(v_val_1981_, v_val_1982_);
return v_res_1984_;
}
}
LEAN_EXPORT lean_object* _lean_main(){
_start:
{
lean_object* v___x_1986_; lean_object* v___x_1987_; lean_object* v___x_1988_; 
v___x_1986_ = lean_get_stdin();
v___x_1987_ = lean_get_stdout();
v___x_1988_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(v___x_1986_, v___x_1987_);
if (lean_obj_tag(v___x_1988_) == 0)
{
lean_object* v___x_1990_; uint8_t v_isShared_1991_; uint8_t v_isSharedCheck_1996_; 
v_isSharedCheck_1996_ = !lean_is_exclusive(v___x_1988_);
if (v_isSharedCheck_1996_ == 0)
{
lean_object* v_unused_1997_; 
v_unused_1997_ = lean_ctor_get(v___x_1988_, 0);
lean_dec(v_unused_1997_);
v___x_1990_ = v___x_1988_;
v_isShared_1991_ = v_isSharedCheck_1996_;
goto v_resetjp_1989_;
}
else
{
lean_dec(v___x_1988_);
v___x_1990_ = lean_box(0);
v_isShared_1991_ = v_isSharedCheck_1996_;
goto v_resetjp_1989_;
}
v_resetjp_1989_:
{
lean_object* v___x_1992_; lean_object* v___x_1994_; 
v___x_1992_ = lean_box(0);
if (v_isShared_1991_ == 0)
{
lean_ctor_set(v___x_1990_, 0, v___x_1992_);
v___x_1994_ = v___x_1990_;
goto v_reusejp_1993_;
}
else
{
lean_object* v_reuseFailAlloc_1995_; 
v_reuseFailAlloc_1995_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1995_, 0, v___x_1992_);
v___x_1994_ = v_reuseFailAlloc_1995_;
goto v_reusejp_1993_;
}
v_reusejp_1993_:
{
return v___x_1994_;
}
}
}
else
{
return v___x_1988_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object* v_a_1998_){
_start:
{
lean_object* v_res_1999_; 
v_res_1999_ = _lean_main();
return v_res_1999_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0(lean_object* v_val_2000_, lean_object* v_val_2001_, lean_object* v_inst_2002_, lean_object* v_a_2003_){
_start:
{
lean_object* v___x_2005_; 
v___x_2005_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(v_val_2000_, v_val_2001_);
return v___x_2005_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___boxed(lean_object* v_val_2006_, lean_object* v_val_2007_, lean_object* v_inst_2008_, lean_object* v_a_2009_, lean_object* v___y_2010_){
_start:
{
lean_object* v_res_2011_; 
v_res_2011_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0(v_val_2006_, v_val_2007_, v_inst_2008_, v_a_2009_);
return v_res_2011_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F4Tree(uint8_t builtin);
lean_object* initialize_Lean_Data_Json(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F4History(uint8_t builtin) {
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
lp_agiBlueprint_F4Grounding_History_catalog = _init_lp_agiBlueprint_F4Grounding_History_catalog();
lean_mark_persistent(lp_agiBlueprint_F4Grounding_History_catalog);
lp_agiBlueprint_F4Grounding_History_small = _init_lp_agiBlueprint_F4Grounding_History_small();
lean_mark_persistent(lp_agiBlueprint_F4Grounding_History_small);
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
  res = initialize_agiBlueprint_F4History(1 /* builtin */);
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
