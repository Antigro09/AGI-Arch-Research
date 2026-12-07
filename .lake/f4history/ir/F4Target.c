// Lean compiler output
// Module: F4Target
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
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t l_List_any___redArg(lean_object*, lean_object*);
lean_object* l_List_filterTR_loop___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
lean_object* l_List_foldl___redArg(lean_object*, lean_object*, lean_object*);
uint8_t l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_candidates___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_actions___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_actions___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_actions(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_actions___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_robustRisk_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_robustRisk___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_robustRisk(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_robustRisk_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_bestAction_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_bestAction___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_bestAction(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_bestAction_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_answerCell___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_answerCell___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_answerCell(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_answerCell___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_F4Grounding_postRisk___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__0___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_postRisk___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_reserve___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_reserve___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_reserve(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_reserve___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg___lam__0___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_F4Grounding_legalQueries___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_legalQueries___redArg___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_legalQueries___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_F4Grounding_firstDelivery___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_firstDelivery___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_firstDelivery___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_firstDelivery(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_firstDelivery___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_F4Grounding_runEpisode___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_runEpisode___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_runEpisode___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_doorModel___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__1(lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__2(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__2___boxed(lean_object*);
static lean_once_cell_t lp_agiBlueprint_F4Grounding_doorModel___lam__3___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__3___closed__0;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__3(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__3___boxed(lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_F4Grounding_doorModel___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_doorModel___lam__0___boxed, .m_arity = 3, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__0_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_doorModel___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_doorModel___lam__1___boxed, .m_arity = 3, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__1_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_doorModel___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_doorModel___lam__2___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__2 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_doorModel___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__3 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_doorModel___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__4 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_doorModel___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__5 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_doorModel___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__6 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__6_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_doorModel___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__6_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__7 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__7_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_doorModel___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__5_value),((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__7_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__8 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__8_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_doorModel___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__4_value),((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__8_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__9 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__9_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_doorModel___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__3_value),((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__9_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__10 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__10_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_doorModel___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__11 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__11_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_doorModel___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_doorModel___lam__3___boxed, .m_arity = 3, .m_num_fixed = 1, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__12 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__12_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_doorModel___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*9 + 0, .m_other = 9, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__10_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__11_value),((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__0_value),((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__1_value),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__2_value),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__12_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_doorModel___closed__13 = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__13_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4Grounding_doorModel = (const lean_object*)&lp_agiBlueprint_F4Grounding_doorModel___closed__13_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__2 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__2_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__2_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__3 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__1_value),((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__3_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__4 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__5 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__5_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__6 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__6_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__6_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__7 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__7_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__4_value),((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__7_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__8 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__8_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__9 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__9_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_aliasPacket___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*6 + 0, .m_other = 6, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__8_value),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__9_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket___closed__10 = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__10_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4Grounding_aliasPacket = (const lean_object*)&lp_agiBlueprint_F4Grounding_aliasPacket___closed__10_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___redArg___lam__0(lean_object* v_m_1_, lean_object* v_w_2_, lean_object* v_epoch_3_, lean_object* v_inst_4_, lean_object* v_x_5_){
_start:
{
lean_object* v_snd_6_; 
v_snd_6_ = lean_ctor_get(v_x_5_, 1);
lean_inc(v_snd_6_);
if (lean_obj_tag(v_snd_6_) == 0)
{
uint8_t v___x_7_; 
lean_dec_ref(v_x_5_);
lean_dec_ref(v_inst_4_);
lean_dec(v_epoch_3_);
lean_dec(v_w_2_);
lean_dec_ref(v_m_1_);
v___x_7_ = 0;
return v___x_7_;
}
else
{
lean_object* v_fst_8_; lean_object* v_val_9_; lean_object* v_expected_10_; lean_object* v___x_11_; lean_object* v___x_12_; uint8_t v___x_13_; 
v_fst_8_ = lean_ctor_get(v_x_5_, 0);
lean_inc(v_fst_8_);
lean_dec_ref(v_x_5_);
v_val_9_ = lean_ctor_get(v_snd_6_, 0);
lean_inc(v_val_9_);
lean_dec_ref_known(v_snd_6_, 1);
v_expected_10_ = lean_ctor_get(v_m_1_, 3);
lean_inc(v_expected_10_);
lean_dec_ref(v_m_1_);
v___x_11_ = lean_apply_3(v_expected_10_, v_w_2_, v_epoch_3_, v_fst_8_);
v___x_12_ = lean_apply_2(v_inst_4_, v_val_9_, v___x_11_);
v___x_13_ = lean_unbox(v___x_12_);
if (v___x_13_ == 0)
{
uint8_t v___x_14_; 
v___x_14_ = 1;
return v___x_14_;
}
else
{
uint8_t v___x_15_; 
v___x_15_ = 0;
return v___x_15_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___redArg___lam__0___boxed(lean_object* v_m_16_, lean_object* v_w_17_, lean_object* v_epoch_18_, lean_object* v_inst_19_, lean_object* v_x_20_){
_start:
{
uint8_t v_res_21_; lean_object* v_r_22_; 
v_res_21_ = lp_agiBlueprint_F4Grounding_mismatch___redArg___lam__0(v_m_16_, v_w_17_, v_epoch_18_, v_inst_19_, v_x_20_);
v_r_22_ = lean_box(v_res_21_);
return v_r_22_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch___redArg(lean_object* v_inst_23_, lean_object* v_m_24_, lean_object* v_epoch_25_, lean_object* v_w_26_, lean_object* v_rs_27_){
_start:
{
lean_object* v___f_28_; uint8_t v___x_29_; 
v___f_28_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_mismatch___redArg___lam__0___boxed), 5, 4);
lean_closure_set(v___f_28_, 0, v_m_24_);
lean_closure_set(v___f_28_, 1, v_w_26_);
lean_closure_set(v___f_28_, 2, v_epoch_25_);
lean_closure_set(v___f_28_, 3, v_inst_23_);
v___x_29_ = l_List_any___redArg(v_rs_27_, v___f_28_);
return v___x_29_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___redArg___boxed(lean_object* v_inst_30_, lean_object* v_m_31_, lean_object* v_epoch_32_, lean_object* v_w_33_, lean_object* v_rs_34_){
_start:
{
uint8_t v_res_35_; lean_object* v_r_36_; 
v_res_35_ = lp_agiBlueprint_F4Grounding_mismatch___redArg(v_inst_30_, v_m_31_, v_epoch_32_, v_w_33_, v_rs_34_);
v_r_36_ = lean_box(v_res_35_);
return v_r_36_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_mismatch(lean_object* v_W_37_, lean_object* v_A_38_, lean_object* v_S_39_, lean_object* v_G_40_, lean_object* v_inst_41_, lean_object* v_m_42_, lean_object* v_epoch_43_, lean_object* v_w_44_, lean_object* v_rs_45_){
_start:
{
uint8_t v___x_46_; 
v___x_46_ = lp_agiBlueprint_F4Grounding_mismatch___redArg(v_inst_41_, v_m_42_, v_epoch_43_, v_w_44_, v_rs_45_);
return v___x_46_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_mismatch___boxed(lean_object* v_W_47_, lean_object* v_A_48_, lean_object* v_S_49_, lean_object* v_G_50_, lean_object* v_inst_51_, lean_object* v_m_52_, lean_object* v_epoch_53_, lean_object* v_w_54_, lean_object* v_rs_55_){
_start:
{
uint8_t v_res_56_; lean_object* v_r_57_; 
v_res_56_ = lp_agiBlueprint_F4Grounding_mismatch(v_W_47_, v_A_48_, v_S_49_, v_G_50_, v_inst_51_, v_m_52_, v_epoch_53_, v_w_54_, v_rs_55_);
v_r_57_ = lean_box(v_res_56_);
return v_r_57_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups___redArg(lean_object* v_inst_58_, lean_object* v_m_59_, lean_object* v_p_60_, lean_object* v_w_61_){
_start:
{
lean_object* v_epoch_62_; lean_object* v_groups_63_; lean_object* v___x_64_; lean_object* v___x_65_; lean_object* v___x_66_; lean_object* v___x_67_; 
v_epoch_62_ = lean_ctor_get(v_p_60_, 0);
lean_inc(v_epoch_62_);
v_groups_63_ = lean_ctor_get(v_p_60_, 2);
lean_inc(v_groups_63_);
lean_dec_ref(v_p_60_);
v___x_64_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_mismatch___boxed), 9, 8);
lean_closure_set(v___x_64_, 0, lean_box(0));
lean_closure_set(v___x_64_, 1, lean_box(0));
lean_closure_set(v___x_64_, 2, lean_box(0));
lean_closure_set(v___x_64_, 3, lean_box(0));
lean_closure_set(v___x_64_, 4, v_inst_58_);
lean_closure_set(v___x_64_, 5, v_m_59_);
lean_closure_set(v___x_64_, 6, v_epoch_62_);
lean_closure_set(v___x_64_, 7, v_w_61_);
v___x_65_ = lean_box(0);
v___x_66_ = l_List_filterTR_loop___redArg(v___x_64_, v_groups_63_, v___x_65_);
v___x_67_ = l_List_lengthTR___redArg(v___x_66_);
lean_dec(v___x_66_);
return v___x_67_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_badGroups(lean_object* v_W_68_, lean_object* v_A_69_, lean_object* v_S_70_, lean_object* v_G_71_, lean_object* v_inst_72_, lean_object* v_m_73_, lean_object* v_p_74_, lean_object* v_w_75_){
_start:
{
lean_object* v___x_76_; 
v___x_76_ = lp_agiBlueprint_F4Grounding_badGroups___redArg(v_inst_72_, v_m_73_, v_p_74_, v_w_75_);
return v___x_76_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_candidates___redArg___lam__0(lean_object* v_p_77_, lean_object* v_inst_78_, lean_object* v_m_79_, lean_object* v_w_80_){
_start:
{
lean_object* v_faultCap_81_; lean_object* v___x_82_; uint8_t v___x_83_; 
v_faultCap_81_ = lean_ctor_get(v_p_77_, 3);
lean_inc(v_faultCap_81_);
v___x_82_ = lp_agiBlueprint_F4Grounding_badGroups___redArg(v_inst_78_, v_m_79_, v_p_77_, v_w_80_);
v___x_83_ = lean_nat_dec_le(v___x_82_, v_faultCap_81_);
lean_dec(v_faultCap_81_);
lean_dec(v___x_82_);
return v___x_83_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___redArg___lam__0___boxed(lean_object* v_p_84_, lean_object* v_inst_85_, lean_object* v_m_86_, lean_object* v_w_87_){
_start:
{
uint8_t v_res_88_; lean_object* v_r_89_; 
v_res_88_ = lp_agiBlueprint_F4Grounding_candidates___redArg___lam__0(v_p_84_, v_inst_85_, v_m_86_, v_w_87_);
v_r_89_ = lean_box(v_res_88_);
return v_r_89_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates___redArg(lean_object* v_inst_90_, lean_object* v_m_91_, lean_object* v_p_92_){
_start:
{
lean_object* v_worlds_93_; lean_object* v___f_94_; lean_object* v___x_95_; lean_object* v___x_96_; 
v_worlds_93_ = lean_ctor_get(v_m_91_, 0);
lean_inc(v_worlds_93_);
v___f_94_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_candidates___redArg___lam__0___boxed), 4, 3);
lean_closure_set(v___f_94_, 0, v_p_92_);
lean_closure_set(v___f_94_, 1, v_inst_90_);
lean_closure_set(v___f_94_, 2, v_m_91_);
v___x_95_ = lean_box(0);
v___x_96_ = l_List_filterTR_loop___redArg(v___f_94_, v_worlds_93_, v___x_95_);
return v___x_96_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_candidates(lean_object* v_W_97_, lean_object* v_A_98_, lean_object* v_S_99_, lean_object* v_G_100_, lean_object* v_inst_101_, lean_object* v_m_102_, lean_object* v_p_103_){
_start:
{
lean_object* v___x_104_; 
v___x_104_ = lp_agiBlueprint_F4Grounding_candidates___redArg(v_inst_101_, v_m_102_, v_p_103_);
return v___x_104_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_actions___redArg(lean_object* v_m_105_){
_start:
{
lean_object* v_defaultAction_106_; lean_object* v_actions_107_; lean_object* v___x_108_; 
v_defaultAction_106_ = lean_ctor_get(v_m_105_, 1);
v_actions_107_ = lean_ctor_get(v_m_105_, 2);
lean_inc(v_actions_107_);
lean_inc(v_defaultAction_106_);
v___x_108_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_108_, 0, v_defaultAction_106_);
lean_ctor_set(v___x_108_, 1, v_actions_107_);
return v___x_108_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_actions___redArg___boxed(lean_object* v_m_109_){
_start:
{
lean_object* v_res_110_; 
v_res_110_ = lp_agiBlueprint_F4Grounding_actions___redArg(v_m_109_);
lean_dec_ref(v_m_109_);
return v_res_110_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_actions(lean_object* v_W_111_, lean_object* v_A_112_, lean_object* v_S_113_, lean_object* v_G_114_, lean_object* v_m_115_){
_start:
{
lean_object* v___x_116_; 
v___x_116_ = lp_agiBlueprint_F4Grounding_actions___redArg(v_m_115_);
return v___x_116_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_actions___boxed(lean_object* v_W_117_, lean_object* v_A_118_, lean_object* v_S_119_, lean_object* v_G_120_, lean_object* v_m_121_){
_start:
{
lean_object* v_res_122_; 
v_res_122_ = lp_agiBlueprint_F4Grounding_actions(v_W_117_, v_A_118_, v_S_119_, v_G_120_, v_m_121_);
lean_dec_ref(v_m_121_);
return v_res_122_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_robustRisk_spec__0___redArg(lean_object* v_m_123_, lean_object* v_g_124_, lean_object* v_a_125_, lean_object* v_x_126_, lean_object* v_x_127_){
_start:
{
if (lean_obj_tag(v_x_127_) == 0)
{
lean_dec(v_a_125_);
lean_dec(v_g_124_);
lean_dec_ref(v_m_123_);
return v_x_126_;
}
else
{
lean_object* v_head_128_; lean_object* v_tail_129_; lean_object* v_regret_130_; lean_object* v___x_131_; uint8_t v___x_132_; 
v_head_128_ = lean_ctor_get(v_x_127_, 0);
lean_inc(v_head_128_);
v_tail_129_ = lean_ctor_get(v_x_127_, 1);
lean_inc(v_tail_129_);
lean_dec_ref_known(v_x_127_, 2);
v_regret_130_ = lean_ctor_get(v_m_123_, 4);
lean_inc_ref(v_regret_130_);
lean_inc(v_a_125_);
lean_inc(v_g_124_);
v___x_131_ = lean_apply_3(v_regret_130_, v_head_128_, v_g_124_, v_a_125_);
v___x_132_ = lean_nat_dec_le(v_x_126_, v___x_131_);
if (v___x_132_ == 0)
{
lean_dec(v___x_131_);
v_x_127_ = v_tail_129_;
goto _start;
}
else
{
lean_dec(v_x_126_);
v_x_126_ = v___x_131_;
v_x_127_ = v_tail_129_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_robustRisk___redArg(lean_object* v_m_135_, lean_object* v_g_136_, lean_object* v_ws_137_, lean_object* v_a_138_){
_start:
{
lean_object* v___x_139_; lean_object* v___x_140_; 
v___x_139_ = lean_unsigned_to_nat(0u);
v___x_140_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_robustRisk_spec__0___redArg(v_m_135_, v_g_136_, v_a_138_, v___x_139_, v_ws_137_);
return v___x_140_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_robustRisk(lean_object* v_W_141_, lean_object* v_A_142_, lean_object* v_S_143_, lean_object* v_G_144_, lean_object* v_m_145_, lean_object* v_g_146_, lean_object* v_ws_147_, lean_object* v_a_148_){
_start:
{
lean_object* v___x_149_; 
v___x_149_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_145_, v_g_146_, v_ws_147_, v_a_148_);
return v___x_149_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_robustRisk_spec__0(lean_object* v_W_150_, lean_object* v_G_151_, lean_object* v_A_152_, lean_object* v_S_153_, lean_object* v_m_154_, lean_object* v_g_155_, lean_object* v_a_156_, lean_object* v_x_157_, lean_object* v_x_158_){
_start:
{
lean_object* v___x_159_; 
v___x_159_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_robustRisk_spec__0___redArg(v_m_154_, v_g_155_, v_a_156_, v_x_157_, v_x_158_);
return v___x_159_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_bestAction_spec__0___redArg(lean_object* v_m_160_, lean_object* v_g_161_, lean_object* v_ws_162_, lean_object* v_x_163_, lean_object* v_x_164_){
_start:
{
if (lean_obj_tag(v_x_164_) == 0)
{
lean_dec(v_ws_162_);
lean_dec(v_g_161_);
lean_dec_ref(v_m_160_);
return v_x_163_;
}
else
{
lean_object* v_head_165_; lean_object* v_tail_166_; lean_object* v___x_167_; lean_object* v___x_168_; uint8_t v___x_169_; 
v_head_165_ = lean_ctor_get(v_x_164_, 0);
lean_inc_n(v_head_165_, 2);
v_tail_166_ = lean_ctor_get(v_x_164_, 1);
lean_inc(v_tail_166_);
lean_dec_ref_known(v_x_164_, 2);
lean_inc_n(v_ws_162_, 2);
lean_inc_n(v_g_161_, 2);
lean_inc_ref_n(v_m_160_, 2);
v___x_167_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_160_, v_g_161_, v_ws_162_, v_head_165_);
lean_inc(v_x_163_);
v___x_168_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_160_, v_g_161_, v_ws_162_, v_x_163_);
v___x_169_ = lean_nat_dec_lt(v___x_167_, v___x_168_);
lean_dec(v___x_168_);
lean_dec(v___x_167_);
if (v___x_169_ == 0)
{
lean_dec(v_head_165_);
v_x_164_ = v_tail_166_;
goto _start;
}
else
{
lean_dec(v_x_163_);
v_x_163_ = v_head_165_;
v_x_164_ = v_tail_166_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_bestAction___redArg(lean_object* v_m_172_, lean_object* v_g_173_, lean_object* v_ws_174_){
_start:
{
lean_object* v_defaultAction_175_; lean_object* v_actions_176_; lean_object* v___x_177_; 
v_defaultAction_175_ = lean_ctor_get(v_m_172_, 1);
lean_inc(v_defaultAction_175_);
v_actions_176_ = lean_ctor_get(v_m_172_, 2);
lean_inc(v_actions_176_);
v___x_177_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_bestAction_spec__0___redArg(v_m_172_, v_g_173_, v_ws_174_, v_defaultAction_175_, v_actions_176_);
return v___x_177_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_bestAction(lean_object* v_W_178_, lean_object* v_A_179_, lean_object* v_S_180_, lean_object* v_G_181_, lean_object* v_m_182_, lean_object* v_g_183_, lean_object* v_ws_184_){
_start:
{
lean_object* v___x_185_; 
v___x_185_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_182_, v_g_183_, v_ws_184_);
return v___x_185_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F4Grounding_bestAction_spec__0(lean_object* v_A_186_, lean_object* v_W_187_, lean_object* v_S_188_, lean_object* v_G_189_, lean_object* v_m_190_, lean_object* v_g_191_, lean_object* v_ws_192_, lean_object* v_x_193_, lean_object* v_x_194_){
_start:
{
lean_object* v___x_195_; 
v___x_195_ = lp_agiBlueprint_List_foldl___at___00F4Grounding_bestAction_spec__0___redArg(v_m_190_, v_g_191_, v_ws_192_, v_x_193_, v_x_194_);
return v___x_195_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___redArg(lean_object* v_inst_196_, lean_object* v_m_197_, lean_object* v_p_198_){
_start:
{
lean_object* v_goal_199_; lean_object* v___x_200_; lean_object* v___x_201_; lean_object* v___x_202_; 
v_goal_199_ = lean_ctor_get(v_p_198_, 1);
lean_inc_n(v_goal_199_, 2);
lean_inc_ref_n(v_m_197_, 2);
v___x_200_ = lp_agiBlueprint_F4Grounding_candidates___redArg(v_inst_196_, v_m_197_, v_p_198_);
lean_inc(v___x_200_);
v___x_201_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_197_, v_goal_199_, v___x_200_);
v___x_202_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_197_, v_goal_199_, v___x_200_, v___x_201_);
return v___x_202_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_passiveRisk(lean_object* v_W_203_, lean_object* v_A_204_, lean_object* v_S_205_, lean_object* v_G_206_, lean_object* v_inst_207_, lean_object* v_m_208_, lean_object* v_p_209_){
_start:
{
lean_object* v___x_210_; 
v___x_210_ = lp_agiBlueprint_F4Grounding_passiveRisk___redArg(v_inst_207_, v_m_208_, v_p_209_);
return v___x_210_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0___redArg(lean_object* v_m_211_, lean_object* v_q_212_, lean_object* v_r_213_, lean_object* v_a_214_, lean_object* v_a_215_){
_start:
{
if (lean_obj_tag(v_a_214_) == 0)
{
lean_object* v___x_216_; 
lean_dec(v_q_212_);
lean_dec_ref(v_m_211_);
v___x_216_ = l_List_reverse___redArg(v_a_215_);
return v___x_216_;
}
else
{
lean_object* v_head_217_; lean_object* v_tail_218_; lean_object* v___x_220_; uint8_t v_isShared_221_; uint8_t v_isSharedCheck_230_; 
v_head_217_ = lean_ctor_get(v_a_214_, 0);
v_tail_218_ = lean_ctor_get(v_a_214_, 1);
v_isSharedCheck_230_ = !lean_is_exclusive(v_a_214_);
if (v_isSharedCheck_230_ == 0)
{
v___x_220_ = v_a_214_;
v_isShared_221_ = v_isSharedCheck_230_;
goto v_resetjp_219_;
}
else
{
lean_inc(v_tail_218_);
lean_inc(v_head_217_);
lean_dec(v_a_214_);
v___x_220_ = lean_box(0);
v_isShared_221_ = v_isSharedCheck_230_;
goto v_resetjp_219_;
}
v_resetjp_219_:
{
lean_object* v_reply_222_; lean_object* v___x_223_; uint8_t v___x_224_; 
v_reply_222_ = lean_ctor_get(v_m_211_, 8);
lean_inc_ref(v_reply_222_);
lean_inc(v_q_212_);
lean_inc(v_head_217_);
v___x_223_ = lean_apply_2(v_reply_222_, v_head_217_, v_q_212_);
v___x_224_ = lean_nat_dec_eq(v___x_223_, v_r_213_);
lean_dec(v___x_223_);
if (v___x_224_ == 0)
{
lean_del_object(v___x_220_);
lean_dec(v_head_217_);
v_a_214_ = v_tail_218_;
goto _start;
}
else
{
lean_object* v___x_227_; 
if (v_isShared_221_ == 0)
{
lean_ctor_set(v___x_220_, 1, v_a_215_);
v___x_227_ = v___x_220_;
goto v_reusejp_226_;
}
else
{
lean_object* v_reuseFailAlloc_229_; 
v_reuseFailAlloc_229_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_229_, 0, v_head_217_);
lean_ctor_set(v_reuseFailAlloc_229_, 1, v_a_215_);
v___x_227_ = v_reuseFailAlloc_229_;
goto v_reusejp_226_;
}
v_reusejp_226_:
{
v_a_214_ = v_tail_218_;
v_a_215_ = v___x_227_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0___redArg___boxed(lean_object* v_m_231_, lean_object* v_q_232_, lean_object* v_r_233_, lean_object* v_a_234_, lean_object* v_a_235_){
_start:
{
lean_object* v_res_236_; 
v_res_236_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0___redArg(v_m_231_, v_q_232_, v_r_233_, v_a_234_, v_a_235_);
lean_dec(v_r_233_);
return v_res_236_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_answerCell___redArg(lean_object* v_m_237_, lean_object* v_ws_238_, lean_object* v_q_239_, lean_object* v_r_240_){
_start:
{
lean_object* v___x_241_; lean_object* v___x_242_; 
v___x_241_ = lean_box(0);
v___x_242_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0___redArg(v_m_237_, v_q_239_, v_r_240_, v_ws_238_, v___x_241_);
return v___x_242_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_answerCell___redArg___boxed(lean_object* v_m_243_, lean_object* v_ws_244_, lean_object* v_q_245_, lean_object* v_r_246_){
_start:
{
lean_object* v_res_247_; 
v_res_247_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_243_, v_ws_244_, v_q_245_, v_r_246_);
lean_dec(v_r_246_);
return v_res_247_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_answerCell(lean_object* v_W_248_, lean_object* v_A_249_, lean_object* v_S_250_, lean_object* v_G_251_, lean_object* v_m_252_, lean_object* v_ws_253_, lean_object* v_q_254_, lean_object* v_r_255_){
_start:
{
lean_object* v___x_256_; 
v___x_256_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_252_, v_ws_253_, v_q_254_, v_r_255_);
return v___x_256_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_answerCell___boxed(lean_object* v_W_257_, lean_object* v_A_258_, lean_object* v_S_259_, lean_object* v_G_260_, lean_object* v_m_261_, lean_object* v_ws_262_, lean_object* v_q_263_, lean_object* v_r_264_){
_start:
{
lean_object* v_res_265_; 
v_res_265_ = lp_agiBlueprint_F4Grounding_answerCell(v_W_257_, v_A_258_, v_S_259_, v_G_260_, v_m_261_, v_ws_262_, v_q_263_, v_r_264_);
lean_dec(v_r_264_);
return v_res_265_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0(lean_object* v_W_266_, lean_object* v_A_267_, lean_object* v_S_268_, lean_object* v_G_269_, lean_object* v_m_270_, lean_object* v_q_271_, lean_object* v_r_272_, lean_object* v_a_273_, lean_object* v_a_274_){
_start:
{
lean_object* v___x_275_; 
v___x_275_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0___redArg(v_m_270_, v_q_271_, v_r_272_, v_a_273_, v_a_274_);
return v___x_275_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0___boxed(lean_object* v_W_276_, lean_object* v_A_277_, lean_object* v_S_278_, lean_object* v_G_279_, lean_object* v_m_280_, lean_object* v_q_281_, lean_object* v_r_282_, lean_object* v_a_283_, lean_object* v_a_284_){
_start:
{
lean_object* v_res_285_; 
v_res_285_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_answerCell_spec__0(v_W_276_, v_A_277_, v_S_278_, v_G_279_, v_m_280_, v_q_281_, v_r_282_, v_a_283_, v_a_284_);
lean_dec(v_r_282_);
return v_res_285_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__0(lean_object* v_x_286_, lean_object* v_y_287_){
_start:
{
uint8_t v___x_288_; 
v___x_288_ = lean_nat_dec_le(v_x_286_, v_y_287_);
if (v___x_288_ == 0)
{
lean_inc(v_x_286_);
return v_x_286_;
}
else
{
lean_inc(v_y_287_);
return v_y_287_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__0___boxed(lean_object* v_x_289_, lean_object* v_y_290_){
_start:
{
lean_object* v_res_291_; 
v_res_291_ = lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__0(v_x_289_, v_y_290_);
lean_dec(v_y_290_);
lean_dec(v_x_289_);
return v_res_291_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__1(lean_object* v_p_292_, lean_object* v_inst_293_, lean_object* v_m_294_, lean_object* v_q_295_, lean_object* v_r_296_){
_start:
{
lean_object* v_goal_297_; lean_object* v___x_298_; lean_object* v_ws_299_; lean_object* v___x_300_; lean_object* v___x_301_; 
v_goal_297_ = lean_ctor_get(v_p_292_, 1);
lean_inc_n(v_goal_297_, 2);
lean_inc_ref_n(v_m_294_, 3);
v___x_298_ = lp_agiBlueprint_F4Grounding_candidates___redArg(v_inst_293_, v_m_294_, v_p_292_);
v_ws_299_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_294_, v___x_298_, v_q_295_, v_r_296_);
lean_inc(v_ws_299_);
v___x_300_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_294_, v_goal_297_, v_ws_299_);
v___x_301_ = lp_agiBlueprint_F4Grounding_robustRisk___redArg(v_m_294_, v_goal_297_, v_ws_299_, v___x_300_);
return v___x_301_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__1___boxed(lean_object* v_p_302_, lean_object* v_inst_303_, lean_object* v_m_304_, lean_object* v_q_305_, lean_object* v_r_306_){
_start:
{
lean_object* v_res_307_; 
v_res_307_ = lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__1(v_p_302_, v_inst_303_, v_m_304_, v_q_305_, v_r_306_);
lean_dec(v_r_306_);
return v_res_307_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk___redArg(lean_object* v_inst_309_, lean_object* v_m_310_, lean_object* v_p_311_, lean_object* v_q_312_){
_start:
{
lean_object* v_replyCount_313_; lean_object* v___f_314_; lean_object* v___f_315_; lean_object* v___x_316_; lean_object* v___x_317_; lean_object* v___x_318_; lean_object* v___x_319_; lean_object* v___x_320_; 
v_replyCount_313_ = lean_ctor_get(v_m_310_, 7);
lean_inc(v_replyCount_313_);
v___f_314_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_postRisk___redArg___closed__0));
v___f_315_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_postRisk___redArg___lam__1___boxed), 5, 4);
lean_closure_set(v___f_315_, 0, v_p_311_);
lean_closure_set(v___f_315_, 1, v_inst_309_);
lean_closure_set(v___f_315_, 2, v_m_310_);
lean_closure_set(v___f_315_, 3, v_q_312_);
v___x_316_ = lean_unsigned_to_nat(0u);
v___x_317_ = lean_unsigned_to_nat(1u);
v___x_318_ = lean_nat_add(v_replyCount_313_, v___x_317_);
lean_dec(v_replyCount_313_);
v___x_319_ = l_List_ofFn___redArg(v___x_318_, v___f_315_);
v___x_320_ = l_List_foldl___redArg(v___f_314_, v___x_316_, v___x_319_);
return v___x_320_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_postRisk(lean_object* v_W_321_, lean_object* v_A_322_, lean_object* v_S_323_, lean_object* v_G_324_, lean_object* v_inst_325_, lean_object* v_m_326_, lean_object* v_p_327_, lean_object* v_q_328_){
_start:
{
lean_object* v___x_329_; 
v___x_329_ = lp_agiBlueprint_F4Grounding_postRisk___redArg(v_inst_325_, v_m_326_, v_p_327_, v_q_328_);
return v___x_329_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_reserve___redArg(lean_object* v_m_330_, lean_object* v_p_331_, lean_object* v_q_332_){
_start:
{
lean_object* v_eraseCap_333_; lean_object* v_queryPrice_334_; lean_object* v___x_335_; lean_object* v___x_336_; lean_object* v___x_337_; lean_object* v___x_338_; 
v_eraseCap_333_ = lean_ctor_get(v_p_331_, 4);
v_queryPrice_334_ = lean_ctor_get(v_m_330_, 6);
lean_inc_ref(v_queryPrice_334_);
lean_dec_ref(v_m_330_);
v___x_335_ = lean_unsigned_to_nat(1u);
v___x_336_ = lean_nat_add(v_eraseCap_333_, v___x_335_);
v___x_337_ = lean_apply_1(v_queryPrice_334_, v_q_332_);
v___x_338_ = lean_nat_mul(v___x_336_, v___x_337_);
lean_dec(v___x_337_);
lean_dec(v___x_336_);
return v___x_338_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_reserve___redArg___boxed(lean_object* v_m_339_, lean_object* v_p_340_, lean_object* v_q_341_){
_start:
{
lean_object* v_res_342_; 
v_res_342_ = lp_agiBlueprint_F4Grounding_reserve___redArg(v_m_339_, v_p_340_, v_q_341_);
lean_dec_ref(v_p_340_);
return v_res_342_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_reserve(lean_object* v_W_343_, lean_object* v_A_344_, lean_object* v_S_345_, lean_object* v_G_346_, lean_object* v_m_347_, lean_object* v_p_348_, lean_object* v_q_349_){
_start:
{
lean_object* v___x_350_; 
v___x_350_ = lp_agiBlueprint_F4Grounding_reserve___redArg(v_m_347_, v_p_348_, v_q_349_);
return v___x_350_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_reserve___boxed(lean_object* v_W_351_, lean_object* v_A_352_, lean_object* v_S_353_, lean_object* v_G_354_, lean_object* v_m_355_, lean_object* v_p_356_, lean_object* v_q_357_){
_start:
{
lean_object* v_res_358_; 
v_res_358_ = lp_agiBlueprint_F4Grounding_reserve(v_W_351_, v_A_352_, v_S_353_, v_G_354_, v_m_355_, v_p_356_, v_q_357_);
lean_dec_ref(v_p_356_);
return v_res_358_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg___lam__0(lean_object* v_q_359_){
_start:
{
lean_inc(v_q_359_);
return v_q_359_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg___lam__0___boxed(lean_object* v_q_360_){
_start:
{
lean_object* v_res_361_; 
v_res_361_ = lp_agiBlueprint_F4Grounding_legalQueries___redArg___lam__0(v_q_360_);
lean_dec(v_q_360_);
return v_res_361_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0___redArg(lean_object* v_p_362_, lean_object* v_a_363_, lean_object* v_a_364_){
_start:
{
if (lean_obj_tag(v_a_363_) == 0)
{
lean_object* v___x_365_; 
v___x_365_ = l_List_reverse___redArg(v_a_364_);
return v___x_365_;
}
else
{
lean_object* v_head_366_; lean_object* v_tail_367_; lean_object* v___x_369_; uint8_t v_isShared_370_; uint8_t v_isSharedCheck_378_; 
v_head_366_ = lean_ctor_get(v_a_363_, 0);
v_tail_367_ = lean_ctor_get(v_a_363_, 1);
v_isSharedCheck_378_ = !lean_is_exclusive(v_a_363_);
if (v_isSharedCheck_378_ == 0)
{
v___x_369_ = v_a_363_;
v_isShared_370_ = v_isSharedCheck_378_;
goto v_resetjp_368_;
}
else
{
lean_inc(v_tail_367_);
lean_inc(v_head_366_);
lean_dec(v_a_363_);
v___x_369_ = lean_box(0);
v_isShared_370_ = v_isSharedCheck_378_;
goto v_resetjp_368_;
}
v_resetjp_368_:
{
lean_object* v_legalIds_371_; uint8_t v___x_372_; 
v_legalIds_371_ = lean_ctor_get(v_p_362_, 5);
v___x_372_ = l_List_elem___at___00Lean_Meta_Occurrences_contains_spec__0(v_head_366_, v_legalIds_371_);
if (v___x_372_ == 0)
{
lean_del_object(v___x_369_);
lean_dec(v_head_366_);
v_a_363_ = v_tail_367_;
goto _start;
}
else
{
lean_object* v___x_375_; 
if (v_isShared_370_ == 0)
{
lean_ctor_set(v___x_369_, 1, v_a_364_);
v___x_375_ = v___x_369_;
goto v_reusejp_374_;
}
else
{
lean_object* v_reuseFailAlloc_377_; 
v_reuseFailAlloc_377_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_377_, 0, v_head_366_);
lean_ctor_set(v_reuseFailAlloc_377_, 1, v_a_364_);
v___x_375_ = v_reuseFailAlloc_377_;
goto v_reusejp_374_;
}
v_reusejp_374_:
{
v_a_363_ = v_tail_367_;
v_a_364_ = v___x_375_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0___redArg___boxed(lean_object* v_p_379_, lean_object* v_a_380_, lean_object* v_a_381_){
_start:
{
lean_object* v_res_382_; 
v_res_382_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0___redArg(v_p_379_, v_a_380_, v_a_381_);
lean_dec_ref(v_p_379_);
return v_res_382_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg(lean_object* v_m_384_, lean_object* v_p_385_){
_start:
{
lean_object* v_queryCount_386_; lean_object* v___f_387_; lean_object* v___x_388_; lean_object* v___x_389_; lean_object* v___x_390_; 
v_queryCount_386_ = lean_ctor_get(v_m_384_, 5);
lean_inc(v_queryCount_386_);
lean_dec_ref(v_m_384_);
v___f_387_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_legalQueries___redArg___closed__0));
v___x_388_ = l_List_ofFn___redArg(v_queryCount_386_, v___f_387_);
v___x_389_ = lean_box(0);
v___x_390_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0___redArg(v_p_385_, v___x_388_, v___x_389_);
return v___x_390_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg___boxed(lean_object* v_m_391_, lean_object* v_p_392_){
_start:
{
lean_object* v_res_393_; 
v_res_393_ = lp_agiBlueprint_F4Grounding_legalQueries___redArg(v_m_391_, v_p_392_);
lean_dec_ref(v_p_392_);
return v_res_393_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries(lean_object* v_W_394_, lean_object* v_A_395_, lean_object* v_S_396_, lean_object* v_G_397_, lean_object* v_m_398_, lean_object* v_p_399_){
_start:
{
lean_object* v___x_400_; 
v___x_400_ = lp_agiBlueprint_F4Grounding_legalQueries___redArg(v_m_398_, v_p_399_);
return v___x_400_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_legalQueries___boxed(lean_object* v_W_401_, lean_object* v_A_402_, lean_object* v_S_403_, lean_object* v_G_404_, lean_object* v_m_405_, lean_object* v_p_406_){
_start:
{
lean_object* v_res_407_; 
v_res_407_ = lp_agiBlueprint_F4Grounding_legalQueries(v_W_401_, v_A_402_, v_S_403_, v_G_404_, v_m_405_, v_p_406_);
lean_dec_ref(v_p_406_);
return v_res_407_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0(lean_object* v_S_408_, lean_object* v_G_409_, lean_object* v_p_410_, lean_object* v_a_411_, lean_object* v_a_412_){
_start:
{
lean_object* v___x_413_; 
v___x_413_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0___redArg(v_p_410_, v_a_411_, v_a_412_);
return v___x_413_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0___boxed(lean_object* v_S_414_, lean_object* v_G_415_, lean_object* v_p_416_, lean_object* v_a_417_, lean_object* v_a_418_){
_start:
{
lean_object* v_res_419_; 
v_res_419_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_legalQueries_spec__0(v_S_414_, v_G_415_, v_p_416_, v_a_417_, v_a_418_);
lean_dec_ref(v_p_416_);
return v_res_419_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0___redArg(lean_object* v_m_420_, lean_object* v_p_421_, lean_object* v_budget_422_, lean_object* v_a_423_, lean_object* v_a_424_){
_start:
{
if (lean_obj_tag(v_a_423_) == 0)
{
lean_object* v___x_425_; 
lean_dec_ref(v_m_420_);
v___x_425_ = l_List_reverse___redArg(v_a_424_);
return v___x_425_;
}
else
{
lean_object* v_head_426_; lean_object* v_tail_427_; lean_object* v___x_429_; uint8_t v_isShared_430_; uint8_t v_isSharedCheck_438_; 
v_head_426_ = lean_ctor_get(v_a_423_, 0);
v_tail_427_ = lean_ctor_get(v_a_423_, 1);
v_isSharedCheck_438_ = !lean_is_exclusive(v_a_423_);
if (v_isSharedCheck_438_ == 0)
{
v___x_429_ = v_a_423_;
v_isShared_430_ = v_isSharedCheck_438_;
goto v_resetjp_428_;
}
else
{
lean_inc(v_tail_427_);
lean_inc(v_head_426_);
lean_dec(v_a_423_);
v___x_429_ = lean_box(0);
v_isShared_430_ = v_isSharedCheck_438_;
goto v_resetjp_428_;
}
v_resetjp_428_:
{
lean_object* v___x_431_; uint8_t v___x_432_; 
lean_inc(v_head_426_);
lean_inc_ref(v_m_420_);
v___x_431_ = lp_agiBlueprint_F4Grounding_reserve___redArg(v_m_420_, v_p_421_, v_head_426_);
v___x_432_ = lean_nat_dec_le(v___x_431_, v_budget_422_);
lean_dec(v___x_431_);
if (v___x_432_ == 0)
{
lean_del_object(v___x_429_);
lean_dec(v_head_426_);
v_a_423_ = v_tail_427_;
goto _start;
}
else
{
lean_object* v___x_435_; 
if (v_isShared_430_ == 0)
{
lean_ctor_set(v___x_429_, 1, v_a_424_);
v___x_435_ = v___x_429_;
goto v_reusejp_434_;
}
else
{
lean_object* v_reuseFailAlloc_437_; 
v_reuseFailAlloc_437_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_437_, 0, v_head_426_);
lean_ctor_set(v_reuseFailAlloc_437_, 1, v_a_424_);
v___x_435_ = v_reuseFailAlloc_437_;
goto v_reusejp_434_;
}
v_reusejp_434_:
{
v_a_423_ = v_tail_427_;
v_a_424_ = v___x_435_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0___redArg___boxed(lean_object* v_m_439_, lean_object* v_p_440_, lean_object* v_budget_441_, lean_object* v_a_442_, lean_object* v_a_443_){
_start:
{
lean_object* v_res_444_; 
v_res_444_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0___redArg(v_m_439_, v_p_440_, v_budget_441_, v_a_442_, v_a_443_);
lean_dec(v_budget_441_);
lean_dec_ref(v_p_440_);
return v_res_444_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(lean_object* v_m_445_, lean_object* v_p_446_, lean_object* v_budget_447_){
_start:
{
lean_object* v___x_448_; lean_object* v___x_449_; lean_object* v___x_450_; 
lean_inc_ref(v_m_445_);
v___x_448_ = lp_agiBlueprint_F4Grounding_legalQueries___redArg(v_m_445_, v_p_446_);
v___x_449_ = lean_box(0);
v___x_450_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0___redArg(v_m_445_, v_p_446_, v_budget_447_, v___x_448_, v___x_449_);
return v___x_450_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks___redArg___boxed(lean_object* v_m_451_, lean_object* v_p_452_, lean_object* v_budget_453_){
_start:
{
lean_object* v_res_454_; 
v_res_454_ = lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(v_m_451_, v_p_452_, v_budget_453_);
lean_dec(v_budget_453_);
lean_dec_ref(v_p_452_);
return v_res_454_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks(lean_object* v_W_455_, lean_object* v_A_456_, lean_object* v_S_457_, lean_object* v_G_458_, lean_object* v_m_459_, lean_object* v_p_460_, lean_object* v_budget_461_){
_start:
{
lean_object* v___x_462_; 
v___x_462_ = lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(v_m_459_, v_p_460_, v_budget_461_);
return v___x_462_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_admissibleChecks___boxed(lean_object* v_W_463_, lean_object* v_A_464_, lean_object* v_S_465_, lean_object* v_G_466_, lean_object* v_m_467_, lean_object* v_p_468_, lean_object* v_budget_469_){
_start:
{
lean_object* v_res_470_; 
v_res_470_ = lp_agiBlueprint_F4Grounding_admissibleChecks(v_W_463_, v_A_464_, v_S_465_, v_G_466_, v_m_467_, v_p_468_, v_budget_469_);
lean_dec(v_budget_469_);
lean_dec_ref(v_p_468_);
return v_res_470_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0(lean_object* v_W_471_, lean_object* v_A_472_, lean_object* v_S_473_, lean_object* v_G_474_, lean_object* v_m_475_, lean_object* v_p_476_, lean_object* v_budget_477_, lean_object* v_a_478_, lean_object* v_a_479_){
_start:
{
lean_object* v___x_480_; 
v___x_480_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0___redArg(v_m_475_, v_p_476_, v_budget_477_, v_a_478_, v_a_479_);
return v___x_480_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0___boxed(lean_object* v_W_481_, lean_object* v_A_482_, lean_object* v_S_483_, lean_object* v_G_484_, lean_object* v_m_485_, lean_object* v_p_486_, lean_object* v_budget_487_, lean_object* v_a_488_, lean_object* v_a_489_){
_start:
{
lean_object* v_res_490_; 
v_res_490_ = lp_agiBlueprint_List_filterTR_loop___at___00F4Grounding_admissibleChecks_spec__0(v_W_481_, v_A_482_, v_S_483_, v_G_484_, v_m_485_, v_p_486_, v_budget_487_, v_a_488_, v_a_489_);
lean_dec(v_budget_487_);
lean_dec_ref(v_p_486_);
return v_res_490_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk___redArg(lean_object* v_inst_491_, lean_object* v_m_492_, lean_object* v_p_493_, lean_object* v_q_494_){
_start:
{
lean_object* v___x_495_; lean_object* v___x_496_; lean_object* v___x_497_; 
lean_inc(v_q_494_);
lean_inc_ref(v_m_492_);
v___x_495_ = lp_agiBlueprint_F4Grounding_reserve___redArg(v_m_492_, v_p_493_, v_q_494_);
v___x_496_ = lp_agiBlueprint_F4Grounding_postRisk___redArg(v_inst_491_, v_m_492_, v_p_493_, v_q_494_);
v___x_497_ = lean_nat_add(v___x_495_, v___x_496_);
lean_dec(v___x_496_);
lean_dec(v___x_495_);
return v___x_497_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_checkRisk(lean_object* v_W_498_, lean_object* v_A_499_, lean_object* v_S_500_, lean_object* v_G_501_, lean_object* v_inst_502_, lean_object* v_m_503_, lean_object* v_p_504_, lean_object* v_q_505_){
_start:
{
lean_object* v___x_506_; 
v___x_506_ = lp_agiBlueprint_F4Grounding_checkRisk___redArg(v_inst_502_, v_m_503_, v_p_504_, v_q_505_);
return v___x_506_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk___redArg(lean_object* v_inst_507_, lean_object* v_m_508_, lean_object* v_p_509_, lean_object* v_x_510_){
_start:
{
if (lean_obj_tag(v_x_510_) == 0)
{
lean_object* v___x_511_; 
v___x_511_ = lp_agiBlueprint_F4Grounding_passiveRisk___redArg(v_inst_507_, v_m_508_, v_p_509_);
return v___x_511_;
}
else
{
lean_object* v_val_512_; lean_object* v___x_513_; 
v_val_512_ = lean_ctor_get(v_x_510_, 0);
lean_inc(v_val_512_);
lean_dec_ref_known(v_x_510_, 1);
v___x_513_ = lp_agiBlueprint_F4Grounding_checkRisk___redArg(v_inst_507_, v_m_508_, v_p_509_, v_val_512_);
return v___x_513_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_offerRisk(lean_object* v_W_514_, lean_object* v_A_515_, lean_object* v_S_516_, lean_object* v_G_517_, lean_object* v_inst_518_, lean_object* v_m_519_, lean_object* v_p_520_, lean_object* v_x_521_){
_start:
{
lean_object* v___x_522_; 
v___x_522_ = lp_agiBlueprint_F4Grounding_offerRisk___redArg(v_inst_518_, v_m_519_, v_p_520_, v_x_521_);
return v___x_522_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___redArg___lam__0(lean_object* v_inst_523_, lean_object* v_m_524_, lean_object* v_p_525_, lean_object* v_a_526_, lean_object* v_q_527_){
_start:
{
lean_object* v___x_528_; lean_object* v___x_529_; uint8_t v___x_530_; 
lean_inc(v_q_527_);
lean_inc_ref(v_p_525_);
lean_inc_ref(v_m_524_);
lean_inc_ref(v_inst_523_);
v___x_528_ = lp_agiBlueprint_F4Grounding_checkRisk___redArg(v_inst_523_, v_m_524_, v_p_525_, v_q_527_);
lean_inc(v_a_526_);
v___x_529_ = lp_agiBlueprint_F4Grounding_offerRisk___redArg(v_inst_523_, v_m_524_, v_p_525_, v_a_526_);
v___x_530_ = lean_nat_dec_lt(v___x_528_, v___x_529_);
lean_dec(v___x_529_);
lean_dec(v___x_528_);
if (v___x_530_ == 0)
{
lean_dec(v_q_527_);
return v_a_526_;
}
else
{
lean_object* v___x_531_; 
lean_dec(v_a_526_);
v___x_531_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_531_, 0, v_q_527_);
return v___x_531_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___redArg(lean_object* v_inst_532_, lean_object* v_m_533_, lean_object* v_p_534_, lean_object* v_budget_535_){
_start:
{
lean_object* v___f_536_; lean_object* v___x_537_; lean_object* v___x_538_; lean_object* v___x_539_; 
lean_inc_ref(v_p_534_);
lean_inc_ref(v_m_533_);
v___f_536_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_choose___redArg___lam__0), 5, 3);
lean_closure_set(v___f_536_, 0, v_inst_532_);
lean_closure_set(v___f_536_, 1, v_m_533_);
lean_closure_set(v___f_536_, 2, v_p_534_);
v___x_537_ = lean_box(0);
v___x_538_ = lp_agiBlueprint_F4Grounding_admissibleChecks___redArg(v_m_533_, v_p_534_, v_budget_535_);
lean_dec_ref(v_p_534_);
v___x_539_ = l_List_foldl___redArg(v___f_536_, v___x_537_, v___x_538_);
return v___x_539_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___redArg___boxed(lean_object* v_inst_540_, lean_object* v_m_541_, lean_object* v_p_542_, lean_object* v_budget_543_){
_start:
{
lean_object* v_res_544_; 
v_res_544_ = lp_agiBlueprint_F4Grounding_choose___redArg(v_inst_540_, v_m_541_, v_p_542_, v_budget_543_);
lean_dec(v_budget_543_);
return v_res_544_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose(lean_object* v_W_545_, lean_object* v_A_546_, lean_object* v_S_547_, lean_object* v_G_548_, lean_object* v_inst_549_, lean_object* v_m_550_, lean_object* v_p_551_, lean_object* v_budget_552_){
_start:
{
lean_object* v___x_553_; 
v___x_553_ = lp_agiBlueprint_F4Grounding_choose___redArg(v_inst_549_, v_m_550_, v_p_551_, v_budget_552_);
return v___x_553_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_choose___boxed(lean_object* v_W_554_, lean_object* v_A_555_, lean_object* v_S_556_, lean_object* v_G_557_, lean_object* v_inst_558_, lean_object* v_m_559_, lean_object* v_p_560_, lean_object* v_budget_561_){
_start:
{
lean_object* v_res_562_; 
v_res_562_ = lp_agiBlueprint_F4Grounding_choose(v_W_554_, v_A_555_, v_S_556_, v_G_557_, v_inst_558_, v_m_559_, v_p_560_, v_budget_561_);
lean_dec(v_budget_561_);
return v_res_562_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_firstDelivery(lean_object* v_x_565_, lean_object* v_x_566_){
_start:
{
lean_object* v_zero_567_; uint8_t v_isZero_568_; 
v_zero_567_ = lean_unsigned_to_nat(0u);
v_isZero_568_ = lean_nat_dec_eq(v_x_566_, v_zero_567_);
if (v_isZero_568_ == 1)
{
lean_object* v___x_569_; 
v___x_569_ = lean_box(0);
return v___x_569_;
}
else
{
if (lean_obj_tag(v_x_565_) == 0)
{
lean_object* v___x_570_; 
v___x_570_ = lean_box(0);
return v___x_570_;
}
else
{
lean_object* v_head_571_; uint8_t v___x_572_; 
v_head_571_ = lean_ctor_get(v_x_565_, 0);
v___x_572_ = lean_unbox(v_head_571_);
if (v___x_572_ == 0)
{
lean_object* v_tail_573_; lean_object* v_one_574_; lean_object* v_n_575_; lean_object* v___x_576_; 
v_tail_573_ = lean_ctor_get(v_x_565_, 1);
v_one_574_ = lean_unsigned_to_nat(1u);
v_n_575_ = lean_nat_sub(v_x_566_, v_one_574_);
v___x_576_ = lp_agiBlueprint_F4Grounding_firstDelivery(v_tail_573_, v_n_575_);
lean_dec(v_n_575_);
if (lean_obj_tag(v___x_576_) == 0)
{
return v___x_576_;
}
else
{
lean_object* v_val_577_; lean_object* v___x_579_; uint8_t v_isShared_580_; uint8_t v_isSharedCheck_585_; 
v_val_577_ = lean_ctor_get(v___x_576_, 0);
v_isSharedCheck_585_ = !lean_is_exclusive(v___x_576_);
if (v_isSharedCheck_585_ == 0)
{
v___x_579_ = v___x_576_;
v_isShared_580_ = v_isSharedCheck_585_;
goto v_resetjp_578_;
}
else
{
lean_inc(v_val_577_);
lean_dec(v___x_576_);
v___x_579_ = lean_box(0);
v_isShared_580_ = v_isSharedCheck_585_;
goto v_resetjp_578_;
}
v_resetjp_578_:
{
lean_object* v___x_581_; lean_object* v___x_583_; 
v___x_581_ = lean_nat_add(v_val_577_, v_one_574_);
lean_dec(v_val_577_);
if (v_isShared_580_ == 0)
{
lean_ctor_set(v___x_579_, 0, v___x_581_);
v___x_583_ = v___x_579_;
goto v_reusejp_582_;
}
else
{
lean_object* v_reuseFailAlloc_584_; 
v_reuseFailAlloc_584_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_584_, 0, v___x_581_);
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
lean_object* v___x_586_; 
v___x_586_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_firstDelivery___closed__0));
return v___x_586_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_firstDelivery___boxed(lean_object* v_x_587_, lean_object* v_x_588_){
_start:
{
lean_object* v_res_589_; 
v_res_589_ = lp_agiBlueprint_F4Grounding_firstDelivery(v_x_587_, v_x_588_);
lean_dec(v_x_588_);
lean_dec(v_x_587_);
return v_res_589_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___redArg(lean_object* v_inst_590_, lean_object* v_m_591_, lean_object* v_p_592_, lean_object* v_budget_593_, lean_object* v_tape_594_){
_start:
{
lean_object* v_goal_595_; lean_object* v_eraseCap_596_; lean_object* v_ws_597_; lean_object* v_fallback_598_; lean_object* v___x_599_; 
v_goal_595_ = lean_ctor_get(v_p_592_, 1);
lean_inc_n(v_goal_595_, 2);
v_eraseCap_596_ = lean_ctor_get(v_p_592_, 4);
lean_inc(v_eraseCap_596_);
lean_inc_ref(v_p_592_);
lean_inc_ref_n(v_m_591_, 3);
lean_inc_ref(v_inst_590_);
v_ws_597_ = lp_agiBlueprint_F4Grounding_candidates___redArg(v_inst_590_, v_m_591_, v_p_592_);
lean_inc(v_ws_597_);
v_fallback_598_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_591_, v_goal_595_, v_ws_597_);
v___x_599_ = lp_agiBlueprint_F4Grounding_choose___redArg(v_inst_590_, v_m_591_, v_p_592_, v_budget_593_);
if (lean_obj_tag(v___x_599_) == 0)
{
lean_object* v___x_600_; lean_object* v___x_601_; 
lean_dec(v_ws_597_);
lean_dec(v_eraseCap_596_);
lean_dec(v_goal_595_);
lean_dec_ref(v_tape_594_);
lean_dec_ref(v_m_591_);
v___x_600_ = lean_unsigned_to_nat(0u);
v___x_601_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_601_, 0, v_fallback_598_);
lean_ctor_set(v___x_601_, 1, v___x_600_);
lean_ctor_set(v___x_601_, 2, v___x_600_);
return v___x_601_;
}
else
{
lean_object* v_val_602_; lean_object* v___y_604_; lean_object* v___x_609_; lean_object* v_fst_610_; lean_object* v_snd_611_; lean_object* v___x_612_; lean_object* v___x_613_; lean_object* v___x_614_; 
v_val_602_ = lean_ctor_get(v___x_599_, 0);
lean_inc_n(v_val_602_, 2);
lean_dec_ref_known(v___x_599_, 1);
v___x_609_ = lean_apply_1(v_tape_594_, v_val_602_);
v_fst_610_ = lean_ctor_get(v___x_609_, 0);
lean_inc(v_fst_610_);
v_snd_611_ = lean_ctor_get(v___x_609_, 1);
lean_inc(v_snd_611_);
lean_dec_ref(v___x_609_);
v___x_612_ = lean_unsigned_to_nat(1u);
v___x_613_ = lean_nat_add(v_eraseCap_596_, v___x_612_);
lean_dec(v_eraseCap_596_);
v___x_614_ = lp_agiBlueprint_F4Grounding_firstDelivery(v_fst_610_, v___x_613_);
if (lean_obj_tag(v___x_614_) == 0)
{
lean_object* v___x_615_; uint8_t v___x_616_; 
lean_dec(v_snd_611_);
lean_dec(v_ws_597_);
lean_dec(v_goal_595_);
v___x_615_ = l_List_lengthTR___redArg(v_fst_610_);
lean_dec(v_fst_610_);
v___x_616_ = lean_nat_dec_le(v___x_615_, v___x_613_);
if (v___x_616_ == 0)
{
lean_dec(v___x_615_);
v___y_604_ = v___x_613_;
goto v___jp_603_;
}
else
{
lean_dec(v___x_613_);
v___y_604_ = v___x_615_;
goto v___jp_603_;
}
}
else
{
lean_object* v_val_617_; lean_object* v_queryPrice_618_; lean_object* v___x_619_; lean_object* v___x_620_; lean_object* v___x_621_; lean_object* v___x_622_; lean_object* v___x_623_; 
lean_dec(v___x_613_);
lean_dec(v_fst_610_);
lean_dec(v_fallback_598_);
v_val_617_ = lean_ctor_get(v___x_614_, 0);
lean_inc(v_val_617_);
lean_dec_ref_known(v___x_614_, 1);
v_queryPrice_618_ = lean_ctor_get(v_m_591_, 6);
lean_inc_ref(v_queryPrice_618_);
lean_inc(v_val_602_);
lean_inc_ref(v_m_591_);
v___x_619_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_591_, v_ws_597_, v_val_602_, v_snd_611_);
lean_dec(v_snd_611_);
v___x_620_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_591_, v_goal_595_, v___x_619_);
v___x_621_ = lean_apply_1(v_queryPrice_618_, v_val_602_);
v___x_622_ = lean_nat_mul(v_val_617_, v___x_621_);
lean_dec(v___x_621_);
v___x_623_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_623_, 0, v___x_620_);
lean_ctor_set(v___x_623_, 1, v_val_617_);
lean_ctor_set(v___x_623_, 2, v___x_622_);
return v___x_623_;
}
v___jp_603_:
{
lean_object* v_queryPrice_605_; lean_object* v___x_606_; lean_object* v___x_607_; lean_object* v___x_608_; 
v_queryPrice_605_ = lean_ctor_get(v_m_591_, 6);
lean_inc_ref(v_queryPrice_605_);
lean_dec_ref(v_m_591_);
v___x_606_ = lean_apply_1(v_queryPrice_605_, v_val_602_);
v___x_607_ = lean_nat_mul(v___y_604_, v___x_606_);
lean_dec(v___x_606_);
v___x_608_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_608_, 0, v_fallback_598_);
lean_ctor_set(v___x_608_, 1, v___y_604_);
lean_ctor_set(v___x_608_, 2, v___x_607_);
return v___x_608_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___redArg___boxed(lean_object* v_inst_624_, lean_object* v_m_625_, lean_object* v_p_626_, lean_object* v_budget_627_, lean_object* v_tape_628_){
_start:
{
lean_object* v_res_629_; 
v_res_629_ = lp_agiBlueprint_F4Grounding_runStep___redArg(v_inst_624_, v_m_625_, v_p_626_, v_budget_627_, v_tape_628_);
lean_dec(v_budget_627_);
return v_res_629_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep(lean_object* v_W_630_, lean_object* v_A_631_, lean_object* v_S_632_, lean_object* v_G_633_, lean_object* v_inst_634_, lean_object* v_m_635_, lean_object* v_p_636_, lean_object* v_budget_637_, lean_object* v_tape_638_){
_start:
{
lean_object* v___x_639_; 
v___x_639_ = lp_agiBlueprint_F4Grounding_runStep___redArg(v_inst_634_, v_m_635_, v_p_636_, v_budget_637_, v_tape_638_);
return v___x_639_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runStep___boxed(lean_object* v_W_640_, lean_object* v_A_641_, lean_object* v_S_642_, lean_object* v_G_643_, lean_object* v_inst_644_, lean_object* v_m_645_, lean_object* v_p_646_, lean_object* v_budget_647_, lean_object* v_tape_648_){
_start:
{
lean_object* v_res_649_; 
v_res_649_ = lp_agiBlueprint_F4Grounding_runStep(v_W_640_, v_A_641_, v_S_642_, v_G_643_, v_inst_644_, v_m_645_, v_p_646_, v_budget_647_, v_tape_648_);
lean_dec(v_budget_647_);
return v_res_649_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___redArg(lean_object* v_inst_652_, lean_object* v_m_653_, lean_object* v_x_654_, lean_object* v_x_655_){
_start:
{
if (lean_obj_tag(v_x_655_) == 0)
{
lean_object* v___x_656_; 
lean_dec_ref(v_m_653_);
lean_dec_ref(v_inst_652_);
v___x_656_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_runEpisode___redArg___closed__0));
return v___x_656_;
}
else
{
lean_object* v_head_657_; lean_object* v_snd_658_; lean_object* v_tail_659_; lean_object* v_fst_660_; lean_object* v_fst_661_; lean_object* v_snd_662_; lean_object* v_o_663_; lean_object* v_action_664_; lean_object* v_spend_665_; lean_object* v_regret_666_; lean_object* v_goal_667_; lean_object* v___x_668_; lean_object* v_rest_669_; lean_object* v_fst_670_; lean_object* v_snd_671_; lean_object* v___x_673_; uint8_t v_isShared_674_; uint8_t v_isSharedCheck_682_; 
v_head_657_ = lean_ctor_get(v_x_655_, 0);
lean_inc(v_head_657_);
v_snd_658_ = lean_ctor_get(v_head_657_, 1);
lean_inc(v_snd_658_);
v_tail_659_ = lean_ctor_get(v_x_655_, 1);
lean_inc(v_tail_659_);
lean_dec_ref_known(v_x_655_, 2);
v_fst_660_ = lean_ctor_get(v_head_657_, 0);
lean_inc_n(v_fst_660_, 2);
lean_dec(v_head_657_);
v_fst_661_ = lean_ctor_get(v_snd_658_, 0);
lean_inc(v_fst_661_);
v_snd_662_ = lean_ctor_get(v_snd_658_, 1);
lean_inc(v_snd_662_);
lean_dec(v_snd_658_);
lean_inc_ref(v_m_653_);
lean_inc_ref(v_inst_652_);
v_o_663_ = lp_agiBlueprint_F4Grounding_runStep___redArg(v_inst_652_, v_m_653_, v_fst_660_, v_x_654_, v_snd_662_);
v_action_664_ = lean_ctor_get(v_o_663_, 0);
lean_inc(v_action_664_);
v_spend_665_ = lean_ctor_get(v_o_663_, 2);
lean_inc(v_spend_665_);
lean_dec_ref(v_o_663_);
v_regret_666_ = lean_ctor_get(v_m_653_, 4);
lean_inc_ref(v_regret_666_);
v_goal_667_ = lean_ctor_get(v_fst_660_, 1);
lean_inc(v_goal_667_);
lean_dec(v_fst_660_);
v___x_668_ = lean_nat_sub(v_x_654_, v_spend_665_);
v_rest_669_ = lp_agiBlueprint_F4Grounding_runEpisode___redArg(v_inst_652_, v_m_653_, v___x_668_, v_tail_659_);
lean_dec(v___x_668_);
v_fst_670_ = lean_ctor_get(v_rest_669_, 0);
v_snd_671_ = lean_ctor_get(v_rest_669_, 1);
v_isSharedCheck_682_ = !lean_is_exclusive(v_rest_669_);
if (v_isSharedCheck_682_ == 0)
{
v___x_673_ = v_rest_669_;
v_isShared_674_ = v_isSharedCheck_682_;
goto v_resetjp_672_;
}
else
{
lean_inc(v_snd_671_);
lean_inc(v_fst_670_);
lean_dec(v_rest_669_);
v___x_673_ = lean_box(0);
v_isShared_674_ = v_isSharedCheck_682_;
goto v_resetjp_672_;
}
v_resetjp_672_:
{
lean_object* v___x_675_; lean_object* v___x_676_; lean_object* v___x_677_; lean_object* v___x_678_; lean_object* v___x_680_; 
v___x_675_ = lean_apply_3(v_regret_666_, v_fst_661_, v_goal_667_, v_action_664_);
v___x_676_ = lean_nat_add(v___x_675_, v_spend_665_);
lean_dec(v___x_675_);
v___x_677_ = lean_nat_add(v___x_676_, v_fst_670_);
lean_dec(v_fst_670_);
lean_dec(v___x_676_);
v___x_678_ = lean_nat_add(v_spend_665_, v_snd_671_);
lean_dec(v_snd_671_);
lean_dec(v_spend_665_);
if (v_isShared_674_ == 0)
{
lean_ctor_set(v___x_673_, 1, v___x_678_);
lean_ctor_set(v___x_673_, 0, v___x_677_);
v___x_680_ = v___x_673_;
goto v_reusejp_679_;
}
else
{
lean_object* v_reuseFailAlloc_681_; 
v_reuseFailAlloc_681_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_681_, 0, v___x_677_);
lean_ctor_set(v_reuseFailAlloc_681_, 1, v___x_678_);
v___x_680_ = v_reuseFailAlloc_681_;
goto v_reusejp_679_;
}
v_reusejp_679_:
{
return v___x_680_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___redArg___boxed(lean_object* v_inst_683_, lean_object* v_m_684_, lean_object* v_x_685_, lean_object* v_x_686_){
_start:
{
lean_object* v_res_687_; 
v_res_687_ = lp_agiBlueprint_F4Grounding_runEpisode___redArg(v_inst_683_, v_m_684_, v_x_685_, v_x_686_);
lean_dec(v_x_685_);
return v_res_687_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode(lean_object* v_W_688_, lean_object* v_A_689_, lean_object* v_S_690_, lean_object* v_G_691_, lean_object* v_inst_692_, lean_object* v_m_693_, lean_object* v_x_694_, lean_object* v_x_695_){
_start:
{
lean_object* v___x_696_; 
v___x_696_ = lp_agiBlueprint_F4Grounding_runEpisode___redArg(v_inst_692_, v_m_693_, v_x_694_, v_x_695_);
return v___x_696_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runEpisode___boxed(lean_object* v_W_697_, lean_object* v_A_698_, lean_object* v_S_699_, lean_object* v_G_700_, lean_object* v_inst_701_, lean_object* v_m_702_, lean_object* v_x_703_, lean_object* v_x_704_){
_start:
{
lean_object* v_res_705_; 
v_res_705_ = lp_agiBlueprint_F4Grounding_runEpisode(v_W_697_, v_A_698_, v_S_699_, v_G_700_, v_inst_701_, v_m_702_, v_x_703_, v_x_704_);
lean_dec(v_x_703_);
return v_res_705_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___redArg(lean_object* v_inst_706_, lean_object* v_m_707_, lean_object* v_x_708_, lean_object* v_x_709_){
_start:
{
if (lean_obj_tag(v_x_709_) == 0)
{
lean_object* v___x_710_; 
lean_dec_ref(v_m_707_);
lean_dec_ref(v_inst_706_);
v___x_710_ = lean_unsigned_to_nat(0u);
return v___x_710_;
}
else
{
lean_object* v_head_711_; lean_object* v_snd_712_; lean_object* v_tail_713_; lean_object* v_fst_714_; lean_object* v_snd_715_; lean_object* v_o_716_; lean_object* v_spend_717_; lean_object* v___x_718_; lean_object* v___x_719_; lean_object* v___x_720_; lean_object* v___x_721_; lean_object* v___x_722_; 
v_head_711_ = lean_ctor_get(v_x_709_, 0);
lean_inc(v_head_711_);
v_snd_712_ = lean_ctor_get(v_head_711_, 1);
lean_inc(v_snd_712_);
v_tail_713_ = lean_ctor_get(v_x_709_, 1);
lean_inc(v_tail_713_);
lean_dec_ref_known(v_x_709_, 2);
v_fst_714_ = lean_ctor_get(v_head_711_, 0);
lean_inc_n(v_fst_714_, 3);
lean_dec(v_head_711_);
v_snd_715_ = lean_ctor_get(v_snd_712_, 1);
lean_inc(v_snd_715_);
lean_dec(v_snd_712_);
lean_inc_ref_n(v_m_707_, 3);
lean_inc_ref_n(v_inst_706_, 3);
v_o_716_ = lp_agiBlueprint_F4Grounding_runStep___redArg(v_inst_706_, v_m_707_, v_fst_714_, v_x_708_, v_snd_715_);
v_spend_717_ = lean_ctor_get(v_o_716_, 2);
lean_inc(v_spend_717_);
lean_dec_ref(v_o_716_);
v___x_718_ = lp_agiBlueprint_F4Grounding_choose___redArg(v_inst_706_, v_m_707_, v_fst_714_, v_x_708_);
v___x_719_ = lp_agiBlueprint_F4Grounding_offerRisk___redArg(v_inst_706_, v_m_707_, v_fst_714_, v___x_718_);
v___x_720_ = lean_nat_sub(v_x_708_, v_spend_717_);
lean_dec(v_spend_717_);
v___x_721_ = lp_agiBlueprint_F4Grounding_episodeCertificate___redArg(v_inst_706_, v_m_707_, v___x_720_, v_tail_713_);
lean_dec(v___x_720_);
v___x_722_ = lean_nat_add(v___x_719_, v___x_721_);
lean_dec(v___x_721_);
lean_dec(v___x_719_);
return v___x_722_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___redArg___boxed(lean_object* v_inst_723_, lean_object* v_m_724_, lean_object* v_x_725_, lean_object* v_x_726_){
_start:
{
lean_object* v_res_727_; 
v_res_727_ = lp_agiBlueprint_F4Grounding_episodeCertificate___redArg(v_inst_723_, v_m_724_, v_x_725_, v_x_726_);
lean_dec(v_x_725_);
return v_res_727_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate(lean_object* v_W_728_, lean_object* v_A_729_, lean_object* v_S_730_, lean_object* v_G_731_, lean_object* v_inst_732_, lean_object* v_m_733_, lean_object* v_x_734_, lean_object* v_x_735_){
_start:
{
lean_object* v___x_736_; 
v___x_736_ = lp_agiBlueprint_F4Grounding_episodeCertificate___redArg(v_inst_732_, v_m_733_, v_x_734_, v_x_735_);
return v___x_736_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_episodeCertificate___boxed(lean_object* v_W_737_, lean_object* v_A_738_, lean_object* v_S_739_, lean_object* v_G_740_, lean_object* v_inst_741_, lean_object* v_m_742_, lean_object* v_x_743_, lean_object* v_x_744_){
_start:
{
lean_object* v_res_745_; 
v_res_745_ = lp_agiBlueprint_F4Grounding_episodeCertificate(v_W_737_, v_A_738_, v_S_739_, v_G_740_, v_inst_741_, v_m_742_, v_x_743_, v_x_744_);
lean_dec(v_x_743_);
return v_res_745_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_doorModel___lam__0(lean_object* v_w_746_, lean_object* v_x_747_, lean_object* v_id_748_){
_start:
{
lean_object* v___x_749_; uint8_t v___x_750_; 
v___x_749_ = lean_unsigned_to_nat(2u);
v___x_750_ = lean_nat_dec_lt(v_id_748_, v___x_749_);
if (v___x_750_ == 0)
{
lean_object* v_snd_751_; uint8_t v___x_752_; 
v_snd_751_ = lean_ctor_get(v_w_746_, 1);
v___x_752_ = lean_unbox(v_snd_751_);
return v___x_752_;
}
else
{
lean_object* v_fst_753_; uint8_t v___x_754_; 
v_fst_753_ = lean_ctor_get(v_w_746_, 0);
v___x_754_ = lean_unbox(v_fst_753_);
return v___x_754_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__0___boxed(lean_object* v_w_755_, lean_object* v_x_756_, lean_object* v_id_757_){
_start:
{
uint8_t v_res_758_; lean_object* v_r_759_; 
v_res_758_ = lp_agiBlueprint_F4Grounding_doorModel___lam__0(v_w_755_, v_x_756_, v_id_757_);
lean_dec(v_id_757_);
lean_dec(v_x_756_);
lean_dec_ref(v_w_755_);
v_r_759_ = lean_box(v_res_758_);
return v_r_759_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__1(lean_object* v_w_760_, lean_object* v_x_761_, uint8_t v_a_762_){
_start:
{
if (v_a_762_ == 0)
{
lean_object* v_fst_763_; uint8_t v___x_764_; 
v_fst_763_ = lean_ctor_get(v_w_760_, 0);
v___x_764_ = lean_unbox(v_fst_763_);
if (v___x_764_ == 0)
{
lean_object* v___x_765_; 
v___x_765_ = lean_unsigned_to_nat(0u);
return v___x_765_;
}
else
{
lean_object* v___x_766_; 
v___x_766_ = lean_unsigned_to_nat(9u);
return v___x_766_;
}
}
else
{
lean_object* v_fst_767_; uint8_t v___x_768_; 
v_fst_767_ = lean_ctor_get(v_w_760_, 0);
v___x_768_ = lean_unbox(v_fst_767_);
if (v___x_768_ == 0)
{
lean_object* v___x_769_; 
v___x_769_ = lean_unsigned_to_nat(9u);
return v___x_769_;
}
else
{
lean_object* v___x_770_; 
v___x_770_ = lean_unsigned_to_nat(0u);
return v___x_770_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__1___boxed(lean_object* v_w_771_, lean_object* v_x_772_, lean_object* v_a_773_){
_start:
{
uint8_t v_a_boxed_774_; lean_object* v_res_775_; 
v_a_boxed_774_ = lean_unbox(v_a_773_);
v_res_775_ = lp_agiBlueprint_F4Grounding_doorModel___lam__1(v_w_771_, v_x_772_, v_a_boxed_774_);
lean_dec_ref(v_w_771_);
return v_res_775_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__2(lean_object* v_x_776_){
_start:
{
lean_object* v___x_777_; 
v___x_777_ = lean_unsigned_to_nat(2u);
return v___x_777_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__2___boxed(lean_object* v_x_778_){
_start:
{
lean_object* v_res_779_; 
v_res_779_ = lp_agiBlueprint_F4Grounding_doorModel___lam__2(v_x_778_);
lean_dec(v_x_778_);
return v_res_779_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_doorModel___lam__3___closed__0(void){
_start:
{
lean_object* v___x_780_; lean_object* v___x_781_; lean_object* v___x_782_; 
v___x_780_ = lean_unsigned_to_nat(2u);
v___x_781_ = lean_unsigned_to_nat(0u);
v___x_782_ = lean_nat_mod(v___x_781_, v___x_780_);
return v___x_782_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__3(lean_object* v___x_783_, lean_object* v_w_784_, lean_object* v_x_785_){
_start:
{
lean_object* v_fst_786_; uint8_t v___x_787_; 
v_fst_786_ = lean_ctor_get(v_w_784_, 0);
v___x_787_ = lean_unbox(v_fst_786_);
if (v___x_787_ == 0)
{
lean_object* v___x_788_; 
v___x_788_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_doorModel___lam__3___closed__0, &lp_agiBlueprint_F4Grounding_doorModel___lam__3___closed__0_once, _init_lp_agiBlueprint_F4Grounding_doorModel___lam__3___closed__0);
return v___x_788_;
}
else
{
lean_object* v___x_789_; lean_object* v___x_790_; 
v___x_789_ = lean_unsigned_to_nat(2u);
v___x_790_ = lean_nat_mod(v___x_783_, v___x_789_);
return v___x_790_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_doorModel___lam__3___boxed(lean_object* v___x_791_, lean_object* v_w_792_, lean_object* v_x_793_){
_start:
{
lean_object* v_res_794_; 
v_res_794_ = lp_agiBlueprint_F4Grounding_doorModel___lam__3(v___x_791_, v_w_792_, v_x_793_);
lean_dec(v_x_793_);
lean_dec_ref(v_w_792_);
lean_dec(v___x_791_);
return v_res_794_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___redArg(lean_object* v_inst_882_, lean_object* v_m_883_, lean_object* v_x_884_, lean_object* v_x_885_){
_start:
{
if (lean_obj_tag(v_x_885_) == 0)
{
lean_object* v___x_886_; 
lean_dec_ref(v_m_883_);
lean_dec_ref(v_inst_882_);
v___x_886_ = lean_unsigned_to_nat(0u);
return v___x_886_;
}
else
{
lean_object* v_head_887_; lean_object* v_snd_888_; lean_object* v_fst_889_; lean_object* v_tail_890_; lean_object* v_fst_891_; lean_object* v_snd_892_; lean_object* v_regret_893_; lean_object* v_goal_894_; lean_object* v_o_895_; lean_object* v_action_896_; lean_object* v_spend_897_; lean_object* v___x_898_; lean_object* v___x_899_; lean_object* v___x_900_; lean_object* v___x_901_; 
v_head_887_ = lean_ctor_get(v_x_885_, 0);
v_snd_888_ = lean_ctor_get(v_head_887_, 1);
lean_inc(v_snd_888_);
v_fst_889_ = lean_ctor_get(v_head_887_, 0);
lean_inc(v_fst_889_);
v_tail_890_ = lean_ctor_get(v_x_885_, 1);
lean_inc(v_tail_890_);
lean_dec_ref_known(v_x_885_, 2);
v_fst_891_ = lean_ctor_get(v_snd_888_, 0);
lean_inc(v_fst_891_);
v_snd_892_ = lean_ctor_get(v_snd_888_, 1);
lean_inc(v_snd_892_);
lean_dec(v_snd_888_);
v_regret_893_ = lean_ctor_get(v_m_883_, 4);
v_goal_894_ = lean_ctor_get(v_fst_889_, 1);
lean_inc(v_goal_894_);
lean_inc_ref(v_m_883_);
lean_inc_ref(v_inst_882_);
v_o_895_ = lp_agiBlueprint_F4Grounding_runStep___redArg(v_inst_882_, v_m_883_, v_fst_889_, v_x_884_, v_snd_892_);
v_action_896_ = lean_ctor_get(v_o_895_, 0);
lean_inc(v_action_896_);
v_spend_897_ = lean_ctor_get(v_o_895_, 2);
lean_inc(v_spend_897_);
lean_dec_ref(v_o_895_);
lean_inc_ref(v_regret_893_);
v___x_898_ = lean_apply_3(v_regret_893_, v_fst_891_, v_goal_894_, v_action_896_);
v___x_899_ = lean_nat_sub(v_x_884_, v_spend_897_);
lean_dec(v_spend_897_);
v___x_900_ = lp_agiBlueprint_F4Grounding_runRegret___redArg(v_inst_882_, v_m_883_, v___x_899_, v_tail_890_);
lean_dec(v___x_899_);
v___x_901_ = lean_nat_add(v___x_898_, v___x_900_);
lean_dec(v___x_900_);
lean_dec(v___x_898_);
return v___x_901_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___redArg___boxed(lean_object* v_inst_902_, lean_object* v_m_903_, lean_object* v_x_904_, lean_object* v_x_905_){
_start:
{
lean_object* v_res_906_; 
v_res_906_ = lp_agiBlueprint_F4Grounding_runRegret___redArg(v_inst_902_, v_m_903_, v_x_904_, v_x_905_);
lean_dec(v_x_904_);
return v_res_906_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret(lean_object* v_W_907_, lean_object* v_A_908_, lean_object* v_S_909_, lean_object* v_G_910_, lean_object* v_inst_911_, lean_object* v_m_912_, lean_object* v_x_913_, lean_object* v_x_914_){
_start:
{
lean_object* v___x_915_; 
v___x_915_ = lp_agiBlueprint_F4Grounding_runRegret___redArg(v_inst_911_, v_m_912_, v_x_913_, v_x_914_);
return v___x_915_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_runRegret___boxed(lean_object* v_W_916_, lean_object* v_A_917_, lean_object* v_S_918_, lean_object* v_G_919_, lean_object* v_inst_920_, lean_object* v_m_921_, lean_object* v_x_922_, lean_object* v_x_923_){
_start:
{
lean_object* v_res_924_; 
v_res_924_ = lp_agiBlueprint_F4Grounding_runRegret(v_W_916_, v_A_917_, v_S_918_, v_G_919_, v_inst_920_, v_m_921_, v_x_922_, v_x_923_);
lean_dec(v_x_922_);
return v_res_924_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_Target(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F4Target(uint8_t builtin) {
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
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
