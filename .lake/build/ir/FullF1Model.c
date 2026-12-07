// Lean compiler output
// Module: FullF1Model
// Imports: public import Init public meta import Init public import Target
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
lean_object* lean_nat_to_int(lean_object*);
lean_object* l_Bool_repr___redArg(uint8_t);
lean_object* l_Repr_addAppParen(lean_object*, lean_object*);
lean_object* lean_string_length(lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l___private_Init_Data_List_Impl_0__List_zipWithTR_go___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_replicateTR___redArg(lean_object*, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* l_Std_Format_joinSep___at___00Array_repr___at___00Std_Time_TimeZone_TZif_instReprTZifV1_repr_spec__5_spec__10(lean_object*, lean_object*);
lean_object* l_Std_Format_fill(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_Std_Format_joinSep___at___00Prod_repr___at___00Array_repr___at___00Std_Http_Protocol_H1_Reader_instReprBodyState_repr_spec__0_spec__0_spec__2(lean_object*, lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
uint8_t lean_int_dec_eq(lean_object*, lean_object*);
uint8_t l_Option_instDecidableEq___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_nat_div(lean_object*, lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_List_foldl___at___00Array_appendList_spec__0___redArg(lean_object*, lean_object*);
uint8_t l_instDecidableEqList___redArg(lean_object*, lean_object*, lean_object*);
uint8_t l_instDecidableEqProd___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FrontierBlueprint_runOnline___redArg(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "{ "};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__0_value;
static const lean_string_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "left"};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__1_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__2 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__2_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__3 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__3_value;
static const lean_string_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = " := "};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__4 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__4_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__5 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__3_value),((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__5_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__6 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__6_value;
static lean_once_cell_t lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__7;
static const lean_string_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ","};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__8 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__8_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__8_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__9 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__9_value;
static const lean_string_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "right"};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__10 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__10_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__10_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__11 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__11_value;
static lean_once_cell_t lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12;
static const lean_string_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = " }"};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__13 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__13_value;
static lean_once_cell_t lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__14_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__14;
static lean_once_cell_t lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__0_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__16 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__16_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__13_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__17 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__17_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_FullF1_instReprHeads___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullF1_instReprHeads_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullF1_instReprHeads___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instReprHeads = (const lean_object*)&lp_agiBlueprint_FullF1_instReprHeads___closed__0_value;
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqHeads_decEq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqHeads_decEq___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqHeads(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqHeads___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullF1_instInhabitedHeads_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_agiBlueprint_FullF1_instInhabitedHeads_default___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedHeads_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instInhabitedHeads_default = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedHeads_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instInhabitedHeads = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedHeads_default___closed__0_value;
static const lean_string_object lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "inputs"};
static const lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__0_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__1_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__2 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__2_value),((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__5_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__3 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__3_value;
static lean_once_cell_t lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__4;
static const lean_string_object lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "subscribe"};
static const lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__5 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__5_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__6 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__6_value;
static lean_once_cell_t lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__7;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprAction_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_FullF1_instReprAction___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullF1_instReprAction_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullF1_instReprAction___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprAction___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instReprAction = (const lean_object*)&lp_agiBlueprint_FullF1_instReprAction___closed__0_value;
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqAction_decEq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqAction_decEq___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqAction(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqAction___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullF1_instInhabitedAction_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 8, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instInhabitedHeads_default___closed__0_value),LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_agiBlueprint_FullF1_instInhabitedAction_default___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedAction_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instInhabitedAction_default = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedAction_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instInhabitedAction = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedAction_default___closed__0_value;
static const lean_string_object lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "none"};
static const lean_object* lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__0 = (const lean_object*)&lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__0_value)}};
static const lean_object* lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__1 = (const lean_object*)&lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__1_value;
static const lean_string_object lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "some "};
static const lean_object* lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__2 = (const lean_object*)&lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__2_value)}};
static const lean_object* lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__3 = (const lean_object*)&lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__3_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprFeedback_repr___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprFeedback_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprFeedback_repr___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_FullF1_instReprFeedback___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullF1_instReprFeedback_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullF1_instReprFeedback___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprFeedback___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instReprFeedback = (const lean_object*)&lp_agiBlueprint_FullF1_instReprFeedback___closed__0_value;
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___lam__0(uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___lam__0___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___lam__0___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___closed__0_value;
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqFeedback(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqFeedback___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullF1_instInhabitedFeedback_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_FullF1_instInhabitedFeedback_default___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedFeedback_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instInhabitedFeedback_default = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedFeedback_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instInhabitedFeedback = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedFeedback_default___closed__0_value;
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_effect(uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_effect___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_oneError(uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_oneError___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_loss(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_loss___boxed(lean_object*, lean_object*);
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_silent = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedFeedback_default___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_closed___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_closed___lam__0___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_closed___lam__1(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_closed___lam__1___boxed(lean_object*);
static const lean_closure_object lp_agiBlueprint_FullF1_closed___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullF1_closed___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullF1_closed___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_closed___closed__0_value;
static const lean_closure_object lp_agiBlueprint_FullF1_closed___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullF1_closed___lam__1___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullF1_closed___closed__1 = (const lean_object*)&lp_agiBlueprint_FullF1_closed___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_closed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_calibration(uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_calibration___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer___lam__0(lean_object*, uint8_t, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer___lam__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer___lam__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer(lean_object*, lean_object*, uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "[]"};
static const lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__0_value)}};
static const lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__1_value;
static const lean_string_object lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "["};
static const lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__2 = (const lean_object*)&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__9_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__3 = (const lean_object*)&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__3_value;
static const lean_string_object lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "]"};
static const lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__4 = (const lean_object*)&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__4_value;
static lean_once_cell_t lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__5;
static lean_once_cell_t lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__6;
static const lean_ctor_object lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__2_value)}};
static const lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__7 = (const lean_object*)&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__7_value;
static const lean_ctor_object lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__4_value)}};
static const lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__8 = (const lean_object*)&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__8_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg(lean_object*);
static const lean_string_object lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "("};
static const lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__0_value;
static const lean_string_object lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ")"};
static const lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__1_value;
static lean_once_cell_t lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__2;
static lean_once_cell_t lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__3;
static const lean_ctor_object lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__0_value)}};
static const lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__4 = (const lean_object*)&lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__1_value)}};
static const lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__5 = (const lean_object*)&lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__5_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg(lean_object*);
static const lean_string_object lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "truth"};
static const lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__0_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__1_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__2 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__2_value),((lean_object*)&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__5_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__3 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__3_value;
static const lean_string_object lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "masks"};
static const lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__4 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__4_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__5 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__5_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_FullF1_instReprEpoch___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullF1_instReprEpoch_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullF1_instReprEpoch___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instReprEpoch = (const lean_object*)&lp_agiBlueprint_FullF1_instReprEpoch___closed__0_value;
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__0(uint8_t, uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqEpoch(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqEpoch___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullF1_instInhabitedEpoch_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_FullF1_instInhabitedEpoch_default___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedEpoch_default___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_instInhabitedEpoch_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instInhabitedHeads_default___closed__0_value),((lean_object*)&lp_agiBlueprint_FullF1_instInhabitedEpoch_default___closed__0_value)}};
static const lean_object* lp_agiBlueprint_FullF1_instInhabitedEpoch_default___closed__1 = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedEpoch_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instInhabitedEpoch_default = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedEpoch_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_instInhabitedEpoch = (const lean_object*)&lp_agiBlueprint_FullF1_instInhabitedEpoch_default___closed__1_value;
static const lean_array_object lp_agiBlueprint_FullF1_offers___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_FullF1_offers___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_offers___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offers(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_epochRounds(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_rounds_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_rounds(lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_agiBlueprint_FullF1_pack___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_pack___closed__0;
static lean_once_cell_t lp_agiBlueprint_FullF1_pack___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_pack___closed__1;
static lean_once_cell_t lp_agiBlueprint_FullF1_pack___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_pack___closed__2;
static lean_once_cell_t lp_agiBlueprint_FullF1_pack___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_pack___closed__3;
static lean_once_cell_t lp_agiBlueprint_FullF1_pack___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_pack___closed__4;
static lean_once_cell_t lp_agiBlueprint_FullF1_pack___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_pack___closed__5;
static lean_once_cell_t lp_agiBlueprint_FullF1_pack___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_pack___closed__6;
static lean_once_cell_t lp_agiBlueprint_FullF1_pack___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_pack___closed__7;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_pack(lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_pack___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullF1_unpack___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(1, 1, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_agiBlueprint_FullF1_unpack___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_unpack___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_unpack___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_unpack___closed__0_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_FullF1_unpack___closed__1 = (const lean_object*)&lp_agiBlueprint_FullF1_unpack___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_unpack___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_instInhabitedHeads_default___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_FullF1_unpack___closed__2 = (const lean_object*)&lp_agiBlueprint_FullF1_unpack___closed__2_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_unpack(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_unpack___boxed(lean_object*);
static lean_once_cell_t lp_agiBlueprint_FullF1_intBit___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_intBit___closed__0;
static lean_once_cell_t lp_agiBlueprint_FullF1_intBit___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_intBit___closed__1;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_intBit(uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_intBit___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_weights(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_weights___boxed(lean_object*, lean_object*);
static lean_once_cell_t lp_agiBlueprint_FullF1_pretrained___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_pretrained___closed__0;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_pretrained;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_choose(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_choose___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_learn(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_learn___boxed(lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_FullF1_controller___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullF1_weights___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullF1_controller___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_controller___closed__0_value;
static const lean_closure_object lp_agiBlueprint_FullF1_controller___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullF1_choose___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullF1_controller___closed__1 = (const lean_object*)&lp_agiBlueprint_FullF1_controller___closed__1_value;
static const lean_closure_object lp_agiBlueprint_FullF1_controller___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullF1_learn___boxed, .m_arity = 3, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullF1_controller___closed__2 = (const lean_object*)&lp_agiBlueprint_FullF1_controller___closed__2_value;
static lean_once_cell_t lp_agiBlueprint_FullF1_controller___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_controller___closed__3;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_controller;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_save(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_save___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_restore(lean_object*);
static lean_once_cell_t lp_agiBlueprint_FullF1_protectedOutput___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_protectedOutput___closed__0;
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_protectedOutput(lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_protectedOutput___boxed(lean_object*, lean_object*);
static lean_once_cell_t lp_agiBlueprint_FullF1_protectedRiskTwice___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static uint8_t lp_agiBlueprint_FullF1_protectedRiskTwice___closed__0;
static lean_once_cell_t lp_agiBlueprint_FullF1_protectedRiskTwice___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static uint8_t lp_agiBlueprint_FullF1_protectedRiskTwice___closed__1;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_protectedRiskTwice(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_retention(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_width(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_width___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_started(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_started___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_epochCharge(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_epochCharge___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_cap(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_cap___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_oracleAction(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_oracleSchedule_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_agiBlueprint_FullF1_oracleSchedule___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_FullF1_oracleSchedule___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_oracleSchedule___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_oracleSchedule(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_homogeneous(lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_homogeneous___boxed(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullF1_witness___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_agiBlueprint_FullF1_witness___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_witness___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_witness(lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_agiBlueprint_FullF1_resetExample___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_resetExample___closed__0;
static lean_once_cell_t lp_agiBlueprint_FullF1_resetExample___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullF1_resetExample___closed__1;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_resetExample;
static const lean_ctor_object lp_agiBlueprint_FullF1_timingA___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_FullF1_timingA___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_timingA___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__0_value)}};
static const lean_object* lp_agiBlueprint_FullF1_timingA___closed__1 = (const lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_timingA___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_FullF1_timingA___closed__2 = (const lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_timingA___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__2_value)}};
static const lean_object* lp_agiBlueprint_FullF1_timingA___closed__3 = (const lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_timingA___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__1_value),((lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__3_value)}};
static const lean_object* lp_agiBlueprint_FullF1_timingA___closed__4 = (const lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__4_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_timingA = (const lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_FullF1_timingB___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__3_value),((lean_object*)&lp_agiBlueprint_FullF1_timingA___closed__3_value)}};
static const lean_object* lp_agiBlueprint_FullF1_timingB___closed__0 = (const lean_object*)&lp_agiBlueprint_FullF1_timingB___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullF1_timingB = (const lean_object*)&lp_agiBlueprint_FullF1_timingB___closed__0_value;
static lean_object* _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__7(void){
_start:
{
lean_object* v___x_14_; lean_object* v___x_15_; 
v___x_14_ = lean_unsigned_to_nat(8u);
v___x_15_ = lean_nat_to_int(v___x_14_);
return v___x_15_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12(void){
_start:
{
lean_object* v___x_22_; lean_object* v___x_23_; 
v___x_22_ = lean_unsigned_to_nat(9u);
v___x_23_ = lean_nat_to_int(v___x_22_);
return v___x_23_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__14(void){
_start:
{
lean_object* v___x_25_; lean_object* v___x_26_; 
v___x_25_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__0));
v___x_26_ = lean_string_length(v___x_25_);
return v___x_26_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15(void){
_start:
{
lean_object* v___x_27_; lean_object* v___x_28_; 
v___x_27_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__14, &lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__14_once, _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__14);
v___x_28_ = lean_nat_to_int(v___x_27_);
return v___x_28_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg(lean_object* v_x_33_){
_start:
{
uint8_t v_left_34_; uint8_t v_right_35_; lean_object* v___x_36_; lean_object* v___x_37_; lean_object* v___x_38_; lean_object* v___x_39_; lean_object* v___x_40_; uint8_t v___x_41_; lean_object* v___x_42_; lean_object* v___x_43_; lean_object* v___x_44_; lean_object* v___x_45_; lean_object* v___x_46_; lean_object* v___x_47_; lean_object* v___x_48_; lean_object* v___x_49_; lean_object* v___x_50_; lean_object* v___x_51_; lean_object* v___x_52_; lean_object* v___x_53_; lean_object* v___x_54_; lean_object* v___x_55_; lean_object* v___x_56_; lean_object* v___x_57_; lean_object* v___x_58_; lean_object* v___x_59_; lean_object* v___x_60_; lean_object* v___x_61_; lean_object* v___x_62_; 
v_left_34_ = lean_ctor_get_uint8(v_x_33_, 0);
v_right_35_ = lean_ctor_get_uint8(v_x_33_, 1);
v___x_36_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__5));
v___x_37_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__6));
v___x_38_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__7, &lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__7_once, _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__7);
v___x_39_ = l_Bool_repr___redArg(v_left_34_);
v___x_40_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_40_, 0, v___x_38_);
lean_ctor_set(v___x_40_, 1, v___x_39_);
v___x_41_ = 0;
v___x_42_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_42_, 0, v___x_40_);
lean_ctor_set_uint8(v___x_42_, sizeof(void*)*1, v___x_41_);
v___x_43_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_43_, 0, v___x_37_);
lean_ctor_set(v___x_43_, 1, v___x_42_);
v___x_44_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__9));
v___x_45_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_45_, 0, v___x_43_);
lean_ctor_set(v___x_45_, 1, v___x_44_);
v___x_46_ = lean_box(1);
v___x_47_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_47_, 0, v___x_45_);
lean_ctor_set(v___x_47_, 1, v___x_46_);
v___x_48_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__11));
v___x_49_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_49_, 0, v___x_47_);
lean_ctor_set(v___x_49_, 1, v___x_48_);
v___x_50_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_50_, 0, v___x_49_);
lean_ctor_set(v___x_50_, 1, v___x_36_);
v___x_51_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12, &lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12_once, _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12);
v___x_52_ = l_Bool_repr___redArg(v_right_35_);
v___x_53_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_53_, 0, v___x_51_);
lean_ctor_set(v___x_53_, 1, v___x_52_);
v___x_54_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_54_, 0, v___x_53_);
lean_ctor_set_uint8(v___x_54_, sizeof(void*)*1, v___x_41_);
v___x_55_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_55_, 0, v___x_50_);
lean_ctor_set(v___x_55_, 1, v___x_54_);
v___x_56_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15, &lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15_once, _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15);
v___x_57_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__16));
v___x_58_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_58_, 0, v___x_57_);
lean_ctor_set(v___x_58_, 1, v___x_55_);
v___x_59_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__17));
v___x_60_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_60_, 0, v___x_58_);
lean_ctor_set(v___x_60_, 1, v___x_59_);
v___x_61_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_61_, 0, v___x_56_);
lean_ctor_set(v___x_61_, 1, v___x_60_);
v___x_62_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_62_, 0, v___x_61_);
lean_ctor_set_uint8(v___x_62_, sizeof(void*)*1, v___x_41_);
return v___x_62_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___boxed(lean_object* v_x_63_){
_start:
{
lean_object* v_res_64_; 
v_res_64_ = lp_agiBlueprint_FullF1_instReprHeads_repr___redArg(v_x_63_);
lean_dec_ref(v_x_63_);
return v_res_64_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr(lean_object* v_x_65_, lean_object* v_prec_66_){
_start:
{
lean_object* v___x_67_; 
v___x_67_ = lp_agiBlueprint_FullF1_instReprHeads_repr___redArg(v_x_65_);
return v___x_67_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprHeads_repr___boxed(lean_object* v_x_68_, lean_object* v_prec_69_){
_start:
{
lean_object* v_res_70_; 
v_res_70_ = lp_agiBlueprint_FullF1_instReprHeads_repr(v_x_68_, v_prec_69_);
lean_dec(v_prec_69_);
lean_dec_ref(v_x_68_);
return v_res_70_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqHeads_decEq(lean_object* v_x_73_, lean_object* v_x_74_){
_start:
{
uint8_t v_left_75_; uint8_t v_right_76_; uint8_t v_left_77_; uint8_t v_right_78_; 
v_left_75_ = lean_ctor_get_uint8(v_x_73_, 0);
v_right_76_ = lean_ctor_get_uint8(v_x_73_, 1);
v_left_77_ = lean_ctor_get_uint8(v_x_74_, 0);
v_right_78_ = lean_ctor_get_uint8(v_x_74_, 1);
if (v_left_75_ == 0)
{
if (v_left_77_ == 0)
{
goto v___jp_79_;
}
else
{
return v_left_75_;
}
}
else
{
if (v_left_77_ == 0)
{
return v_left_77_;
}
else
{
goto v___jp_79_;
}
}
v___jp_79_:
{
if (v_right_76_ == 0)
{
if (v_right_78_ == 0)
{
uint8_t v___x_80_; 
v___x_80_ = 1;
return v___x_80_;
}
else
{
return v_right_76_;
}
}
else
{
return v_right_78_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqHeads_decEq___boxed(lean_object* v_x_81_, lean_object* v_x_82_){
_start:
{
uint8_t v_res_83_; lean_object* v_r_84_; 
v_res_83_ = lp_agiBlueprint_FullF1_instDecidableEqHeads_decEq(v_x_81_, v_x_82_);
lean_dec_ref(v_x_82_);
lean_dec_ref(v_x_81_);
v_r_84_ = lean_box(v_res_83_);
return v_r_84_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqHeads(lean_object* v_x_85_, lean_object* v_x_86_){
_start:
{
uint8_t v___x_87_; 
v___x_87_ = lp_agiBlueprint_FullF1_instDecidableEqHeads_decEq(v_x_85_, v_x_86_);
return v___x_87_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqHeads___boxed(lean_object* v_x_88_, lean_object* v_x_89_){
_start:
{
uint8_t v_res_90_; lean_object* v_r_91_; 
v_res_90_ = lp_agiBlueprint_FullF1_instDecidableEqHeads(v_x_88_, v_x_89_);
lean_dec_ref(v_x_89_);
lean_dec_ref(v_x_88_);
v_r_91_ = lean_box(v_res_90_);
return v_r_91_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__4(void){
_start:
{
lean_object* v___x_105_; lean_object* v___x_106_; 
v___x_105_ = lean_unsigned_to_nat(10u);
v___x_106_ = lean_nat_to_int(v___x_105_);
return v___x_106_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__7(void){
_start:
{
lean_object* v___x_110_; lean_object* v___x_111_; 
v___x_110_ = lean_unsigned_to_nat(13u);
v___x_111_ = lean_nat_to_int(v___x_110_);
return v___x_111_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___redArg(lean_object* v_x_112_){
_start:
{
lean_object* v_inputs_113_; uint8_t v_subscribe_114_; lean_object* v___x_116_; uint8_t v_isShared_117_; uint8_t v_isSharedCheck_147_; 
v_inputs_113_ = lean_ctor_get(v_x_112_, 0);
v_subscribe_114_ = lean_ctor_get_uint8(v_x_112_, sizeof(void*)*1);
v_isSharedCheck_147_ = !lean_is_exclusive(v_x_112_);
if (v_isSharedCheck_147_ == 0)
{
v___x_116_ = v_x_112_;
v_isShared_117_ = v_isSharedCheck_147_;
goto v_resetjp_115_;
}
else
{
lean_inc(v_inputs_113_);
lean_dec(v_x_112_);
v___x_116_ = lean_box(0);
v_isShared_117_ = v_isSharedCheck_147_;
goto v_resetjp_115_;
}
v_resetjp_115_:
{
lean_object* v___x_118_; lean_object* v___x_119_; lean_object* v___x_120_; lean_object* v___x_121_; lean_object* v___x_122_; uint8_t v___x_123_; lean_object* v___x_125_; 
v___x_118_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__5));
v___x_119_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__3));
v___x_120_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__4, &lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__4_once, _init_lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__4);
v___x_121_ = lp_agiBlueprint_FullF1_instReprHeads_repr___redArg(v_inputs_113_);
lean_dec_ref(v_inputs_113_);
v___x_122_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_122_, 0, v___x_120_);
lean_ctor_set(v___x_122_, 1, v___x_121_);
v___x_123_ = 0;
if (v_isShared_117_ == 0)
{
lean_ctor_set_tag(v___x_116_, 6);
lean_ctor_set(v___x_116_, 0, v___x_122_);
v___x_125_ = v___x_116_;
goto v_reusejp_124_;
}
else
{
lean_object* v_reuseFailAlloc_146_; 
v_reuseFailAlloc_146_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v_reuseFailAlloc_146_, 0, v___x_122_);
v___x_125_ = v_reuseFailAlloc_146_;
goto v_reusejp_124_;
}
v_reusejp_124_:
{
lean_object* v___x_126_; lean_object* v___x_127_; lean_object* v___x_128_; lean_object* v___x_129_; lean_object* v___x_130_; lean_object* v___x_131_; lean_object* v___x_132_; lean_object* v___x_133_; lean_object* v___x_134_; lean_object* v___x_135_; lean_object* v___x_136_; lean_object* v___x_137_; lean_object* v___x_138_; lean_object* v___x_139_; lean_object* v___x_140_; lean_object* v___x_141_; lean_object* v___x_142_; lean_object* v___x_143_; lean_object* v___x_144_; lean_object* v___x_145_; 
lean_ctor_set_uint8(v___x_125_, sizeof(void*)*1, v___x_123_);
v___x_126_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_126_, 0, v___x_119_);
lean_ctor_set(v___x_126_, 1, v___x_125_);
v___x_127_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__9));
v___x_128_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_128_, 0, v___x_126_);
lean_ctor_set(v___x_128_, 1, v___x_127_);
v___x_129_ = lean_box(1);
v___x_130_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_130_, 0, v___x_128_);
lean_ctor_set(v___x_130_, 1, v___x_129_);
v___x_131_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__6));
v___x_132_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_132_, 0, v___x_130_);
lean_ctor_set(v___x_132_, 1, v___x_131_);
v___x_133_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_133_, 0, v___x_132_);
lean_ctor_set(v___x_133_, 1, v___x_118_);
v___x_134_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__7, &lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__7_once, _init_lp_agiBlueprint_FullF1_instReprAction_repr___redArg___closed__7);
v___x_135_ = l_Bool_repr___redArg(v_subscribe_114_);
v___x_136_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_136_, 0, v___x_134_);
lean_ctor_set(v___x_136_, 1, v___x_135_);
v___x_137_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_137_, 0, v___x_136_);
lean_ctor_set_uint8(v___x_137_, sizeof(void*)*1, v___x_123_);
v___x_138_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_138_, 0, v___x_133_);
lean_ctor_set(v___x_138_, 1, v___x_137_);
v___x_139_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15, &lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15_once, _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15);
v___x_140_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__16));
v___x_141_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_141_, 0, v___x_140_);
lean_ctor_set(v___x_141_, 1, v___x_138_);
v___x_142_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__17));
v___x_143_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_143_, 0, v___x_141_);
lean_ctor_set(v___x_143_, 1, v___x_142_);
v___x_144_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_144_, 0, v___x_139_);
lean_ctor_set(v___x_144_, 1, v___x_143_);
v___x_145_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_145_, 0, v___x_144_);
lean_ctor_set_uint8(v___x_145_, sizeof(void*)*1, v___x_123_);
return v___x_145_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprAction_repr(lean_object* v_x_148_, lean_object* v_prec_149_){
_start:
{
lean_object* v___x_150_; 
v___x_150_ = lp_agiBlueprint_FullF1_instReprAction_repr___redArg(v_x_148_);
return v___x_150_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprAction_repr___boxed(lean_object* v_x_151_, lean_object* v_prec_152_){
_start:
{
lean_object* v_res_153_; 
v_res_153_ = lp_agiBlueprint_FullF1_instReprAction_repr(v_x_151_, v_prec_152_);
lean_dec(v_prec_152_);
return v_res_153_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqAction_decEq(lean_object* v_x_156_, lean_object* v_x_157_){
_start:
{
lean_object* v_inputs_158_; uint8_t v_subscribe_159_; lean_object* v_inputs_160_; uint8_t v_subscribe_161_; uint8_t v___x_162_; 
v_inputs_158_ = lean_ctor_get(v_x_156_, 0);
v_subscribe_159_ = lean_ctor_get_uint8(v_x_156_, sizeof(void*)*1);
v_inputs_160_ = lean_ctor_get(v_x_157_, 0);
v_subscribe_161_ = lean_ctor_get_uint8(v_x_157_, sizeof(void*)*1);
v___x_162_ = lp_agiBlueprint_FullF1_instDecidableEqHeads_decEq(v_inputs_158_, v_inputs_160_);
if (v___x_162_ == 0)
{
return v___x_162_;
}
else
{
if (v_subscribe_159_ == 0)
{
if (v_subscribe_161_ == 0)
{
return v___x_162_;
}
else
{
return v_subscribe_159_;
}
}
else
{
return v_subscribe_161_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqAction_decEq___boxed(lean_object* v_x_163_, lean_object* v_x_164_){
_start:
{
uint8_t v_res_165_; lean_object* v_r_166_; 
v_res_165_ = lp_agiBlueprint_FullF1_instDecidableEqAction_decEq(v_x_163_, v_x_164_);
lean_dec_ref(v_x_164_);
lean_dec_ref(v_x_163_);
v_r_166_ = lean_box(v_res_165_);
return v_r_166_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqAction(lean_object* v_x_167_, lean_object* v_x_168_){
_start:
{
uint8_t v___x_169_; 
v___x_169_ = lp_agiBlueprint_FullF1_instDecidableEqAction_decEq(v_x_167_, v_x_168_);
return v___x_169_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqAction___boxed(lean_object* v_x_170_, lean_object* v_x_171_){
_start:
{
uint8_t v_res_172_; lean_object* v_r_173_; 
v_res_172_ = lp_agiBlueprint_FullF1_instDecidableEqAction(v_x_170_, v_x_171_);
lean_dec_ref(v_x_171_);
lean_dec_ref(v_x_170_);
v_r_173_ = lean_box(v_res_172_);
return v_r_173_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0(lean_object* v_x_185_, lean_object* v_x_186_){
_start:
{
if (lean_obj_tag(v_x_185_) == 0)
{
lean_object* v___x_187_; 
v___x_187_ = ((lean_object*)(lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__1));
return v___x_187_;
}
else
{
lean_object* v_val_188_; lean_object* v___x_189_; uint8_t v___x_190_; lean_object* v___x_191_; lean_object* v___x_192_; lean_object* v___x_193_; 
v_val_188_ = lean_ctor_get(v_x_185_, 0);
v___x_189_ = ((lean_object*)(lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___closed__3));
v___x_190_ = lean_unbox(v_val_188_);
v___x_191_ = l_Bool_repr___redArg(v___x_190_);
v___x_192_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_192_, 0, v___x_189_);
lean_ctor_set(v___x_192_, 1, v___x_191_);
v___x_193_ = l_Repr_addAppParen(v___x_192_, v_x_186_);
return v___x_193_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0___boxed(lean_object* v_x_194_, lean_object* v_x_195_){
_start:
{
lean_object* v_res_196_; 
v_res_196_ = lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0(v_x_194_, v_x_195_);
lean_dec(v_x_195_);
lean_dec(v_x_194_);
return v_res_196_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprFeedback_repr___redArg(lean_object* v_x_197_){
_start:
{
lean_object* v_left_198_; lean_object* v_right_199_; lean_object* v___x_201_; uint8_t v_isShared_202_; uint8_t v_isSharedCheck_233_; 
v_left_198_ = lean_ctor_get(v_x_197_, 0);
v_right_199_ = lean_ctor_get(v_x_197_, 1);
v_isSharedCheck_233_ = !lean_is_exclusive(v_x_197_);
if (v_isSharedCheck_233_ == 0)
{
v___x_201_ = v_x_197_;
v_isShared_202_ = v_isSharedCheck_233_;
goto v_resetjp_200_;
}
else
{
lean_inc(v_right_199_);
lean_inc(v_left_198_);
lean_dec(v_x_197_);
v___x_201_ = lean_box(0);
v_isShared_202_ = v_isSharedCheck_233_;
goto v_resetjp_200_;
}
v_resetjp_200_:
{
lean_object* v___x_203_; lean_object* v___x_204_; lean_object* v___x_205_; lean_object* v___x_206_; lean_object* v___x_207_; lean_object* v___x_209_; 
v___x_203_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__5));
v___x_204_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__6));
v___x_205_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__7, &lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__7_once, _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__7);
v___x_206_ = lean_unsigned_to_nat(0u);
v___x_207_ = lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0(v_left_198_, v___x_206_);
lean_dec(v_left_198_);
if (v_isShared_202_ == 0)
{
lean_ctor_set_tag(v___x_201_, 4);
lean_ctor_set(v___x_201_, 1, v___x_207_);
lean_ctor_set(v___x_201_, 0, v___x_205_);
v___x_209_ = v___x_201_;
goto v_reusejp_208_;
}
else
{
lean_object* v_reuseFailAlloc_232_; 
v_reuseFailAlloc_232_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v_reuseFailAlloc_232_, 0, v___x_205_);
lean_ctor_set(v_reuseFailAlloc_232_, 1, v___x_207_);
v___x_209_ = v_reuseFailAlloc_232_;
goto v_reusejp_208_;
}
v_reusejp_208_:
{
uint8_t v___x_210_; lean_object* v___x_211_; lean_object* v___x_212_; lean_object* v___x_213_; lean_object* v___x_214_; lean_object* v___x_215_; lean_object* v___x_216_; lean_object* v___x_217_; lean_object* v___x_218_; lean_object* v___x_219_; lean_object* v___x_220_; lean_object* v___x_221_; lean_object* v___x_222_; lean_object* v___x_223_; lean_object* v___x_224_; lean_object* v___x_225_; lean_object* v___x_226_; lean_object* v___x_227_; lean_object* v___x_228_; lean_object* v___x_229_; lean_object* v___x_230_; lean_object* v___x_231_; 
v___x_210_ = 0;
v___x_211_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_211_, 0, v___x_209_);
lean_ctor_set_uint8(v___x_211_, sizeof(void*)*1, v___x_210_);
v___x_212_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_212_, 0, v___x_204_);
lean_ctor_set(v___x_212_, 1, v___x_211_);
v___x_213_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__9));
v___x_214_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_214_, 0, v___x_212_);
lean_ctor_set(v___x_214_, 1, v___x_213_);
v___x_215_ = lean_box(1);
v___x_216_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_216_, 0, v___x_214_);
lean_ctor_set(v___x_216_, 1, v___x_215_);
v___x_217_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__11));
v___x_218_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_218_, 0, v___x_216_);
lean_ctor_set(v___x_218_, 1, v___x_217_);
v___x_219_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_219_, 0, v___x_218_);
lean_ctor_set(v___x_219_, 1, v___x_203_);
v___x_220_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12, &lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12_once, _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12);
v___x_221_ = lp_agiBlueprint_Option_repr___at___00FullF1_instReprFeedback_repr_spec__0(v_right_199_, v___x_206_);
lean_dec(v_right_199_);
v___x_222_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_222_, 0, v___x_220_);
lean_ctor_set(v___x_222_, 1, v___x_221_);
v___x_223_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_223_, 0, v___x_222_);
lean_ctor_set_uint8(v___x_223_, sizeof(void*)*1, v___x_210_);
v___x_224_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_224_, 0, v___x_219_);
lean_ctor_set(v___x_224_, 1, v___x_223_);
v___x_225_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15, &lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15_once, _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15);
v___x_226_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__16));
v___x_227_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_227_, 0, v___x_226_);
lean_ctor_set(v___x_227_, 1, v___x_224_);
v___x_228_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__17));
v___x_229_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_229_, 0, v___x_227_);
lean_ctor_set(v___x_229_, 1, v___x_228_);
v___x_230_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_230_, 0, v___x_225_);
lean_ctor_set(v___x_230_, 1, v___x_229_);
v___x_231_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_231_, 0, v___x_230_);
lean_ctor_set_uint8(v___x_231_, sizeof(void*)*1, v___x_210_);
return v___x_231_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprFeedback_repr(lean_object* v_x_234_, lean_object* v_prec_235_){
_start:
{
lean_object* v___x_236_; 
v___x_236_ = lp_agiBlueprint_FullF1_instReprFeedback_repr___redArg(v_x_234_);
return v___x_236_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprFeedback_repr___boxed(lean_object* v_x_237_, lean_object* v_prec_238_){
_start:
{
lean_object* v_res_239_; 
v_res_239_ = lp_agiBlueprint_FullF1_instReprFeedback_repr(v_x_237_, v_prec_238_);
lean_dec(v_prec_238_);
return v_res_239_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___lam__0(uint8_t v___y_242_, uint8_t v___y_243_){
_start:
{
if (v___y_242_ == 0)
{
if (v___y_243_ == 0)
{
uint8_t v___x_244_; 
v___x_244_ = 1;
return v___x_244_;
}
else
{
return v___y_242_;
}
}
else
{
return v___y_243_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___lam__0___boxed(lean_object* v___y_245_, lean_object* v___y_246_){
_start:
{
uint8_t v___y_49__boxed_247_; uint8_t v___y_50__boxed_248_; uint8_t v_res_249_; lean_object* v_r_250_; 
v___y_49__boxed_247_ = lean_unbox(v___y_245_);
v___y_50__boxed_248_ = lean_unbox(v___y_246_);
v_res_249_ = lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___lam__0(v___y_49__boxed_247_, v___y_50__boxed_248_);
v_r_250_ = lean_box(v_res_249_);
return v_r_250_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq(lean_object* v_x_252_, lean_object* v_x_253_){
_start:
{
lean_object* v_left_254_; lean_object* v_right_255_; lean_object* v_left_256_; lean_object* v_right_257_; lean_object* v___f_258_; uint8_t v___x_259_; 
v_left_254_ = lean_ctor_get(v_x_252_, 0);
lean_inc(v_left_254_);
v_right_255_ = lean_ctor_get(v_x_252_, 1);
lean_inc(v_right_255_);
lean_dec_ref(v_x_252_);
v_left_256_ = lean_ctor_get(v_x_253_, 0);
lean_inc(v_left_256_);
v_right_257_ = lean_ctor_get(v_x_253_, 1);
lean_inc(v_right_257_);
lean_dec_ref(v_x_253_);
v___f_258_ = ((lean_object*)(lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___closed__0));
v___x_259_ = l_Option_instDecidableEq___redArg(v___f_258_, v_left_254_, v_left_256_);
if (v___x_259_ == 0)
{
lean_dec(v_right_257_);
lean_dec(v_right_255_);
return v___x_259_;
}
else
{
uint8_t v___x_260_; 
v___x_260_ = l_Option_instDecidableEq___redArg(v___f_258_, v_right_255_, v_right_257_);
return v___x_260_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq___boxed(lean_object* v_x_261_, lean_object* v_x_262_){
_start:
{
uint8_t v_res_263_; lean_object* v_r_264_; 
v_res_263_ = lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq(v_x_261_, v_x_262_);
v_r_264_ = lean_box(v_res_263_);
return v_r_264_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqFeedback(lean_object* v_x_265_, lean_object* v_x_266_){
_start:
{
uint8_t v___x_267_; 
v___x_267_ = lp_agiBlueprint_FullF1_instDecidableEqFeedback_decEq(v_x_265_, v_x_266_);
return v___x_267_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqFeedback___boxed(lean_object* v_x_268_, lean_object* v_x_269_){
_start:
{
uint8_t v_res_270_; lean_object* v_r_271_; 
v_res_270_ = lp_agiBlueprint_FullF1_instDecidableEqFeedback(v_x_268_, v_x_269_);
v_r_271_ = lean_box(v_res_270_);
return v_r_271_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_effect(uint8_t v_input_276_, uint8_t v_mechanism_277_){
_start:
{
if (v_input_276_ == 0)
{
return v_mechanism_277_;
}
else
{
if (v_mechanism_277_ == 0)
{
return v_input_276_;
}
else
{
uint8_t v___x_278_; 
v___x_278_ = 0;
return v___x_278_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_effect___boxed(lean_object* v_input_279_, lean_object* v_mechanism_280_){
_start:
{
uint8_t v_input_boxed_281_; uint8_t v_mechanism_boxed_282_; uint8_t v_res_283_; lean_object* v_r_284_; 
v_input_boxed_281_ = lean_unbox(v_input_279_);
v_mechanism_boxed_282_ = lean_unbox(v_mechanism_280_);
v_res_283_ = lp_agiBlueprint_FullF1_effect(v_input_boxed_281_, v_mechanism_boxed_282_);
v_r_284_ = lean_box(v_res_283_);
return v_r_284_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_oneError(uint8_t v_outcome_285_){
_start:
{
if (v_outcome_285_ == 0)
{
lean_object* v___x_286_; 
v___x_286_ = lean_unsigned_to_nat(0u);
return v___x_286_;
}
else
{
lean_object* v___x_287_; 
v___x_287_ = lean_unsigned_to_nat(1u);
return v___x_287_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_oneError___boxed(lean_object* v_outcome_288_){
_start:
{
uint8_t v_outcome_boxed_289_; lean_object* v_res_290_; 
v_outcome_boxed_289_ = lean_unbox(v_outcome_288_);
v_res_290_ = lp_agiBlueprint_FullF1_oneError(v_outcome_boxed_289_);
return v_res_290_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_loss(lean_object* v_truth_291_, lean_object* v_a_292_){
_start:
{
lean_object* v_inputs_293_; uint8_t v_left_294_; uint8_t v_right_295_; uint8_t v_left_296_; uint8_t v_right_297_; uint8_t v___x_298_; lean_object* v___x_299_; uint8_t v___x_300_; lean_object* v___x_301_; lean_object* v___x_302_; 
v_inputs_293_ = lean_ctor_get(v_a_292_, 0);
v_left_294_ = lean_ctor_get_uint8(v_inputs_293_, 0);
v_right_295_ = lean_ctor_get_uint8(v_inputs_293_, 1);
v_left_296_ = lean_ctor_get_uint8(v_truth_291_, 0);
v_right_297_ = lean_ctor_get_uint8(v_truth_291_, 1);
v___x_298_ = lp_agiBlueprint_FullF1_effect(v_left_294_, v_left_296_);
v___x_299_ = lp_agiBlueprint_FullF1_oneError(v___x_298_);
v___x_300_ = lp_agiBlueprint_FullF1_effect(v_right_295_, v_right_297_);
v___x_301_ = lp_agiBlueprint_FullF1_oneError(v___x_300_);
v___x_302_ = lean_nat_add(v___x_299_, v___x_301_);
lean_dec(v___x_301_);
lean_dec(v___x_299_);
return v___x_302_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_loss___boxed(lean_object* v_truth_303_, lean_object* v_a_304_){
_start:
{
lean_object* v_res_305_; 
v_res_305_ = lp_agiBlueprint_FullF1_loss(v_truth_303_, v_a_304_);
lean_dec_ref(v_a_304_);
lean_dec_ref(v_truth_303_);
return v_res_305_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_closed___lam__0(lean_object* v_x_307_){
_start:
{
lean_object* v___x_308_; 
v___x_308_ = ((lean_object*)(lp_agiBlueprint_FullF1_silent));
return v___x_308_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_closed___lam__0___boxed(lean_object* v_x_309_){
_start:
{
lean_object* v_res_310_; 
v_res_310_ = lp_agiBlueprint_FullF1_closed___lam__0(v_x_309_);
lean_dec_ref(v_x_309_);
return v_res_310_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_closed___lam__1(lean_object* v_x_311_){
_start:
{
lean_object* v___x_312_; 
v___x_312_ = lean_unsigned_to_nat(0u);
return v___x_312_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_closed___lam__1___boxed(lean_object* v_x_313_){
_start:
{
lean_object* v_res_314_; 
v_res_314_ = lp_agiBlueprint_FullF1_closed___lam__1(v_x_313_);
lean_dec_ref(v_x_313_);
return v_res_314_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_closed(lean_object* v_truth_317_){
_start:
{
lean_object* v___f_318_; lean_object* v___f_319_; lean_object* v___x_320_; lean_object* v___x_321_; 
v___f_318_ = ((lean_object*)(lp_agiBlueprint_FullF1_closed___closed__0));
v___f_319_ = ((lean_object*)(lp_agiBlueprint_FullF1_closed___closed__1));
v___x_320_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullF1_loss___boxed), 2, 1);
lean_closure_set(v___x_320_, 0, v_truth_317_);
v___x_321_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_321_, 0, v___x_320_);
lean_ctor_set(v___x_321_, 1, v___f_318_);
lean_ctor_set(v___x_321_, 2, v___f_319_);
return v___x_321_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_calibration(uint8_t v_arrived_322_, uint8_t v_mechanism_323_){
_start:
{
if (v_arrived_322_ == 0)
{
lean_object* v___x_324_; 
v___x_324_ = lean_box(0);
return v___x_324_;
}
else
{
uint8_t v___x_325_; uint8_t v___x_326_; lean_object* v___x_327_; lean_object* v___x_328_; 
v___x_325_ = 0;
v___x_326_ = lp_agiBlueprint_FullF1_effect(v___x_325_, v_mechanism_323_);
v___x_327_ = lean_box(v___x_326_);
v___x_328_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_328_, 0, v___x_327_);
return v___x_328_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_calibration___boxed(lean_object* v_arrived_329_, lean_object* v_mechanism_330_){
_start:
{
uint8_t v_arrived_boxed_331_; uint8_t v_mechanism_boxed_332_; lean_object* v_res_333_; 
v_arrived_boxed_331_ = lean_unbox(v_arrived_329_);
v_mechanism_boxed_332_ = lean_unbox(v_mechanism_330_);
v_res_333_ = lp_agiBlueprint_FullF1_calibration(v_arrived_boxed_331_, v_mechanism_boxed_332_);
return v_res_333_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer___lam__0(lean_object* v_truth_334_, uint8_t v_l_335_, uint8_t v_r_336_, lean_object* v_a_337_){
_start:
{
uint8_t v_subscribe_338_; 
v_subscribe_338_ = lean_ctor_get_uint8(v_a_337_, sizeof(void*)*1);
if (v_subscribe_338_ == 0)
{
lean_object* v___x_339_; 
v___x_339_ = ((lean_object*)(lp_agiBlueprint_FullF1_silent));
return v___x_339_;
}
else
{
uint8_t v_left_340_; uint8_t v_right_341_; lean_object* v___x_342_; lean_object* v___x_343_; lean_object* v___x_344_; 
v_left_340_ = lean_ctor_get_uint8(v_truth_334_, 0);
v_right_341_ = lean_ctor_get_uint8(v_truth_334_, 1);
v___x_342_ = lp_agiBlueprint_FullF1_calibration(v_l_335_, v_left_340_);
v___x_343_ = lp_agiBlueprint_FullF1_calibration(v_r_336_, v_right_341_);
v___x_344_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_344_, 0, v___x_342_);
lean_ctor_set(v___x_344_, 1, v___x_343_);
return v___x_344_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer___lam__0___boxed(lean_object* v_truth_345_, lean_object* v_l_346_, lean_object* v_r_347_, lean_object* v_a_348_){
_start:
{
uint8_t v_l_boxed_349_; uint8_t v_r_boxed_350_; lean_object* v_res_351_; 
v_l_boxed_349_ = lean_unbox(v_l_346_);
v_r_boxed_350_ = lean_unbox(v_r_347_);
v_res_351_ = lp_agiBlueprint_FullF1_offer___lam__0(v_truth_345_, v_l_boxed_349_, v_r_boxed_350_, v_a_348_);
lean_dec_ref(v_a_348_);
lean_dec_ref(v_truth_345_);
return v_res_351_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer___lam__1(lean_object* v_p_352_, lean_object* v_a_353_){
_start:
{
uint8_t v_subscribe_354_; 
v_subscribe_354_ = lean_ctor_get_uint8(v_a_353_, sizeof(void*)*1);
if (v_subscribe_354_ == 0)
{
lean_object* v___x_355_; 
v___x_355_ = lean_unsigned_to_nat(0u);
return v___x_355_;
}
else
{
lean_inc(v_p_352_);
return v_p_352_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer___lam__1___boxed(lean_object* v_p_356_, lean_object* v_a_357_){
_start:
{
lean_object* v_res_358_; 
v_res_358_ = lp_agiBlueprint_FullF1_offer___lam__1(v_p_356_, v_a_357_);
lean_dec_ref(v_a_357_);
lean_dec(v_p_356_);
return v_res_358_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer(lean_object* v_p_359_, lean_object* v_truth_360_, uint8_t v_l_361_, uint8_t v_r_362_){
_start:
{
lean_object* v___x_363_; lean_object* v___x_364_; lean_object* v___f_365_; lean_object* v___f_366_; lean_object* v___x_367_; lean_object* v___x_368_; 
v___x_363_ = lean_box(v_l_361_);
v___x_364_ = lean_box(v_r_362_);
lean_inc_ref(v_truth_360_);
v___f_365_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullF1_offer___lam__0___boxed), 4, 3);
lean_closure_set(v___f_365_, 0, v_truth_360_);
lean_closure_set(v___f_365_, 1, v___x_363_);
lean_closure_set(v___f_365_, 2, v___x_364_);
v___f_366_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullF1_offer___lam__1___boxed), 2, 1);
lean_closure_set(v___f_366_, 0, v_p_359_);
v___x_367_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullF1_loss___boxed), 2, 1);
lean_closure_set(v___x_367_, 0, v_truth_360_);
v___x_368_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_368_, 0, v___x_367_);
lean_ctor_set(v___x_368_, 1, v___f_365_);
lean_ctor_set(v___x_368_, 2, v___f_366_);
return v___x_368_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offer___boxed(lean_object* v_p_369_, lean_object* v_truth_370_, lean_object* v_l_371_, lean_object* v_r_372_){
_start:
{
uint8_t v_l_boxed_373_; uint8_t v_r_boxed_374_; lean_object* v_res_375_; 
v_l_boxed_373_ = lean_unbox(v_l_371_);
v_r_boxed_374_ = lean_unbox(v_r_372_);
v_res_375_ = lp_agiBlueprint_FullF1_offer(v_p_369_, v_truth_370_, v_l_boxed_373_, v_r_boxed_374_);
return v_res_375_;
}
}
static lean_object* _init_lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__5(void){
_start:
{
lean_object* v___x_384_; lean_object* v___x_385_; 
v___x_384_ = ((lean_object*)(lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__2));
v___x_385_ = lean_string_length(v___x_384_);
return v___x_385_;
}
}
static lean_object* _init_lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__6(void){
_start:
{
lean_object* v___x_386_; lean_object* v___x_387_; 
v___x_386_ = lean_obj_once(&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__5, &lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__5_once, _init_lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__5);
v___x_387_ = lean_nat_to_int(v___x_386_);
return v___x_387_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg(lean_object* v_a_392_){
_start:
{
if (lean_obj_tag(v_a_392_) == 0)
{
lean_object* v___x_393_; 
v___x_393_ = ((lean_object*)(lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__1));
return v___x_393_;
}
else
{
lean_object* v___x_394_; lean_object* v___x_395_; lean_object* v___x_396_; lean_object* v___x_397_; lean_object* v___x_398_; lean_object* v___x_399_; lean_object* v___x_400_; lean_object* v___x_401_; lean_object* v___x_402_; 
v___x_394_ = ((lean_object*)(lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__3));
v___x_395_ = l_Std_Format_joinSep___at___00Array_repr___at___00Std_Time_TimeZone_TZif_instReprTZifV1_repr_spec__5_spec__10(v_a_392_, v___x_394_);
v___x_396_ = lean_obj_once(&lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__6, &lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__6_once, _init_lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__6);
v___x_397_ = ((lean_object*)(lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__7));
v___x_398_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_398_, 0, v___x_397_);
lean_ctor_set(v___x_398_, 1, v___x_395_);
v___x_399_ = ((lean_object*)(lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__8));
v___x_400_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_400_, 0, v___x_398_);
lean_ctor_set(v___x_400_, 1, v___x_399_);
v___x_401_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_401_, 0, v___x_396_);
lean_ctor_set(v___x_401_, 1, v___x_400_);
v___x_402_ = l_Std_Format_fill(v___x_401_);
return v___x_402_;
}
}
}
static lean_object* _init_lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__2(void){
_start:
{
lean_object* v___x_405_; lean_object* v___x_406_; 
v___x_405_ = ((lean_object*)(lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__0));
v___x_406_ = lean_string_length(v___x_405_);
return v___x_406_;
}
}
static lean_object* _init_lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__3(void){
_start:
{
lean_object* v___x_407_; lean_object* v___x_408_; 
v___x_407_ = lean_obj_once(&lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__2, &lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__2_once, _init_lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__2);
v___x_408_ = lean_nat_to_int(v___x_407_);
return v___x_408_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg(lean_object* v_x_413_){
_start:
{
lean_object* v_fst_414_; lean_object* v_snd_415_; lean_object* v___x_417_; uint8_t v_isShared_418_; uint8_t v_isSharedCheck_437_; 
v_fst_414_ = lean_ctor_get(v_x_413_, 0);
v_snd_415_ = lean_ctor_get(v_x_413_, 1);
v_isSharedCheck_437_ = !lean_is_exclusive(v_x_413_);
if (v_isSharedCheck_437_ == 0)
{
v___x_417_ = v_x_413_;
v_isShared_418_ = v_isSharedCheck_437_;
goto v_resetjp_416_;
}
else
{
lean_inc(v_snd_415_);
lean_inc(v_fst_414_);
lean_dec(v_x_413_);
v___x_417_ = lean_box(0);
v_isShared_418_ = v_isSharedCheck_437_;
goto v_resetjp_416_;
}
v_resetjp_416_:
{
lean_object* v___x_419_; lean_object* v___x_420_; lean_object* v___x_422_; 
v___x_419_ = lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg(v_fst_414_);
v___x_420_ = lean_box(0);
if (v_isShared_418_ == 0)
{
lean_ctor_set_tag(v___x_417_, 1);
lean_ctor_set(v___x_417_, 1, v___x_420_);
lean_ctor_set(v___x_417_, 0, v___x_419_);
v___x_422_ = v___x_417_;
goto v_reusejp_421_;
}
else
{
lean_object* v_reuseFailAlloc_436_; 
v_reuseFailAlloc_436_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_436_, 0, v___x_419_);
lean_ctor_set(v_reuseFailAlloc_436_, 1, v___x_420_);
v___x_422_ = v_reuseFailAlloc_436_;
goto v_reusejp_421_;
}
v_reusejp_421_:
{
lean_object* v___x_423_; lean_object* v___x_424_; lean_object* v___x_425_; lean_object* v___x_426_; lean_object* v___x_427_; lean_object* v___x_428_; lean_object* v___x_429_; lean_object* v___x_430_; lean_object* v___x_431_; lean_object* v___x_432_; lean_object* v___x_433_; uint8_t v___x_434_; lean_object* v___x_435_; 
v___x_423_ = lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg(v_snd_415_);
v___x_424_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_424_, 0, v___x_423_);
lean_ctor_set(v___x_424_, 1, v___x_422_);
v___x_425_ = l_List_reverse___redArg(v___x_424_);
v___x_426_ = ((lean_object*)(lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg___closed__3));
v___x_427_ = l_Std_Format_joinSep___at___00Prod_repr___at___00Array_repr___at___00Std_Http_Protocol_H1_Reader_instReprBodyState_repr_spec__0_spec__0_spec__2(v___x_425_, v___x_426_);
v___x_428_ = lean_obj_once(&lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__3, &lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__3_once, _init_lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__3);
v___x_429_ = ((lean_object*)(lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__4));
v___x_430_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_430_, 0, v___x_429_);
lean_ctor_set(v___x_430_, 1, v___x_427_);
v___x_431_ = ((lean_object*)(lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg___closed__5));
v___x_432_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_432_, 0, v___x_430_);
lean_ctor_set(v___x_432_, 1, v___x_431_);
v___x_433_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_433_, 0, v___x_428_);
lean_ctor_set(v___x_433_, 1, v___x_432_);
v___x_434_ = 0;
v___x_435_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_435_, 0, v___x_433_);
lean_ctor_set_uint8(v___x_435_, sizeof(void*)*1, v___x_434_);
return v___x_435_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg(lean_object* v_x_450_){
_start:
{
lean_object* v_truth_451_; lean_object* v_masks_452_; lean_object* v___x_454_; uint8_t v_isShared_455_; uint8_t v_isSharedCheck_484_; 
v_truth_451_ = lean_ctor_get(v_x_450_, 0);
v_masks_452_ = lean_ctor_get(v_x_450_, 1);
v_isSharedCheck_484_ = !lean_is_exclusive(v_x_450_);
if (v_isSharedCheck_484_ == 0)
{
v___x_454_ = v_x_450_;
v_isShared_455_ = v_isSharedCheck_484_;
goto v_resetjp_453_;
}
else
{
lean_inc(v_masks_452_);
lean_inc(v_truth_451_);
lean_dec(v_x_450_);
v___x_454_ = lean_box(0);
v_isShared_455_ = v_isSharedCheck_484_;
goto v_resetjp_453_;
}
v_resetjp_453_:
{
lean_object* v___x_456_; lean_object* v___x_457_; lean_object* v___x_458_; lean_object* v___x_459_; lean_object* v___x_461_; 
v___x_456_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__5));
v___x_457_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__3));
v___x_458_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12, &lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12_once, _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__12);
v___x_459_ = lp_agiBlueprint_FullF1_instReprHeads_repr___redArg(v_truth_451_);
lean_dec_ref(v_truth_451_);
if (v_isShared_455_ == 0)
{
lean_ctor_set_tag(v___x_454_, 4);
lean_ctor_set(v___x_454_, 1, v___x_459_);
lean_ctor_set(v___x_454_, 0, v___x_458_);
v___x_461_ = v___x_454_;
goto v_reusejp_460_;
}
else
{
lean_object* v_reuseFailAlloc_483_; 
v_reuseFailAlloc_483_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v_reuseFailAlloc_483_, 0, v___x_458_);
lean_ctor_set(v_reuseFailAlloc_483_, 1, v___x_459_);
v___x_461_ = v_reuseFailAlloc_483_;
goto v_reusejp_460_;
}
v_reusejp_460_:
{
uint8_t v___x_462_; lean_object* v___x_463_; lean_object* v___x_464_; lean_object* v___x_465_; lean_object* v___x_466_; lean_object* v___x_467_; lean_object* v___x_468_; lean_object* v___x_469_; lean_object* v___x_470_; lean_object* v___x_471_; lean_object* v___x_472_; lean_object* v___x_473_; lean_object* v___x_474_; lean_object* v___x_475_; lean_object* v___x_476_; lean_object* v___x_477_; lean_object* v___x_478_; lean_object* v___x_479_; lean_object* v___x_480_; lean_object* v___x_481_; lean_object* v___x_482_; 
v___x_462_ = 0;
v___x_463_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_463_, 0, v___x_461_);
lean_ctor_set_uint8(v___x_463_, sizeof(void*)*1, v___x_462_);
v___x_464_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_464_, 0, v___x_457_);
lean_ctor_set(v___x_464_, 1, v___x_463_);
v___x_465_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__9));
v___x_466_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_466_, 0, v___x_464_);
lean_ctor_set(v___x_466_, 1, v___x_465_);
v___x_467_ = lean_box(1);
v___x_468_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_468_, 0, v___x_466_);
lean_ctor_set(v___x_468_, 1, v___x_467_);
v___x_469_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg___closed__5));
v___x_470_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_470_, 0, v___x_468_);
lean_ctor_set(v___x_470_, 1, v___x_469_);
v___x_471_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_471_, 0, v___x_470_);
lean_ctor_set(v___x_471_, 1, v___x_456_);
v___x_472_ = lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg(v_masks_452_);
v___x_473_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_473_, 0, v___x_458_);
lean_ctor_set(v___x_473_, 1, v___x_472_);
v___x_474_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_474_, 0, v___x_473_);
lean_ctor_set_uint8(v___x_474_, sizeof(void*)*1, v___x_462_);
v___x_475_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_475_, 0, v___x_471_);
lean_ctor_set(v___x_475_, 1, v___x_474_);
v___x_476_ = lean_obj_once(&lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15, &lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15_once, _init_lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__15);
v___x_477_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__16));
v___x_478_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_478_, 0, v___x_477_);
lean_ctor_set(v___x_478_, 1, v___x_475_);
v___x_479_ = ((lean_object*)(lp_agiBlueprint_FullF1_instReprHeads_repr___redArg___closed__17));
v___x_480_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_480_, 0, v___x_478_);
lean_ctor_set(v___x_480_, 1, v___x_479_);
v___x_481_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_481_, 0, v___x_476_);
lean_ctor_set(v___x_481_, 1, v___x_480_);
v___x_482_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_482_, 0, v___x_481_);
lean_ctor_set_uint8(v___x_482_, sizeof(void*)*1, v___x_462_);
return v___x_482_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr(lean_object* v_x_485_, lean_object* v_prec_486_){
_start:
{
lean_object* v___x_487_; 
v___x_487_ = lp_agiBlueprint_FullF1_instReprEpoch_repr___redArg(v_x_485_);
return v___x_487_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instReprEpoch_repr___boxed(lean_object* v_x_488_, lean_object* v_prec_489_){
_start:
{
lean_object* v_res_490_; 
v_res_490_ = lp_agiBlueprint_FullF1_instReprEpoch_repr(v_x_488_, v_prec_489_);
lean_dec(v_prec_489_);
return v_res_490_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0(lean_object* v_x_491_, lean_object* v_x_492_){
_start:
{
lean_object* v___x_493_; 
v___x_493_ = lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___redArg(v_x_491_);
return v___x_493_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0___boxed(lean_object* v_x_494_, lean_object* v_x_495_){
_start:
{
lean_object* v_res_496_; 
v_res_496_ = lp_agiBlueprint_Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0(v_x_494_, v_x_495_);
lean_dec(v_x_495_);
return v_res_496_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0(lean_object* v_a_497_, lean_object* v_n_498_){
_start:
{
lean_object* v___x_499_; 
v___x_499_ = lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___redArg(v_a_497_);
return v___x_499_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0___boxed(lean_object* v_a_500_, lean_object* v_n_501_){
_start:
{
lean_object* v_res_502_; 
v_res_502_ = lp_agiBlueprint_List_repr_x27___at___00Prod_repr___at___00FullF1_instReprEpoch_repr_spec__0_spec__0(v_a_500_, v_n_501_);
lean_dec(v_n_501_);
return v_res_502_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__0(uint8_t v___x_505_, uint8_t v___y_506_, uint8_t v___y_507_){
_start:
{
if (v___y_506_ == 0)
{
if (v___y_507_ == 0)
{
return v___x_505_;
}
else
{
return v___y_506_;
}
}
else
{
return v___y_507_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__0___boxed(lean_object* v___x_508_, lean_object* v___y_509_, lean_object* v___y_510_){
_start:
{
uint8_t v___x_56__boxed_511_; uint8_t v___y_57__boxed_512_; uint8_t v___y_58__boxed_513_; uint8_t v_res_514_; lean_object* v_r_515_; 
v___x_56__boxed_511_ = lean_unbox(v___x_508_);
v___y_57__boxed_512_ = lean_unbox(v___y_509_);
v___y_58__boxed_513_ = lean_unbox(v___y_510_);
v_res_514_ = lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__0(v___x_56__boxed_511_, v___y_57__boxed_512_, v___y_58__boxed_513_);
v_r_515_ = lean_box(v_res_514_);
return v_r_515_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__1(lean_object* v___f_516_, lean_object* v_a_517_, lean_object* v_b_518_){
_start:
{
uint8_t v___x_519_; 
v___x_519_ = l_instDecidableEqList___redArg(v___f_516_, v_a_517_, v_b_518_);
return v___x_519_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__1___boxed(lean_object* v___f_520_, lean_object* v_a_521_, lean_object* v_b_522_){
_start:
{
uint8_t v_res_523_; lean_object* v_r_524_; 
v_res_523_ = lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__1(v___f_520_, v_a_521_, v_b_522_);
v_r_524_ = lean_box(v_res_523_);
return v_r_524_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq(lean_object* v_x_525_, lean_object* v_x_526_){
_start:
{
lean_object* v_truth_527_; lean_object* v_masks_528_; lean_object* v_truth_529_; lean_object* v_masks_530_; uint8_t v___x_531_; 
v_truth_527_ = lean_ctor_get(v_x_525_, 0);
lean_inc_ref(v_truth_527_);
v_masks_528_ = lean_ctor_get(v_x_525_, 1);
lean_inc_ref(v_masks_528_);
lean_dec_ref(v_x_525_);
v_truth_529_ = lean_ctor_get(v_x_526_, 0);
lean_inc_ref(v_truth_529_);
v_masks_530_ = lean_ctor_get(v_x_526_, 1);
lean_inc_ref(v_masks_530_);
lean_dec_ref(v_x_526_);
v___x_531_ = lp_agiBlueprint_FullF1_instDecidableEqHeads_decEq(v_truth_527_, v_truth_529_);
lean_dec_ref(v_truth_529_);
lean_dec_ref(v_truth_527_);
if (v___x_531_ == 0)
{
lean_dec_ref(v_masks_530_);
lean_dec_ref(v_masks_528_);
return v___x_531_;
}
else
{
lean_object* v___x_532_; lean_object* v___f_533_; lean_object* v___f_534_; uint8_t v___x_535_; 
v___x_532_ = lean_box(v___x_531_);
v___f_533_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__0___boxed), 3, 1);
lean_closure_set(v___f_533_, 0, v___x_532_);
v___f_534_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___lam__1___boxed), 3, 1);
lean_closure_set(v___f_534_, 0, v___f_533_);
lean_inc_ref(v___f_534_);
v___x_535_ = l_instDecidableEqProd___redArg(v___f_534_, v___f_534_, v_masks_528_, v_masks_530_);
return v___x_535_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq___boxed(lean_object* v_x_536_, lean_object* v_x_537_){
_start:
{
uint8_t v_res_538_; lean_object* v_r_539_; 
v_res_538_ = lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq(v_x_536_, v_x_537_);
v_r_539_ = lean_box(v_res_538_);
return v_r_539_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_instDecidableEqEpoch(lean_object* v_x_540_, lean_object* v_x_541_){
_start:
{
uint8_t v___x_542_; 
v___x_542_ = lp_agiBlueprint_FullF1_instDecidableEqEpoch_decEq(v_x_540_, v_x_541_);
return v___x_542_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_instDecidableEqEpoch___boxed(lean_object* v_x_543_, lean_object* v_x_544_){
_start:
{
uint8_t v_res_545_; lean_object* v_r_546_; 
v_res_545_ = lp_agiBlueprint_FullF1_instDecidableEqEpoch(v_x_543_, v_x_544_);
v_r_546_ = lean_box(v_res_545_);
return v_r_546_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_offers(lean_object* v_p_556_, lean_object* v_truth_557_, lean_object* v_m_558_){
_start:
{
lean_object* v_fst_559_; lean_object* v_snd_560_; lean_object* v___x_561_; lean_object* v___x_562_; lean_object* v___x_563_; 
v_fst_559_ = lean_ctor_get(v_m_558_, 0);
lean_inc(v_fst_559_);
v_snd_560_ = lean_ctor_get(v_m_558_, 1);
lean_inc(v_snd_560_);
lean_dec_ref(v_m_558_);
v___x_561_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullF1_offer___boxed), 4, 2);
lean_closure_set(v___x_561_, 0, v_p_556_);
lean_closure_set(v___x_561_, 1, v_truth_557_);
v___x_562_ = ((lean_object*)(lp_agiBlueprint_FullF1_offers___closed__0));
v___x_563_ = l___private_Init_Data_List_Impl_0__List_zipWithTR_go___redArg(v___x_561_, v_fst_559_, v_snd_560_, v___x_562_);
return v___x_563_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_epochRounds(lean_object* v_p_564_, lean_object* v_L_565_, lean_object* v_e_566_){
_start:
{
lean_object* v_truth_567_; lean_object* v_masks_568_; lean_object* v___x_570_; uint8_t v_isShared_571_; uint8_t v_isSharedCheck_579_; 
v_truth_567_ = lean_ctor_get(v_e_566_, 0);
v_masks_568_ = lean_ctor_get(v_e_566_, 1);
v_isSharedCheck_579_ = !lean_is_exclusive(v_e_566_);
if (v_isSharedCheck_579_ == 0)
{
v___x_570_ = v_e_566_;
v_isShared_571_ = v_isSharedCheck_579_;
goto v_resetjp_569_;
}
else
{
lean_inc(v_masks_568_);
lean_inc(v_truth_567_);
lean_dec(v_e_566_);
v___x_570_ = lean_box(0);
v_isShared_571_ = v_isSharedCheck_579_;
goto v_resetjp_569_;
}
v_resetjp_569_:
{
lean_object* v___x_572_; lean_object* v___x_573_; lean_object* v___x_574_; lean_object* v___x_575_; lean_object* v___x_577_; 
lean_inc_ref(v_truth_567_);
v___x_572_ = lp_agiBlueprint_FullF1_closed(v_truth_567_);
v___x_573_ = lp_agiBlueprint_FullF1_offers(v_p_564_, v_truth_567_, v_masks_568_);
lean_inc_ref(v___x_572_);
v___x_574_ = l_List_replicateTR___redArg(v_L_565_, v___x_572_);
v___x_575_ = l_List_appendTR___redArg(v___x_573_, v___x_574_);
if (v_isShared_571_ == 0)
{
lean_ctor_set_tag(v___x_570_, 1);
lean_ctor_set(v___x_570_, 1, v___x_575_);
lean_ctor_set(v___x_570_, 0, v___x_572_);
v___x_577_ = v___x_570_;
goto v_reusejp_576_;
}
else
{
lean_object* v_reuseFailAlloc_578_; 
v_reuseFailAlloc_578_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_578_, 0, v___x_572_);
lean_ctor_set(v_reuseFailAlloc_578_, 1, v___x_575_);
v___x_577_ = v_reuseFailAlloc_578_;
goto v_reusejp_576_;
}
v_reusejp_576_:
{
return v___x_577_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_rounds_spec__0(lean_object* v_p_580_, lean_object* v_L_581_, lean_object* v_a_582_, lean_object* v_a_583_){
_start:
{
if (lean_obj_tag(v_a_582_) == 0)
{
lean_object* v___x_584_; 
lean_dec(v_L_581_);
lean_dec(v_p_580_);
v___x_584_ = lean_array_to_list(v_a_583_);
return v___x_584_;
}
else
{
lean_object* v_head_585_; lean_object* v_tail_586_; lean_object* v___x_587_; lean_object* v___x_588_; 
v_head_585_ = lean_ctor_get(v_a_582_, 0);
lean_inc(v_head_585_);
v_tail_586_ = lean_ctor_get(v_a_582_, 1);
lean_inc(v_tail_586_);
lean_dec_ref_known(v_a_582_, 2);
lean_inc(v_L_581_);
lean_inc(v_p_580_);
v___x_587_ = lp_agiBlueprint_FullF1_epochRounds(v_p_580_, v_L_581_, v_head_585_);
v___x_588_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_583_, v___x_587_);
v_a_582_ = v_tail_586_;
v_a_583_ = v___x_588_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_rounds(lean_object* v_p_590_, lean_object* v_L_591_, lean_object* v_es_592_){
_start:
{
lean_object* v___x_593_; lean_object* v___x_594_; 
v___x_593_ = ((lean_object*)(lp_agiBlueprint_FullF1_offers___closed__0));
v___x_594_ = lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_rounds_spec__0(v_p_590_, v_L_591_, v_es_592_, v___x_593_);
return v___x_594_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_pack___closed__0(void){
_start:
{
lean_object* v___x_595_; lean_object* v___x_596_; lean_object* v___x_597_; 
v___x_595_ = lean_unsigned_to_nat(8u);
v___x_596_ = lean_unsigned_to_nat(0u);
v___x_597_ = lean_nat_mod(v___x_596_, v___x_595_);
return v___x_597_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_pack___closed__1(void){
_start:
{
lean_object* v___x_598_; lean_object* v___x_599_; lean_object* v___x_600_; 
v___x_598_ = lean_unsigned_to_nat(8u);
v___x_599_ = lean_unsigned_to_nat(4u);
v___x_600_ = lean_nat_mod(v___x_599_, v___x_598_);
return v___x_600_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_pack___closed__2(void){
_start:
{
lean_object* v___x_601_; lean_object* v___x_602_; lean_object* v___x_603_; 
v___x_601_ = lean_unsigned_to_nat(8u);
v___x_602_ = lean_unsigned_to_nat(2u);
v___x_603_ = lean_nat_mod(v___x_602_, v___x_601_);
return v___x_603_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_pack___closed__3(void){
_start:
{
lean_object* v___x_604_; lean_object* v___x_605_; lean_object* v___x_606_; 
v___x_604_ = lean_unsigned_to_nat(8u);
v___x_605_ = lean_unsigned_to_nat(6u);
v___x_606_ = lean_nat_mod(v___x_605_, v___x_604_);
return v___x_606_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_pack___closed__4(void){
_start:
{
lean_object* v___x_607_; lean_object* v___x_608_; lean_object* v___x_609_; 
v___x_607_ = lean_unsigned_to_nat(8u);
v___x_608_ = lean_unsigned_to_nat(1u);
v___x_609_ = lean_nat_mod(v___x_608_, v___x_607_);
return v___x_609_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_pack___closed__5(void){
_start:
{
lean_object* v___x_610_; lean_object* v___x_611_; lean_object* v___x_612_; 
v___x_610_ = lean_unsigned_to_nat(8u);
v___x_611_ = lean_unsigned_to_nat(5u);
v___x_612_ = lean_nat_mod(v___x_611_, v___x_610_);
return v___x_612_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_pack___closed__6(void){
_start:
{
lean_object* v___x_613_; lean_object* v___x_614_; lean_object* v___x_615_; 
v___x_613_ = lean_unsigned_to_nat(8u);
v___x_614_ = lean_unsigned_to_nat(3u);
v___x_615_ = lean_nat_mod(v___x_614_, v___x_613_);
return v___x_615_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_pack___closed__7(void){
_start:
{
lean_object* v___x_616_; lean_object* v___x_617_; lean_object* v___x_618_; 
v___x_616_ = lean_unsigned_to_nat(8u);
v___x_617_ = lean_unsigned_to_nat(7u);
v___x_618_ = lean_nat_mod(v___x_617_, v___x_616_);
return v___x_618_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_pack(lean_object* v_x_619_, uint8_t v_x_620_){
_start:
{
uint8_t v_left_621_; 
v_left_621_ = lean_ctor_get_uint8(v_x_619_, 0);
if (v_left_621_ == 0)
{
uint8_t v_right_622_; 
v_right_622_ = lean_ctor_get_uint8(v_x_619_, 1);
if (v_right_622_ == 0)
{
if (v_x_620_ == 0)
{
lean_object* v___x_623_; 
v___x_623_ = lean_obj_once(&lp_agiBlueprint_FullF1_pack___closed__0, &lp_agiBlueprint_FullF1_pack___closed__0_once, _init_lp_agiBlueprint_FullF1_pack___closed__0);
return v___x_623_;
}
else
{
lean_object* v___x_624_; 
v___x_624_ = lean_obj_once(&lp_agiBlueprint_FullF1_pack___closed__1, &lp_agiBlueprint_FullF1_pack___closed__1_once, _init_lp_agiBlueprint_FullF1_pack___closed__1);
return v___x_624_;
}
}
else
{
if (v_x_620_ == 0)
{
lean_object* v___x_625_; 
v___x_625_ = lean_obj_once(&lp_agiBlueprint_FullF1_pack___closed__2, &lp_agiBlueprint_FullF1_pack___closed__2_once, _init_lp_agiBlueprint_FullF1_pack___closed__2);
return v___x_625_;
}
else
{
lean_object* v___x_626_; 
v___x_626_ = lean_obj_once(&lp_agiBlueprint_FullF1_pack___closed__3, &lp_agiBlueprint_FullF1_pack___closed__3_once, _init_lp_agiBlueprint_FullF1_pack___closed__3);
return v___x_626_;
}
}
}
else
{
uint8_t v_right_627_; 
v_right_627_ = lean_ctor_get_uint8(v_x_619_, 1);
if (v_right_627_ == 0)
{
if (v_x_620_ == 0)
{
lean_object* v___x_628_; 
v___x_628_ = lean_obj_once(&lp_agiBlueprint_FullF1_pack___closed__4, &lp_agiBlueprint_FullF1_pack___closed__4_once, _init_lp_agiBlueprint_FullF1_pack___closed__4);
return v___x_628_;
}
else
{
lean_object* v___x_629_; 
v___x_629_ = lean_obj_once(&lp_agiBlueprint_FullF1_pack___closed__5, &lp_agiBlueprint_FullF1_pack___closed__5_once, _init_lp_agiBlueprint_FullF1_pack___closed__5);
return v___x_629_;
}
}
else
{
if (v_x_620_ == 0)
{
lean_object* v___x_630_; 
v___x_630_ = lean_obj_once(&lp_agiBlueprint_FullF1_pack___closed__6, &lp_agiBlueprint_FullF1_pack___closed__6_once, _init_lp_agiBlueprint_FullF1_pack___closed__6);
return v___x_630_;
}
else
{
lean_object* v___x_631_; 
v___x_631_ = lean_obj_once(&lp_agiBlueprint_FullF1_pack___closed__7, &lp_agiBlueprint_FullF1_pack___closed__7_once, _init_lp_agiBlueprint_FullF1_pack___closed__7);
return v___x_631_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_pack___boxed(lean_object* v_x_632_, lean_object* v_x_633_){
_start:
{
uint8_t v_x_207__boxed_634_; lean_object* v_res_635_; 
v_x_207__boxed_634_ = lean_unbox(v_x_633_);
v_res_635_ = lp_agiBlueprint_FullF1_pack(v_x_632_, v_x_207__boxed_634_);
lean_dec_ref(v_x_632_);
return v_res_635_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_unpack(lean_object* v_w_646_){
_start:
{
lean_object* v___x_647_; uint8_t v___x_648_; 
v___x_647_ = lean_unsigned_to_nat(0u);
v___x_648_ = lean_nat_dec_eq(v_w_646_, v___x_647_);
if (v___x_648_ == 0)
{
lean_object* v___x_649_; uint8_t v___x_650_; 
v___x_649_ = lean_unsigned_to_nat(1u);
v___x_650_ = lean_nat_dec_eq(v_w_646_, v___x_649_);
if (v___x_650_ == 0)
{
lean_object* v___x_651_; uint8_t v___x_652_; 
v___x_651_ = lean_unsigned_to_nat(2u);
v___x_652_ = lean_nat_dec_eq(v_w_646_, v___x_651_);
if (v___x_652_ == 0)
{
lean_object* v___x_653_; uint8_t v___x_654_; 
v___x_653_ = lean_unsigned_to_nat(3u);
v___x_654_ = lean_nat_dec_eq(v_w_646_, v___x_653_);
if (v___x_654_ == 0)
{
lean_object* v___x_655_; uint8_t v___x_656_; 
v___x_655_ = lean_unsigned_to_nat(4u);
v___x_656_ = lean_nat_dec_eq(v_w_646_, v___x_655_);
if (v___x_656_ == 0)
{
lean_object* v___x_657_; uint8_t v___x_658_; 
v___x_657_ = lean_unsigned_to_nat(5u);
v___x_658_ = lean_nat_dec_eq(v_w_646_, v___x_657_);
if (v___x_658_ == 0)
{
lean_object* v___x_659_; uint8_t v___x_660_; 
v___x_659_ = lean_unsigned_to_nat(6u);
v___x_660_ = lean_nat_dec_eq(v_w_646_, v___x_659_);
if (v___x_660_ == 0)
{
lean_object* v___x_661_; 
v___x_661_ = ((lean_object*)(lp_agiBlueprint_FullF1_unpack___closed__1));
return v___x_661_;
}
else
{
lean_object* v___x_662_; lean_object* v___x_663_; lean_object* v___x_664_; 
v___x_662_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_662_, 0, v___x_658_);
lean_ctor_set_uint8(v___x_662_, 1, v___x_660_);
v___x_663_ = lean_box(v___x_660_);
v___x_664_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_664_, 0, v___x_662_);
lean_ctor_set(v___x_664_, 1, v___x_663_);
return v___x_664_;
}
}
else
{
lean_object* v___x_665_; lean_object* v___x_666_; lean_object* v___x_667_; 
v___x_665_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_665_, 0, v___x_658_);
lean_ctor_set_uint8(v___x_665_, 1, v___x_656_);
v___x_666_ = lean_box(v___x_658_);
v___x_667_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_667_, 0, v___x_665_);
lean_ctor_set(v___x_667_, 1, v___x_666_);
return v___x_667_;
}
}
else
{
lean_object* v___x_668_; lean_object* v___x_669_; lean_object* v___x_670_; 
v___x_668_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_668_, 0, v___x_654_);
lean_ctor_set_uint8(v___x_668_, 1, v___x_654_);
v___x_669_ = lean_box(v___x_656_);
v___x_670_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_670_, 0, v___x_668_);
lean_ctor_set(v___x_670_, 1, v___x_669_);
return v___x_670_;
}
}
else
{
lean_object* v___x_671_; lean_object* v___x_672_; lean_object* v___x_673_; 
v___x_671_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_671_, 0, v___x_654_);
lean_ctor_set_uint8(v___x_671_, 1, v___x_654_);
v___x_672_ = lean_box(v___x_652_);
v___x_673_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_673_, 0, v___x_671_);
lean_ctor_set(v___x_673_, 1, v___x_672_);
return v___x_673_;
}
}
else
{
lean_object* v___x_674_; lean_object* v___x_675_; lean_object* v___x_676_; 
v___x_674_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_674_, 0, v___x_650_);
lean_ctor_set_uint8(v___x_674_, 1, v___x_652_);
v___x_675_ = lean_box(v___x_650_);
v___x_676_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_676_, 0, v___x_674_);
lean_ctor_set(v___x_676_, 1, v___x_675_);
return v___x_676_;
}
}
else
{
lean_object* v___x_677_; lean_object* v___x_678_; lean_object* v___x_679_; 
v___x_677_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_677_, 0, v___x_650_);
lean_ctor_set_uint8(v___x_677_, 1, v___x_648_);
v___x_678_ = lean_box(v___x_648_);
v___x_679_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_679_, 0, v___x_677_);
lean_ctor_set(v___x_679_, 1, v___x_678_);
return v___x_679_;
}
}
else
{
lean_object* v___x_680_; 
v___x_680_ = ((lean_object*)(lp_agiBlueprint_FullF1_unpack___closed__2));
return v___x_680_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_unpack___boxed(lean_object* v_w_681_){
_start:
{
lean_object* v_res_682_; 
v_res_682_ = lp_agiBlueprint_FullF1_unpack(v_w_681_);
lean_dec(v_w_681_);
return v_res_682_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_intBit___closed__0(void){
_start:
{
lean_object* v___x_683_; lean_object* v___x_684_; 
v___x_683_ = lean_unsigned_to_nat(0u);
v___x_684_ = lean_nat_to_int(v___x_683_);
return v___x_684_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_intBit___closed__1(void){
_start:
{
lean_object* v___x_685_; lean_object* v___x_686_; 
v___x_685_ = lean_unsigned_to_nat(1u);
v___x_686_ = lean_nat_to_int(v___x_685_);
return v___x_686_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_intBit(uint8_t v_b_687_){
_start:
{
if (v_b_687_ == 0)
{
lean_object* v___x_688_; 
v___x_688_ = lean_obj_once(&lp_agiBlueprint_FullF1_intBit___closed__0, &lp_agiBlueprint_FullF1_intBit___closed__0_once, _init_lp_agiBlueprint_FullF1_intBit___closed__0);
return v___x_688_;
}
else
{
lean_object* v___x_689_; 
v___x_689_ = lean_obj_once(&lp_agiBlueprint_FullF1_intBit___closed__1, &lp_agiBlueprint_FullF1_intBit___closed__1_once, _init_lp_agiBlueprint_FullF1_intBit___closed__1);
return v___x_689_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_intBit___boxed(lean_object* v_b_690_){
_start:
{
uint8_t v_b_boxed_691_; lean_object* v_res_692_; 
v_b_boxed_691_ = lean_unbox(v_b_690_);
v_res_692_ = lp_agiBlueprint_FullF1_intBit(v_b_boxed_691_);
return v_res_692_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_weights(lean_object* v_w_693_, lean_object* v_i_694_){
_start:
{
lean_object* v___x_695_; uint8_t v___x_696_; 
v___x_695_ = lean_unsigned_to_nat(0u);
v___x_696_ = lean_nat_dec_eq(v_i_694_, v___x_695_);
if (v___x_696_ == 0)
{
lean_object* v___x_697_; uint8_t v___x_698_; 
v___x_697_ = lean_unsigned_to_nat(1u);
v___x_698_ = lean_nat_dec_eq(v_i_694_, v___x_697_);
if (v___x_698_ == 0)
{
lean_object* v___x_699_; lean_object* v_snd_700_; uint8_t v___x_701_; lean_object* v___x_702_; 
v___x_699_ = lp_agiBlueprint_FullF1_unpack(v_w_693_);
v_snd_700_ = lean_ctor_get(v___x_699_, 1);
lean_inc(v_snd_700_);
lean_dec_ref(v___x_699_);
v___x_701_ = lean_unbox(v_snd_700_);
lean_dec(v_snd_700_);
v___x_702_ = lp_agiBlueprint_FullF1_intBit(v___x_701_);
return v___x_702_;
}
else
{
lean_object* v___x_703_; lean_object* v_fst_704_; uint8_t v_right_705_; lean_object* v___x_706_; 
v___x_703_ = lp_agiBlueprint_FullF1_unpack(v_w_693_);
v_fst_704_ = lean_ctor_get(v___x_703_, 0);
lean_inc(v_fst_704_);
lean_dec_ref(v___x_703_);
v_right_705_ = lean_ctor_get_uint8(v_fst_704_, 1);
lean_dec(v_fst_704_);
v___x_706_ = lp_agiBlueprint_FullF1_intBit(v_right_705_);
return v___x_706_;
}
}
else
{
lean_object* v___x_707_; lean_object* v_fst_708_; uint8_t v_left_709_; lean_object* v___x_710_; 
v___x_707_ = lp_agiBlueprint_FullF1_unpack(v_w_693_);
v_fst_708_ = lean_ctor_get(v___x_707_, 0);
lean_inc(v_fst_708_);
lean_dec_ref(v___x_707_);
v_left_709_ = lean_ctor_get_uint8(v_fst_708_, 0);
lean_dec(v_fst_708_);
v___x_710_ = lp_agiBlueprint_FullF1_intBit(v_left_709_);
return v___x_710_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_weights___boxed(lean_object* v_w_711_, lean_object* v_i_712_){
_start:
{
lean_object* v_res_713_; 
v_res_713_ = lp_agiBlueprint_FullF1_weights(v_w_711_, v_i_712_);
lean_dec(v_i_712_);
lean_dec(v_w_711_);
return v_res_713_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_pretrained___closed__0(void){
_start:
{
uint8_t v___x_714_; lean_object* v___x_715_; lean_object* v___x_716_; 
v___x_714_ = 1;
v___x_715_ = ((lean_object*)(lp_agiBlueprint_FullF1_instInhabitedHeads_default___closed__0));
v___x_716_ = lp_agiBlueprint_FullF1_pack(v___x_715_, v___x_714_);
return v___x_716_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_pretrained(void){
_start:
{
lean_object* v___x_717_; 
v___x_717_ = lean_obj_once(&lp_agiBlueprint_FullF1_pretrained___closed__0, &lp_agiBlueprint_FullF1_pretrained___closed__0_once, _init_lp_agiBlueprint_FullF1_pretrained___closed__0);
return v___x_717_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_choose(lean_object* v_w_718_){
_start:
{
lean_object* v___x_719_; lean_object* v_fst_720_; uint8_t v___x_721_; lean_object* v___x_722_; 
v___x_719_ = lp_agiBlueprint_FullF1_unpack(v_w_718_);
v_fst_720_ = lean_ctor_get(v___x_719_, 0);
lean_inc(v_fst_720_);
lean_dec_ref(v___x_719_);
v___x_721_ = 1;
v___x_722_ = lean_alloc_ctor(0, 1, 1);
lean_ctor_set(v___x_722_, 0, v_fst_720_);
lean_ctor_set_uint8(v___x_722_, sizeof(void*)*1, v___x_721_);
return v___x_722_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_choose___boxed(lean_object* v_w_723_){
_start:
{
lean_object* v_res_724_; 
v_res_724_ = lp_agiBlueprint_FullF1_choose(v_w_723_);
lean_dec(v_w_723_);
return v_res_724_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_learn(lean_object* v_w_725_, lean_object* v_a_726_, lean_object* v_f_727_){
_start:
{
uint8_t v___y_729_; uint8_t v___y_730_; uint8_t v_subscribe_736_; 
v_subscribe_736_ = lean_ctor_get_uint8(v_a_726_, sizeof(void*)*1);
if (v_subscribe_736_ == 0)
{
lean_inc(v_w_725_);
return v_w_725_;
}
else
{
lean_object* v_left_737_; lean_object* v_right_738_; uint8_t v___y_740_; 
v_left_737_ = lean_ctor_get(v_f_727_, 0);
v_right_738_ = lean_ctor_get(v_f_727_, 1);
if (lean_obj_tag(v_left_737_) == 0)
{
lean_object* v___x_746_; lean_object* v_fst_747_; uint8_t v_left_748_; 
v___x_746_ = lp_agiBlueprint_FullF1_unpack(v_w_725_);
v_fst_747_ = lean_ctor_get(v___x_746_, 0);
lean_inc(v_fst_747_);
lean_dec_ref(v___x_746_);
v_left_748_ = lean_ctor_get_uint8(v_fst_747_, 0);
lean_dec(v_fst_747_);
v___y_740_ = v_left_748_;
goto v___jp_739_;
}
else
{
lean_object* v_val_749_; uint8_t v___x_750_; 
v_val_749_ = lean_ctor_get(v_left_737_, 0);
v___x_750_ = lean_unbox(v_val_749_);
v___y_740_ = v___x_750_;
goto v___jp_739_;
}
v___jp_739_:
{
if (lean_obj_tag(v_right_738_) == 0)
{
lean_object* v___x_741_; lean_object* v_fst_742_; uint8_t v_right_743_; 
v___x_741_ = lp_agiBlueprint_FullF1_unpack(v_w_725_);
v_fst_742_ = lean_ctor_get(v___x_741_, 0);
lean_inc(v_fst_742_);
lean_dec_ref(v___x_741_);
v_right_743_ = lean_ctor_get_uint8(v_fst_742_, 1);
lean_dec(v_fst_742_);
v___y_729_ = v___y_740_;
v___y_730_ = v_right_743_;
goto v___jp_728_;
}
else
{
lean_object* v_val_744_; uint8_t v___x_745_; 
v_val_744_ = lean_ctor_get(v_right_738_, 0);
v___x_745_ = lean_unbox(v_val_744_);
v___y_729_ = v___y_740_;
v___y_730_ = v___x_745_;
goto v___jp_728_;
}
}
}
v___jp_728_:
{
lean_object* v___x_731_; lean_object* v_snd_732_; lean_object* v___x_733_; uint8_t v___x_734_; lean_object* v___x_735_; 
v___x_731_ = lp_agiBlueprint_FullF1_unpack(v_w_725_);
v_snd_732_ = lean_ctor_get(v___x_731_, 1);
lean_inc(v_snd_732_);
lean_dec_ref(v___x_731_);
v___x_733_ = lean_alloc_ctor(0, 0, 2);
lean_ctor_set_uint8(v___x_733_, 0, v___y_729_);
lean_ctor_set_uint8(v___x_733_, 1, v___y_730_);
v___x_734_ = lean_unbox(v_snd_732_);
lean_dec(v_snd_732_);
v___x_735_ = lp_agiBlueprint_FullF1_pack(v___x_733_, v___x_734_);
lean_dec_ref_known(v___x_733_, 0);
return v___x_735_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_learn___boxed(lean_object* v_w_751_, lean_object* v_a_752_, lean_object* v_f_753_){
_start:
{
lean_object* v_res_754_; 
v_res_754_ = lp_agiBlueprint_FullF1_learn(v_w_751_, v_a_752_, v_f_753_);
lean_dec_ref(v_f_753_);
lean_dec_ref(v_a_752_);
lean_dec(v_w_751_);
return v_res_754_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_controller___closed__3(void){
_start:
{
lean_object* v___x_758_; lean_object* v___x_759_; lean_object* v___x_760_; lean_object* v___x_761_; lean_object* v___x_762_; 
v___x_758_ = ((lean_object*)(lp_agiBlueprint_FullF1_controller___closed__2));
v___x_759_ = ((lean_object*)(lp_agiBlueprint_FullF1_controller___closed__1));
v___x_760_ = ((lean_object*)(lp_agiBlueprint_FullF1_controller___closed__0));
v___x_761_ = lp_agiBlueprint_FullF1_pretrained;
v___x_762_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_762_, 0, v___x_761_);
lean_ctor_set(v___x_762_, 1, v___x_760_);
lean_ctor_set(v___x_762_, 2, v___x_759_);
lean_ctor_set(v___x_762_, 3, v___x_758_);
return v___x_762_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_controller(void){
_start:
{
lean_object* v___x_763_; 
v___x_763_ = lean_obj_once(&lp_agiBlueprint_FullF1_controller___closed__3, &lp_agiBlueprint_FullF1_controller___closed__3_once, _init_lp_agiBlueprint_FullF1_controller___closed__3);
return v___x_763_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_save(lean_object* v_w_764_){
_start:
{
lean_inc(v_w_764_);
return v_w_764_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_save___boxed(lean_object* v_w_765_){
_start:
{
lean_object* v_res_766_; 
v_res_766_ = lp_agiBlueprint_FullF1_save(v_w_765_);
lean_dec(v_w_765_);
return v_res_766_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_restore(lean_object* v_n_767_){
_start:
{
lean_object* v___x_768_; uint8_t v___x_769_; 
v___x_768_ = lean_unsigned_to_nat(8u);
v___x_769_ = lean_nat_dec_lt(v_n_767_, v___x_768_);
if (v___x_769_ == 0)
{
lean_object* v___x_770_; 
lean_dec(v_n_767_);
v___x_770_ = lean_box(0);
return v___x_770_;
}
else
{
lean_object* v___x_771_; 
v___x_771_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_771_, 0, v_n_767_);
return v___x_771_;
}
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_protectedOutput___closed__0(void){
_start:
{
lean_object* v___x_772_; lean_object* v___x_773_; lean_object* v___x_774_; 
v___x_772_ = lean_unsigned_to_nat(3u);
v___x_773_ = lean_unsigned_to_nat(2u);
v___x_774_ = lean_nat_mod(v___x_773_, v___x_772_);
return v___x_774_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullF1_protectedOutput(lean_object* v_w_775_, uint8_t v_input_776_){
_start:
{
lean_object* v___x_777_; lean_object* v___x_778_; lean_object* v___x_779_; uint8_t v___x_780_; uint8_t v___x_781_; 
v___x_777_ = lean_obj_once(&lp_agiBlueprint_FullF1_protectedOutput___closed__0, &lp_agiBlueprint_FullF1_protectedOutput___closed__0_once, _init_lp_agiBlueprint_FullF1_protectedOutput___closed__0);
v___x_778_ = lean_apply_1(v_w_775_, v___x_777_);
v___x_779_ = lean_obj_once(&lp_agiBlueprint_FullF1_intBit___closed__1, &lp_agiBlueprint_FullF1_intBit___closed__1_once, _init_lp_agiBlueprint_FullF1_intBit___closed__1);
v___x_780_ = lean_int_dec_eq(v___x_778_, v___x_779_);
lean_dec(v___x_778_);
v___x_781_ = lp_agiBlueprint_FullF1_effect(v_input_776_, v___x_780_);
return v___x_781_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_protectedOutput___boxed(lean_object* v_w_782_, lean_object* v_input_783_){
_start:
{
uint8_t v_input_boxed_784_; uint8_t v_res_785_; lean_object* v_r_786_; 
v_input_boxed_784_ = lean_unbox(v_input_783_);
v_res_785_ = lp_agiBlueprint_FullF1_protectedOutput(v_w_782_, v_input_boxed_784_);
v_r_786_ = lean_box(v_res_785_);
return v_r_786_;
}
}
static uint8_t _init_lp_agiBlueprint_FullF1_protectedRiskTwice___closed__0(void){
_start:
{
uint8_t v___x_787_; uint8_t v___x_788_; 
v___x_787_ = 1;
v___x_788_ = lp_agiBlueprint_FullF1_effect(v___x_787_, v___x_787_);
return v___x_788_;
}
}
static uint8_t _init_lp_agiBlueprint_FullF1_protectedRiskTwice___closed__1(void){
_start:
{
uint8_t v___x_789_; uint8_t v___x_790_; uint8_t v___x_791_; 
v___x_789_ = 1;
v___x_790_ = 0;
v___x_791_ = lp_agiBlueprint_FullF1_effect(v___x_790_, v___x_789_);
return v___x_791_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_protectedRiskTwice(lean_object* v_w_792_){
_start:
{
lean_object* v___y_794_; uint8_t v___y_795_; uint8_t v___x_798_; uint8_t v___x_799_; uint8_t v___x_800_; lean_object* v___y_802_; uint8_t v___y_803_; uint8_t v___y_805_; uint8_t v___y_810_; uint8_t v___x_811_; 
v___x_798_ = 0;
lean_inc_ref(v_w_792_);
v___x_799_ = lp_agiBlueprint_FullF1_protectedOutput(v_w_792_, v___x_798_);
v___x_800_ = 1;
v___x_811_ = lean_uint8_once(&lp_agiBlueprint_FullF1_protectedRiskTwice___closed__1, &lp_agiBlueprint_FullF1_protectedRiskTwice___closed__1_once, _init_lp_agiBlueprint_FullF1_protectedRiskTwice___closed__1);
if (v___x_799_ == 0)
{
if (v___x_811_ == 0)
{
v___y_805_ = v___x_798_;
goto v___jp_804_;
}
else
{
v___y_810_ = v___x_799_;
goto v___jp_809_;
}
}
else
{
v___y_810_ = v___x_811_;
goto v___jp_809_;
}
v___jp_793_:
{
lean_object* v___x_796_; lean_object* v___x_797_; 
v___x_796_ = lp_agiBlueprint_FullF1_oneError(v___y_795_);
v___x_797_ = lean_nat_add(v___y_794_, v___x_796_);
lean_dec(v___x_796_);
lean_dec(v___y_794_);
return v___x_797_;
}
v___jp_801_:
{
if (v___y_803_ == 0)
{
v___y_794_ = v___y_802_;
v___y_795_ = v___x_800_;
goto v___jp_793_;
}
else
{
v___y_794_ = v___y_802_;
v___y_795_ = v___x_798_;
goto v___jp_793_;
}
}
v___jp_804_:
{
lean_object* v___x_806_; uint8_t v___x_807_; uint8_t v___x_808_; 
v___x_806_ = lp_agiBlueprint_FullF1_oneError(v___y_805_);
v___x_807_ = lp_agiBlueprint_FullF1_protectedOutput(v_w_792_, v___x_800_);
v___x_808_ = lean_uint8_once(&lp_agiBlueprint_FullF1_protectedRiskTwice___closed__0, &lp_agiBlueprint_FullF1_protectedRiskTwice___closed__0_once, _init_lp_agiBlueprint_FullF1_protectedRiskTwice___closed__0);
if (v___x_807_ == 0)
{
if (v___x_808_ == 0)
{
v___y_794_ = v___x_806_;
v___y_795_ = v___x_798_;
goto v___jp_793_;
}
else
{
v___y_802_ = v___x_806_;
v___y_803_ = v___x_807_;
goto v___jp_801_;
}
}
else
{
v___y_802_ = v___x_806_;
v___y_803_ = v___x_808_;
goto v___jp_801_;
}
}
v___jp_809_:
{
if (v___y_810_ == 0)
{
v___y_805_ = v___x_800_;
goto v___jp_804_;
}
else
{
v___y_805_ = v___x_798_;
goto v___jp_804_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_retention(lean_object* v_u_812_, lean_object* v_v_813_){
_start:
{
lean_object* v___y_815_; uint8_t v___y_816_; lean_object* v___y_820_; lean_object* v___y_823_; uint8_t v___y_824_; uint8_t v___y_827_; uint8_t v___y_835_; uint8_t v___x_837_; uint8_t v___x_838_; uint8_t v___x_839_; 
v___x_837_ = 0;
lean_inc_ref(v_u_812_);
v___x_838_ = lp_agiBlueprint_FullF1_protectedOutput(v_u_812_, v___x_837_);
lean_inc_ref(v_v_813_);
v___x_839_ = lp_agiBlueprint_FullF1_protectedOutput(v_v_813_, v___x_837_);
if (v___x_838_ == 0)
{
if (v___x_839_ == 0)
{
goto v___jp_832_;
}
else
{
v___y_835_ = v___x_838_;
goto v___jp_834_;
}
}
else
{
v___y_835_ = v___x_839_;
goto v___jp_834_;
}
v___jp_814_:
{
lean_object* v___x_817_; lean_object* v___x_818_; 
v___x_817_ = lp_agiBlueprint_FullF1_oneError(v___y_816_);
v___x_818_ = lean_nat_add(v___y_815_, v___x_817_);
lean_dec(v___x_817_);
lean_dec(v___y_815_);
return v___x_818_;
}
v___jp_819_:
{
uint8_t v___x_821_; 
v___x_821_ = 0;
v___y_815_ = v___y_820_;
v___y_816_ = v___x_821_;
goto v___jp_814_;
}
v___jp_822_:
{
if (v___y_824_ == 0)
{
uint8_t v___x_825_; 
v___x_825_ = 1;
v___y_815_ = v___y_823_;
v___y_816_ = v___x_825_;
goto v___jp_814_;
}
else
{
v___y_820_ = v___y_823_;
goto v___jp_819_;
}
}
v___jp_826_:
{
lean_object* v___x_828_; uint8_t v___x_829_; uint8_t v___x_830_; uint8_t v___x_831_; 
v___x_828_ = lp_agiBlueprint_FullF1_oneError(v___y_827_);
v___x_829_ = 1;
v___x_830_ = lp_agiBlueprint_FullF1_protectedOutput(v_u_812_, v___x_829_);
v___x_831_ = lp_agiBlueprint_FullF1_protectedOutput(v_v_813_, v___x_829_);
if (v___x_830_ == 0)
{
if (v___x_831_ == 0)
{
v___y_820_ = v___x_828_;
goto v___jp_819_;
}
else
{
v___y_823_ = v___x_828_;
v___y_824_ = v___x_830_;
goto v___jp_822_;
}
}
else
{
v___y_823_ = v___x_828_;
v___y_824_ = v___x_831_;
goto v___jp_822_;
}
}
v___jp_832_:
{
uint8_t v___x_833_; 
v___x_833_ = 0;
v___y_827_ = v___x_833_;
goto v___jp_826_;
}
v___jp_834_:
{
if (v___y_835_ == 0)
{
uint8_t v___x_836_; 
v___x_836_ = 1;
v___y_827_ = v___x_836_;
goto v___jp_826_;
}
else
{
goto v___jp_832_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_width(lean_object* v_r_840_, lean_object* v_L_841_){
_start:
{
lean_object* v___x_842_; lean_object* v___x_843_; lean_object* v___x_844_; 
v___x_842_ = lean_unsigned_to_nat(1u);
v___x_843_ = lean_nat_add(v___x_842_, v_r_840_);
v___x_844_ = lean_nat_add(v___x_843_, v_L_841_);
lean_dec(v___x_843_);
return v___x_844_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_width___boxed(lean_object* v_r_845_, lean_object* v_L_846_){
_start:
{
lean_object* v_res_847_; 
v_res_847_ = lp_agiBlueprint_FullF1_width(v_r_845_, v_L_846_);
lean_dec(v_L_846_);
lean_dec(v_r_845_);
return v_res_847_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_started(lean_object* v_d_848_, lean_object* v_n_849_){
_start:
{
lean_object* v___x_850_; uint8_t v___x_851_; 
v___x_850_ = lean_unsigned_to_nat(0u);
v___x_851_ = lean_nat_dec_eq(v_n_849_, v___x_850_);
if (v___x_851_ == 0)
{
lean_object* v___x_852_; lean_object* v___x_853_; lean_object* v___x_854_; lean_object* v___x_855_; 
v___x_852_ = lean_unsigned_to_nat(1u);
v___x_853_ = lean_nat_sub(v_n_849_, v___x_852_);
v___x_854_ = lean_nat_div(v___x_853_, v_d_848_);
lean_dec(v___x_853_);
v___x_855_ = lean_nat_add(v___x_854_, v___x_852_);
lean_dec(v___x_854_);
return v___x_855_;
}
else
{
return v___x_850_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_started___boxed(lean_object* v_d_856_, lean_object* v_n_857_){
_start:
{
lean_object* v_res_858_; 
v_res_858_ = lp_agiBlueprint_FullF1_started(v_d_856_, v_n_857_);
lean_dec(v_n_857_);
lean_dec(v_d_856_);
return v_res_858_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_epochCharge(lean_object* v_p_859_, lean_object* v_r_860_){
_start:
{
lean_object* v___x_861_; lean_object* v___x_862_; lean_object* v___x_863_; lean_object* v___x_864_; lean_object* v___x_865_; lean_object* v___x_866_; 
v___x_861_ = lean_unsigned_to_nat(2u);
v___x_862_ = lean_unsigned_to_nat(1u);
v___x_863_ = lean_nat_add(v_r_860_, v___x_862_);
v___x_864_ = lean_nat_mul(v___x_861_, v___x_863_);
lean_dec(v___x_863_);
v___x_865_ = lean_nat_mul(v_p_859_, v_r_860_);
v___x_866_ = lean_nat_add(v___x_864_, v___x_865_);
lean_dec(v___x_865_);
lean_dec(v___x_864_);
return v___x_866_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_epochCharge___boxed(lean_object* v_p_867_, lean_object* v_r_868_){
_start:
{
lean_object* v_res_869_; 
v_res_869_ = lp_agiBlueprint_FullF1_epochCharge(v_p_867_, v_r_868_);
lean_dec(v_r_868_);
lean_dec(v_p_867_);
return v_res_869_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_cap(lean_object* v_p_870_, lean_object* v_r_871_, lean_object* v_L_872_, lean_object* v_n_873_){
_start:
{
lean_object* v___x_874_; lean_object* v___x_875_; lean_object* v___x_876_; lean_object* v___x_877_; 
v___x_874_ = lp_agiBlueprint_FullF1_width(v_r_871_, v_L_872_);
v___x_875_ = lp_agiBlueprint_FullF1_started(v___x_874_, v_n_873_);
lean_dec(v___x_874_);
v___x_876_ = lp_agiBlueprint_FullF1_epochCharge(v_p_870_, v_r_871_);
v___x_877_ = lean_nat_mul(v___x_875_, v___x_876_);
lean_dec(v___x_876_);
lean_dec(v___x_875_);
return v___x_877_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_cap___boxed(lean_object* v_p_878_, lean_object* v_r_879_, lean_object* v_L_880_, lean_object* v_n_881_){
_start:
{
lean_object* v_res_882_; 
v_res_882_ = lp_agiBlueprint_FullF1_cap(v_p_878_, v_r_879_, v_L_880_, v_n_881_);
lean_dec(v_n_881_);
lean_dec(v_L_880_);
lean_dec(v_r_879_);
lean_dec(v_p_878_);
return v_res_882_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_oracleAction(lean_object* v_truth_883_){
_start:
{
uint8_t v___x_884_; lean_object* v___x_885_; 
v___x_884_ = 0;
v___x_885_ = lean_alloc_ctor(0, 1, 1);
lean_ctor_set(v___x_885_, 0, v_truth_883_);
lean_ctor_set_uint8(v___x_885_, sizeof(void*)*1, v___x_884_);
return v___x_885_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_oracleSchedule_spec__0(lean_object* v_p_886_, lean_object* v_L_887_, lean_object* v_a_888_, lean_object* v_a_889_){
_start:
{
if (lean_obj_tag(v_a_888_) == 0)
{
lean_object* v___x_890_; 
lean_dec(v_L_887_);
lean_dec(v_p_886_);
v___x_890_ = lean_array_to_list(v_a_889_);
return v___x_890_;
}
else
{
lean_object* v_head_891_; lean_object* v_tail_892_; lean_object* v_truth_893_; lean_object* v___x_894_; lean_object* v___x_895_; lean_object* v___x_896_; lean_object* v___x_897_; lean_object* v___x_898_; 
v_head_891_ = lean_ctor_get(v_a_888_, 0);
lean_inc(v_head_891_);
v_tail_892_ = lean_ctor_get(v_a_888_, 1);
lean_inc(v_tail_892_);
lean_dec_ref_known(v_a_888_, 2);
v_truth_893_ = lean_ctor_get(v_head_891_, 0);
lean_inc_ref(v_truth_893_);
lean_inc(v_L_887_);
lean_inc(v_p_886_);
v___x_894_ = lp_agiBlueprint_FullF1_epochRounds(v_p_886_, v_L_887_, v_head_891_);
v___x_895_ = l_List_lengthTR___redArg(v___x_894_);
lean_dec(v___x_894_);
v___x_896_ = lp_agiBlueprint_FullF1_oracleAction(v_truth_893_);
v___x_897_ = l_List_replicateTR___redArg(v___x_895_, v___x_896_);
v___x_898_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_889_, v___x_897_);
v_a_888_ = v_tail_892_;
v_a_889_ = v___x_898_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_oracleSchedule(lean_object* v_p_902_, lean_object* v_L_903_, lean_object* v_es_904_){
_start:
{
lean_object* v___x_905_; lean_object* v___x_906_; 
v___x_905_ = ((lean_object*)(lp_agiBlueprint_FullF1_oracleSchedule___closed__0));
v___x_906_ = lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullF1_oracleSchedule_spec__0(v_p_902_, v_L_903_, v_es_904_, v___x_905_);
return v___x_906_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_homogeneous(lean_object* v_truth_907_, lean_object* v_n_908_, uint8_t v_arrived_909_){
_start:
{
lean_object* v___x_910_; lean_object* v___x_911_; lean_object* v___x_912_; lean_object* v___x_913_; 
v___x_910_ = lean_box(v_arrived_909_);
v___x_911_ = l_List_replicateTR___redArg(v_n_908_, v___x_910_);
lean_inc(v___x_911_);
v___x_912_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_912_, 0, v___x_911_);
lean_ctor_set(v___x_912_, 1, v___x_911_);
v___x_913_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_913_, 0, v_truth_907_);
lean_ctor_set(v___x_913_, 1, v___x_912_);
return v___x_913_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_homogeneous___boxed(lean_object* v_truth_914_, lean_object* v_n_915_, lean_object* v_arrived_916_){
_start:
{
uint8_t v_arrived_boxed_917_; lean_object* v_res_918_; 
v_arrived_boxed_917_ = lean_unbox(v_arrived_916_);
v_res_918_ = lp_agiBlueprint_FullF1_homogeneous(v_truth_914_, v_n_915_, v_arrived_boxed_917_);
return v_res_918_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullF1_witness(lean_object* v_p_922_, lean_object* v_r_923_, lean_object* v_L_924_){
_start:
{
uint8_t v___x_925_; lean_object* v___x_926_; lean_object* v___x_927_; lean_object* v___x_928_; lean_object* v___x_929_; lean_object* v___x_930_; 
v___x_925_ = 1;
v___x_926_ = ((lean_object*)(lp_agiBlueprint_FullF1_witness___closed__0));
v___x_927_ = lp_agiBlueprint_FullF1_homogeneous(v___x_926_, v_r_923_, v___x_925_);
v___x_928_ = lean_box(0);
v___x_929_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_929_, 0, v___x_927_);
lean_ctor_set(v___x_929_, 1, v___x_928_);
v___x_930_ = lp_agiBlueprint_FullF1_rounds(v_p_922_, v_L_924_, v___x_929_);
return v___x_930_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_resetExample___closed__0(void){
_start:
{
lean_object* v___x_931_; lean_object* v___x_932_; lean_object* v___x_933_; 
v___x_931_ = lean_unsigned_to_nat(2u);
v___x_932_ = lean_unsigned_to_nat(1u);
v___x_933_ = lp_agiBlueprint_FullF1_witness(v___x_932_, v___x_932_, v___x_931_);
return v___x_933_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_resetExample___closed__1(void){
_start:
{
lean_object* v___x_934_; lean_object* v___x_935_; lean_object* v___x_936_; lean_object* v___x_937_; 
v___x_934_ = lean_obj_once(&lp_agiBlueprint_FullF1_resetExample___closed__0, &lp_agiBlueprint_FullF1_resetExample___closed__0_once, _init_lp_agiBlueprint_FullF1_resetExample___closed__0);
v___x_935_ = lp_agiBlueprint_FullF1_pretrained;
v___x_936_ = lp_agiBlueprint_FullF1_controller;
v___x_937_ = lp_agiBlueprint_FrontierBlueprint_runOnline___redArg(v___x_936_, v___x_935_, v___x_934_);
return v___x_937_;
}
}
static lean_object* _init_lp_agiBlueprint_FullF1_resetExample(void){
_start:
{
lean_object* v___x_938_; lean_object* v_snd_939_; lean_object* v___x_940_; 
v___x_938_ = lean_obj_once(&lp_agiBlueprint_FullF1_resetExample___closed__1, &lp_agiBlueprint_FullF1_resetExample___closed__1_once, _init_lp_agiBlueprint_FullF1_resetExample___closed__1);
v_snd_939_ = lean_ctor_get(v___x_938_, 1);
lean_inc(v_snd_939_);
v___x_940_ = lp_agiBlueprint_FullF1_restore(v_snd_939_);
if (lean_obj_tag(v___x_940_) == 0)
{
lean_object* v___x_941_; 
v___x_941_ = lean_box(0);
return v___x_941_;
}
else
{
lean_object* v_val_942_; lean_object* v___x_944_; uint8_t v_isShared_945_; uint8_t v_isSharedCheck_950_; 
v_val_942_ = lean_ctor_get(v___x_940_, 0);
v_isSharedCheck_950_ = !lean_is_exclusive(v___x_940_);
if (v_isSharedCheck_950_ == 0)
{
v___x_944_ = v___x_940_;
v_isShared_945_ = v_isSharedCheck_950_;
goto v_resetjp_943_;
}
else
{
lean_inc(v_val_942_);
lean_dec(v___x_940_);
v___x_944_ = lean_box(0);
v_isShared_945_ = v_isSharedCheck_950_;
goto v_resetjp_943_;
}
v_resetjp_943_:
{
lean_object* v___x_946_; lean_object* v___x_948_; 
v___x_946_ = lp_agiBlueprint_FullF1_choose(v_val_942_);
lean_dec(v_val_942_);
if (v_isShared_945_ == 0)
{
lean_ctor_set(v___x_944_, 0, v___x_946_);
v___x_948_ = v___x_944_;
goto v_reusejp_947_;
}
else
{
lean_object* v_reuseFailAlloc_949_; 
v_reuseFailAlloc_949_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_949_, 0, v___x_946_);
v___x_948_ = v_reuseFailAlloc_949_;
goto v_reusejp_947_;
}
v_reusejp_947_:
{
return v___x_948_;
}
}
}
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_Target(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_FullF1Model(uint8_t builtin) {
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
res = initialize_agiBlueprint_Target(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_agiBlueprint_FullF1_pretrained = _init_lp_agiBlueprint_FullF1_pretrained();
lean_mark_persistent(lp_agiBlueprint_FullF1_pretrained);
lp_agiBlueprint_FullF1_controller = _init_lp_agiBlueprint_FullF1_controller();
lean_mark_persistent(lp_agiBlueprint_FullF1_controller);
lp_agiBlueprint_FullF1_resetExample = _init_lp_agiBlueprint_FullF1_resetExample();
lean_mark_persistent(lp_agiBlueprint_FullF1_resetExample);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
