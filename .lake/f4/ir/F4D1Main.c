// Lean compiler output
// Module: F4D1Main
// Imports: public import Init public meta import Init public import F4Target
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
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* lean_nat_pow(lean_object*, lean_object*);
lean_object* lean_nat_div(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_toNat_x3f(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* l_List_replicateTR___redArg(lean_object*, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* l_List_range(lean_object*);
lean_object* l_List_drop___redArg(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* l_List_get_x21Internal___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_bestAction___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_reserve___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_answerCell___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_robustRisk___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
lean_object* l_List_foldl___at___00List_max_x3f___at___00Std_Sat_CNF_Clause_maxLiteral_spec__1_spec__1(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_firstDelivery(lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* l_IO_FS_Stream_putStrLn(lean_object*, lean_object*);
lean_object* lean_get_stdin();
lean_object* lean_get_stdout();
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_digit(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_digit___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_F4D1_model___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4D1_model___lam__0___boxed, .m_arity = 5, .m_num_fixed = 2, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4D1_model___closed__0 = (const lean_object*)&lp_agiBlueprint_F4D1_model___closed__0_value;
static const lean_closure_object lp_agiBlueprint_F4D1_model___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*4, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4D1_model___lam__1___boxed, .m_arity = 7, .m_num_fixed = 4, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)(((size_t)(3) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4D1_model___closed__1 = (const lean_object*)&lp_agiBlueprint_F4D1_model___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_F4D1_model___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(3) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4D1_model___closed__2 = (const lean_object*)&lp_agiBlueprint_F4D1_model___closed__2_value;
static const lean_closure_object lp_agiBlueprint_F4D1_model___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*4, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4D1_model___lam__2___boxed, .m_arity = 5, .m_num_fixed = 4, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4D1_model___closed__2_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4D1_model___closed__3 = (const lean_object*)&lp_agiBlueprint_F4D1_model___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_F4D1_model___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4D1_model___closed__2_value)}};
static const lean_object* lp_agiBlueprint_F4D1_model___closed__4 = (const lean_object*)&lp_agiBlueprint_F4D1_model___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_F4D1_model___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4D1_model___closed__4_value)}};
static const lean_object* lp_agiBlueprint_F4D1_model___closed__5 = (const lean_object*)&lp_agiBlueprint_F4D1_model___closed__5_value;
static const lean_closure_object lp_agiBlueprint_F4D1_model___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*4, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4D1_model___lam__3___boxed, .m_arity = 6, .m_num_fixed = 4, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)(((size_t)(4) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4D1_model___closed__6 = (const lean_object*)&lp_agiBlueprint_F4D1_model___closed__6_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_sym(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_sym___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4D1_parseRound_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4D1_parseRound_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRound___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRound___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4D1_parseRound_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4D1_parseRound_spec__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4D1_parseRound___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 30, .m_capacity = 30, .m_length = 29, .m_data = "expected fifteen round fields"};
static const lean_object* lp_agiBlueprint_F4D1_parseRound___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_F4D1_parseRound___redArg___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4D1_parseRound___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4D1_parseRound___redArg___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4D1_parseRound___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint_F4D1_parseRound___redArg___closed__1_value;
static const lean_array_object lp_agiBlueprint_F4D1_parseRound___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_F4D1_parseRound___redArg___closed__2 = (const lean_object*)&lp_agiBlueprint_F4D1_parseRound___redArg___closed__2_value;
static lean_once_cell_t lp_agiBlueprint_F4D1_parseRound___redArg___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4D1_parseRound___redArg___closed__3;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRound___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRound(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRound___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_F4D1_parseRounds___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4D1_parseRounds___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_F4D1_parseRounds___redArg___closed__0_value;
static const lean_string_object lp_agiBlueprint_F4D1_parseRounds___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "extra round fields"};
static const lean_object* lp_agiBlueprint_F4D1_parseRounds___redArg___closed__1 = (const lean_object*)&lp_agiBlueprint_F4D1_parseRounds___redArg___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_F4D1_parseRounds___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4D1_parseRounds___redArg___closed__1_value)}};
static const lean_object* lp_agiBlueprint_F4D1_parseRounds___redArg___closed__2 = (const lean_object*)&lp_agiBlueprint_F4D1_parseRounds___redArg___closed__2_value;
static const lean_array_object lp_agiBlueprint_F4D1_parseRounds___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_F4D1_parseRounds___redArg___closed__3 = (const lean_object*)&lp_agiBlueprint_F4D1_parseRounds___redArg___closed__3_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRounds___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRounds___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRounds(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRounds___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4D1_mask_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldr___at___00List_sum___at___00F4D1_mask_spec__1_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldr___at___00List_sum___at___00F4D1_mask_spec__1_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_sum___at___00F4D1_mask_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_sum___at___00F4D1_mask_spec__1___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_mask(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__7___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__6___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4D1_audit_spec__4___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4D1_audit_spec__7___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4D1_audit_spec__3___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4D1_audit_spec__9___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4D1_audit_spec__5_spec__8___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___redArg___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4D1_audit_spec__8(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_audit(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4D1_audit_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4D1_audit_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4D1_audit_spec__7(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4D1_audit_spec__9(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__6(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4D1_audit_spec__5_spec__8(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__7(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4D1_line_spec__1(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_List_mapM_loop___at___00F4D1_line_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "invalid integer: "};
static const lean_object* lp_agiBlueprint_List_mapM_loop___at___00F4D1_line_spec__0___closed__0 = (const lean_object*)&lp_agiBlueprint_List_mapM_loop___at___00F4D1_line_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapM_loop___at___00F4D1_line_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_agiBlueprint_F4D1_line___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "missing header"};
static const lean_object* lp_agiBlueprint_F4D1_line___closed__0 = (const lean_object*)&lp_agiBlueprint_F4D1_line___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4D1_line___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4D1_line___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4D1_line___closed__1 = (const lean_object*)&lp_agiBlueprint_F4D1_line___closed__1_value;
static const lean_string_object lp_agiBlueprint_F4D1_line___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_agiBlueprint_F4D1_line___closed__2 = (const lean_object*)&lp_agiBlueprint_F4D1_line___closed__2_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_line(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* _lean_main();
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_digit(lean_object* v_n_1_, lean_object* v_base_2_, lean_object* v_i_3_){
_start:
{
lean_object* v___x_4_; lean_object* v___x_5_; lean_object* v___x_6_; 
v___x_4_ = lean_nat_pow(v_base_2_, v_i_3_);
v___x_5_ = lean_nat_div(v_n_1_, v___x_4_);
lean_dec(v___x_4_);
v___x_6_ = lean_nat_mod(v___x_5_, v_base_2_);
lean_dec(v___x_5_);
return v___x_6_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_digit___boxed(lean_object* v_n_7_, lean_object* v_base_8_, lean_object* v_i_9_){
_start:
{
lean_object* v_res_10_; 
v_res_10_ = lp_agiBlueprint_F4D1_digit(v_n_7_, v_base_8_, v_i_9_);
lean_dec(v_i_9_);
lean_dec(v_base_8_);
lean_dec(v_n_7_);
return v_res_10_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__0(lean_object* v___x_11_, lean_object* v___x_12_, lean_object* v_w_13_, lean_object* v_g_14_, lean_object* v_a_15_){
_start:
{
lean_object* v___x_16_; lean_object* v___x_17_; lean_object* v___x_18_; lean_object* v___x_19_; uint8_t v___x_20_; 
v___x_16_ = lean_nat_mul(v___x_11_, v_g_14_);
v___x_17_ = lean_nat_add(v_w_13_, v___x_16_);
lean_dec(v___x_16_);
v___x_18_ = lean_unsigned_to_nat(4u);
v___x_19_ = lean_nat_mod(v___x_17_, v___x_18_);
lean_dec(v___x_17_);
v___x_20_ = lean_nat_dec_eq(v_a_15_, v___x_19_);
lean_dec(v___x_19_);
if (v___x_20_ == 0)
{
lean_object* v___x_21_; 
v___x_21_ = lean_unsigned_to_nat(12u);
return v___x_21_;
}
else
{
lean_inc(v___x_12_);
return v___x_12_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__0___boxed(lean_object* v___x_22_, lean_object* v___x_23_, lean_object* v_w_24_, lean_object* v_g_25_, lean_object* v_a_26_){
_start:
{
lean_object* v_res_27_; 
v_res_27_ = lp_agiBlueprint_F4D1_model___lam__0(v___x_22_, v___x_23_, v_w_24_, v_g_25_, v_a_26_);
lean_dec(v_a_26_);
lean_dec(v_g_25_);
lean_dec(v_w_24_);
lean_dec(v___x_23_);
lean_dec(v___x_22_);
return v_res_27_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__1(lean_object* v___x_28_, lean_object* v___x_29_, lean_object* v___x_30_, lean_object* v___x_31_, lean_object* v_w_32_, lean_object* v_e_33_, lean_object* v_i_34_){
_start:
{
lean_object* v___y_36_; uint8_t v___x_39_; 
v___x_39_ = lean_nat_dec_lt(v_i_34_, v___x_28_);
if (v___x_39_ == 0)
{
uint8_t v___x_40_; 
v___x_40_ = lean_nat_dec_eq(v_i_34_, v___x_28_);
if (v___x_40_ == 0)
{
uint8_t v___x_41_; 
v___x_41_ = lean_nat_dec_eq(v_i_34_, v___x_29_);
if (v___x_41_ == 0)
{
lean_object* v___x_42_; lean_object* v___x_43_; lean_object* v___x_44_; 
v___x_42_ = lp_agiBlueprint_F4D1_digit(v_w_32_, v___x_28_, v___x_30_);
v___x_43_ = lp_agiBlueprint_F4D1_digit(v_w_32_, v___x_28_, v___x_31_);
v___x_44_ = lean_nat_add(v___x_42_, v___x_43_);
lean_dec(v___x_43_);
lean_dec(v___x_42_);
v___y_36_ = v___x_44_;
goto v___jp_35_;
}
else
{
lean_object* v___x_45_; 
v___x_45_ = lp_agiBlueprint_F4D1_digit(v_w_32_, v___x_28_, v___x_28_);
v___y_36_ = v___x_45_;
goto v___jp_35_;
}
}
else
{
lean_object* v___x_46_; 
v___x_46_ = lp_agiBlueprint_F4D1_digit(v_w_32_, v___x_28_, v___x_31_);
v___y_36_ = v___x_46_;
goto v___jp_35_;
}
}
else
{
lean_object* v___x_47_; 
v___x_47_ = lp_agiBlueprint_F4D1_digit(v_w_32_, v___x_28_, v___x_30_);
v___y_36_ = v___x_47_;
goto v___jp_35_;
}
v___jp_35_:
{
lean_object* v___x_37_; lean_object* v___x_38_; 
v___x_37_ = lean_nat_add(v___y_36_, v_e_33_);
lean_dec(v___y_36_);
v___x_38_ = lean_nat_mod(v___x_37_, v___x_28_);
lean_dec(v___x_37_);
return v___x_38_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__1___boxed(lean_object* v___x_48_, lean_object* v___x_49_, lean_object* v___x_50_, lean_object* v___x_51_, lean_object* v_w_52_, lean_object* v_e_53_, lean_object* v_i_54_){
_start:
{
lean_object* v_res_55_; 
v_res_55_ = lp_agiBlueprint_F4D1_model___lam__1(v___x_48_, v___x_49_, v___x_50_, v___x_51_, v_w_52_, v_e_53_, v_i_54_);
lean_dec(v_i_54_);
lean_dec(v_e_53_);
lean_dec(v_w_52_);
lean_dec(v___x_51_);
lean_dec(v___x_50_);
lean_dec(v___x_49_);
lean_dec(v___x_48_);
return v_res_55_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__2(lean_object* v___x_56_, lean_object* v___x_57_, lean_object* v___x_58_, lean_object* v___x_59_, lean_object* v_q_60_){
_start:
{
lean_object* v___x_61_; lean_object* v___x_62_; lean_object* v___x_63_; lean_object* v___x_64_; 
lean_inc(v___x_56_);
v___x_61_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_61_, 0, v___x_56_);
lean_ctor_set(v___x_61_, 1, v___x_57_);
v___x_62_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_62_, 0, v___x_56_);
lean_ctor_set(v___x_62_, 1, v___x_61_);
v___x_63_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_63_, 0, v___x_58_);
lean_ctor_set(v___x_63_, 1, v___x_62_);
v___x_64_ = l_List_get_x21Internal___redArg(v___x_59_, v___x_63_, v_q_60_);
lean_dec_ref_known(v___x_63_, 2);
return v___x_64_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__2___boxed(lean_object* v___x_65_, lean_object* v___x_66_, lean_object* v___x_67_, lean_object* v___x_68_, lean_object* v_q_69_){
_start:
{
lean_object* v_res_70_; 
v_res_70_ = lp_agiBlueprint_F4D1_model___lam__2(v___x_65_, v___x_66_, v___x_67_, v___x_68_, v_q_69_);
lean_dec(v___x_68_);
return v_res_70_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__3(lean_object* v___x_71_, lean_object* v___x_72_, lean_object* v___x_73_, lean_object* v___x_74_, lean_object* v_w_75_, lean_object* v_q_76_){
_start:
{
uint8_t v___x_77_; 
v___x_77_ = lean_nat_dec_eq(v_q_76_, v___x_71_);
if (v___x_77_ == 0)
{
uint8_t v___x_78_; 
v___x_78_ = lean_nat_dec_eq(v_q_76_, v___x_72_);
if (v___x_78_ == 0)
{
uint8_t v___x_79_; 
v___x_79_ = lean_nat_dec_eq(v_q_76_, v___x_73_);
if (v___x_79_ == 0)
{
lean_object* v___x_80_; 
v___x_80_ = lean_nat_mod(v_w_75_, v___x_74_);
return v___x_80_;
}
else
{
lean_object* v___x_81_; lean_object* v___x_82_; 
v___x_81_ = lp_agiBlueprint_F4D1_digit(v_w_75_, v___x_73_, v___x_72_);
v___x_82_ = lean_nat_mod(v___x_81_, v___x_74_);
lean_dec(v___x_81_);
return v___x_82_;
}
}
else
{
lean_object* v___x_83_; lean_object* v___x_84_; 
v___x_83_ = lp_agiBlueprint_F4D1_digit(v_w_75_, v___x_73_, v___x_71_);
v___x_84_ = lean_nat_mod(v___x_83_, v___x_74_);
lean_dec(v___x_83_);
return v___x_84_;
}
}
else
{
lean_object* v___x_85_; 
v___x_85_ = lean_nat_mod(v___x_71_, v___x_74_);
return v___x_85_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model___lam__3___boxed(lean_object* v___x_86_, lean_object* v___x_87_, lean_object* v___x_88_, lean_object* v___x_89_, lean_object* v_w_90_, lean_object* v_q_91_){
_start:
{
lean_object* v_res_92_; 
v_res_92_ = lp_agiBlueprint_F4D1_model___lam__3(v___x_86_, v___x_87_, v___x_88_, v___x_89_, v_w_90_, v_q_91_);
lean_dec(v_q_91_);
lean_dec(v_w_90_);
lean_dec(v___x_89_);
lean_dec(v___x_88_);
lean_dec(v___x_87_);
lean_dec(v___x_86_);
return v_res_92_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_model(lean_object* v_size_119_){
_start:
{
lean_object* v___x_120_; lean_object* v___x_121_; lean_object* v___f_122_; lean_object* v___x_123_; lean_object* v___f_124_; lean_object* v___f_125_; lean_object* v___x_126_; lean_object* v___x_127_; lean_object* v___f_128_; lean_object* v___x_129_; 
v___x_120_ = lean_unsigned_to_nat(0u);
v___x_121_ = l_List_range(v_size_119_);
v___f_122_ = ((lean_object*)(lp_agiBlueprint_F4D1_model___closed__0));
v___x_123_ = lean_unsigned_to_nat(3u);
v___f_124_ = ((lean_object*)(lp_agiBlueprint_F4D1_model___closed__1));
v___f_125_ = ((lean_object*)(lp_agiBlueprint_F4D1_model___closed__3));
v___x_126_ = ((lean_object*)(lp_agiBlueprint_F4D1_model___closed__5));
v___x_127_ = lean_unsigned_to_nat(4u);
v___f_128_ = ((lean_object*)(lp_agiBlueprint_F4D1_model___closed__6));
v___x_129_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v___x_129_, 0, v___x_121_);
lean_ctor_set(v___x_129_, 1, v___x_120_);
lean_ctor_set(v___x_129_, 2, v___x_126_);
lean_ctor_set(v___x_129_, 3, v___f_124_);
lean_ctor_set(v___x_129_, 4, v___f_122_);
lean_ctor_set(v___x_129_, 5, v___x_127_);
lean_ctor_set(v___x_129_, 6, v___f_125_);
lean_ctor_set(v___x_129_, 7, v___x_123_);
lean_ctor_set(v___x_129_, 8, v___f_128_);
return v___x_129_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_sym(lean_object* v_v_130_){
_start:
{
lean_object* v___x_131_; uint8_t v___x_132_; 
v___x_131_ = lean_unsigned_to_nat(0u);
v___x_132_ = lean_nat_dec_eq(v_v_130_, v___x_131_);
if (v___x_132_ == 0)
{
lean_object* v___x_133_; lean_object* v___x_134_; lean_object* v___x_135_; 
v___x_133_ = lean_unsigned_to_nat(1u);
v___x_134_ = lean_nat_sub(v_v_130_, v___x_133_);
v___x_135_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_135_, 0, v___x_134_);
return v___x_135_;
}
else
{
lean_object* v___x_136_; 
v___x_136_ = lean_box(0);
return v___x_136_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_sym___boxed(lean_object* v_v_137_){
_start:
{
lean_object* v_res_138_; 
v_res_138_ = lp_agiBlueprint_F4D1_sym(v_v_137_);
lean_dec(v_v_137_);
return v_res_138_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4D1_parseRound_spec__0(lean_object* v_q_139_, lean_object* v_head_140_, lean_object* v_a_141_, lean_object* v_a_142_){
_start:
{
if (lean_obj_tag(v_a_141_) == 0)
{
lean_object* v___x_143_; 
v___x_143_ = l_List_reverse___redArg(v_a_142_);
return v___x_143_;
}
else
{
lean_object* v_head_144_; lean_object* v_tail_145_; lean_object* v___x_147_; uint8_t v_isShared_148_; uint8_t v_isSharedCheck_161_; 
v_head_144_ = lean_ctor_get(v_a_141_, 0);
v_tail_145_ = lean_ctor_get(v_a_141_, 1);
v_isSharedCheck_161_ = !lean_is_exclusive(v_a_141_);
if (v_isSharedCheck_161_ == 0)
{
v___x_147_ = v_a_141_;
v_isShared_148_ = v_isSharedCheck_161_;
goto v_resetjp_146_;
}
else
{
lean_inc(v_tail_145_);
lean_inc(v_head_144_);
lean_dec(v_a_141_);
v___x_147_ = lean_box(0);
v_isShared_148_ = v_isSharedCheck_161_;
goto v_resetjp_146_;
}
v_resetjp_146_:
{
lean_object* v___x_149_; lean_object* v___x_150_; lean_object* v___x_151_; lean_object* v___x_152_; lean_object* v___x_153_; lean_object* v___x_154_; uint8_t v___x_155_; lean_object* v___x_156_; lean_object* v___x_158_; 
v___x_149_ = lean_unsigned_to_nat(3u);
v___x_150_ = lean_unsigned_to_nat(2u);
v___x_151_ = lean_unsigned_to_nat(1u);
v___x_152_ = lean_nat_mul(v___x_149_, v_q_139_);
v___x_153_ = lean_nat_add(v___x_152_, v_head_144_);
lean_dec(v_head_144_);
lean_dec(v___x_152_);
v___x_154_ = lp_agiBlueprint_F4D1_digit(v_head_140_, v___x_150_, v___x_153_);
lean_dec(v___x_153_);
v___x_155_ = lean_nat_dec_eq(v___x_154_, v___x_151_);
lean_dec(v___x_154_);
v___x_156_ = lean_box(v___x_155_);
if (v_isShared_148_ == 0)
{
lean_ctor_set(v___x_147_, 1, v_a_142_);
lean_ctor_set(v___x_147_, 0, v___x_156_);
v___x_158_ = v___x_147_;
goto v_reusejp_157_;
}
else
{
lean_object* v_reuseFailAlloc_160_; 
v_reuseFailAlloc_160_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_160_, 0, v___x_156_);
lean_ctor_set(v_reuseFailAlloc_160_, 1, v_a_142_);
v___x_158_ = v_reuseFailAlloc_160_;
goto v_reusejp_157_;
}
v_reusejp_157_:
{
v_a_141_ = v_tail_145_;
v_a_142_ = v___x_158_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4D1_parseRound_spec__0___boxed(lean_object* v_q_162_, lean_object* v_head_163_, lean_object* v_a_164_, lean_object* v_a_165_){
_start:
{
lean_object* v_res_166_; 
v_res_166_ = lp_agiBlueprint_List_mapTR_loop___at___00F4D1_parseRound_spec__0(v_q_162_, v_head_163_, v_a_164_, v_a_165_);
lean_dec(v_head_163_);
lean_dec(v_q_162_);
return v_res_166_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRound___redArg___lam__0(lean_object* v_head_167_, lean_object* v___x_168_, lean_object* v_head_169_, lean_object* v_head_170_, lean_object* v___x_171_, lean_object* v_q_172_){
_start:
{
lean_object* v___x_173_; lean_object* v___x_174_; lean_object* v___x_175_; lean_object* v___x_176_; lean_object* v___x_177_; lean_object* v___x_178_; 
v___x_173_ = lean_nat_add(v_head_167_, v___x_168_);
v___x_174_ = l_List_range(v___x_173_);
v___x_175_ = lean_box(0);
v___x_176_ = lp_agiBlueprint_List_mapTR_loop___at___00F4D1_parseRound_spec__0(v_q_172_, v_head_169_, v___x_174_, v___x_175_);
v___x_177_ = lp_agiBlueprint_F4D1_digit(v_head_170_, v___x_171_, v_q_172_);
v___x_178_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_178_, 0, v___x_176_);
lean_ctor_set(v___x_178_, 1, v___x_177_);
return v___x_178_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRound___redArg___lam__0___boxed(lean_object* v_head_179_, lean_object* v___x_180_, lean_object* v_head_181_, lean_object* v_head_182_, lean_object* v___x_183_, lean_object* v_q_184_){
_start:
{
lean_object* v_res_185_; 
v_res_185_ = lp_agiBlueprint_F4D1_parseRound___redArg___lam__0(v_head_179_, v___x_180_, v_head_181_, v_head_182_, v___x_183_, v_q_184_);
lean_dec(v_q_184_);
lean_dec(v___x_183_);
lean_dec(v_head_182_);
lean_dec(v_head_181_);
lean_dec(v___x_180_);
lean_dec(v_head_179_);
return v_res_185_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4D1_parseRound_spec__1(lean_object* v_head_186_, lean_object* v_a_187_, lean_object* v_a_188_){
_start:
{
if (lean_obj_tag(v_a_187_) == 0)
{
lean_object* v___x_189_; 
v___x_189_ = l_List_reverse___redArg(v_a_188_);
return v___x_189_;
}
else
{
lean_object* v_head_190_; lean_object* v_tail_191_; lean_object* v___x_193_; uint8_t v_isShared_194_; uint8_t v_isSharedCheck_204_; 
v_head_190_ = lean_ctor_get(v_a_187_, 0);
v_tail_191_ = lean_ctor_get(v_a_187_, 1);
v_isSharedCheck_204_ = !lean_is_exclusive(v_a_187_);
if (v_isSharedCheck_204_ == 0)
{
v___x_193_ = v_a_187_;
v_isShared_194_ = v_isSharedCheck_204_;
goto v_resetjp_192_;
}
else
{
lean_inc(v_tail_191_);
lean_inc(v_head_190_);
lean_dec(v_a_187_);
v___x_193_ = lean_box(0);
v_isShared_194_ = v_isSharedCheck_204_;
goto v_resetjp_192_;
}
v_resetjp_192_:
{
lean_object* v___x_195_; lean_object* v___x_196_; lean_object* v___x_197_; uint8_t v___x_198_; 
v___x_195_ = lean_unsigned_to_nat(2u);
v___x_196_ = lean_unsigned_to_nat(1u);
v___x_197_ = lp_agiBlueprint_F4D1_digit(v_head_186_, v___x_195_, v_head_190_);
v___x_198_ = lean_nat_dec_eq(v___x_197_, v___x_196_);
lean_dec(v___x_197_);
if (v___x_198_ == 0)
{
lean_del_object(v___x_193_);
lean_dec(v_head_190_);
v_a_187_ = v_tail_191_;
goto _start;
}
else
{
lean_object* v___x_201_; 
if (v_isShared_194_ == 0)
{
lean_ctor_set(v___x_193_, 1, v_a_188_);
v___x_201_ = v___x_193_;
goto v_reusejp_200_;
}
else
{
lean_object* v_reuseFailAlloc_203_; 
v_reuseFailAlloc_203_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_203_, 0, v_head_190_);
lean_ctor_set(v_reuseFailAlloc_203_, 1, v_a_188_);
v___x_201_ = v_reuseFailAlloc_203_;
goto v_reusejp_200_;
}
v_reusejp_200_:
{
v_a_187_ = v_tail_191_;
v_a_188_ = v___x_201_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4D1_parseRound_spec__1___boxed(lean_object* v_head_205_, lean_object* v_a_206_, lean_object* v_a_207_){
_start:
{
lean_object* v_res_208_; 
v_res_208_ = lp_agiBlueprint_List_filterTR_loop___at___00F4D1_parseRound_spec__1(v_head_205_, v_a_206_, v_a_207_);
lean_dec(v_head_205_);
return v_res_208_;
}
}
static lean_object* _init_lp_agiBlueprint_F4D1_parseRound___redArg___closed__3(void){
_start:
{
lean_object* v___x_214_; lean_object* v___x_215_; 
v___x_214_ = lean_unsigned_to_nat(8u);
v___x_215_ = l_List_range(v___x_214_);
return v___x_215_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRound___redArg(lean_object* v_v_216_){
_start:
{
if (lean_obj_tag(v_v_216_) == 1)
{
lean_object* v_tail_219_; 
v_tail_219_ = lean_ctor_get(v_v_216_, 1);
lean_inc(v_tail_219_);
if (lean_obj_tag(v_tail_219_) == 1)
{
lean_object* v_tail_220_; 
v_tail_220_ = lean_ctor_get(v_tail_219_, 1);
lean_inc(v_tail_220_);
if (lean_obj_tag(v_tail_220_) == 1)
{
lean_object* v_tail_221_; 
v_tail_221_ = lean_ctor_get(v_tail_220_, 1);
lean_inc(v_tail_221_);
if (lean_obj_tag(v_tail_221_) == 1)
{
lean_object* v_tail_222_; 
v_tail_222_ = lean_ctor_get(v_tail_221_, 1);
lean_inc(v_tail_222_);
if (lean_obj_tag(v_tail_222_) == 1)
{
lean_object* v_tail_223_; 
v_tail_223_ = lean_ctor_get(v_tail_222_, 1);
lean_inc(v_tail_223_);
if (lean_obj_tag(v_tail_223_) == 1)
{
lean_object* v_tail_224_; 
v_tail_224_ = lean_ctor_get(v_tail_223_, 1);
lean_inc(v_tail_224_);
if (lean_obj_tag(v_tail_224_) == 1)
{
lean_object* v_tail_225_; 
v_tail_225_ = lean_ctor_get(v_tail_224_, 1);
lean_inc(v_tail_225_);
if (lean_obj_tag(v_tail_225_) == 1)
{
lean_object* v_tail_226_; 
v_tail_226_ = lean_ctor_get(v_tail_225_, 1);
lean_inc(v_tail_226_);
if (lean_obj_tag(v_tail_226_) == 1)
{
lean_object* v_tail_227_; 
v_tail_227_ = lean_ctor_get(v_tail_226_, 1);
lean_inc(v_tail_227_);
if (lean_obj_tag(v_tail_227_) == 1)
{
lean_object* v_tail_228_; 
v_tail_228_ = lean_ctor_get(v_tail_227_, 1);
lean_inc(v_tail_228_);
if (lean_obj_tag(v_tail_228_) == 1)
{
lean_object* v_tail_229_; 
v_tail_229_ = lean_ctor_get(v_tail_228_, 1);
lean_inc(v_tail_229_);
if (lean_obj_tag(v_tail_229_) == 1)
{
lean_object* v_tail_230_; 
v_tail_230_ = lean_ctor_get(v_tail_229_, 1);
lean_inc(v_tail_230_);
if (lean_obj_tag(v_tail_230_) == 1)
{
lean_object* v_tail_231_; 
v_tail_231_ = lean_ctor_get(v_tail_230_, 1);
lean_inc(v_tail_231_);
if (lean_obj_tag(v_tail_231_) == 1)
{
lean_object* v_tail_232_; 
v_tail_232_ = lean_ctor_get(v_tail_231_, 1);
lean_inc(v_tail_232_);
if (lean_obj_tag(v_tail_232_) == 1)
{
lean_object* v_tail_233_; 
v_tail_233_ = lean_ctor_get(v_tail_232_, 1);
lean_inc(v_tail_233_);
if (lean_obj_tag(v_tail_233_) == 0)
{
lean_object* v_head_234_; lean_object* v___x_236_; uint8_t v_isShared_237_; uint8_t v_isSharedCheck_388_; 
v_head_234_ = lean_ctor_get(v_v_216_, 0);
v_isSharedCheck_388_ = !lean_is_exclusive(v_v_216_);
if (v_isSharedCheck_388_ == 0)
{
lean_object* v_unused_389_; 
v_unused_389_ = lean_ctor_get(v_v_216_, 1);
lean_dec(v_unused_389_);
v___x_236_ = v_v_216_;
v_isShared_237_ = v_isSharedCheck_388_;
goto v_resetjp_235_;
}
else
{
lean_inc(v_head_234_);
lean_dec(v_v_216_);
v___x_236_ = lean_box(0);
v_isShared_237_ = v_isSharedCheck_388_;
goto v_resetjp_235_;
}
v_resetjp_235_:
{
lean_object* v_head_238_; lean_object* v___x_240_; uint8_t v_isShared_241_; uint8_t v_isSharedCheck_386_; 
v_head_238_ = lean_ctor_get(v_tail_219_, 0);
v_isSharedCheck_386_ = !lean_is_exclusive(v_tail_219_);
if (v_isSharedCheck_386_ == 0)
{
lean_object* v_unused_387_; 
v_unused_387_ = lean_ctor_get(v_tail_219_, 1);
lean_dec(v_unused_387_);
v___x_240_ = v_tail_219_;
v_isShared_241_ = v_isSharedCheck_386_;
goto v_resetjp_239_;
}
else
{
lean_inc(v_head_238_);
lean_dec(v_tail_219_);
v___x_240_ = lean_box(0);
v_isShared_241_ = v_isSharedCheck_386_;
goto v_resetjp_239_;
}
v_resetjp_239_:
{
lean_object* v_head_242_; lean_object* v___x_244_; uint8_t v_isShared_245_; uint8_t v_isSharedCheck_384_; 
v_head_242_ = lean_ctor_get(v_tail_220_, 0);
v_isSharedCheck_384_ = !lean_is_exclusive(v_tail_220_);
if (v_isSharedCheck_384_ == 0)
{
lean_object* v_unused_385_; 
v_unused_385_ = lean_ctor_get(v_tail_220_, 1);
lean_dec(v_unused_385_);
v___x_244_ = v_tail_220_;
v_isShared_245_ = v_isSharedCheck_384_;
goto v_resetjp_243_;
}
else
{
lean_inc(v_head_242_);
lean_dec(v_tail_220_);
v___x_244_ = lean_box(0);
v_isShared_245_ = v_isSharedCheck_384_;
goto v_resetjp_243_;
}
v_resetjp_243_:
{
lean_object* v_head_246_; lean_object* v___x_248_; uint8_t v_isShared_249_; uint8_t v_isSharedCheck_382_; 
v_head_246_ = lean_ctor_get(v_tail_221_, 0);
v_isSharedCheck_382_ = !lean_is_exclusive(v_tail_221_);
if (v_isSharedCheck_382_ == 0)
{
lean_object* v_unused_383_; 
v_unused_383_ = lean_ctor_get(v_tail_221_, 1);
lean_dec(v_unused_383_);
v___x_248_ = v_tail_221_;
v_isShared_249_ = v_isSharedCheck_382_;
goto v_resetjp_247_;
}
else
{
lean_inc(v_head_246_);
lean_dec(v_tail_221_);
v___x_248_ = lean_box(0);
v_isShared_249_ = v_isSharedCheck_382_;
goto v_resetjp_247_;
}
v_resetjp_247_:
{
lean_object* v_head_250_; lean_object* v___x_252_; uint8_t v_isShared_253_; uint8_t v_isSharedCheck_380_; 
v_head_250_ = lean_ctor_get(v_tail_222_, 0);
v_isSharedCheck_380_ = !lean_is_exclusive(v_tail_222_);
if (v_isSharedCheck_380_ == 0)
{
lean_object* v_unused_381_; 
v_unused_381_ = lean_ctor_get(v_tail_222_, 1);
lean_dec(v_unused_381_);
v___x_252_ = v_tail_222_;
v_isShared_253_ = v_isSharedCheck_380_;
goto v_resetjp_251_;
}
else
{
lean_inc(v_head_250_);
lean_dec(v_tail_222_);
v___x_252_ = lean_box(0);
v_isShared_253_ = v_isSharedCheck_380_;
goto v_resetjp_251_;
}
v_resetjp_251_:
{
lean_object* v_head_254_; lean_object* v___x_256_; uint8_t v_isShared_257_; uint8_t v_isSharedCheck_378_; 
v_head_254_ = lean_ctor_get(v_tail_223_, 0);
v_isSharedCheck_378_ = !lean_is_exclusive(v_tail_223_);
if (v_isSharedCheck_378_ == 0)
{
lean_object* v_unused_379_; 
v_unused_379_ = lean_ctor_get(v_tail_223_, 1);
lean_dec(v_unused_379_);
v___x_256_ = v_tail_223_;
v_isShared_257_ = v_isSharedCheck_378_;
goto v_resetjp_255_;
}
else
{
lean_inc(v_head_254_);
lean_dec(v_tail_223_);
v___x_256_ = lean_box(0);
v_isShared_257_ = v_isSharedCheck_378_;
goto v_resetjp_255_;
}
v_resetjp_255_:
{
lean_object* v_head_258_; lean_object* v___x_260_; uint8_t v_isShared_261_; uint8_t v_isSharedCheck_376_; 
v_head_258_ = lean_ctor_get(v_tail_224_, 0);
v_isSharedCheck_376_ = !lean_is_exclusive(v_tail_224_);
if (v_isSharedCheck_376_ == 0)
{
lean_object* v_unused_377_; 
v_unused_377_ = lean_ctor_get(v_tail_224_, 1);
lean_dec(v_unused_377_);
v___x_260_ = v_tail_224_;
v_isShared_261_ = v_isSharedCheck_376_;
goto v_resetjp_259_;
}
else
{
lean_inc(v_head_258_);
lean_dec(v_tail_224_);
v___x_260_ = lean_box(0);
v_isShared_261_ = v_isSharedCheck_376_;
goto v_resetjp_259_;
}
v_resetjp_259_:
{
lean_object* v_head_262_; lean_object* v___x_264_; uint8_t v_isShared_265_; uint8_t v_isSharedCheck_374_; 
v_head_262_ = lean_ctor_get(v_tail_225_, 0);
v_isSharedCheck_374_ = !lean_is_exclusive(v_tail_225_);
if (v_isSharedCheck_374_ == 0)
{
lean_object* v_unused_375_; 
v_unused_375_ = lean_ctor_get(v_tail_225_, 1);
lean_dec(v_unused_375_);
v___x_264_ = v_tail_225_;
v_isShared_265_ = v_isSharedCheck_374_;
goto v_resetjp_263_;
}
else
{
lean_inc(v_head_262_);
lean_dec(v_tail_225_);
v___x_264_ = lean_box(0);
v_isShared_265_ = v_isSharedCheck_374_;
goto v_resetjp_263_;
}
v_resetjp_263_:
{
lean_object* v_head_266_; lean_object* v___x_268_; uint8_t v_isShared_269_; uint8_t v_isSharedCheck_372_; 
v_head_266_ = lean_ctor_get(v_tail_226_, 0);
v_isSharedCheck_372_ = !lean_is_exclusive(v_tail_226_);
if (v_isSharedCheck_372_ == 0)
{
lean_object* v_unused_373_; 
v_unused_373_ = lean_ctor_get(v_tail_226_, 1);
lean_dec(v_unused_373_);
v___x_268_ = v_tail_226_;
v_isShared_269_ = v_isSharedCheck_372_;
goto v_resetjp_267_;
}
else
{
lean_inc(v_head_266_);
lean_dec(v_tail_226_);
v___x_268_ = lean_box(0);
v_isShared_269_ = v_isSharedCheck_372_;
goto v_resetjp_267_;
}
v_resetjp_267_:
{
lean_object* v_head_270_; lean_object* v___x_272_; uint8_t v_isShared_273_; uint8_t v_isSharedCheck_370_; 
v_head_270_ = lean_ctor_get(v_tail_227_, 0);
v_isSharedCheck_370_ = !lean_is_exclusive(v_tail_227_);
if (v_isSharedCheck_370_ == 0)
{
lean_object* v_unused_371_; 
v_unused_371_ = lean_ctor_get(v_tail_227_, 1);
lean_dec(v_unused_371_);
v___x_272_ = v_tail_227_;
v_isShared_273_ = v_isSharedCheck_370_;
goto v_resetjp_271_;
}
else
{
lean_inc(v_head_270_);
lean_dec(v_tail_227_);
v___x_272_ = lean_box(0);
v_isShared_273_ = v_isSharedCheck_370_;
goto v_resetjp_271_;
}
v_resetjp_271_:
{
lean_object* v_head_274_; lean_object* v___x_276_; uint8_t v_isShared_277_; uint8_t v_isSharedCheck_368_; 
v_head_274_ = lean_ctor_get(v_tail_228_, 0);
v_isSharedCheck_368_ = !lean_is_exclusive(v_tail_228_);
if (v_isSharedCheck_368_ == 0)
{
lean_object* v_unused_369_; 
v_unused_369_ = lean_ctor_get(v_tail_228_, 1);
lean_dec(v_unused_369_);
v___x_276_ = v_tail_228_;
v_isShared_277_ = v_isSharedCheck_368_;
goto v_resetjp_275_;
}
else
{
lean_inc(v_head_274_);
lean_dec(v_tail_228_);
v___x_276_ = lean_box(0);
v_isShared_277_ = v_isSharedCheck_368_;
goto v_resetjp_275_;
}
v_resetjp_275_:
{
lean_object* v_head_278_; lean_object* v___x_280_; uint8_t v_isShared_281_; uint8_t v_isSharedCheck_366_; 
v_head_278_ = lean_ctor_get(v_tail_229_, 0);
v_isSharedCheck_366_ = !lean_is_exclusive(v_tail_229_);
if (v_isSharedCheck_366_ == 0)
{
lean_object* v_unused_367_; 
v_unused_367_ = lean_ctor_get(v_tail_229_, 1);
lean_dec(v_unused_367_);
v___x_280_ = v_tail_229_;
v_isShared_281_ = v_isSharedCheck_366_;
goto v_resetjp_279_;
}
else
{
lean_inc(v_head_278_);
lean_dec(v_tail_229_);
v___x_280_ = lean_box(0);
v_isShared_281_ = v_isSharedCheck_366_;
goto v_resetjp_279_;
}
v_resetjp_279_:
{
lean_object* v_head_282_; lean_object* v___x_284_; uint8_t v_isShared_285_; uint8_t v_isSharedCheck_364_; 
v_head_282_ = lean_ctor_get(v_tail_230_, 0);
v_isSharedCheck_364_ = !lean_is_exclusive(v_tail_230_);
if (v_isSharedCheck_364_ == 0)
{
lean_object* v_unused_365_; 
v_unused_365_ = lean_ctor_get(v_tail_230_, 1);
lean_dec(v_unused_365_);
v___x_284_ = v_tail_230_;
v_isShared_285_ = v_isSharedCheck_364_;
goto v_resetjp_283_;
}
else
{
lean_inc(v_head_282_);
lean_dec(v_tail_230_);
v___x_284_ = lean_box(0);
v_isShared_285_ = v_isSharedCheck_364_;
goto v_resetjp_283_;
}
v_resetjp_283_:
{
lean_object* v_head_286_; lean_object* v___x_288_; uint8_t v_isShared_289_; uint8_t v_isSharedCheck_362_; 
v_head_286_ = lean_ctor_get(v_tail_231_, 0);
v_isSharedCheck_362_ = !lean_is_exclusive(v_tail_231_);
if (v_isSharedCheck_362_ == 0)
{
lean_object* v_unused_363_; 
v_unused_363_ = lean_ctor_get(v_tail_231_, 1);
lean_dec(v_unused_363_);
v___x_288_ = v_tail_231_;
v_isShared_289_ = v_isSharedCheck_362_;
goto v_resetjp_287_;
}
else
{
lean_inc(v_head_286_);
lean_dec(v_tail_231_);
v___x_288_ = lean_box(0);
v_isShared_289_ = v_isSharedCheck_362_;
goto v_resetjp_287_;
}
v_resetjp_287_:
{
lean_object* v_head_290_; lean_object* v___x_292_; uint8_t v_isShared_293_; uint8_t v_isSharedCheck_360_; 
v_head_290_ = lean_ctor_get(v_tail_232_, 0);
v_isSharedCheck_360_ = !lean_is_exclusive(v_tail_232_);
if (v_isSharedCheck_360_ == 0)
{
lean_object* v_unused_361_; 
v_unused_361_ = lean_ctor_get(v_tail_232_, 1);
lean_dec(v_unused_361_);
v___x_292_ = v_tail_232_;
v_isShared_293_ = v_isSharedCheck_360_;
goto v_resetjp_291_;
}
else
{
lean_inc(v_head_290_);
lean_dec(v_tail_232_);
v___x_292_ = lean_box(0);
v_isShared_293_ = v_isSharedCheck_360_;
goto v_resetjp_291_;
}
v_resetjp_291_:
{
lean_object* v___x_294_; lean_object* v___x_295_; lean_object* v___x_297_; 
v___x_294_ = lean_unsigned_to_nat(0u);
v___x_295_ = lp_agiBlueprint_F4D1_sym(v_head_262_);
lean_dec(v_head_262_);
if (v_isShared_257_ == 0)
{
lean_ctor_set_tag(v___x_256_, 0);
lean_ctor_set(v___x_256_, 1, v___x_295_);
lean_ctor_set(v___x_256_, 0, v___x_294_);
v___x_297_ = v___x_256_;
goto v_reusejp_296_;
}
else
{
lean_object* v_reuseFailAlloc_359_; 
v_reuseFailAlloc_359_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_359_, 0, v___x_294_);
lean_ctor_set(v_reuseFailAlloc_359_, 1, v___x_295_);
v___x_297_ = v_reuseFailAlloc_359_;
goto v_reusejp_296_;
}
v_reusejp_296_:
{
lean_object* v___x_298_; lean_object* v___x_299_; lean_object* v___x_301_; 
v___x_298_ = lean_unsigned_to_nat(1u);
v___x_299_ = lp_agiBlueprint_F4D1_sym(v_head_266_);
lean_dec(v_head_266_);
if (v_isShared_253_ == 0)
{
lean_ctor_set_tag(v___x_252_, 0);
lean_ctor_set(v___x_252_, 1, v___x_299_);
lean_ctor_set(v___x_252_, 0, v___x_298_);
v___x_301_ = v___x_252_;
goto v_reusejp_300_;
}
else
{
lean_object* v_reuseFailAlloc_358_; 
v_reuseFailAlloc_358_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_358_, 0, v___x_298_);
lean_ctor_set(v_reuseFailAlloc_358_, 1, v___x_299_);
v___x_301_ = v_reuseFailAlloc_358_;
goto v_reusejp_300_;
}
v_reusejp_300_:
{
lean_object* v___x_302_; lean_object* v___x_304_; 
v___x_302_ = lean_box(0);
if (v_isShared_293_ == 0)
{
lean_ctor_set(v___x_292_, 1, v___x_302_);
lean_ctor_set(v___x_292_, 0, v___x_301_);
v___x_304_ = v___x_292_;
goto v_reusejp_303_;
}
else
{
lean_object* v_reuseFailAlloc_357_; 
v_reuseFailAlloc_357_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_357_, 0, v___x_301_);
lean_ctor_set(v_reuseFailAlloc_357_, 1, v___x_302_);
v___x_304_ = v_reuseFailAlloc_357_;
goto v_reusejp_303_;
}
v_reusejp_303_:
{
lean_object* v___x_306_; 
lean_inc_ref(v___x_297_);
if (v_isShared_289_ == 0)
{
lean_ctor_set(v___x_288_, 1, v___x_304_);
lean_ctor_set(v___x_288_, 0, v___x_297_);
v___x_306_ = v___x_288_;
goto v_reusejp_305_;
}
else
{
lean_object* v_reuseFailAlloc_356_; 
v_reuseFailAlloc_356_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_356_, 0, v___x_297_);
lean_ctor_set(v_reuseFailAlloc_356_, 1, v___x_304_);
v___x_306_ = v_reuseFailAlloc_356_;
goto v_reusejp_305_;
}
v_reusejp_305_:
{
lean_object* v___x_307_; lean_object* v_first_308_; lean_object* v___x_309_; lean_object* v___x_310_; lean_object* v___x_312_; 
v___x_307_ = l_List_replicateTR___redArg(v_head_258_, v___x_297_);
v_first_308_ = l_List_appendTR___redArg(v___x_306_, v___x_307_);
v___x_309_ = lean_unsigned_to_nat(2u);
v___x_310_ = lp_agiBlueprint_F4D1_sym(v_head_270_);
lean_dec(v_head_270_);
if (v_isShared_249_ == 0)
{
lean_ctor_set_tag(v___x_248_, 0);
lean_ctor_set(v___x_248_, 1, v___x_310_);
lean_ctor_set(v___x_248_, 0, v___x_309_);
v___x_312_ = v___x_248_;
goto v_reusejp_311_;
}
else
{
lean_object* v_reuseFailAlloc_355_; 
v_reuseFailAlloc_355_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_355_, 0, v___x_309_);
lean_ctor_set(v_reuseFailAlloc_355_, 1, v___x_310_);
v___x_312_ = v_reuseFailAlloc_355_;
goto v_reusejp_311_;
}
v_reusejp_311_:
{
lean_object* v___x_314_; 
if (v_isShared_285_ == 0)
{
lean_ctor_set(v___x_284_, 1, v___x_302_);
lean_ctor_set(v___x_284_, 0, v___x_312_);
v___x_314_ = v___x_284_;
goto v_reusejp_313_;
}
else
{
lean_object* v_reuseFailAlloc_354_; 
v_reuseFailAlloc_354_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_354_, 0, v___x_312_);
lean_ctor_set(v_reuseFailAlloc_354_, 1, v___x_302_);
v___x_314_ = v_reuseFailAlloc_354_;
goto v_reusejp_313_;
}
v_reusejp_313_:
{
lean_object* v___x_315_; lean_object* v___x_316_; lean_object* v___x_318_; 
v___x_315_ = lean_unsigned_to_nat(3u);
v___x_316_ = lp_agiBlueprint_F4D1_sym(v_head_274_);
lean_dec(v_head_274_);
if (v_isShared_245_ == 0)
{
lean_ctor_set_tag(v___x_244_, 0);
lean_ctor_set(v___x_244_, 1, v___x_316_);
lean_ctor_set(v___x_244_, 0, v___x_315_);
v___x_318_ = v___x_244_;
goto v_reusejp_317_;
}
else
{
lean_object* v_reuseFailAlloc_353_; 
v_reuseFailAlloc_353_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_353_, 0, v___x_315_);
lean_ctor_set(v_reuseFailAlloc_353_, 1, v___x_316_);
v___x_318_ = v_reuseFailAlloc_353_;
goto v_reusejp_317_;
}
v_reusejp_317_:
{
lean_object* v___x_320_; 
if (v_isShared_281_ == 0)
{
lean_ctor_set(v___x_280_, 1, v___x_302_);
lean_ctor_set(v___x_280_, 0, v___x_318_);
v___x_320_ = v___x_280_;
goto v_reusejp_319_;
}
else
{
lean_object* v_reuseFailAlloc_352_; 
v_reuseFailAlloc_352_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_352_, 0, v___x_318_);
lean_ctor_set(v_reuseFailAlloc_352_, 1, v___x_302_);
v___x_320_ = v_reuseFailAlloc_352_;
goto v_reusejp_319_;
}
v_reusejp_319_:
{
lean_object* v___x_321_; lean_object* v_ch_322_; lean_object* v___x_323_; lean_object* v___x_325_; 
v___x_321_ = lean_unsigned_to_nat(4u);
lean_inc(v_head_250_);
v_ch_322_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4D1_parseRound___redArg___lam__0___boxed), 6, 5);
lean_closure_set(v_ch_322_, 0, v_head_250_);
lean_closure_set(v_ch_322_, 1, v___x_298_);
lean_closure_set(v_ch_322_, 2, v_head_286_);
lean_closure_set(v_ch_322_, 3, v_head_290_);
lean_closure_set(v_ch_322_, 4, v___x_321_);
v___x_323_ = lp_agiBlueprint_F4D1_sym(v_head_278_);
lean_dec(v_head_278_);
if (v_isShared_241_ == 0)
{
lean_ctor_set_tag(v___x_240_, 0);
lean_ctor_set(v___x_240_, 1, v___x_323_);
lean_ctor_set(v___x_240_, 0, v___x_321_);
v___x_325_ = v___x_240_;
goto v_reusejp_324_;
}
else
{
lean_object* v_reuseFailAlloc_351_; 
v_reuseFailAlloc_351_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_351_, 0, v___x_321_);
lean_ctor_set(v_reuseFailAlloc_351_, 1, v___x_323_);
v___x_325_ = v_reuseFailAlloc_351_;
goto v_reusejp_324_;
}
v_reusejp_324_:
{
lean_object* v___x_327_; 
if (v_isShared_277_ == 0)
{
lean_ctor_set(v___x_276_, 1, v___x_302_);
lean_ctor_set(v___x_276_, 0, v___x_325_);
v___x_327_ = v___x_276_;
goto v_reusejp_326_;
}
else
{
lean_object* v_reuseFailAlloc_350_; 
v_reuseFailAlloc_350_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_350_, 0, v___x_325_);
lean_ctor_set(v_reuseFailAlloc_350_, 1, v___x_302_);
v___x_327_ = v_reuseFailAlloc_350_;
goto v_reusejp_326_;
}
v_reusejp_326_:
{
lean_object* v___x_329_; 
if (v_isShared_273_ == 0)
{
lean_ctor_set(v___x_272_, 1, v___x_302_);
lean_ctor_set(v___x_272_, 0, v___x_327_);
v___x_329_ = v___x_272_;
goto v_reusejp_328_;
}
else
{
lean_object* v_reuseFailAlloc_349_; 
v_reuseFailAlloc_349_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_349_, 0, v___x_327_);
lean_ctor_set(v_reuseFailAlloc_349_, 1, v___x_302_);
v___x_329_ = v_reuseFailAlloc_349_;
goto v_reusejp_328_;
}
v_reusejp_328_:
{
lean_object* v___x_331_; 
if (v_isShared_269_ == 0)
{
lean_ctor_set(v___x_268_, 1, v___x_329_);
lean_ctor_set(v___x_268_, 0, v___x_320_);
v___x_331_ = v___x_268_;
goto v_reusejp_330_;
}
else
{
lean_object* v_reuseFailAlloc_348_; 
v_reuseFailAlloc_348_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_348_, 0, v___x_320_);
lean_ctor_set(v_reuseFailAlloc_348_, 1, v___x_329_);
v___x_331_ = v_reuseFailAlloc_348_;
goto v_reusejp_330_;
}
v_reusejp_330_:
{
lean_object* v___x_333_; 
if (v_isShared_265_ == 0)
{
lean_ctor_set(v___x_264_, 1, v___x_331_);
lean_ctor_set(v___x_264_, 0, v___x_314_);
v___x_333_ = v___x_264_;
goto v_reusejp_332_;
}
else
{
lean_object* v_reuseFailAlloc_347_; 
v_reuseFailAlloc_347_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_347_, 0, v___x_314_);
lean_ctor_set(v_reuseFailAlloc_347_, 1, v___x_331_);
v___x_333_ = v_reuseFailAlloc_347_;
goto v_reusejp_332_;
}
v_reusejp_332_:
{
lean_object* v___x_335_; 
if (v_isShared_261_ == 0)
{
lean_ctor_set(v___x_260_, 1, v___x_333_);
lean_ctor_set(v___x_260_, 0, v_first_308_);
v___x_335_ = v___x_260_;
goto v_reusejp_334_;
}
else
{
lean_object* v_reuseFailAlloc_346_; 
v_reuseFailAlloc_346_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_346_, 0, v_first_308_);
lean_ctor_set(v_reuseFailAlloc_346_, 1, v___x_333_);
v___x_335_ = v_reuseFailAlloc_346_;
goto v_reusejp_334_;
}
v_reusejp_334_:
{
lean_object* v___x_336_; lean_object* v_groups_337_; lean_object* v___x_338_; lean_object* v___x_339_; lean_object* v_p_340_; lean_object* v___x_342_; 
v___x_336_ = ((lean_object*)(lp_agiBlueprint_F4D1_parseRound___redArg___closed__2));
lean_inc_ref(v___x_335_);
v_groups_337_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v___x_335_, v___x_335_, v_head_234_, v___x_336_);
lean_dec_ref(v___x_335_);
v___x_338_ = lean_obj_once(&lp_agiBlueprint_F4D1_parseRound___redArg___closed__3, &lp_agiBlueprint_F4D1_parseRound___redArg___closed__3_once, _init_lp_agiBlueprint_F4D1_parseRound___redArg___closed__3);
v___x_339_ = lp_agiBlueprint_List_filterTR_loop___at___00F4D1_parseRound_spec__1(v_head_254_, v___x_338_, v_tail_233_);
lean_dec(v_head_254_);
v_p_340_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_p_340_, 0, v_head_238_);
lean_ctor_set(v_p_340_, 1, v_head_242_);
lean_ctor_set(v_p_340_, 2, v_groups_337_);
lean_ctor_set(v_p_340_, 3, v_head_246_);
lean_ctor_set(v_p_340_, 4, v_head_250_);
lean_ctor_set(v_p_340_, 5, v___x_339_);
if (v_isShared_237_ == 0)
{
lean_ctor_set_tag(v___x_236_, 0);
lean_ctor_set(v___x_236_, 1, v_ch_322_);
lean_ctor_set(v___x_236_, 0, v_head_282_);
v___x_342_ = v___x_236_;
goto v_reusejp_341_;
}
else
{
lean_object* v_reuseFailAlloc_345_; 
v_reuseFailAlloc_345_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_345_, 0, v_head_282_);
lean_ctor_set(v_reuseFailAlloc_345_, 1, v_ch_322_);
v___x_342_ = v_reuseFailAlloc_345_;
goto v_reusejp_341_;
}
v_reusejp_341_:
{
lean_object* v___x_343_; lean_object* v___x_344_; 
v___x_343_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_343_, 0, v_p_340_);
lean_ctor_set(v___x_343_, 1, v___x_342_);
v___x_344_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_344_, 0, v___x_343_);
return v___x_344_;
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
}
}
}
}
}
}
}
else
{
lean_dec(v_tail_233_);
lean_dec_ref_known(v_tail_232_, 2);
lean_dec_ref_known(v_tail_231_, 2);
lean_dec_ref_known(v_tail_230_, 2);
lean_dec_ref_known(v_tail_229_, 2);
lean_dec_ref_known(v_tail_228_, 2);
lean_dec_ref_known(v_tail_227_, 2);
lean_dec_ref_known(v_tail_226_, 2);
lean_dec_ref_known(v_tail_225_, 2);
lean_dec_ref_known(v_tail_224_, 2);
lean_dec_ref_known(v_tail_223_, 2);
lean_dec_ref_known(v_tail_222_, 2);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec_ref_known(v_tail_231_, 2);
lean_dec(v_tail_232_);
lean_dec_ref_known(v_tail_230_, 2);
lean_dec_ref_known(v_tail_229_, 2);
lean_dec_ref_known(v_tail_228_, 2);
lean_dec_ref_known(v_tail_227_, 2);
lean_dec_ref_known(v_tail_226_, 2);
lean_dec_ref_known(v_tail_225_, 2);
lean_dec_ref_known(v_tail_224_, 2);
lean_dec_ref_known(v_tail_223_, 2);
lean_dec_ref_known(v_tail_222_, 2);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec(v_tail_231_);
lean_dec_ref_known(v_tail_230_, 2);
lean_dec_ref_known(v_tail_229_, 2);
lean_dec_ref_known(v_tail_228_, 2);
lean_dec_ref_known(v_tail_227_, 2);
lean_dec_ref_known(v_tail_226_, 2);
lean_dec_ref_known(v_tail_225_, 2);
lean_dec_ref_known(v_tail_224_, 2);
lean_dec_ref_known(v_tail_223_, 2);
lean_dec_ref_known(v_tail_222_, 2);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec(v_tail_230_);
lean_dec_ref_known(v_tail_229_, 2);
lean_dec_ref_known(v_tail_228_, 2);
lean_dec_ref_known(v_tail_227_, 2);
lean_dec_ref_known(v_tail_226_, 2);
lean_dec_ref_known(v_tail_225_, 2);
lean_dec_ref_known(v_tail_224_, 2);
lean_dec_ref_known(v_tail_223_, 2);
lean_dec_ref_known(v_tail_222_, 2);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec_ref_known(v_tail_228_, 2);
lean_dec(v_tail_229_);
lean_dec_ref_known(v_tail_227_, 2);
lean_dec_ref_known(v_tail_226_, 2);
lean_dec_ref_known(v_tail_225_, 2);
lean_dec_ref_known(v_tail_224_, 2);
lean_dec_ref_known(v_tail_223_, 2);
lean_dec_ref_known(v_tail_222_, 2);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec_ref_known(v_tail_227_, 2);
lean_dec(v_tail_228_);
lean_dec_ref_known(v_tail_226_, 2);
lean_dec_ref_known(v_tail_225_, 2);
lean_dec_ref_known(v_tail_224_, 2);
lean_dec_ref_known(v_tail_223_, 2);
lean_dec_ref_known(v_tail_222_, 2);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec(v_tail_227_);
lean_dec_ref_known(v_tail_226_, 2);
lean_dec_ref_known(v_tail_225_, 2);
lean_dec_ref_known(v_tail_224_, 2);
lean_dec_ref_known(v_tail_223_, 2);
lean_dec_ref_known(v_tail_222_, 2);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec(v_tail_226_);
lean_dec_ref_known(v_tail_225_, 2);
lean_dec_ref_known(v_tail_224_, 2);
lean_dec_ref_known(v_tail_223_, 2);
lean_dec_ref_known(v_tail_222_, 2);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec(v_tail_225_);
lean_dec_ref_known(v_tail_224_, 2);
lean_dec_ref_known(v_tail_223_, 2);
lean_dec_ref_known(v_tail_222_, 2);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec_ref_known(v_tail_223_, 2);
lean_dec(v_tail_224_);
lean_dec_ref_known(v_tail_222_, 2);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec_ref_known(v_tail_222_, 2);
lean_dec(v_tail_223_);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec(v_tail_222_);
lean_dec_ref_known(v_tail_221_, 2);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec(v_tail_221_);
lean_dec_ref_known(v_tail_220_, 2);
lean_dec_ref_known(v_tail_219_, 2);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec_ref_known(v_tail_219_, 2);
lean_dec(v_tail_220_);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec(v_tail_219_);
lean_dec_ref_known(v_v_216_, 2);
goto v___jp_217_;
}
}
else
{
lean_dec(v_v_216_);
goto v___jp_217_;
}
v___jp_217_:
{
lean_object* v___x_218_; 
v___x_218_ = ((lean_object*)(lp_agiBlueprint_F4D1_parseRound___redArg___closed__1));
return v___x_218_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRound(lean_object* v_n_390_, lean_object* v_v_391_){
_start:
{
lean_object* v___x_392_; 
v___x_392_ = lp_agiBlueprint_F4D1_parseRound___redArg(v_v_391_);
return v___x_392_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRound___boxed(lean_object* v_n_393_, lean_object* v_v_394_){
_start:
{
lean_object* v_res_395_; 
v_res_395_ = lp_agiBlueprint_F4D1_parseRound(v_n_393_, v_v_394_);
lean_dec(v_n_393_);
return v_res_395_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRounds___redArg(lean_object* v_x_403_, lean_object* v_x_404_){
_start:
{
lean_object* v_zero_405_; uint8_t v_isZero_406_; 
v_zero_405_ = lean_unsigned_to_nat(0u);
v_isZero_406_ = lean_nat_dec_eq(v_x_403_, v_zero_405_);
if (v_isZero_406_ == 1)
{
if (lean_obj_tag(v_x_404_) == 0)
{
lean_object* v___x_407_; 
v___x_407_ = ((lean_object*)(lp_agiBlueprint_F4D1_parseRounds___redArg___closed__0));
return v___x_407_;
}
else
{
lean_object* v___x_408_; 
lean_dec(v_x_404_);
v___x_408_ = ((lean_object*)(lp_agiBlueprint_F4D1_parseRounds___redArg___closed__2));
return v___x_408_;
}
}
else
{
lean_object* v___x_409_; lean_object* v___x_410_; lean_object* v___x_411_; lean_object* v___x_412_; 
v___x_409_ = lean_unsigned_to_nat(15u);
v___x_410_ = ((lean_object*)(lp_agiBlueprint_F4D1_parseRounds___redArg___closed__3));
lean_inc(v_x_404_);
v___x_411_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v_x_404_, v_x_404_, v___x_409_, v___x_410_);
v___x_412_ = lp_agiBlueprint_F4D1_parseRound___redArg(v___x_411_);
if (lean_obj_tag(v___x_412_) == 0)
{
lean_object* v_a_413_; lean_object* v___x_415_; uint8_t v_isShared_416_; uint8_t v_isSharedCheck_420_; 
lean_dec(v_x_404_);
v_a_413_ = lean_ctor_get(v___x_412_, 0);
v_isSharedCheck_420_ = !lean_is_exclusive(v___x_412_);
if (v_isSharedCheck_420_ == 0)
{
v___x_415_ = v___x_412_;
v_isShared_416_ = v_isSharedCheck_420_;
goto v_resetjp_414_;
}
else
{
lean_inc(v_a_413_);
lean_dec(v___x_412_);
v___x_415_ = lean_box(0);
v_isShared_416_ = v_isSharedCheck_420_;
goto v_resetjp_414_;
}
v_resetjp_414_:
{
lean_object* v___x_418_; 
if (v_isShared_416_ == 0)
{
v___x_418_ = v___x_415_;
goto v_reusejp_417_;
}
else
{
lean_object* v_reuseFailAlloc_419_; 
v_reuseFailAlloc_419_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_419_, 0, v_a_413_);
v___x_418_ = v_reuseFailAlloc_419_;
goto v_reusejp_417_;
}
v_reusejp_417_:
{
return v___x_418_;
}
}
}
else
{
lean_object* v_a_421_; lean_object* v_one_422_; lean_object* v_n_423_; lean_object* v___x_424_; lean_object* v___x_425_; 
v_a_421_ = lean_ctor_get(v___x_412_, 0);
lean_inc(v_a_421_);
lean_dec_ref_known(v___x_412_, 1);
v_one_422_ = lean_unsigned_to_nat(1u);
v_n_423_ = lean_nat_sub(v_x_403_, v_one_422_);
v___x_424_ = l_List_drop___redArg(v___x_409_, v_x_404_);
lean_dec(v_x_404_);
v___x_425_ = lp_agiBlueprint_F4D1_parseRounds___redArg(v_n_423_, v___x_424_);
lean_dec(v_n_423_);
if (lean_obj_tag(v___x_425_) == 0)
{
lean_dec(v_a_421_);
return v___x_425_;
}
else
{
lean_object* v_a_426_; lean_object* v___x_428_; uint8_t v_isShared_429_; uint8_t v_isSharedCheck_434_; 
v_a_426_ = lean_ctor_get(v___x_425_, 0);
v_isSharedCheck_434_ = !lean_is_exclusive(v___x_425_);
if (v_isSharedCheck_434_ == 0)
{
v___x_428_ = v___x_425_;
v_isShared_429_ = v_isSharedCheck_434_;
goto v_resetjp_427_;
}
else
{
lean_inc(v_a_426_);
lean_dec(v___x_425_);
v___x_428_ = lean_box(0);
v_isShared_429_ = v_isSharedCheck_434_;
goto v_resetjp_427_;
}
v_resetjp_427_:
{
lean_object* v___x_430_; lean_object* v___x_432_; 
v___x_430_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_430_, 0, v_a_421_);
lean_ctor_set(v___x_430_, 1, v_a_426_);
if (v_isShared_429_ == 0)
{
lean_ctor_set(v___x_428_, 0, v___x_430_);
v___x_432_ = v___x_428_;
goto v_reusejp_431_;
}
else
{
lean_object* v_reuseFailAlloc_433_; 
v_reuseFailAlloc_433_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_433_, 0, v___x_430_);
v___x_432_ = v_reuseFailAlloc_433_;
goto v_reusejp_431_;
}
v_reusejp_431_:
{
return v___x_432_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRounds___redArg___boxed(lean_object* v_x_435_, lean_object* v_x_436_){
_start:
{
lean_object* v_res_437_; 
v_res_437_ = lp_agiBlueprint_F4D1_parseRounds___redArg(v_x_435_, v_x_436_);
lean_dec(v_x_435_);
return v_res_437_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRounds(lean_object* v_n_438_, lean_object* v_x_439_, lean_object* v_x_440_){
_start:
{
lean_object* v___x_441_; 
v___x_441_ = lp_agiBlueprint_F4D1_parseRounds___redArg(v_x_439_, v_x_440_);
return v___x_441_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_parseRounds___boxed(lean_object* v_n_442_, lean_object* v_x_443_, lean_object* v_x_444_){
_start:
{
lean_object* v_res_445_; 
v_res_445_ = lp_agiBlueprint_F4D1_parseRounds(v_n_442_, v_x_443_, v_x_444_);
lean_dec(v_x_443_);
lean_dec(v_n_442_);
return v_res_445_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4D1_mask_spec__0(lean_object* v_a_446_, lean_object* v_a_447_){
_start:
{
if (lean_obj_tag(v_a_446_) == 0)
{
lean_object* v___x_448_; 
v___x_448_ = l_List_reverse___redArg(v_a_447_);
return v___x_448_;
}
else
{
lean_object* v_head_449_; lean_object* v_tail_450_; lean_object* v___x_452_; uint8_t v_isShared_453_; uint8_t v_isSharedCheck_460_; 
v_head_449_ = lean_ctor_get(v_a_446_, 0);
v_tail_450_ = lean_ctor_get(v_a_446_, 1);
v_isSharedCheck_460_ = !lean_is_exclusive(v_a_446_);
if (v_isSharedCheck_460_ == 0)
{
v___x_452_ = v_a_446_;
v_isShared_453_ = v_isSharedCheck_460_;
goto v_resetjp_451_;
}
else
{
lean_inc(v_tail_450_);
lean_inc(v_head_449_);
lean_dec(v_a_446_);
v___x_452_ = lean_box(0);
v_isShared_453_ = v_isSharedCheck_460_;
goto v_resetjp_451_;
}
v_resetjp_451_:
{
lean_object* v___x_454_; lean_object* v___x_455_; lean_object* v___x_457_; 
v___x_454_ = lean_unsigned_to_nat(2u);
v___x_455_ = lean_nat_pow(v___x_454_, v_head_449_);
lean_dec(v_head_449_);
if (v_isShared_453_ == 0)
{
lean_ctor_set(v___x_452_, 1, v_a_447_);
lean_ctor_set(v___x_452_, 0, v___x_455_);
v___x_457_ = v___x_452_;
goto v_reusejp_456_;
}
else
{
lean_object* v_reuseFailAlloc_459_; 
v_reuseFailAlloc_459_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_459_, 0, v___x_455_);
lean_ctor_set(v_reuseFailAlloc_459_, 1, v_a_447_);
v___x_457_ = v_reuseFailAlloc_459_;
goto v_reusejp_456_;
}
v_reusejp_456_:
{
v_a_446_ = v_tail_450_;
v_a_447_ = v___x_457_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldr___at___00List_sum___at___00F4D1_mask_spec__1_spec__1(lean_object* v_init_461_, lean_object* v_x_462_){
_start:
{
if (lean_obj_tag(v_x_462_) == 0)
{
lean_inc(v_init_461_);
return v_init_461_;
}
else
{
lean_object* v_head_463_; lean_object* v_tail_464_; lean_object* v___x_465_; lean_object* v___x_466_; 
v_head_463_ = lean_ctor_get(v_x_462_, 0);
v_tail_464_ = lean_ctor_get(v_x_462_, 1);
v___x_465_ = lp_agiBlueprint_List_foldr___at___00List_sum___at___00F4D1_mask_spec__1_spec__1(v_init_461_, v_tail_464_);
v___x_466_ = lean_nat_add(v_head_463_, v___x_465_);
lean_dec(v___x_465_);
return v___x_466_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldr___at___00List_sum___at___00F4D1_mask_spec__1_spec__1___boxed(lean_object* v_init_467_, lean_object* v_x_468_){
_start:
{
lean_object* v_res_469_; 
v_res_469_ = lp_agiBlueprint_List_foldr___at___00List_sum___at___00F4D1_mask_spec__1_spec__1(v_init_467_, v_x_468_);
lean_dec(v_x_468_);
lean_dec(v_init_467_);
return v_res_469_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_sum___at___00F4D1_mask_spec__1(lean_object* v_l_470_){
_start:
{
lean_object* v___x_471_; lean_object* v___x_472_; 
v___x_471_ = lean_unsigned_to_nat(0u);
v___x_472_ = lp_agiBlueprint_List_foldr___at___00List_sum___at___00F4D1_mask_spec__1_spec__1(v___x_471_, v_l_470_);
return v___x_472_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_sum___at___00F4D1_mask_spec__1___boxed(lean_object* v_l_473_){
_start:
{
lean_object* v_res_474_; 
v_res_474_ = lp_agiBlueprint_List_sum___at___00F4D1_mask_spec__1(v_l_473_);
lean_dec(v_l_473_);
return v_res_474_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_mask(lean_object* v_ws_475_){
_start:
{
lean_object* v___x_476_; lean_object* v___x_477_; lean_object* v___x_478_; 
v___x_476_ = lean_box(0);
v___x_477_ = lp_agiBlueprint_List_mapTR_loop___at___00F4D1_mask_spec__0(v_ws_475_, v___x_476_);
v___x_478_ = lp_agiBlueprint_List_sum___at___00F4D1_mask_spec__1(v___x_477_);
lean_dec(v___x_477_);
return v___x_478_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___redArg(lean_object* v_m_479_, lean_object* v_w_480_, lean_object* v_epoch_481_, lean_object* v_x_482_){
_start:
{
if (lean_obj_tag(v_x_482_) == 0)
{
uint8_t v___x_483_; 
lean_dec(v_epoch_481_);
lean_dec(v_w_480_);
lean_dec_ref(v_m_479_);
v___x_483_ = 0;
return v___x_483_;
}
else
{
lean_object* v_head_484_; lean_object* v_snd_485_; 
v_head_484_ = lean_ctor_get(v_x_482_, 0);
v_snd_485_ = lean_ctor_get(v_head_484_, 1);
if (lean_obj_tag(v_snd_485_) == 0)
{
lean_object* v_tail_486_; 
v_tail_486_ = lean_ctor_get(v_x_482_, 1);
lean_inc(v_tail_486_);
lean_dec_ref_known(v_x_482_, 2);
v_x_482_ = v_tail_486_;
goto _start;
}
else
{
lean_object* v_tail_488_; lean_object* v_fst_489_; lean_object* v_val_490_; lean_object* v_expected_491_; lean_object* v___x_492_; uint8_t v___x_493_; 
lean_inc_ref(v_snd_485_);
lean_inc(v_head_484_);
v_tail_488_ = lean_ctor_get(v_x_482_, 1);
lean_inc(v_tail_488_);
lean_dec_ref_known(v_x_482_, 2);
v_fst_489_ = lean_ctor_get(v_head_484_, 0);
lean_inc(v_fst_489_);
lean_dec(v_head_484_);
v_val_490_ = lean_ctor_get(v_snd_485_, 0);
lean_inc(v_val_490_);
lean_dec_ref_known(v_snd_485_, 1);
v_expected_491_ = lean_ctor_get(v_m_479_, 3);
lean_inc(v_expected_491_);
lean_inc(v_epoch_481_);
lean_inc(v_w_480_);
v___x_492_ = lean_apply_3(v_expected_491_, v_w_480_, v_epoch_481_, v_fst_489_);
v___x_493_ = lean_nat_dec_eq(v_val_490_, v___x_492_);
lean_dec(v___x_492_);
lean_dec(v_val_490_);
if (v___x_493_ == 0)
{
uint8_t v___x_494_; 
lean_dec(v_tail_488_);
lean_dec(v_epoch_481_);
lean_dec(v_w_480_);
lean_dec_ref(v_m_479_);
v___x_494_ = 1;
return v___x_494_;
}
else
{
v_x_482_ = v_tail_488_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___redArg___boxed(lean_object* v_m_496_, lean_object* v_w_497_, lean_object* v_epoch_498_, lean_object* v_x_499_){
_start:
{
uint8_t v_res_500_; lean_object* v_r_501_; 
v_res_500_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___redArg(v_m_496_, v_w_497_, v_epoch_498_, v_x_499_);
v_r_501_ = lean_box(v_res_500_);
return v_r_501_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__7___redArg(lean_object* v_m_502_, lean_object* v___x_503_, lean_object* v_w_504_, lean_object* v_a_505_, lean_object* v_a_506_){
_start:
{
if (lean_obj_tag(v_a_505_) == 0)
{
lean_object* v___x_507_; 
lean_dec(v_w_504_);
lean_dec(v___x_503_);
lean_dec_ref(v_m_502_);
v___x_507_ = l_List_reverse___redArg(v_a_506_);
return v___x_507_;
}
else
{
lean_object* v_head_508_; lean_object* v_tail_509_; lean_object* v___x_511_; uint8_t v_isShared_512_; uint8_t v_isSharedCheck_519_; 
v_head_508_ = lean_ctor_get(v_a_505_, 0);
v_tail_509_ = lean_ctor_get(v_a_505_, 1);
v_isSharedCheck_519_ = !lean_is_exclusive(v_a_505_);
if (v_isSharedCheck_519_ == 0)
{
v___x_511_ = v_a_505_;
v_isShared_512_ = v_isSharedCheck_519_;
goto v_resetjp_510_;
}
else
{
lean_inc(v_tail_509_);
lean_inc(v_head_508_);
lean_dec(v_a_505_);
v___x_511_ = lean_box(0);
v_isShared_512_ = v_isSharedCheck_519_;
goto v_resetjp_510_;
}
v_resetjp_510_:
{
uint8_t v___x_513_; 
lean_inc(v_head_508_);
lean_inc(v___x_503_);
lean_inc(v_w_504_);
lean_inc_ref(v_m_502_);
v___x_513_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___redArg(v_m_502_, v_w_504_, v___x_503_, v_head_508_);
if (v___x_513_ == 0)
{
lean_del_object(v___x_511_);
lean_dec(v_head_508_);
v_a_505_ = v_tail_509_;
goto _start;
}
else
{
lean_object* v___x_516_; 
if (v_isShared_512_ == 0)
{
lean_ctor_set(v___x_511_, 1, v_a_506_);
v___x_516_ = v___x_511_;
goto v_reusejp_515_;
}
else
{
lean_object* v_reuseFailAlloc_518_; 
v_reuseFailAlloc_518_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_518_, 0, v_head_508_);
lean_ctor_set(v_reuseFailAlloc_518_, 1, v_a_506_);
v___x_516_ = v_reuseFailAlloc_518_;
goto v_reusejp_515_;
}
v_reusejp_515_:
{
v_a_505_ = v_tail_509_;
v_a_506_ = v___x_516_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5___redArg(lean_object* v_m_520_, lean_object* v_p_521_, lean_object* v_w_522_){
_start:
{
lean_object* v_epoch_523_; lean_object* v_groups_524_; lean_object* v___x_525_; lean_object* v___x_526_; lean_object* v___x_527_; 
v_epoch_523_ = lean_ctor_get(v_p_521_, 0);
lean_inc(v_epoch_523_);
v_groups_524_ = lean_ctor_get(v_p_521_, 2);
lean_inc(v_groups_524_);
lean_dec_ref(v_p_521_);
v___x_525_ = lean_box(0);
v___x_526_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__7___redArg(v_m_520_, v_epoch_523_, v_w_522_, v_groups_524_, v___x_525_);
v___x_527_ = l_List_lengthTR___redArg(v___x_526_);
lean_dec(v___x_526_);
return v___x_527_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__6___redArg(lean_object* v_m_528_, lean_object* v_p_529_, lean_object* v_a_530_, lean_object* v_a_531_){
_start:
{
if (lean_obj_tag(v_a_530_) == 0)
{
lean_object* v___x_532_; 
lean_dec_ref(v_p_529_);
lean_dec_ref(v_m_528_);
v___x_532_ = l_List_reverse___redArg(v_a_531_);
return v___x_532_;
}
else
{
lean_object* v_head_533_; lean_object* v_tail_534_; lean_object* v___x_536_; uint8_t v_isShared_537_; uint8_t v_isSharedCheck_546_; 
v_head_533_ = lean_ctor_get(v_a_530_, 0);
v_tail_534_ = lean_ctor_get(v_a_530_, 1);
v_isSharedCheck_546_ = !lean_is_exclusive(v_a_530_);
if (v_isSharedCheck_546_ == 0)
{
v___x_536_ = v_a_530_;
v_isShared_537_ = v_isSharedCheck_546_;
goto v_resetjp_535_;
}
else
{
lean_inc(v_tail_534_);
lean_inc(v_head_533_);
lean_dec(v_a_530_);
v___x_536_ = lean_box(0);
v_isShared_537_ = v_isSharedCheck_546_;
goto v_resetjp_535_;
}
v_resetjp_535_:
{
lean_object* v_faultCap_538_; lean_object* v___x_539_; uint8_t v___x_540_; 
v_faultCap_538_ = lean_ctor_get(v_p_529_, 3);
lean_inc(v_head_533_);
lean_inc_ref(v_p_529_);
lean_inc_ref(v_m_528_);
v___x_539_ = lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5___redArg(v_m_528_, v_p_529_, v_head_533_);
v___x_540_ = lean_nat_dec_le(v___x_539_, v_faultCap_538_);
lean_dec(v___x_539_);
if (v___x_540_ == 0)
{
lean_del_object(v___x_536_);
lean_dec(v_head_533_);
v_a_530_ = v_tail_534_;
goto _start;
}
else
{
lean_object* v___x_543_; 
if (v_isShared_537_ == 0)
{
lean_ctor_set(v___x_536_, 1, v_a_531_);
v___x_543_ = v___x_536_;
goto v_reusejp_542_;
}
else
{
lean_object* v_reuseFailAlloc_545_; 
v_reuseFailAlloc_545_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_545_, 0, v_head_533_);
lean_ctor_set(v_reuseFailAlloc_545_, 1, v_a_531_);
v___x_543_ = v_reuseFailAlloc_545_;
goto v_reusejp_542_;
}
v_reusejp_542_:
{
v_a_530_ = v_tail_534_;
v_a_531_ = v___x_543_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4D1_audit_spec__4___redArg(lean_object* v_m_547_, lean_object* v_p_548_){
_start:
{
lean_object* v_worlds_549_; lean_object* v___x_550_; lean_object* v___x_551_; 
v_worlds_549_ = lean_ctor_get(v_m_547_, 0);
lean_inc(v_worlds_549_);
v___x_550_ = lean_box(0);
v___x_551_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__6___redArg(v_m_547_, v_p_548_, v_worlds_549_, v___x_550_);
return v___x_551_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4D1_audit_spec__7___redArg(lean_object* v_m_552_, lean_object* v_p_553_){
_start:
{
lean_object* v_goal_554_; lean_object* v___x_555_; lean_object* v___x_556_; lean_object* v___x_557_; 
v_goal_554_ = lean_ctor_get(v_p_553_, 1);
lean_inc_n(v_goal_554_, 2);
lean_inc_ref_n(v_m_552_, 2);
v___x_555_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4D1_audit_spec__4___redArg(v_m_552_, v_p_553_);
lean_inc(v___x_555_);
v___x_556_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_552_, v_goal_554_, v___x_555_);
v___x_557_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_552_, v_goal_554_, v___x_555_, v___x_556_);
return v___x_557_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3___redArg___lam__0(lean_object* v_p_558_, lean_object* v_m_559_, lean_object* v_q_560_, lean_object* v_r_561_){
_start:
{
lean_object* v_goal_562_; lean_object* v___x_563_; lean_object* v_ws_564_; lean_object* v___x_565_; lean_object* v___x_566_; 
v_goal_562_ = lean_ctor_get(v_p_558_, 1);
lean_inc_n(v_goal_562_, 2);
lean_inc_ref_n(v_m_559_, 3);
v___x_563_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4D1_audit_spec__4___redArg(v_m_559_, v_p_558_);
v_ws_564_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_559_, v___x_563_, v_q_560_, v_r_561_);
lean_inc(v_ws_564_);
v___x_565_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_559_, v_goal_562_, v_ws_564_);
v___x_566_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_559_, v_goal_562_, v_ws_564_, v___x_565_);
return v___x_566_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3___redArg___lam__0___boxed(lean_object* v_p_567_, lean_object* v_m_568_, lean_object* v_q_569_, lean_object* v_r_570_){
_start:
{
lean_object* v_res_571_; 
v_res_571_ = lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3___redArg___lam__0(v_p_567_, v_m_568_, v_q_569_, v_r_570_);
lean_dec(v_r_570_);
return v_res_571_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3___redArg(lean_object* v_m_572_, lean_object* v_p_573_, lean_object* v_q_574_){
_start:
{
lean_object* v_replyCount_575_; lean_object* v___f_576_; lean_object* v___x_577_; lean_object* v___x_578_; lean_object* v___x_579_; lean_object* v___x_580_; lean_object* v___x_581_; 
v_replyCount_575_ = lean_ctor_get(v_m_572_, 7);
lean_inc(v_replyCount_575_);
v___f_576_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3___redArg___lam__0___boxed), 4, 3);
lean_closure_set(v___f_576_, 0, v_p_573_);
lean_closure_set(v___f_576_, 1, v_m_572_);
lean_closure_set(v___f_576_, 2, v_q_574_);
v___x_577_ = lean_unsigned_to_nat(0u);
v___x_578_ = lean_unsigned_to_nat(1u);
v___x_579_ = lean_nat_add(v_replyCount_575_, v___x_578_);
lean_dec(v_replyCount_575_);
v___x_580_ = l_List_ofFn___redArg(v___x_579_, v___f_576_);
v___x_581_ = l_List_foldl___at___00List_max_x3f___at___00Std_Sat_CNF_Clause_maxLiteral_spec__1_spec__1(v___x_577_, v___x_580_);
lean_dec(v___x_580_);
return v___x_581_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4D1_audit_spec__3___redArg(lean_object* v_m_582_, lean_object* v_p_583_, lean_object* v_q_584_){
_start:
{
lean_object* v___x_585_; lean_object* v___x_586_; lean_object* v___x_587_; 
lean_inc(v_q_584_);
lean_inc_ref(v_m_582_);
v___x_585_ = lp_agiBlueprint_F4Grounding_reserve___redArg(v_m_582_, v_p_583_, v_q_584_);
v___x_586_ = lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3___redArg(v_m_582_, v_p_583_, v_q_584_);
v___x_587_ = lean_nat_add(v___x_585_, v___x_586_);
lean_dec(v___x_586_);
lean_dec(v___x_585_);
return v___x_587_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4D1_audit_spec__9___redArg(lean_object* v_m_588_, lean_object* v_p_589_, lean_object* v_x_590_){
_start:
{
if (lean_obj_tag(v_x_590_) == 0)
{
lean_object* v___x_591_; 
v___x_591_ = lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4D1_audit_spec__7___redArg(v_m_588_, v_p_589_);
return v___x_591_;
}
else
{
lean_object* v_val_592_; lean_object* v___x_593_; 
v_val_592_ = lean_ctor_get(v_x_590_, 0);
lean_inc(v_val_592_);
lean_dec_ref_known(v_x_590_, 1);
v___x_593_ = lp_agiBlueprint_F4Grounding_checkRisk___at___00F4D1_audit_spec__3___redArg(v_m_588_, v_p_589_, v_val_592_);
return v___x_593_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4D1_audit_spec__5_spec__8___redArg(lean_object* v_m_594_, lean_object* v_p_595_, lean_object* v_x_596_, lean_object* v_x_597_){
_start:
{
if (lean_obj_tag(v_x_597_) == 0)
{
lean_dec_ref(v_p_595_);
lean_dec_ref(v_m_594_);
return v_x_596_;
}
else
{
lean_object* v_head_598_; lean_object* v_tail_599_; lean_object* v___x_600_; lean_object* v___x_601_; uint8_t v___x_602_; 
v_head_598_ = lean_ctor_get(v_x_597_, 0);
lean_inc_n(v_head_598_, 2);
v_tail_599_ = lean_ctor_get(v_x_597_, 1);
lean_inc(v_tail_599_);
lean_dec_ref_known(v_x_597_, 2);
lean_inc_ref_n(v_p_595_, 2);
lean_inc_ref_n(v_m_594_, 2);
v___x_600_ = lp_agiBlueprint_F4Grounding_checkRisk___at___00F4D1_audit_spec__3___redArg(v_m_594_, v_p_595_, v_head_598_);
lean_inc(v_x_596_);
v___x_601_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4D1_audit_spec__9___redArg(v_m_594_, v_p_595_, v_x_596_);
v___x_602_ = lean_nat_dec_lt(v___x_600_, v___x_601_);
lean_dec(v___x_601_);
lean_dec(v___x_600_);
if (v___x_602_ == 0)
{
lean_dec(v_head_598_);
v_x_597_ = v_tail_599_;
goto _start;
}
else
{
lean_object* v___x_604_; 
lean_dec(v_x_596_);
v___x_604_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_604_, 0, v_head_598_);
v_x_596_ = v___x_604_;
v_x_597_ = v_tail_599_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___redArg(lean_object* v_m_606_, lean_object* v_p_607_, lean_object* v_budget_608_){
_start:
{
lean_object* v___x_609_; lean_object* v___x_610_; lean_object* v___x_611_; 
v___x_609_ = lean_box(0);
lean_inc_ref(v_m_606_);
v___x_610_ = lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(v_m_606_, v_p_607_, v_budget_608_);
v___x_611_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4D1_audit_spec__5_spec__8___redArg(v_m_606_, v_p_607_, v___x_609_, v___x_610_);
return v___x_611_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___redArg___boxed(lean_object* v_m_612_, lean_object* v_p_613_, lean_object* v_budget_614_){
_start:
{
lean_object* v_res_615_; 
v_res_615_ = lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___redArg(v_m_612_, v_p_613_, v_budget_614_);
lean_dec(v_budget_614_);
return v_res_615_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___redArg(lean_object* v_m_616_, lean_object* v_p_617_, lean_object* v_budget_618_, lean_object* v_tape_619_){
_start:
{
lean_object* v_goal_620_; lean_object* v_eraseCap_621_; lean_object* v_ws_622_; lean_object* v_fallback_623_; lean_object* v___x_624_; 
v_goal_620_ = lean_ctor_get(v_p_617_, 1);
lean_inc_n(v_goal_620_, 2);
v_eraseCap_621_ = lean_ctor_get(v_p_617_, 4);
lean_inc(v_eraseCap_621_);
lean_inc_ref(v_p_617_);
lean_inc_ref_n(v_m_616_, 3);
v_ws_622_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4D1_audit_spec__4___redArg(v_m_616_, v_p_617_);
lean_inc(v_ws_622_);
v_fallback_623_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_616_, v_goal_620_, v_ws_622_);
v___x_624_ = lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___redArg(v_m_616_, v_p_617_, v_budget_618_);
if (lean_obj_tag(v___x_624_) == 0)
{
lean_object* v___x_625_; lean_object* v___x_626_; 
lean_dec(v_ws_622_);
lean_dec(v_eraseCap_621_);
lean_dec(v_goal_620_);
lean_dec_ref(v_tape_619_);
lean_dec_ref(v_m_616_);
v___x_625_ = lean_unsigned_to_nat(0u);
v___x_626_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_626_, 0, v_fallback_623_);
lean_ctor_set(v___x_626_, 1, v___x_625_);
lean_ctor_set(v___x_626_, 2, v___x_625_);
return v___x_626_;
}
else
{
lean_object* v_val_627_; lean_object* v___y_629_; lean_object* v___x_634_; lean_object* v_fst_635_; lean_object* v_snd_636_; lean_object* v___x_637_; lean_object* v___x_638_; lean_object* v___x_639_; 
v_val_627_ = lean_ctor_get(v___x_624_, 0);
lean_inc_n(v_val_627_, 2);
lean_dec_ref_known(v___x_624_, 1);
v___x_634_ = lean_apply_1(v_tape_619_, v_val_627_);
v_fst_635_ = lean_ctor_get(v___x_634_, 0);
lean_inc(v_fst_635_);
v_snd_636_ = lean_ctor_get(v___x_634_, 1);
lean_inc(v_snd_636_);
lean_dec_ref(v___x_634_);
v___x_637_ = lean_unsigned_to_nat(1u);
v___x_638_ = lean_nat_add(v_eraseCap_621_, v___x_637_);
lean_dec(v_eraseCap_621_);
v___x_639_ = lp_agiBlueprint_F4Grounding_firstDelivery(v_fst_635_, v___x_638_);
if (lean_obj_tag(v___x_639_) == 0)
{
lean_object* v___x_640_; uint8_t v___x_641_; 
lean_dec(v_snd_636_);
lean_dec(v_ws_622_);
lean_dec(v_goal_620_);
v___x_640_ = l_List_lengthTR___redArg(v_fst_635_);
lean_dec(v_fst_635_);
v___x_641_ = lean_nat_dec_le(v___x_640_, v___x_638_);
if (v___x_641_ == 0)
{
lean_dec(v___x_640_);
v___y_629_ = v___x_638_;
goto v___jp_628_;
}
else
{
lean_dec(v___x_638_);
v___y_629_ = v___x_640_;
goto v___jp_628_;
}
}
else
{
lean_object* v_val_642_; lean_object* v_queryPrice_643_; lean_object* v___x_644_; lean_object* v___x_645_; lean_object* v___x_646_; lean_object* v___x_647_; lean_object* v___x_648_; 
lean_dec(v___x_638_);
lean_dec(v_fst_635_);
lean_dec(v_fallback_623_);
v_val_642_ = lean_ctor_get(v___x_639_, 0);
lean_inc(v_val_642_);
lean_dec_ref_known(v___x_639_, 1);
v_queryPrice_643_ = lean_ctor_get(v_m_616_, 6);
lean_inc_ref(v_queryPrice_643_);
lean_inc(v_val_627_);
lean_inc_ref(v_m_616_);
v___x_644_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_616_, v_ws_622_, v_val_627_, v_snd_636_);
lean_dec(v_snd_636_);
v___x_645_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_616_, v_goal_620_, v___x_644_);
v___x_646_ = lean_apply_1(v_queryPrice_643_, v_val_627_);
v___x_647_ = lean_nat_mul(v_val_642_, v___x_646_);
lean_dec(v___x_646_);
v___x_648_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_648_, 0, v___x_645_);
lean_ctor_set(v___x_648_, 1, v_val_642_);
lean_ctor_set(v___x_648_, 2, v___x_647_);
return v___x_648_;
}
v___jp_628_:
{
lean_object* v_queryPrice_630_; lean_object* v___x_631_; lean_object* v___x_632_; lean_object* v___x_633_; 
v_queryPrice_630_ = lean_ctor_get(v_m_616_, 6);
lean_inc_ref(v_queryPrice_630_);
lean_dec_ref(v_m_616_);
v___x_631_ = lean_apply_1(v_queryPrice_630_, v_val_627_);
v___x_632_ = lean_nat_mul(v___y_629_, v___x_631_);
lean_dec(v___x_631_);
v___x_633_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_633_, 0, v_fallback_623_);
lean_ctor_set(v___x_633_, 1, v___y_629_);
lean_ctor_set(v___x_633_, 2, v___x_632_);
return v___x_633_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___redArg___boxed(lean_object* v_m_649_, lean_object* v_p_650_, lean_object* v_budget_651_, lean_object* v_tape_652_){
_start:
{
lean_object* v_res_653_; 
v_res_653_ = lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___redArg(v_m_649_, v_p_650_, v_budget_651_, v_tape_652_);
lean_dec(v_budget_651_);
return v_res_653_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1___redArg(lean_object* v_m_654_, lean_object* v_x_655_, lean_object* v_x_656_){
_start:
{
if (lean_obj_tag(v_x_656_) == 0)
{
lean_object* v___x_657_; 
lean_dec_ref(v_m_654_);
v___x_657_ = lean_unsigned_to_nat(0u);
return v___x_657_;
}
else
{
lean_object* v_head_658_; lean_object* v_snd_659_; lean_object* v_fst_660_; lean_object* v_tail_661_; lean_object* v_fst_662_; lean_object* v_snd_663_; lean_object* v_regret_664_; lean_object* v_goal_665_; lean_object* v_o_666_; lean_object* v_action_667_; lean_object* v_spend_668_; lean_object* v___x_669_; lean_object* v___x_670_; lean_object* v___x_671_; lean_object* v___x_672_; 
v_head_658_ = lean_ctor_get(v_x_656_, 0);
v_snd_659_ = lean_ctor_get(v_head_658_, 1);
lean_inc(v_snd_659_);
v_fst_660_ = lean_ctor_get(v_head_658_, 0);
lean_inc(v_fst_660_);
v_tail_661_ = lean_ctor_get(v_x_656_, 1);
lean_inc(v_tail_661_);
lean_dec_ref_known(v_x_656_, 2);
v_fst_662_ = lean_ctor_get(v_snd_659_, 0);
lean_inc(v_fst_662_);
v_snd_663_ = lean_ctor_get(v_snd_659_, 1);
lean_inc(v_snd_663_);
lean_dec(v_snd_659_);
v_regret_664_ = lean_ctor_get(v_m_654_, 4);
v_goal_665_ = lean_ctor_get(v_fst_660_, 1);
lean_inc(v_goal_665_);
lean_inc_ref(v_m_654_);
v_o_666_ = lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___redArg(v_m_654_, v_fst_660_, v_x_655_, v_snd_663_);
v_action_667_ = lean_ctor_get(v_o_666_, 0);
lean_inc(v_action_667_);
v_spend_668_ = lean_ctor_get(v_o_666_, 2);
lean_inc(v_spend_668_);
lean_dec_ref(v_o_666_);
lean_inc_ref(v_regret_664_);
v___x_669_ = lean_apply_3(v_regret_664_, v_fst_662_, v_goal_665_, v_action_667_);
v___x_670_ = lean_nat_sub(v_x_655_, v_spend_668_);
lean_dec(v_spend_668_);
v___x_671_ = lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1___redArg(v_m_654_, v___x_670_, v_tail_661_);
lean_dec(v___x_670_);
v___x_672_ = lean_nat_add(v___x_669_, v___x_671_);
lean_dec(v___x_671_);
lean_dec(v___x_669_);
return v___x_672_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1___redArg___boxed(lean_object* v_m_673_, lean_object* v_x_674_, lean_object* v_x_675_){
_start:
{
lean_object* v_res_676_; 
v_res_676_ = lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1___redArg(v_m_673_, v_x_674_, v_x_675_);
lean_dec(v_x_674_);
return v_res_676_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg(lean_object* v_m_679_, lean_object* v_x_680_, lean_object* v_x_681_){
_start:
{
if (lean_obj_tag(v_x_681_) == 0)
{
lean_object* v___x_682_; 
lean_dec_ref(v_m_679_);
v___x_682_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg___closed__0));
return v___x_682_;
}
else
{
lean_object* v_head_683_; lean_object* v_snd_684_; lean_object* v_tail_685_; lean_object* v_fst_686_; lean_object* v_fst_687_; lean_object* v_snd_688_; lean_object* v_o_689_; lean_object* v_action_690_; lean_object* v_spend_691_; lean_object* v_regret_692_; lean_object* v_goal_693_; lean_object* v___x_694_; lean_object* v_rest_695_; lean_object* v_fst_696_; lean_object* v_snd_697_; lean_object* v___x_699_; uint8_t v_isShared_700_; uint8_t v_isSharedCheck_708_; 
v_head_683_ = lean_ctor_get(v_x_681_, 0);
lean_inc(v_head_683_);
v_snd_684_ = lean_ctor_get(v_head_683_, 1);
lean_inc(v_snd_684_);
v_tail_685_ = lean_ctor_get(v_x_681_, 1);
lean_inc(v_tail_685_);
lean_dec_ref_known(v_x_681_, 2);
v_fst_686_ = lean_ctor_get(v_head_683_, 0);
lean_inc_n(v_fst_686_, 2);
lean_dec(v_head_683_);
v_fst_687_ = lean_ctor_get(v_snd_684_, 0);
lean_inc(v_fst_687_);
v_snd_688_ = lean_ctor_get(v_snd_684_, 1);
lean_inc(v_snd_688_);
lean_dec(v_snd_684_);
lean_inc_ref(v_m_679_);
v_o_689_ = lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___redArg(v_m_679_, v_fst_686_, v_x_680_, v_snd_688_);
v_action_690_ = lean_ctor_get(v_o_689_, 0);
lean_inc(v_action_690_);
v_spend_691_ = lean_ctor_get(v_o_689_, 2);
lean_inc(v_spend_691_);
lean_dec_ref(v_o_689_);
v_regret_692_ = lean_ctor_get(v_m_679_, 4);
lean_inc_ref(v_regret_692_);
v_goal_693_ = lean_ctor_get(v_fst_686_, 1);
lean_inc(v_goal_693_);
lean_dec(v_fst_686_);
v___x_694_ = lean_nat_sub(v_x_680_, v_spend_691_);
v_rest_695_ = lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg(v_m_679_, v___x_694_, v_tail_685_);
lean_dec(v___x_694_);
v_fst_696_ = lean_ctor_get(v_rest_695_, 0);
v_snd_697_ = lean_ctor_get(v_rest_695_, 1);
v_isSharedCheck_708_ = !lean_is_exclusive(v_rest_695_);
if (v_isSharedCheck_708_ == 0)
{
v___x_699_ = v_rest_695_;
v_isShared_700_ = v_isSharedCheck_708_;
goto v_resetjp_698_;
}
else
{
lean_inc(v_snd_697_);
lean_inc(v_fst_696_);
lean_dec(v_rest_695_);
v___x_699_ = lean_box(0);
v_isShared_700_ = v_isSharedCheck_708_;
goto v_resetjp_698_;
}
v_resetjp_698_:
{
lean_object* v___x_701_; lean_object* v___x_702_; lean_object* v___x_703_; lean_object* v___x_704_; lean_object* v___x_706_; 
v___x_701_ = lean_apply_3(v_regret_692_, v_fst_687_, v_goal_693_, v_action_690_);
v___x_702_ = lean_nat_add(v___x_701_, v_spend_691_);
lean_dec(v___x_701_);
v___x_703_ = lean_nat_add(v___x_702_, v_fst_696_);
lean_dec(v_fst_696_);
lean_dec(v___x_702_);
v___x_704_ = lean_nat_add(v_spend_691_, v_snd_697_);
lean_dec(v_snd_697_);
lean_dec(v_spend_691_);
if (v_isShared_700_ == 0)
{
lean_ctor_set(v___x_699_, 1, v___x_704_);
lean_ctor_set(v___x_699_, 0, v___x_703_);
v___x_706_ = v___x_699_;
goto v_reusejp_705_;
}
else
{
lean_object* v_reuseFailAlloc_707_; 
v_reuseFailAlloc_707_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_707_, 0, v___x_703_);
lean_ctor_set(v_reuseFailAlloc_707_, 1, v___x_704_);
v___x_706_ = v_reuseFailAlloc_707_;
goto v_reusejp_705_;
}
v_reusejp_705_:
{
return v___x_706_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg___boxed(lean_object* v_m_709_, lean_object* v_x_710_, lean_object* v_x_711_){
_start:
{
lean_object* v_res_712_; 
v_res_712_ = lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg(v_m_709_, v_x_710_, v_x_711_);
lean_dec(v_x_710_);
return v_res_712_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___redArg___lam__0(lean_object* v_m_713_, lean_object* v_fst_714_, lean_object* v_k_715_){
_start:
{
lean_object* v___x_716_; 
v___x_716_ = lp_agiBlueprint_F4Grounding_checkRisk___at___00F4D1_audit_spec__3___redArg(v_m_713_, v_fst_714_, v_k_715_);
return v___x_716_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4D1_audit_spec__8(lean_object* v_a_717_, lean_object* v_a_718_){
_start:
{
if (lean_obj_tag(v_a_717_) == 0)
{
lean_object* v___x_719_; 
v___x_719_ = l_List_reverse___redArg(v_a_718_);
return v___x_719_;
}
else
{
lean_object* v_head_720_; lean_object* v_tail_721_; lean_object* v___x_723_; uint8_t v_isShared_724_; uint8_t v_isSharedCheck_729_; 
v_head_720_ = lean_ctor_get(v_a_717_, 0);
v_tail_721_ = lean_ctor_get(v_a_717_, 1);
v_isSharedCheck_729_ = !lean_is_exclusive(v_a_717_);
if (v_isSharedCheck_729_ == 0)
{
v___x_723_ = v_a_717_;
v_isShared_724_ = v_isSharedCheck_729_;
goto v_resetjp_722_;
}
else
{
lean_inc(v_tail_721_);
lean_inc(v_head_720_);
lean_dec(v_a_717_);
v___x_723_ = lean_box(0);
v_isShared_724_ = v_isSharedCheck_729_;
goto v_resetjp_722_;
}
v_resetjp_722_:
{
lean_object* v___x_726_; 
if (v_isShared_724_ == 0)
{
lean_ctor_set(v___x_723_, 1, v_a_718_);
v___x_726_ = v___x_723_;
goto v_reusejp_725_;
}
else
{
lean_object* v_reuseFailAlloc_728_; 
v_reuseFailAlloc_728_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_728_, 0, v_head_720_);
lean_ctor_set(v_reuseFailAlloc_728_, 1, v_a_718_);
v___x_726_ = v_reuseFailAlloc_728_;
goto v_reusejp_725_;
}
v_reusejp_725_:
{
v_a_717_ = v_tail_721_;
v_a_718_ = v___x_726_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___redArg(lean_object* v_m_730_, lean_object* v_as_x27_731_, lean_object* v_b_732_){
_start:
{
if (lean_obj_tag(v_as_x27_731_) == 0)
{
lean_dec_ref(v_m_730_);
return v_b_732_;
}
else
{
lean_object* v_head_733_; lean_object* v_snd_734_; lean_object* v_tail_735_; lean_object* v_fst_736_; lean_object* v_fst_737_; lean_object* v_snd_738_; lean_object* v_fst_739_; lean_object* v_snd_740_; lean_object* v___x_742_; uint8_t v_isShared_743_; uint8_t v_isSharedCheck_810_; 
v_head_733_ = lean_ctor_get(v_as_x27_731_, 0);
v_snd_734_ = lean_ctor_get(v_head_733_, 1);
v_tail_735_ = lean_ctor_get(v_as_x27_731_, 1);
v_fst_736_ = lean_ctor_get(v_head_733_, 0);
v_fst_737_ = lean_ctor_get(v_snd_734_, 0);
v_snd_738_ = lean_ctor_get(v_snd_734_, 1);
v_fst_739_ = lean_ctor_get(v_b_732_, 0);
v_snd_740_ = lean_ctor_get(v_b_732_, 1);
v_isSharedCheck_810_ = !lean_is_exclusive(v_b_732_);
if (v_isSharedCheck_810_ == 0)
{
v___x_742_ = v_b_732_;
v_isShared_743_ = v_isSharedCheck_810_;
goto v_resetjp_741_;
}
else
{
lean_inc(v_snd_740_);
lean_inc(v_fst_739_);
lean_dec(v_b_732_);
v___x_742_ = lean_box(0);
v_isShared_743_ = v_isSharedCheck_810_;
goto v_resetjp_741_;
}
v_resetjp_741_:
{
lean_object* v___x_744_; lean_object* v___f_745_; lean_object* v___x_746_; lean_object* v___x_747_; lean_object* v___x_748_; lean_object* v___y_750_; lean_object* v___y_751_; lean_object* v___y_752_; lean_object* v___y_753_; lean_object* v___y_754_; lean_object* v___y_755_; lean_object* v___y_756_; lean_object* v___y_757_; lean_object* v___y_758_; lean_object* v___y_784_; 
v___x_744_ = lean_box(0);
lean_inc_n(v_fst_736_, 4);
lean_inc_ref_n(v_m_730_, 4);
v___f_745_ = lean_alloc_closure((void*)(lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___redArg___lam__0), 3, 2);
lean_closure_set(v___f_745_, 0, v_m_730_);
lean_closure_set(v___f_745_, 1, v_fst_736_);
v___x_746_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4D1_audit_spec__4___redArg(v_m_730_, v_fst_736_);
v___x_747_ = lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___redArg(v_m_730_, v_fst_736_, v_snd_740_);
lean_inc(v_snd_738_);
v___x_748_ = lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___redArg(v_m_730_, v_fst_736_, v_snd_740_, v_snd_738_);
if (lean_obj_tag(v___x_747_) == 0)
{
lean_object* v___x_799_; 
v___x_799_ = lean_unsigned_to_nat(0u);
v___y_784_ = v___x_799_;
goto v___jp_783_;
}
else
{
lean_object* v_val_800_; lean_object* v___x_801_; lean_object* v_fst_802_; lean_object* v_snd_803_; lean_object* v_eraseCap_804_; lean_object* v___x_805_; lean_object* v___x_806_; lean_object* v___x_807_; 
v_val_800_ = lean_ctor_get(v___x_747_, 0);
lean_inc(v_val_800_);
lean_inc(v_snd_738_);
v___x_801_ = lean_apply_1(v_snd_738_, v_val_800_);
v_fst_802_ = lean_ctor_get(v___x_801_, 0);
lean_inc(v_fst_802_);
v_snd_803_ = lean_ctor_get(v___x_801_, 1);
lean_inc(v_snd_803_);
lean_dec_ref(v___x_801_);
v_eraseCap_804_ = lean_ctor_get(v_fst_736_, 4);
v___x_805_ = lean_unsigned_to_nat(1u);
v___x_806_ = lean_nat_add(v_eraseCap_804_, v___x_805_);
v___x_807_ = lp_agiBlueprint_F4Grounding_firstDelivery(v_fst_802_, v___x_806_);
lean_dec(v___x_806_);
lean_dec(v_fst_802_);
if (lean_obj_tag(v___x_807_) == 0)
{
lean_object* v___x_808_; 
lean_dec(v_snd_803_);
v___x_808_ = lean_unsigned_to_nat(0u);
v___y_784_ = v___x_808_;
goto v___jp_783_;
}
else
{
lean_object* v___x_809_; 
lean_dec_ref_known(v___x_807_, 1);
v___x_809_ = lean_nat_add(v_snd_803_, v___x_805_);
lean_dec(v_snd_803_);
v___y_784_ = v___x_809_;
goto v___jp_783_;
}
}
v___jp_749_:
{
lean_object* v_action_759_; lean_object* v_attempts_760_; lean_object* v_spend_761_; lean_object* v___x_762_; lean_object* v___x_763_; lean_object* v___x_764_; lean_object* v___x_765_; lean_object* v___x_766_; lean_object* v___x_767_; lean_object* v___x_768_; lean_object* v___x_769_; lean_object* v___x_770_; lean_object* v___x_771_; lean_object* v___x_772_; lean_object* v___x_773_; lean_object* v___x_774_; lean_object* v___x_775_; lean_object* v___x_776_; lean_object* v___x_777_; lean_object* v___x_778_; lean_object* v___x_780_; 
v_action_759_ = lean_ctor_get(v___x_748_, 0);
lean_inc_n(v_action_759_, 2);
v_attempts_760_ = lean_ctor_get(v___x_748_, 1);
lean_inc(v_attempts_760_);
v_spend_761_ = lean_ctor_get(v___x_748_, 2);
lean_inc_n(v_spend_761_, 2);
lean_dec_ref(v___x_748_);
lean_inc(v_fst_736_);
lean_inc_ref(v_m_730_);
v___x_762_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4D1_audit_spec__9___redArg(v_m_730_, v_fst_736_, v___x_747_);
lean_inc(v_fst_737_);
v___x_763_ = lean_apply_3(v___y_754_, v_fst_737_, v___y_756_, v_action_759_);
v___x_764_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_764_, 0, v___x_763_);
lean_ctor_set(v___x_764_, 1, v___x_744_);
v___x_765_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_765_, 0, v_action_759_);
lean_ctor_set(v___x_765_, 1, v___x_764_);
v___x_766_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_766_, 0, v_spend_761_);
lean_ctor_set(v___x_766_, 1, v___x_765_);
v___x_767_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_767_, 0, v_attempts_760_);
lean_ctor_set(v___x_767_, 1, v___x_766_);
v___x_768_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_768_, 0, v___y_753_);
lean_ctor_set(v___x_768_, 1, v___x_767_);
v___x_769_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_769_, 0, v___x_762_);
lean_ctor_set(v___x_769_, 1, v___x_768_);
v___x_770_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_770_, 0, v___y_758_);
lean_ctor_set(v___x_770_, 1, v___x_769_);
v___x_771_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_771_, 0, v___y_757_);
lean_ctor_set(v___x_771_, 1, v___x_770_);
v___x_772_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_772_, 0, v___y_751_);
lean_ctor_set(v___x_772_, 1, v___x_771_);
v___x_773_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_773_, 0, v___y_750_);
lean_ctor_set(v___x_773_, 1, v___x_772_);
v___x_774_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_774_, 0, v___y_752_);
lean_ctor_set(v___x_774_, 1, v___x_773_);
lean_inc(v_snd_740_);
v___x_775_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_775_, 0, v_snd_740_);
lean_ctor_set(v___x_775_, 1, v___x_774_);
v___x_776_ = l_List_appendTR___redArg(v_fst_739_, v___x_775_);
v___x_777_ = l_List_appendTR___redArg(v___x_776_, v___y_755_);
v___x_778_ = lean_nat_sub(v_snd_740_, v_spend_761_);
lean_dec(v_spend_761_);
lean_dec(v_snd_740_);
if (v_isShared_743_ == 0)
{
lean_ctor_set(v___x_742_, 1, v___x_778_);
lean_ctor_set(v___x_742_, 0, v___x_777_);
v___x_780_ = v___x_742_;
goto v_reusejp_779_;
}
else
{
lean_object* v_reuseFailAlloc_782_; 
v_reuseFailAlloc_782_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_782_, 0, v___x_777_);
lean_ctor_set(v_reuseFailAlloc_782_, 1, v___x_778_);
v___x_780_ = v_reuseFailAlloc_782_;
goto v_reusejp_779_;
}
v_reusejp_779_:
{
v_as_x27_731_ = v_tail_735_;
v_b_732_ = v___x_780_;
goto _start;
}
}
v___jp_783_:
{
lean_object* v_regret_785_; lean_object* v_queryCount_786_; lean_object* v_goal_787_; lean_object* v___x_788_; lean_object* v___x_789_; lean_object* v___x_790_; lean_object* v___x_791_; lean_object* v___x_792_; lean_object* v___x_793_; lean_object* v___x_794_; 
v_regret_785_ = lean_ctor_get(v_m_730_, 4);
v_queryCount_786_ = lean_ctor_get(v_m_730_, 5);
v_goal_787_ = lean_ctor_get(v_fst_736_, 1);
lean_inc(v_queryCount_786_);
v___x_788_ = l_List_ofFn___redArg(v_queryCount_786_, v___f_745_);
lean_inc(v___x_746_);
v___x_789_ = lp_agiBlueprint_F4D1_mask(v___x_746_);
lean_inc(v_goal_787_);
lean_inc_ref_n(v_m_730_, 3);
v___x_790_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_730_, v_goal_787_, v___x_746_);
lean_inc(v_fst_736_);
v___x_791_ = lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4D1_audit_spec__7___redArg(v_m_730_, v_fst_736_);
v___x_792_ = lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(v_m_730_, v_fst_736_, v_snd_740_);
v___x_793_ = lp_agiBlueprint_List_mapTR_loop___at___00F4D1_audit_spec__8(v___x_792_, v___x_744_);
v___x_794_ = lp_agiBlueprint_F4D1_mask(v___x_793_);
if (lean_obj_tag(v___x_747_) == 0)
{
lean_object* v___x_795_; 
v___x_795_ = lean_unsigned_to_nat(0u);
lean_inc(v_goal_787_);
lean_inc_ref(v_regret_785_);
v___y_750_ = v___x_790_;
v___y_751_ = v___x_791_;
v___y_752_ = v___x_789_;
v___y_753_ = v___y_784_;
v___y_754_ = v_regret_785_;
v___y_755_ = v___x_788_;
v___y_756_ = v_goal_787_;
v___y_757_ = v___x_794_;
v___y_758_ = v___x_795_;
goto v___jp_749_;
}
else
{
lean_object* v_val_796_; lean_object* v___x_797_; lean_object* v___x_798_; 
v_val_796_ = lean_ctor_get(v___x_747_, 0);
lean_inc(v_val_796_);
v___x_797_ = lean_unsigned_to_nat(1u);
v___x_798_ = lean_nat_add(v_val_796_, v___x_797_);
lean_dec(v_val_796_);
lean_inc(v_goal_787_);
lean_inc_ref(v_regret_785_);
v___y_750_ = v___x_790_;
v___y_751_ = v___x_791_;
v___y_752_ = v___x_789_;
v___y_753_ = v___y_784_;
v___y_754_ = v_regret_785_;
v___y_755_ = v___x_788_;
v___y_756_ = v_goal_787_;
v___y_757_ = v___x_794_;
v___y_758_ = v___x_798_;
goto v___jp_749_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___redArg___boxed(lean_object* v_m_811_, lean_object* v_as_x27_812_, lean_object* v_b_813_){
_start:
{
lean_object* v_res_814_; 
v_res_814_ = lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___redArg(v_m_811_, v_as_x27_812_, v_b_813_);
lean_dec(v_as_x27_812_);
return v_res_814_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2___redArg(lean_object* v_m_815_, lean_object* v_x_816_, lean_object* v_x_817_){
_start:
{
if (lean_obj_tag(v_x_817_) == 0)
{
lean_object* v___x_818_; 
lean_dec_ref(v_m_815_);
v___x_818_ = lean_unsigned_to_nat(0u);
return v___x_818_;
}
else
{
lean_object* v_head_819_; lean_object* v_snd_820_; lean_object* v_tail_821_; lean_object* v_fst_822_; lean_object* v_snd_823_; lean_object* v_o_824_; lean_object* v_spend_825_; lean_object* v___x_826_; lean_object* v___x_827_; lean_object* v___x_828_; lean_object* v___x_829_; lean_object* v___x_830_; 
v_head_819_ = lean_ctor_get(v_x_817_, 0);
lean_inc(v_head_819_);
v_snd_820_ = lean_ctor_get(v_head_819_, 1);
lean_inc(v_snd_820_);
v_tail_821_ = lean_ctor_get(v_x_817_, 1);
lean_inc(v_tail_821_);
lean_dec_ref_known(v_x_817_, 2);
v_fst_822_ = lean_ctor_get(v_head_819_, 0);
lean_inc_n(v_fst_822_, 3);
lean_dec(v_head_819_);
v_snd_823_ = lean_ctor_get(v_snd_820_, 1);
lean_inc(v_snd_823_);
lean_dec(v_snd_820_);
lean_inc_ref_n(v_m_815_, 3);
v_o_824_ = lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___redArg(v_m_815_, v_fst_822_, v_x_816_, v_snd_823_);
v_spend_825_ = lean_ctor_get(v_o_824_, 2);
lean_inc(v_spend_825_);
lean_dec_ref(v_o_824_);
v___x_826_ = lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___redArg(v_m_815_, v_fst_822_, v_x_816_);
v___x_827_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4D1_audit_spec__9___redArg(v_m_815_, v_fst_822_, v___x_826_);
v___x_828_ = lean_nat_sub(v_x_816_, v_spend_825_);
lean_dec(v_spend_825_);
v___x_829_ = lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2___redArg(v_m_815_, v___x_828_, v_tail_821_);
lean_dec(v___x_828_);
v___x_830_ = lean_nat_add(v___x_827_, v___x_829_);
lean_dec(v___x_829_);
lean_dec(v___x_827_);
return v___x_830_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2___redArg___boxed(lean_object* v_m_831_, lean_object* v_x_832_, lean_object* v_x_833_){
_start:
{
lean_object* v_res_834_; 
v_res_834_ = lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2___redArg(v_m_831_, v_x_832_, v_x_833_);
lean_dec(v_x_832_);
return v_res_834_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_audit(lean_object* v_n_835_, lean_object* v_b_836_, lean_object* v_rs_837_){
_start:
{
lean_object* v_m_838_; lean_object* v___x_839_; lean_object* v_fst_840_; lean_object* v_snd_841_; lean_object* v___x_843_; uint8_t v_isShared_844_; uint8_t v_isSharedCheck_857_; 
v_m_838_ = lp_agiBlueprint_F4D1_model(v_n_835_);
lean_inc(v_rs_837_);
lean_inc_ref(v_m_838_);
v___x_839_ = lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg(v_m_838_, v_b_836_, v_rs_837_);
v_fst_840_ = lean_ctor_get(v___x_839_, 0);
v_snd_841_ = lean_ctor_get(v___x_839_, 1);
v_isSharedCheck_857_ = !lean_is_exclusive(v___x_839_);
if (v_isSharedCheck_857_ == 0)
{
v___x_843_ = v___x_839_;
v_isShared_844_ = v_isSharedCheck_857_;
goto v_resetjp_842_;
}
else
{
lean_inc(v_snd_841_);
lean_inc(v_fst_840_);
lean_dec(v___x_839_);
v___x_843_ = lean_box(0);
v_isShared_844_ = v_isSharedCheck_857_;
goto v_resetjp_842_;
}
v_resetjp_842_:
{
lean_object* v___x_845_; lean_object* v___x_846_; lean_object* v___x_847_; lean_object* v___x_848_; lean_object* v___x_849_; lean_object* v___x_850_; lean_object* v_out_851_; lean_object* v___x_853_; 
lean_inc_n(v_rs_837_, 2);
lean_inc_ref_n(v_m_838_, 2);
v___x_845_ = lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1___redArg(v_m_838_, v_b_836_, v_rs_837_);
v___x_846_ = lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2___redArg(v_m_838_, v_b_836_, v_rs_837_);
v___x_847_ = lean_box(0);
v___x_848_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_848_, 0, v___x_846_);
lean_ctor_set(v___x_848_, 1, v___x_847_);
v___x_849_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_849_, 0, v___x_845_);
lean_ctor_set(v___x_849_, 1, v___x_848_);
v___x_850_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_850_, 0, v_snd_841_);
lean_ctor_set(v___x_850_, 1, v___x_849_);
v_out_851_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_out_851_, 0, v_fst_840_);
lean_ctor_set(v_out_851_, 1, v___x_850_);
if (v_isShared_844_ == 0)
{
lean_ctor_set(v___x_843_, 1, v_b_836_);
lean_ctor_set(v___x_843_, 0, v_out_851_);
v___x_853_ = v___x_843_;
goto v_reusejp_852_;
}
else
{
lean_object* v_reuseFailAlloc_856_; 
v_reuseFailAlloc_856_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_856_, 0, v_out_851_);
lean_ctor_set(v_reuseFailAlloc_856_, 1, v_b_836_);
v___x_853_ = v_reuseFailAlloc_856_;
goto v_reusejp_852_;
}
v_reusejp_852_:
{
lean_object* v___x_854_; lean_object* v_fst_855_; 
v___x_854_ = lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___redArg(v_m_838_, v_rs_837_, v___x_853_);
lean_dec(v_rs_837_);
v_fst_855_ = lean_ctor_get(v___x_854_, 0);
lean_inc(v_fst_855_);
lean_dec_ref(v___x_854_);
return v_fst_855_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0(lean_object* v_W_858_, lean_object* v_A_859_, lean_object* v_G_860_, lean_object* v_m_861_, lean_object* v_x_862_, lean_object* v_x_863_){
_start:
{
lean_object* v___x_864_; 
v___x_864_ = lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___redArg(v_m_861_, v_x_862_, v_x_863_);
return v___x_864_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0___boxed(lean_object* v_W_865_, lean_object* v_A_866_, lean_object* v_G_867_, lean_object* v_m_868_, lean_object* v_x_869_, lean_object* v_x_870_){
_start:
{
lean_object* v_res_871_; 
v_res_871_ = lp_agiBlueprint_F4Grounding_runEpisode___at___00F4D1_audit_spec__0(v_W_865_, v_A_866_, v_G_867_, v_m_868_, v_x_869_, v_x_870_);
lean_dec(v_x_869_);
return v_res_871_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1(lean_object* v_W_872_, lean_object* v_A_873_, lean_object* v_G_874_, lean_object* v_m_875_, lean_object* v_x_876_, lean_object* v_x_877_){
_start:
{
lean_object* v___x_878_; 
v___x_878_ = lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1___redArg(v_m_875_, v_x_876_, v_x_877_);
return v___x_878_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1___boxed(lean_object* v_W_879_, lean_object* v_A_880_, lean_object* v_G_881_, lean_object* v_m_882_, lean_object* v_x_883_, lean_object* v_x_884_){
_start:
{
lean_object* v_res_885_; 
v_res_885_ = lp_agiBlueprint_F4Grounding_runRegret___at___00F4D1_audit_spec__1(v_W_879_, v_A_880_, v_G_881_, v_m_882_, v_x_883_, v_x_884_);
lean_dec(v_x_883_);
return v_res_885_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2(lean_object* v_W_886_, lean_object* v_A_887_, lean_object* v_G_888_, lean_object* v_m_889_, lean_object* v_x_890_, lean_object* v_x_891_){
_start:
{
lean_object* v___x_892_; 
v___x_892_ = lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2___redArg(v_m_889_, v_x_890_, v_x_891_);
return v___x_892_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2___boxed(lean_object* v_W_893_, lean_object* v_A_894_, lean_object* v_G_895_, lean_object* v_m_896_, lean_object* v_x_897_, lean_object* v_x_898_){
_start:
{
lean_object* v_res_899_; 
v_res_899_ = lp_agiBlueprint_F4Grounding_episodeCertificate___at___00F4D1_audit_spec__2(v_W_893_, v_A_894_, v_G_895_, v_m_896_, v_x_897_, v_x_898_);
lean_dec(v_x_897_);
return v_res_899_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___at___00F4D1_audit_spec__3(lean_object* v_W_900_, lean_object* v_A_901_, lean_object* v_G_902_, lean_object* v_m_903_, lean_object* v_p_904_, lean_object* v_q_905_){
_start:
{
lean_object* v___x_906_; 
v___x_906_ = lp_agiBlueprint_F4Grounding_checkRisk___at___00F4D1_audit_spec__3___redArg(v_m_903_, v_p_904_, v_q_905_);
return v___x_906_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___at___00F4D1_audit_spec__4(lean_object* v_W_907_, lean_object* v_A_908_, lean_object* v_G_909_, lean_object* v_m_910_, lean_object* v_p_911_){
_start:
{
lean_object* v___x_912_; 
v___x_912_ = lp_agiBlueprint_F4Grounding_candidates___at___00F4D1_audit_spec__4___redArg(v_m_910_, v_p_911_);
return v___x_912_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5(lean_object* v_W_913_, lean_object* v_A_914_, lean_object* v_G_915_, lean_object* v_m_916_, lean_object* v_p_917_, lean_object* v_budget_918_){
_start:
{
lean_object* v___x_919_; 
v___x_919_ = lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___redArg(v_m_916_, v_p_917_, v_budget_918_);
return v___x_919_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5___boxed(lean_object* v_W_920_, lean_object* v_A_921_, lean_object* v_G_922_, lean_object* v_m_923_, lean_object* v_p_924_, lean_object* v_budget_925_){
_start:
{
lean_object* v_res_926_; 
v_res_926_ = lp_agiBlueprint_F4Grounding_choose___at___00F4D1_audit_spec__5(v_W_920_, v_A_921_, v_G_922_, v_m_923_, v_p_924_, v_budget_925_);
lean_dec(v_budget_925_);
return v_res_926_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6(lean_object* v_W_927_, lean_object* v_A_928_, lean_object* v_G_929_, lean_object* v_m_930_, lean_object* v_p_931_, lean_object* v_budget_932_, lean_object* v_tape_933_){
_start:
{
lean_object* v___x_934_; 
v___x_934_ = lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___redArg(v_m_930_, v_p_931_, v_budget_932_, v_tape_933_);
return v___x_934_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6___boxed(lean_object* v_W_935_, lean_object* v_A_936_, lean_object* v_G_937_, lean_object* v_m_938_, lean_object* v_p_939_, lean_object* v_budget_940_, lean_object* v_tape_941_){
_start:
{
lean_object* v_res_942_; 
v_res_942_ = lp_agiBlueprint_F4Grounding_runStep___at___00F4D1_audit_spec__6(v_W_935_, v_A_936_, v_G_937_, v_m_938_, v_p_939_, v_budget_940_, v_tape_941_);
lean_dec(v_budget_940_);
return v_res_942_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4D1_audit_spec__7(lean_object* v_W_943_, lean_object* v_A_944_, lean_object* v_G_945_, lean_object* v_m_946_, lean_object* v_p_947_){
_start:
{
lean_object* v___x_948_; 
v___x_948_ = lp_agiBlueprint_F4Grounding_passiveRisk___at___00F4D1_audit_spec__7___redArg(v_m_946_, v_p_947_);
return v___x_948_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___at___00F4D1_audit_spec__9(lean_object* v_W_949_, lean_object* v_A_950_, lean_object* v_G_951_, lean_object* v_m_952_, lean_object* v_p_953_, lean_object* v_x_954_){
_start:
{
lean_object* v___x_955_; 
v___x_955_ = lp_agiBlueprint_F4Grounding_offerRisk___at___00F4D1_audit_spec__9___redArg(v_m_952_, v_p_953_, v_x_954_);
return v___x_955_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10(lean_object* v_m_956_, lean_object* v_as_957_, lean_object* v_as_x27_958_, lean_object* v_b_959_, lean_object* v_a_960_){
_start:
{
lean_object* v___x_961_; 
v___x_961_ = lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___redArg(v_m_956_, v_as_x27_958_, v_b_959_);
return v___x_961_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10___boxed(lean_object* v_m_962_, lean_object* v_as_963_, lean_object* v_as_x27_964_, lean_object* v_b_965_, lean_object* v_a_966_){
_start:
{
lean_object* v_res_967_; 
v_res_967_ = lp_agiBlueprint_List_forIn_x27_loop___at___00F4D1_audit_spec__10(v_m_962_, v_as_963_, v_as_x27_964_, v_b_965_, v_a_966_);
lean_dec(v_as_x27_964_);
lean_dec(v_as_963_);
return v_res_967_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3(lean_object* v_W_968_, lean_object* v_A_969_, lean_object* v_G_970_, lean_object* v_m_971_, lean_object* v_p_972_, lean_object* v_q_973_){
_start:
{
lean_object* v___x_974_; 
v___x_974_ = lp_agiBlueprint_F4Grounding_postRisk___at___00F4Grounding_checkRisk___at___00F4D1_audit_spec__3_spec__3___redArg(v_m_971_, v_p_972_, v_q_973_);
return v___x_974_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5(lean_object* v_W_975_, lean_object* v_A_976_, lean_object* v_G_977_, lean_object* v_m_978_, lean_object* v_p_979_, lean_object* v_w_980_){
_start:
{
lean_object* v___x_981_; 
v___x_981_ = lp_agiBlueprint_F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5___redArg(v_m_978_, v_p_979_, v_w_980_);
return v___x_981_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__6(lean_object* v_W_982_, lean_object* v_A_983_, lean_object* v_G_984_, lean_object* v_m_985_, lean_object* v_p_986_, lean_object* v_a_987_, lean_object* v_a_988_){
_start:
{
lean_object* v___x_989_; 
v___x_989_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__6___redArg(v_m_985_, v_p_986_, v_a_987_, v_a_988_);
return v___x_989_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4D1_audit_spec__5_spec__8(lean_object* v_W_990_, lean_object* v_A_991_, lean_object* v_G_992_, lean_object* v_m_993_, lean_object* v_p_994_, lean_object* v_x_995_, lean_object* v_x_996_){
_start:
{
lean_object* v___x_997_; 
v___x_997_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_choose___at___00F4D1_audit_spec__5_spec__8___redArg(v_m_993_, v_p_994_, v_x_995_, v_x_996_);
return v___x_997_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6___redArg(lean_object* v_m_998_, lean_object* v_epoch_999_, lean_object* v_w_1000_, lean_object* v_rs_1001_){
_start:
{
uint8_t v___x_1002_; 
v___x_1002_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___redArg(v_m_998_, v_w_1000_, v_epoch_999_, v_rs_1001_);
return v___x_1002_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6___redArg___boxed(lean_object* v_m_1003_, lean_object* v_epoch_1004_, lean_object* v_w_1005_, lean_object* v_rs_1006_){
_start:
{
uint8_t v_res_1007_; lean_object* v_r_1008_; 
v_res_1007_ = lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6___redArg(v_m_1003_, v_epoch_1004_, v_w_1005_, v_rs_1006_);
v_r_1008_ = lean_box(v_res_1007_);
return v_r_1008_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6(lean_object* v_W_1009_, lean_object* v_A_1010_, lean_object* v_G_1011_, lean_object* v_m_1012_, lean_object* v_epoch_1013_, lean_object* v_w_1014_, lean_object* v_rs_1015_){
_start:
{
uint8_t v___x_1016_; 
v___x_1016_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___redArg(v_m_1012_, v_w_1014_, v_epoch_1013_, v_rs_1015_);
return v___x_1016_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6___boxed(lean_object* v_W_1017_, lean_object* v_A_1018_, lean_object* v_G_1019_, lean_object* v_m_1020_, lean_object* v_epoch_1021_, lean_object* v_w_1022_, lean_object* v_rs_1023_){
_start:
{
uint8_t v_res_1024_; lean_object* v_r_1025_; 
v_res_1024_ = lp_agiBlueprint_F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6(v_W_1017_, v_A_1018_, v_G_1019_, v_m_1020_, v_epoch_1021_, v_w_1022_, v_rs_1023_);
v_r_1025_ = lean_box(v_res_1024_);
return v_r_1025_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__7(lean_object* v_W_1026_, lean_object* v_A_1027_, lean_object* v_G_1028_, lean_object* v_m_1029_, lean_object* v___x_1030_, lean_object* v_w_1031_, lean_object* v_a_1032_, lean_object* v_a_1033_){
_start:
{
lean_object* v___x_1034_; 
v___x_1034_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__7___redArg(v_m_1029_, v___x_1030_, v_w_1031_, v_a_1032_, v_a_1033_);
return v___x_1034_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13(lean_object* v_W_1035_, lean_object* v_A_1036_, lean_object* v_G_1037_, lean_object* v_m_1038_, lean_object* v_w_1039_, lean_object* v_epoch_1040_, lean_object* v_x_1041_){
_start:
{
uint8_t v___x_1042_; 
v___x_1042_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___redArg(v_m_1038_, v_w_1039_, v_epoch_1040_, v_x_1041_);
return v___x_1042_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13___boxed(lean_object* v_W_1043_, lean_object* v_A_1044_, lean_object* v_G_1045_, lean_object* v_m_1046_, lean_object* v_w_1047_, lean_object* v_epoch_1048_, lean_object* v_x_1049_){
_start:
{
uint8_t v_res_1050_; lean_object* v_r_1051_; 
v_res_1050_ = lp_agiBlueprint_List_any___at___00F4Grounding_mismatch___at___00F4Grounding_badGroups___at___00F4Grounding_candidates___at___00F4D1_audit_spec__4_spec__5_spec__6_spec__13(v_W_1043_, v_A_1044_, v_G_1045_, v_m_1046_, v_w_1047_, v_epoch_1048_, v_x_1049_);
v_r_1051_ = lean_box(v_res_1050_);
return v_r_1051_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00F4D1_line_spec__1(lean_object* v_a_1052_, lean_object* v_a_1053_){
_start:
{
if (lean_obj_tag(v_a_1052_) == 0)
{
lean_object* v___x_1054_; 
v___x_1054_ = l_List_reverse___redArg(v_a_1053_);
return v___x_1054_;
}
else
{
lean_object* v_head_1055_; lean_object* v_tail_1056_; lean_object* v___x_1058_; uint8_t v_isShared_1059_; uint8_t v_isSharedCheck_1065_; 
v_head_1055_ = lean_ctor_get(v_a_1052_, 0);
v_tail_1056_ = lean_ctor_get(v_a_1052_, 1);
v_isSharedCheck_1065_ = !lean_is_exclusive(v_a_1052_);
if (v_isSharedCheck_1065_ == 0)
{
v___x_1058_ = v_a_1052_;
v_isShared_1059_ = v_isSharedCheck_1065_;
goto v_resetjp_1057_;
}
else
{
lean_inc(v_tail_1056_);
lean_inc(v_head_1055_);
lean_dec(v_a_1052_);
v___x_1058_ = lean_box(0);
v_isShared_1059_ = v_isSharedCheck_1065_;
goto v_resetjp_1057_;
}
v_resetjp_1057_:
{
lean_object* v___x_1060_; lean_object* v___x_1062_; 
v___x_1060_ = l_Nat_reprFast(v_head_1055_);
if (v_isShared_1059_ == 0)
{
lean_ctor_set(v___x_1058_, 1, v_a_1053_);
lean_ctor_set(v___x_1058_, 0, v___x_1060_);
v___x_1062_ = v___x_1058_;
goto v_reusejp_1061_;
}
else
{
lean_object* v_reuseFailAlloc_1064_; 
v_reuseFailAlloc_1064_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1064_, 0, v___x_1060_);
lean_ctor_set(v_reuseFailAlloc_1064_, 1, v_a_1053_);
v___x_1062_ = v_reuseFailAlloc_1064_;
goto v_reusejp_1061_;
}
v_reusejp_1061_:
{
v_a_1052_ = v_tail_1056_;
v_a_1053_ = v___x_1062_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapM_loop___at___00F4D1_line_spec__0(lean_object* v_x_1067_, lean_object* v_x_1068_){
_start:
{
if (lean_obj_tag(v_x_1067_) == 0)
{
lean_object* v___x_1069_; lean_object* v___x_1070_; 
v___x_1069_ = l_List_reverse___redArg(v_x_1068_);
v___x_1070_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1070_, 0, v___x_1069_);
return v___x_1070_;
}
else
{
lean_object* v_head_1071_; lean_object* v_tail_1072_; lean_object* v___x_1074_; uint8_t v_isShared_1075_; uint8_t v_isSharedCheck_1088_; 
v_head_1071_ = lean_ctor_get(v_x_1067_, 0);
v_tail_1072_ = lean_ctor_get(v_x_1067_, 1);
v_isSharedCheck_1088_ = !lean_is_exclusive(v_x_1067_);
if (v_isSharedCheck_1088_ == 0)
{
v___x_1074_ = v_x_1067_;
v_isShared_1075_ = v_isSharedCheck_1088_;
goto v_resetjp_1073_;
}
else
{
lean_inc(v_tail_1072_);
lean_inc(v_head_1071_);
lean_dec(v_x_1067_);
v___x_1074_ = lean_box(0);
v_isShared_1075_ = v_isSharedCheck_1088_;
goto v_resetjp_1073_;
}
v_resetjp_1073_:
{
lean_object* v___x_1076_; lean_object* v___x_1077_; lean_object* v___x_1078_; lean_object* v___x_1079_; 
v___x_1076_ = lean_unsigned_to_nat(0u);
v___x_1077_ = lean_string_utf8_byte_size(v_head_1071_);
lean_inc(v_head_1071_);
v___x_1078_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1078_, 0, v_head_1071_);
lean_ctor_set(v___x_1078_, 1, v___x_1076_);
lean_ctor_set(v___x_1078_, 2, v___x_1077_);
v___x_1079_ = l_String_Slice_toNat_x3f(v___x_1078_);
lean_dec_ref_known(v___x_1078_, 3);
if (lean_obj_tag(v___x_1079_) == 0)
{
lean_object* v___x_1080_; lean_object* v___x_1081_; lean_object* v___x_1082_; 
lean_del_object(v___x_1074_);
lean_dec(v_tail_1072_);
lean_dec(v_x_1068_);
v___x_1080_ = ((lean_object*)(lp_agiBlueprint_List_mapM_loop___at___00F4D1_line_spec__0___closed__0));
v___x_1081_ = lean_string_append(v___x_1080_, v_head_1071_);
lean_dec(v_head_1071_);
v___x_1082_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1082_, 0, v___x_1081_);
return v___x_1082_;
}
else
{
lean_object* v_val_1083_; lean_object* v___x_1085_; 
lean_dec(v_head_1071_);
v_val_1083_ = lean_ctor_get(v___x_1079_, 0);
lean_inc(v_val_1083_);
lean_dec_ref_known(v___x_1079_, 1);
if (v_isShared_1075_ == 0)
{
lean_ctor_set(v___x_1074_, 1, v_x_1068_);
lean_ctor_set(v___x_1074_, 0, v_val_1083_);
v___x_1085_ = v___x_1074_;
goto v_reusejp_1084_;
}
else
{
lean_object* v_reuseFailAlloc_1087_; 
v_reuseFailAlloc_1087_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1087_, 0, v_val_1083_);
lean_ctor_set(v_reuseFailAlloc_1087_, 1, v_x_1068_);
v___x_1085_ = v_reuseFailAlloc_1087_;
goto v_reusejp_1084_;
}
v_reusejp_1084_:
{
v_x_1067_ = v_tail_1072_;
v_x_1068_ = v___x_1085_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4D1_line(lean_object* v_s_1093_){
_start:
{
lean_object* v___x_1096_; lean_object* v___x_1097_; lean_object* v___x_1098_; lean_object* v___x_1099_; lean_object* v___x_1100_; lean_object* v___x_1101_; lean_object* v___x_1102_; lean_object* v___x_1103_; lean_object* v___x_1104_; 
v___x_1096_ = lean_unsigned_to_nat(0u);
v___x_1097_ = lean_string_utf8_byte_size(v_s_1093_);
v___x_1098_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1098_, 0, v_s_1093_);
lean_ctor_set(v___x_1098_, 1, v___x_1096_);
lean_ctor_set(v___x_1098_, 2, v___x_1097_);
v___x_1099_ = l_String_Slice_trimAscii(v___x_1098_);
v___x_1100_ = l_String_Slice_toString(v___x_1099_);
lean_dec_ref(v___x_1099_);
v___x_1101_ = ((lean_object*)(lp_agiBlueprint_F4D1_line___closed__2));
v___x_1102_ = lean_box(0);
v___x_1103_ = l_String_splitOnAux(v___x_1100_, v___x_1101_, v___x_1096_, v___x_1096_, v___x_1096_, v___x_1102_);
lean_dec_ref(v___x_1100_);
v___x_1104_ = lp_agiBlueprint_List_mapM_loop___at___00F4D1_line_spec__0(v___x_1103_, v___x_1102_);
if (lean_obj_tag(v___x_1104_) == 0)
{
lean_object* v_a_1105_; lean_object* v___x_1107_; uint8_t v_isShared_1108_; uint8_t v_isSharedCheck_1112_; 
v_a_1105_ = lean_ctor_get(v___x_1104_, 0);
v_isSharedCheck_1112_ = !lean_is_exclusive(v___x_1104_);
if (v_isSharedCheck_1112_ == 0)
{
v___x_1107_ = v___x_1104_;
v_isShared_1108_ = v_isSharedCheck_1112_;
goto v_resetjp_1106_;
}
else
{
lean_inc(v_a_1105_);
lean_dec(v___x_1104_);
v___x_1107_ = lean_box(0);
v_isShared_1108_ = v_isSharedCheck_1112_;
goto v_resetjp_1106_;
}
v_resetjp_1106_:
{
lean_object* v___x_1110_; 
if (v_isShared_1108_ == 0)
{
v___x_1110_ = v___x_1107_;
goto v_reusejp_1109_;
}
else
{
lean_object* v_reuseFailAlloc_1111_; 
v_reuseFailAlloc_1111_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1111_, 0, v_a_1105_);
v___x_1110_ = v_reuseFailAlloc_1111_;
goto v_reusejp_1109_;
}
v_reusejp_1109_:
{
return v___x_1110_;
}
}
}
else
{
lean_object* v_a_1113_; 
v_a_1113_ = lean_ctor_get(v___x_1104_, 0);
lean_inc(v_a_1113_);
lean_dec_ref_known(v___x_1104_, 1);
if (lean_obj_tag(v_a_1113_) == 1)
{
lean_object* v_tail_1114_; 
v_tail_1114_ = lean_ctor_get(v_a_1113_, 1);
lean_inc(v_tail_1114_);
if (lean_obj_tag(v_tail_1114_) == 1)
{
lean_object* v_tail_1115_; 
v_tail_1115_ = lean_ctor_get(v_tail_1114_, 1);
lean_inc(v_tail_1115_);
if (lean_obj_tag(v_tail_1115_) == 1)
{
lean_object* v_head_1116_; lean_object* v_head_1117_; lean_object* v_head_1118_; lean_object* v_tail_1119_; lean_object* v___x_1120_; 
v_head_1116_ = lean_ctor_get(v_a_1113_, 0);
lean_inc(v_head_1116_);
lean_dec_ref_known(v_a_1113_, 2);
v_head_1117_ = lean_ctor_get(v_tail_1114_, 0);
lean_inc(v_head_1117_);
lean_dec_ref_known(v_tail_1114_, 2);
v_head_1118_ = lean_ctor_get(v_tail_1115_, 0);
lean_inc(v_head_1118_);
v_tail_1119_ = lean_ctor_get(v_tail_1115_, 1);
lean_inc(v_tail_1119_);
lean_dec_ref_known(v_tail_1115_, 2);
v___x_1120_ = lp_agiBlueprint_F4D1_parseRounds___redArg(v_head_1118_, v_tail_1119_);
lean_dec(v_head_1118_);
if (lean_obj_tag(v___x_1120_) == 0)
{
lean_object* v_a_1121_; lean_object* v___x_1123_; uint8_t v_isShared_1124_; uint8_t v_isSharedCheck_1128_; 
lean_dec(v_head_1117_);
lean_dec(v_head_1116_);
v_a_1121_ = lean_ctor_get(v___x_1120_, 0);
v_isSharedCheck_1128_ = !lean_is_exclusive(v___x_1120_);
if (v_isSharedCheck_1128_ == 0)
{
v___x_1123_ = v___x_1120_;
v_isShared_1124_ = v_isSharedCheck_1128_;
goto v_resetjp_1122_;
}
else
{
lean_inc(v_a_1121_);
lean_dec(v___x_1120_);
v___x_1123_ = lean_box(0);
v_isShared_1124_ = v_isSharedCheck_1128_;
goto v_resetjp_1122_;
}
v_resetjp_1122_:
{
lean_object* v___x_1126_; 
if (v_isShared_1124_ == 0)
{
v___x_1126_ = v___x_1123_;
goto v_reusejp_1125_;
}
else
{
lean_object* v_reuseFailAlloc_1127_; 
v_reuseFailAlloc_1127_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1127_, 0, v_a_1121_);
v___x_1126_ = v_reuseFailAlloc_1127_;
goto v_reusejp_1125_;
}
v_reusejp_1125_:
{
return v___x_1126_;
}
}
}
else
{
lean_object* v_a_1129_; lean_object* v___x_1131_; uint8_t v_isShared_1132_; uint8_t v_isSharedCheck_1139_; 
v_a_1129_ = lean_ctor_get(v___x_1120_, 0);
v_isSharedCheck_1139_ = !lean_is_exclusive(v___x_1120_);
if (v_isSharedCheck_1139_ == 0)
{
v___x_1131_ = v___x_1120_;
v_isShared_1132_ = v_isSharedCheck_1139_;
goto v_resetjp_1130_;
}
else
{
lean_inc(v_a_1129_);
lean_dec(v___x_1120_);
v___x_1131_ = lean_box(0);
v_isShared_1132_ = v_isSharedCheck_1139_;
goto v_resetjp_1130_;
}
v_resetjp_1130_:
{
lean_object* v___x_1133_; lean_object* v___x_1134_; lean_object* v___x_1135_; lean_object* v___x_1137_; 
v___x_1133_ = lp_agiBlueprint_F4D1_audit(v_head_1116_, v_head_1117_, v_a_1129_);
v___x_1134_ = lp_agiBlueprint_List_mapTR_loop___at___00F4D1_line_spec__1(v___x_1133_, v___x_1102_);
v___x_1135_ = l_String_intercalate(v___x_1101_, v___x_1134_);
if (v_isShared_1132_ == 0)
{
lean_ctor_set(v___x_1131_, 0, v___x_1135_);
v___x_1137_ = v___x_1131_;
goto v_reusejp_1136_;
}
else
{
lean_object* v_reuseFailAlloc_1138_; 
v_reuseFailAlloc_1138_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1138_, 0, v___x_1135_);
v___x_1137_ = v_reuseFailAlloc_1138_;
goto v_reusejp_1136_;
}
v_reusejp_1136_:
{
return v___x_1137_;
}
}
}
}
else
{
lean_dec_ref_known(v_tail_1114_, 2);
lean_dec(v_tail_1115_);
lean_dec_ref_known(v_a_1113_, 2);
goto v___jp_1094_;
}
}
else
{
lean_dec(v_tail_1114_);
lean_dec_ref_known(v_a_1113_, 2);
goto v___jp_1094_;
}
}
else
{
lean_dec(v_a_1113_);
goto v___jp_1094_;
}
}
v___jp_1094_:
{
lean_object* v___x_1095_; 
v___x_1095_ = ((lean_object*)(lp_agiBlueprint_F4D1_line___closed__1));
return v___x_1095_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(lean_object* v_val_1140_, lean_object* v_val_1141_){
_start:
{
lean_object* v_getLine_1143_; lean_object* v___x_1144_; 
v_getLine_1143_ = lean_ctor_get(v_val_1140_, 3);
lean_inc_ref(v_getLine_1143_);
v___x_1144_ = lean_apply_1(v_getLine_1143_, lean_box(0));
if (lean_obj_tag(v___x_1144_) == 0)
{
lean_object* v_a_1145_; lean_object* v___x_1147_; uint8_t v_isShared_1148_; uint8_t v_isSharedCheck_1171_; 
v_a_1145_ = lean_ctor_get(v___x_1144_, 0);
v_isSharedCheck_1171_ = !lean_is_exclusive(v___x_1144_);
if (v_isSharedCheck_1171_ == 0)
{
v___x_1147_ = v___x_1144_;
v_isShared_1148_ = v_isSharedCheck_1171_;
goto v_resetjp_1146_;
}
else
{
lean_inc(v_a_1145_);
lean_dec(v___x_1144_);
v___x_1147_ = lean_box(0);
v_isShared_1148_ = v_isSharedCheck_1171_;
goto v_resetjp_1146_;
}
v_resetjp_1146_:
{
lean_object* v___x_1149_; lean_object* v___x_1150_; uint8_t v___x_1151_; 
v___x_1149_ = lean_string_utf8_byte_size(v_a_1145_);
v___x_1150_ = lean_unsigned_to_nat(0u);
v___x_1151_ = lean_nat_dec_eq(v___x_1149_, v___x_1150_);
if (v___x_1151_ == 0)
{
lean_object* v___x_1152_; 
v___x_1152_ = lp_agiBlueprint_F4D1_line(v_a_1145_);
if (lean_obj_tag(v___x_1152_) == 0)
{
lean_object* v_a_1153_; lean_object* v___x_1155_; uint8_t v_isShared_1156_; uint8_t v_isSharedCheck_1163_; 
lean_dec_ref(v_val_1141_);
lean_dec_ref(v_val_1140_);
v_a_1153_ = lean_ctor_get(v___x_1152_, 0);
v_isSharedCheck_1163_ = !lean_is_exclusive(v___x_1152_);
if (v_isSharedCheck_1163_ == 0)
{
v___x_1155_ = v___x_1152_;
v_isShared_1156_ = v_isSharedCheck_1163_;
goto v_resetjp_1154_;
}
else
{
lean_inc(v_a_1153_);
lean_dec(v___x_1152_);
v___x_1155_ = lean_box(0);
v_isShared_1156_ = v_isSharedCheck_1163_;
goto v_resetjp_1154_;
}
v_resetjp_1154_:
{
lean_object* v___x_1158_; 
if (v_isShared_1156_ == 0)
{
lean_ctor_set_tag(v___x_1155_, 18);
v___x_1158_ = v___x_1155_;
goto v_reusejp_1157_;
}
else
{
lean_object* v_reuseFailAlloc_1162_; 
v_reuseFailAlloc_1162_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1162_, 0, v_a_1153_);
v___x_1158_ = v_reuseFailAlloc_1162_;
goto v_reusejp_1157_;
}
v_reusejp_1157_:
{
lean_object* v___x_1160_; 
if (v_isShared_1148_ == 0)
{
lean_ctor_set_tag(v___x_1147_, 1);
lean_ctor_set(v___x_1147_, 0, v___x_1158_);
v___x_1160_ = v___x_1147_;
goto v_reusejp_1159_;
}
else
{
lean_object* v_reuseFailAlloc_1161_; 
v_reuseFailAlloc_1161_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1161_, 0, v___x_1158_);
v___x_1160_ = v_reuseFailAlloc_1161_;
goto v_reusejp_1159_;
}
v_reusejp_1159_:
{
return v___x_1160_;
}
}
}
}
else
{
lean_object* v_a_1164_; lean_object* v___x_1165_; 
lean_del_object(v___x_1147_);
v_a_1164_ = lean_ctor_get(v___x_1152_, 0);
lean_inc(v_a_1164_);
lean_dec_ref_known(v___x_1152_, 1);
lean_inc_ref(v_val_1141_);
v___x_1165_ = l_IO_FS_Stream_putStrLn(v_val_1141_, v_a_1164_);
if (lean_obj_tag(v___x_1165_) == 0)
{
lean_dec_ref_known(v___x_1165_, 1);
goto _start;
}
else
{
lean_dec_ref(v_val_1141_);
lean_dec_ref(v_val_1140_);
return v___x_1165_;
}
}
}
else
{
lean_object* v___x_1167_; lean_object* v___x_1169_; 
lean_dec(v_a_1145_);
lean_dec_ref(v_val_1141_);
lean_dec_ref(v_val_1140_);
v___x_1167_ = lean_box(0);
if (v_isShared_1148_ == 0)
{
lean_ctor_set(v___x_1147_, 0, v___x_1167_);
v___x_1169_ = v___x_1147_;
goto v_reusejp_1168_;
}
else
{
lean_object* v_reuseFailAlloc_1170_; 
v_reuseFailAlloc_1170_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1170_, 0, v___x_1167_);
v___x_1169_ = v_reuseFailAlloc_1170_;
goto v_reusejp_1168_;
}
v_reusejp_1168_:
{
return v___x_1169_;
}
}
}
}
else
{
lean_object* v_a_1172_; lean_object* v___x_1174_; uint8_t v_isShared_1175_; uint8_t v_isSharedCheck_1179_; 
lean_dec_ref(v_val_1141_);
lean_dec_ref(v_val_1140_);
v_a_1172_ = lean_ctor_get(v___x_1144_, 0);
v_isSharedCheck_1179_ = !lean_is_exclusive(v___x_1144_);
if (v_isSharedCheck_1179_ == 0)
{
v___x_1174_ = v___x_1144_;
v_isShared_1175_ = v_isSharedCheck_1179_;
goto v_resetjp_1173_;
}
else
{
lean_inc(v_a_1172_);
lean_dec(v___x_1144_);
v___x_1174_ = lean_box(0);
v_isShared_1175_ = v_isSharedCheck_1179_;
goto v_resetjp_1173_;
}
v_resetjp_1173_:
{
lean_object* v___x_1177_; 
if (v_isShared_1175_ == 0)
{
v___x_1177_ = v___x_1174_;
goto v_reusejp_1176_;
}
else
{
lean_object* v_reuseFailAlloc_1178_; 
v_reuseFailAlloc_1178_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1178_, 0, v_a_1172_);
v___x_1177_ = v_reuseFailAlloc_1178_;
goto v_reusejp_1176_;
}
v_reusejp_1176_:
{
return v___x_1177_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg___boxed(lean_object* v_val_1180_, lean_object* v_val_1181_, lean_object* v___y_1182_){
_start:
{
lean_object* v_res_1183_; 
v_res_1183_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(v_val_1180_, v_val_1181_);
return v_res_1183_;
}
}
LEAN_EXPORT lean_object* _lean_main(){
_start:
{
lean_object* v___x_1185_; lean_object* v___x_1186_; lean_object* v___x_1187_; 
v___x_1185_ = lean_get_stdin();
v___x_1186_ = lean_get_stdout();
v___x_1187_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(v___x_1185_, v___x_1186_);
if (lean_obj_tag(v___x_1187_) == 0)
{
lean_object* v___x_1189_; uint8_t v_isShared_1190_; uint8_t v_isSharedCheck_1195_; 
v_isSharedCheck_1195_ = !lean_is_exclusive(v___x_1187_);
if (v_isSharedCheck_1195_ == 0)
{
lean_object* v_unused_1196_; 
v_unused_1196_ = lean_ctor_get(v___x_1187_, 0);
lean_dec(v_unused_1196_);
v___x_1189_ = v___x_1187_;
v_isShared_1190_ = v_isSharedCheck_1195_;
goto v_resetjp_1188_;
}
else
{
lean_dec(v___x_1187_);
v___x_1189_ = lean_box(0);
v_isShared_1190_ = v_isSharedCheck_1195_;
goto v_resetjp_1188_;
}
v_resetjp_1188_:
{
lean_object* v___x_1191_; lean_object* v___x_1193_; 
v___x_1191_ = lean_box(0);
if (v_isShared_1190_ == 0)
{
lean_ctor_set(v___x_1189_, 0, v___x_1191_);
v___x_1193_ = v___x_1189_;
goto v_reusejp_1192_;
}
else
{
lean_object* v_reuseFailAlloc_1194_; 
v_reuseFailAlloc_1194_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1194_, 0, v___x_1191_);
v___x_1193_ = v_reuseFailAlloc_1194_;
goto v_reusejp_1192_;
}
v_reusejp_1192_:
{
return v___x_1193_;
}
}
}
else
{
return v___x_1187_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_main___boxed(lean_object* v_a_1197_){
_start:
{
lean_object* v_res_1198_; 
v_res_1198_ = _lean_main();
return v_res_1198_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0(lean_object* v_val_1199_, lean_object* v_val_1200_, lean_object* v_inst_1201_, lean_object* v_a_1202_){
_start:
{
lean_object* v___x_1204_; 
v___x_1204_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___redArg(v_val_1199_, v_val_1200_);
return v___x_1204_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0___boxed(lean_object* v_val_1205_, lean_object* v_val_1206_, lean_object* v_inst_1207_, lean_object* v_a_1208_, lean_object* v___y_1209_){
_start:
{
lean_object* v_res_1210_; 
v_res_1210_ = lp_agiBlueprint___private_Init_While_0__repeatM_erased___at___00main_spec__0(v_val_1205_, v_val_1206_, v_inst_1207_, v_a_1208_);
return v_res_1210_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F4Target(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F4D1Main(uint8_t builtin) {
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
res = initialize_agiBlueprint_F4Target(builtin);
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
  res = initialize_agiBlueprint_F4D1Main(1 /* builtin */);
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
