// Lean compiler output
// Module: F4Tree
// Imports: public import Init public meta import Init public import F4Episode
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
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_answerCell___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_bestAction___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_instBEqOfDecidableEq___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_actions___redArg(lean_object*);
uint8_t l_List_elem___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
uint8_t l_List_all___redArg(lean_object*, lean_object*);
lean_object* l_instDecidableEqFin___boxed(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_legalQueries___redArg(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_candidates___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_List_foldl___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_choose___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_offerRisk___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_runStep___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t l_List_isEmpty___redArg(lean_object*);
lean_object* lp_agiBlueprint_F4Grounding_passiveRisk___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
uint8_t l_Option_instDecidableEq___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_act_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_act_elim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ask_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ask_elim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_remaining(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_Option_instBEq_beq___at___00F4Grounding_Adaptive_canErase_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Option_instBEq_beq___at___00F4Grounding_Adaptive_canErase_spec__0___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_canErase___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_canErase___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_canErase___closed__0_value;
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_canErase(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_canErase___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_branches___lam__0(lean_object*);
static const lean_closure_object lp_agiBlueprint_F4Grounding_Adaptive_branches___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_Adaptive_branches___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_branches___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_branches___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_branches(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_branches___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_safe(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_safe___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_worldCost(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_accepted___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_accepted___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_accepted(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_accepted___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_observed___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_observed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_observed___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_consume___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_consume(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_consume___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_charge___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_charge___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_charge(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_charge___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_execute___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_execute(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_queries(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_safe_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_safe_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_safe_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_execute_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_execute_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_execute_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_worldCost_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_worldCost_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_worldCost_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_run___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_run(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__3_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__3_splitter___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__3_splitter(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__3_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retry__execution_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retry__execution_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_go___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_go(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_debit___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_debit(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_regret___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_regret(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_passive___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_passive(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_episode___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*4 + 0, .m_other = 4, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_episode___redArg___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_episode___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_episode___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_episode(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_episode_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_episode_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__0___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__1(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__0_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__1___boxed, .m_arity = 4, .m_num_fixed = 1, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__1_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*3, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__2___boxed, .m_arity = 6, .m_num_fixed = 3, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__2 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__2_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*3, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__3___boxed, .m_arity = 5, .m_num_fixed = 3, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__3 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(3) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__4 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__4_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__4_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__5 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__5_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__5_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__6 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__6_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__6_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__7 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__7_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*9 + 0, .m_other = 9, .m_tag = 0}, .m_objs = {((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__7_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__6_value),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__1_value),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__2_value),((lean_object*)(((size_t)(2) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__0_value),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__3_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__8 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__8_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchModel___closed__8_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__1_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*6 + 0, .m_other = 6, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__1_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__2 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__2_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchPacket = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchPacket___closed__2_value;
static const lean_closure_object lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_instDecidableEqFin___boxed, .m_arity = 3, .m_num_fixed = 1, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1))} };
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__0_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__1;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__2;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__3 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__3_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(2) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__4 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__4_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__1(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__0_value;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__1;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__2;
static lean_once_cell_t lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__3;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchTape___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTape___closed__0 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchTape___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_F4Grounding_Adaptive_switchTape___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchTape___closed__0_value)}};
static const lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTape___closed__1 = (const lean_object*)&lp_agiBlueprint_F4Grounding_Adaptive_switchTape___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTape(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_prepend___redArg(lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_prepend___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_prepend(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_prepend___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx___redArg(lean_object* v_x_1_){
_start:
{
if (lean_obj_tag(v_x_1_) == 0)
{
lean_object* v___x_2_; 
v___x_2_ = lean_unsigned_to_nat(0u);
return v___x_2_;
}
else
{
lean_object* v___x_3_; 
v___x_3_ = lean_unsigned_to_nat(1u);
return v___x_3_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx___redArg___boxed(lean_object* v_x_4_){
_start:
{
lean_object* v_res_5_; 
v_res_5_ = lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx___redArg(v_x_4_);
lean_dec_ref(v_x_4_);
return v_res_5_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx(lean_object* v_A_6_, lean_object* v_Q_7_, lean_object* v_R_8_, lean_object* v_x_9_){
_start:
{
lean_object* v___x_10_; 
v___x_10_ = lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx___redArg(v_x_9_);
return v___x_10_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx___boxed(lean_object* v_A_11_, lean_object* v_Q_12_, lean_object* v_R_13_, lean_object* v_x_14_){
_start:
{
lean_object* v_res_15_; 
v_res_15_ = lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorIdx(v_A_11_, v_Q_12_, v_R_13_, v_x_14_);
lean_dec_ref(v_x_14_);
return v_res_15_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim___redArg(lean_object* v_t_16_, lean_object* v_k_17_){
_start:
{
if (lean_obj_tag(v_t_16_) == 0)
{
lean_object* v_a_18_; lean_object* v___x_19_; 
v_a_18_ = lean_ctor_get(v_t_16_, 0);
lean_inc(v_a_18_);
lean_dec_ref_known(v_t_16_, 1);
v___x_19_ = lean_apply_1(v_k_17_, v_a_18_);
return v___x_19_;
}
else
{
lean_object* v_q_20_; lean_object* v_next_21_; lean_object* v___x_22_; 
v_q_20_ = lean_ctor_get(v_t_16_, 0);
lean_inc(v_q_20_);
v_next_21_ = lean_ctor_get(v_t_16_, 1);
lean_inc_ref(v_next_21_);
lean_dec_ref_known(v_t_16_, 2);
v___x_22_ = lean_apply_2(v_k_17_, v_q_20_, v_next_21_);
return v___x_22_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim(lean_object* v_A_23_, lean_object* v_Q_24_, lean_object* v_R_25_, lean_object* v_motive_26_, lean_object* v_ctorIdx_27_, lean_object* v_t_28_, lean_object* v_h_29_, lean_object* v_k_30_){
_start:
{
lean_object* v___x_31_; 
v___x_31_ = lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim___redArg(v_t_28_, v_k_30_);
return v___x_31_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim___boxed(lean_object* v_A_32_, lean_object* v_Q_33_, lean_object* v_R_34_, lean_object* v_motive_35_, lean_object* v_ctorIdx_36_, lean_object* v_t_37_, lean_object* v_h_38_, lean_object* v_k_39_){
_start:
{
lean_object* v_res_40_; 
v_res_40_ = lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim(v_A_32_, v_Q_33_, v_R_34_, v_motive_35_, v_ctorIdx_36_, v_t_37_, v_h_38_, v_k_39_);
lean_dec(v_ctorIdx_36_);
return v_res_40_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_act_elim___redArg(lean_object* v_t_41_, lean_object* v_act_42_){
_start:
{
lean_object* v___x_43_; 
v___x_43_ = lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim___redArg(v_t_41_, v_act_42_);
return v___x_43_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_act_elim(lean_object* v_A_44_, lean_object* v_Q_45_, lean_object* v_R_46_, lean_object* v_motive_47_, lean_object* v_t_48_, lean_object* v_h_49_, lean_object* v_act_50_){
_start:
{
lean_object* v___x_51_; 
v___x_51_ = lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim___redArg(v_t_48_, v_act_50_);
return v___x_51_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ask_elim___redArg(lean_object* v_t_52_, lean_object* v_ask_53_){
_start:
{
lean_object* v___x_54_; 
v___x_54_ = lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim___redArg(v_t_52_, v_ask_53_);
return v___x_54_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Tree_ask_elim(lean_object* v_A_55_, lean_object* v_Q_56_, lean_object* v_R_57_, lean_object* v_motive_58_, lean_object* v_t_59_, lean_object* v_h_60_, lean_object* v_ask_61_){
_start:
{
lean_object* v___x_62_; 
v___x_62_ = lp_agiBlueprint_F4Grounding_Adaptive_Tree_ctorElim___redArg(v_t_59_, v_ask_61_);
return v___x_62_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___redArg(lean_object* v_inst_63_, lean_object* v_f_64_, lean_object* v_q_65_, lean_object* v_v_66_, lean_object* v_k_67_){
_start:
{
lean_object* v___x_68_; uint8_t v___x_69_; 
lean_inc(v_k_67_);
v___x_68_ = lean_apply_2(v_inst_63_, v_k_67_, v_q_65_);
v___x_69_ = lean_unbox(v___x_68_);
if (v___x_69_ == 0)
{
lean_object* v___x_70_; 
v___x_70_ = lean_apply_1(v_f_64_, v_k_67_);
return v___x_70_;
}
else
{
lean_dec(v_k_67_);
lean_dec(v_f_64_);
lean_inc(v_v_66_);
return v_v_66_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___redArg___boxed(lean_object* v_inst_71_, lean_object* v_f_72_, lean_object* v_q_73_, lean_object* v_v_74_, lean_object* v_k_75_){
_start:
{
lean_object* v_res_76_; 
v_res_76_ = lp_agiBlueprint_F4Grounding_Adaptive_update___redArg(v_inst_71_, v_f_72_, v_q_73_, v_v_74_, v_k_75_);
lean_dec(v_v_74_);
return v_res_76_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update(lean_object* v_00_u03b1_77_, lean_object* v_00_u03b2_78_, lean_object* v_inst_79_, lean_object* v_f_80_, lean_object* v_q_81_, lean_object* v_v_82_, lean_object* v_k_83_){
_start:
{
lean_object* v___x_84_; 
v___x_84_ = lp_agiBlueprint_F4Grounding_Adaptive_update___redArg(v_inst_79_, v_f_80_, v_q_81_, v_v_82_, v_k_83_);
return v___x_84_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___boxed(lean_object* v_00_u03b1_85_, lean_object* v_00_u03b2_86_, lean_object* v_inst_87_, lean_object* v_f_88_, lean_object* v_q_89_, lean_object* v_v_90_, lean_object* v_k_91_){
_start:
{
lean_object* v_res_92_; 
v_res_92_ = lp_agiBlueprint_F4Grounding_Adaptive_update(v_00_u03b1_85_, v_00_u03b2_86_, v_inst_87_, v_f_88_, v_q_89_, v_v_90_, v_k_91_);
lean_dec(v_v_90_);
return v_res_92_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_remaining(lean_object* v_a_93_){
_start:
{
if (lean_obj_tag(v_a_93_) == 0)
{
return v_a_93_;
}
else
{
lean_object* v_val_94_; lean_object* v___x_96_; uint8_t v_isShared_97_; uint8_t v_isSharedCheck_103_; 
v_val_94_ = lean_ctor_get(v_a_93_, 0);
v_isSharedCheck_103_ = !lean_is_exclusive(v_a_93_);
if (v_isSharedCheck_103_ == 0)
{
v___x_96_ = v_a_93_;
v_isShared_97_ = v_isSharedCheck_103_;
goto v_resetjp_95_;
}
else
{
lean_inc(v_val_94_);
lean_dec(v_a_93_);
v___x_96_ = lean_box(0);
v_isShared_97_ = v_isSharedCheck_103_;
goto v_resetjp_95_;
}
v_resetjp_95_:
{
lean_object* v___x_98_; lean_object* v___x_99_; lean_object* v___x_101_; 
v___x_98_ = lean_unsigned_to_nat(1u);
v___x_99_ = lean_nat_sub(v_val_94_, v___x_98_);
lean_dec(v_val_94_);
if (v_isShared_97_ == 0)
{
lean_ctor_set(v___x_96_, 0, v___x_99_);
v___x_101_ = v___x_96_;
goto v_reusejp_100_;
}
else
{
lean_object* v_reuseFailAlloc_102_; 
v_reuseFailAlloc_102_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_102_, 0, v___x_99_);
v___x_101_ = v_reuseFailAlloc_102_;
goto v_reusejp_100_;
}
v_reusejp_100_:
{
return v___x_101_;
}
}
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_Option_instBEq_beq___at___00F4Grounding_Adaptive_canErase_spec__0(lean_object* v_x_104_, lean_object* v_x_105_){
_start:
{
if (lean_obj_tag(v_x_104_) == 0)
{
if (lean_obj_tag(v_x_105_) == 0)
{
uint8_t v___x_106_; 
v___x_106_ = 1;
return v___x_106_;
}
else
{
uint8_t v___x_107_; 
v___x_107_ = 0;
return v___x_107_;
}
}
else
{
if (lean_obj_tag(v_x_105_) == 0)
{
uint8_t v___x_108_; 
v___x_108_ = 0;
return v___x_108_;
}
else
{
lean_object* v_val_109_; lean_object* v_val_110_; uint8_t v___x_111_; 
v_val_109_ = lean_ctor_get(v_x_104_, 0);
v_val_110_ = lean_ctor_get(v_x_105_, 0);
v___x_111_ = lean_nat_dec_eq(v_val_109_, v_val_110_);
return v___x_111_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Option_instBEq_beq___at___00F4Grounding_Adaptive_canErase_spec__0___boxed(lean_object* v_x_112_, lean_object* v_x_113_){
_start:
{
uint8_t v_res_114_; lean_object* v_r_115_; 
v_res_114_ = lp_agiBlueprint_Option_instBEq_beq___at___00F4Grounding_Adaptive_canErase_spec__0(v_x_112_, v_x_113_);
lean_dec(v_x_113_);
lean_dec(v_x_112_);
v_r_115_ = lean_box(v_res_114_);
return v_r_115_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_canErase(lean_object* v_k_118_){
_start:
{
lean_object* v___x_119_; uint8_t v___x_120_; 
v___x_119_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_Adaptive_canErase___closed__0));
v___x_120_ = lp_agiBlueprint_Option_instBEq_beq___at___00F4Grounding_Adaptive_canErase_spec__0(v_k_118_, v___x_119_);
if (v___x_120_ == 0)
{
uint8_t v___x_121_; 
v___x_121_ = 1;
return v___x_121_;
}
else
{
uint8_t v___x_122_; 
v___x_122_ = 0;
return v___x_122_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_canErase___boxed(lean_object* v_k_123_){
_start:
{
uint8_t v_res_124_; lean_object* v_r_125_; 
v_res_124_ = lp_agiBlueprint_F4Grounding_Adaptive_canErase(v_k_123_);
lean_dec(v_k_123_);
v_r_125_ = lean_box(v_res_124_);
return v_r_125_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_branches___lam__0(lean_object* v_val_126_){
_start:
{
lean_object* v___x_127_; 
v___x_127_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_127_, 0, v_val_126_);
return v___x_127_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_branches(lean_object* v_n_129_){
_start:
{
lean_object* v___f_130_; lean_object* v___x_131_; lean_object* v___x_132_; lean_object* v___x_133_; lean_object* v___x_134_; lean_object* v___x_135_; 
v___f_130_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_Adaptive_branches___closed__0));
v___x_131_ = lean_box(0);
v___x_132_ = lean_unsigned_to_nat(1u);
v___x_133_ = lean_nat_add(v_n_129_, v___x_132_);
v___x_134_ = l_List_ofFn___redArg(v___x_133_, v___f_130_);
v___x_135_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_135_, 0, v___x_131_);
lean_ctor_set(v___x_135_, 1, v___x_134_);
return v___x_135_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_branches___boxed(lean_object* v_n_136_){
_start:
{
lean_object* v_res_137_; 
v_res_137_ = lp_agiBlueprint_F4Grounding_Adaptive_branches(v_n_136_);
lean_dec(v_n_136_);
return v_res_137_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg___lam__0___boxed(lean_object* v_next_138_, lean_object* v_queryPrice_139_, lean_object* v_q_140_, lean_object* v_x_141_, lean_object* v_x_142_, lean_object* v_m_143_, lean_object* v_inst_144_, lean_object* v_p_145_, lean_object* v_r_146_){
_start:
{
uint8_t v_res_147_; lean_object* v_r_148_; 
v_res_147_ = lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg___lam__0(v_next_138_, v_queryPrice_139_, v_q_140_, v_x_141_, v_x_142_, v_m_143_, v_inst_144_, v_p_145_, v_r_146_);
lean_dec(v_x_142_);
lean_dec(v_x_141_);
v_r_148_ = lean_box(v_res_147_);
return v_r_148_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg(lean_object* v_m_149_, lean_object* v_inst_150_, lean_object* v_p_151_, lean_object* v_x_152_, lean_object* v_x_153_, lean_object* v_x_154_){
_start:
{
if (lean_obj_tag(v_x_152_) == 0)
{
lean_object* v_a_155_; lean_object* v___f_156_; lean_object* v___x_157_; uint8_t v___x_158_; 
lean_dec(v_x_154_);
lean_dec(v_x_153_);
lean_dec_ref(v_p_151_);
v_a_155_ = lean_ctor_get(v_x_152_, 0);
lean_inc(v_a_155_);
lean_dec_ref_known(v_x_152_, 1);
v___f_156_ = lean_alloc_closure((void*)(l_instBEqOfDecidableEq___redArg___lam__0___boxed), 3, 1);
lean_closure_set(v___f_156_, 0, v_inst_150_);
v___x_157_ = lp_agiBlueprint_F4Grounding_actions___redArg(v_m_149_);
lean_dec_ref(v_m_149_);
v___x_158_ = l_List_elem___redArg(v___f_156_, v_a_155_, v___x_157_);
return v___x_158_;
}
else
{
lean_object* v_q_159_; lean_object* v_next_160_; lean_object* v_queryCount_161_; lean_object* v_queryPrice_162_; lean_object* v_replyCount_163_; lean_object* v___f_164_; uint8_t v___y_166_; lean_object* v___x_171_; lean_object* v___f_172_; lean_object* v___x_173_; uint8_t v___x_174_; 
v_q_159_ = lean_ctor_get(v_x_152_, 0);
lean_inc_n(v_q_159_, 3);
v_next_160_ = lean_ctor_get(v_x_152_, 1);
lean_inc_ref(v_next_160_);
lean_dec_ref_known(v_x_152_, 2);
v_queryCount_161_ = lean_ctor_get(v_m_149_, 5);
v_queryPrice_162_ = lean_ctor_get(v_m_149_, 6);
lean_inc_ref_n(v_queryPrice_162_, 2);
v_replyCount_163_ = lean_ctor_get(v_m_149_, 7);
lean_inc(v_replyCount_163_);
lean_inc_ref(v_p_151_);
lean_inc_ref(v_m_149_);
lean_inc(v_x_154_);
lean_inc(v_x_153_);
v___f_164_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg___lam__0___boxed), 9, 8);
lean_closure_set(v___f_164_, 0, v_next_160_);
lean_closure_set(v___f_164_, 1, v_queryPrice_162_);
lean_closure_set(v___f_164_, 2, v_q_159_);
lean_closure_set(v___f_164_, 3, v_x_153_);
lean_closure_set(v___f_164_, 4, v_x_154_);
lean_closure_set(v___f_164_, 5, v_m_149_);
lean_closure_set(v___f_164_, 6, v_inst_150_);
lean_closure_set(v___f_164_, 7, v_p_151_);
lean_inc(v_queryCount_161_);
v___x_171_ = lean_alloc_closure((void*)(l_instDecidableEqFin___boxed), 3, 1);
lean_closure_set(v___x_171_, 0, v_queryCount_161_);
v___f_172_ = lean_alloc_closure((void*)(l_instBEqOfDecidableEq___redArg___lam__0___boxed), 3, 1);
lean_closure_set(v___f_172_, 0, v___x_171_);
v___x_173_ = lp_agiBlueprint_F4Grounding_legalQueries___redArg(v_m_149_, v_p_151_);
lean_dec_ref(v_p_151_);
v___x_174_ = l_List_elem___redArg(v___f_172_, v_q_159_, v___x_173_);
if (v___x_174_ == 0)
{
lean_dec_ref(v_queryPrice_162_);
lean_dec(v_q_159_);
lean_dec(v_x_153_);
v___y_166_ = v___x_174_;
goto v___jp_165_;
}
else
{
lean_object* v___x_175_; uint8_t v___x_176_; 
v___x_175_ = lean_apply_1(v_queryPrice_162_, v_q_159_);
v___x_176_ = lean_nat_dec_le(v___x_175_, v_x_153_);
lean_dec(v_x_153_);
lean_dec(v___x_175_);
v___y_166_ = v___x_176_;
goto v___jp_165_;
}
v___jp_165_:
{
if (v___y_166_ == 0)
{
lean_dec_ref(v___f_164_);
lean_dec(v_replyCount_163_);
lean_dec(v_x_154_);
return v___y_166_;
}
else
{
lean_object* v___x_167_; uint8_t v___x_168_; 
v___x_167_ = lean_unsigned_to_nat(0u);
v___x_168_ = lean_nat_dec_lt(v___x_167_, v_x_154_);
lean_dec(v_x_154_);
if (v___x_168_ == 0)
{
lean_dec_ref(v___f_164_);
lean_dec(v_replyCount_163_);
return v___x_168_;
}
else
{
lean_object* v___x_169_; uint8_t v___x_170_; 
v___x_169_ = lp_agiBlueprint_F4Grounding_Adaptive_branches(v_replyCount_163_);
lean_dec(v_replyCount_163_);
v___x_170_ = l_List_all___redArg(v___x_169_, v___f_164_);
return v___x_170_;
}
}
}
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg___lam__0(lean_object* v_next_177_, lean_object* v_queryPrice_178_, lean_object* v_q_179_, lean_object* v_x_180_, lean_object* v_x_181_, lean_object* v_m_182_, lean_object* v_inst_183_, lean_object* v_p_184_, lean_object* v_r_185_){
_start:
{
lean_object* v___x_186_; lean_object* v___x_187_; lean_object* v___x_188_; lean_object* v___x_189_; lean_object* v___x_190_; uint8_t v___x_191_; 
v___x_186_ = lean_apply_1(v_next_177_, v_r_185_);
v___x_187_ = lean_apply_1(v_queryPrice_178_, v_q_179_);
v___x_188_ = lean_nat_sub(v_x_180_, v___x_187_);
lean_dec(v___x_187_);
v___x_189_ = lean_unsigned_to_nat(1u);
v___x_190_ = lean_nat_sub(v_x_181_, v___x_189_);
v___x_191_ = lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg(v_m_182_, v_inst_183_, v_p_184_, v___x_186_, v___x_188_, v___x_190_);
return v___x_191_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg___boxed(lean_object* v_m_192_, lean_object* v_inst_193_, lean_object* v_p_194_, lean_object* v_x_195_, lean_object* v_x_196_, lean_object* v_x_197_){
_start:
{
uint8_t v_res_198_; lean_object* v_r_199_; 
v_res_198_ = lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg(v_m_192_, v_inst_193_, v_p_194_, v_x_195_, v_x_196_, v_x_197_);
v_r_199_ = lean_box(v_res_198_);
return v_r_199_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_safe(lean_object* v_W_200_, lean_object* v_A_201_, lean_object* v_S_202_, lean_object* v_G_203_, lean_object* v_m_204_, lean_object* v_inst_205_, lean_object* v_p_206_, lean_object* v_x_207_, lean_object* v_x_208_, lean_object* v_x_209_){
_start:
{
uint8_t v___x_210_; 
v___x_210_ = lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg(v_m_204_, v_inst_205_, v_p_206_, v_x_207_, v_x_208_, v_x_209_);
return v___x_210_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_safe___boxed(lean_object* v_W_211_, lean_object* v_A_212_, lean_object* v_S_213_, lean_object* v_G_214_, lean_object* v_m_215_, lean_object* v_inst_216_, lean_object* v_p_217_, lean_object* v_x_218_, lean_object* v_x_219_, lean_object* v_x_220_){
_start:
{
uint8_t v_res_221_; lean_object* v_r_222_; 
v_res_221_ = lp_agiBlueprint_F4Grounding_Adaptive_safe(v_W_211_, v_A_212_, v_S_213_, v_G_214_, v_m_215_, v_inst_216_, v_p_217_, v_x_218_, v_x_219_, v_x_220_);
v_r_222_ = lean_box(v_res_221_);
return v_r_222_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___redArg(lean_object* v_f_223_, lean_object* v_q_224_, lean_object* v_v_225_, lean_object* v_k_226_){
_start:
{
uint8_t v___x_227_; 
v___x_227_ = lean_nat_dec_eq(v_k_226_, v_q_224_);
if (v___x_227_ == 0)
{
lean_object* v___x_228_; 
v___x_228_ = lean_apply_1(v_f_223_, v_k_226_);
return v___x_228_;
}
else
{
lean_dec(v_k_226_);
lean_dec(v_f_223_);
lean_inc(v_v_225_);
return v_v_225_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___redArg___boxed(lean_object* v_f_229_, lean_object* v_q_230_, lean_object* v_v_231_, lean_object* v_k_232_){
_start:
{
lean_object* v_res_233_; 
v_res_233_ = lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___redArg(v_f_229_, v_q_230_, v_v_231_, v_k_232_);
lean_dec(v_v_231_);
lean_dec(v_q_230_);
return v_res_233_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0(lean_object* v___x_234_, lean_object* v_00_u03b2_235_, lean_object* v_f_236_, lean_object* v_q_237_, lean_object* v_v_238_, lean_object* v_k_239_){
_start:
{
lean_object* v___x_240_; 
v___x_240_ = lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___redArg(v_f_236_, v_q_237_, v_v_238_, v_k_239_);
return v___x_240_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___boxed(lean_object* v___x_241_, lean_object* v_00_u03b2_242_, lean_object* v_f_243_, lean_object* v_q_244_, lean_object* v_v_245_, lean_object* v_k_246_){
_start:
{
lean_object* v_res_247_; 
v_res_247_ = lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0(v___x_241_, v_00_u03b2_242_, v_f_243_, v_q_244_, v_v_245_, v_k_246_);
lean_dec(v_v_245_);
lean_dec(v_q_244_);
lean_dec(v___x_241_);
return v_res_247_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg___lam__0(lean_object* v_x_248_, lean_object* v_q_249_, lean_object* v___x_250_, lean_object* v___y_251_){
_start:
{
lean_object* v___x_252_; 
v___x_252_ = lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___redArg(v_x_248_, v_q_249_, v___x_250_, v___y_251_);
return v___x_252_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg___lam__0___boxed(lean_object* v_x_253_, lean_object* v_q_254_, lean_object* v___x_255_, lean_object* v___y_256_){
_start:
{
lean_object* v_res_257_; 
v_res_257_ = lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg___lam__0(v_x_253_, v_q_254_, v___x_255_, v___y_256_);
lean_dec(v___x_255_);
lean_dec(v_q_254_);
return v_res_257_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg(lean_object* v_m_258_, lean_object* v_p_259_, lean_object* v_w_260_, lean_object* v_x_261_, lean_object* v_x_262_){
_start:
{
if (lean_obj_tag(v_x_261_) == 0)
{
lean_object* v_a_263_; lean_object* v_regret_264_; lean_object* v_goal_265_; lean_object* v___x_266_; 
lean_dec_ref(v_x_262_);
v_a_263_ = lean_ctor_get(v_x_261_, 0);
lean_inc(v_a_263_);
lean_dec_ref_known(v_x_261_, 1);
v_regret_264_ = lean_ctor_get(v_m_258_, 4);
lean_inc_ref(v_regret_264_);
lean_dec_ref(v_m_258_);
v_goal_265_ = lean_ctor_get(v_p_259_, 1);
lean_inc(v_goal_265_);
lean_dec_ref(v_p_259_);
v___x_266_ = lean_apply_3(v_regret_264_, v_w_260_, v_goal_265_, v_a_263_);
return v___x_266_;
}
else
{
lean_object* v_q_267_; lean_object* v_next_268_; lean_object* v_queryPrice_269_; lean_object* v_reply_270_; lean_object* v___x_271_; lean_object* v___x_272_; lean_object* v___x_273_; lean_object* v___x_274_; lean_object* v___f_275_; lean_object* v_delivered_276_; lean_object* v___x_277_; lean_object* v___x_278_; uint8_t v___x_279_; 
v_q_267_ = lean_ctor_get(v_x_261_, 0);
lean_inc_n(v_q_267_, 5);
v_next_268_ = lean_ctor_get(v_x_261_, 1);
lean_inc_ref_n(v_next_268_, 2);
lean_dec_ref_known(v_x_261_, 2);
v_queryPrice_269_ = lean_ctor_get(v_m_258_, 6);
v_reply_270_ = lean_ctor_get(v_m_258_, 8);
lean_inc_ref(v_reply_270_);
lean_inc_n(v_w_260_, 2);
v___x_271_ = lean_apply_2(v_reply_270_, v_w_260_, v_q_267_);
v___x_272_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_272_, 0, v___x_271_);
v___x_273_ = lean_apply_1(v_next_268_, v___x_272_);
v___x_274_ = lean_box(0);
lean_inc_ref_n(v_x_262_, 2);
v___f_275_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg___lam__0___boxed), 4, 3);
lean_closure_set(v___f_275_, 0, v_x_262_);
lean_closure_set(v___f_275_, 1, v_q_267_);
lean_closure_set(v___f_275_, 2, v___x_274_);
lean_inc_ref(v_p_259_);
lean_inc_ref(v_m_258_);
v_delivered_276_ = lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg(v_m_258_, v_p_259_, v_w_260_, v___x_273_, v___f_275_);
lean_inc_ref(v_queryPrice_269_);
v___x_277_ = lean_apply_1(v_queryPrice_269_, v_q_267_);
v___x_278_ = lean_apply_1(v_x_262_, v_q_267_);
v___x_279_ = lp_agiBlueprint_F4Grounding_Adaptive_canErase(v___x_278_);
if (v___x_279_ == 0)
{
lean_object* v___x_280_; 
lean_dec(v___x_278_);
lean_dec_ref(v_next_268_);
lean_dec(v_q_267_);
lean_dec_ref(v_x_262_);
lean_dec(v_w_260_);
lean_dec_ref(v_p_259_);
lean_dec_ref(v_m_258_);
v___x_280_ = lean_nat_add(v___x_277_, v_delivered_276_);
lean_dec(v_delivered_276_);
lean_dec(v___x_277_);
return v___x_280_;
}
else
{
lean_object* v___x_281_; lean_object* v___x_282_; lean_object* v___f_283_; lean_object* v___x_284_; uint8_t v___x_285_; 
v___x_281_ = lean_apply_1(v_next_268_, v___x_274_);
v___x_282_ = lp_agiBlueprint_F4Grounding_Adaptive_remaining(v___x_278_);
v___f_283_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg___lam__0___boxed), 4, 3);
lean_closure_set(v___f_283_, 0, v_x_262_);
lean_closure_set(v___f_283_, 1, v_q_267_);
lean_closure_set(v___f_283_, 2, v___x_282_);
v___x_284_ = lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg(v_m_258_, v_p_259_, v_w_260_, v___x_281_, v___f_283_);
v___x_285_ = lean_nat_dec_le(v_delivered_276_, v___x_284_);
if (v___x_285_ == 0)
{
lean_object* v___x_286_; 
lean_dec(v___x_284_);
v___x_286_ = lean_nat_add(v___x_277_, v_delivered_276_);
lean_dec(v_delivered_276_);
lean_dec(v___x_277_);
return v___x_286_;
}
else
{
lean_object* v___x_287_; 
lean_dec(v_delivered_276_);
v___x_287_ = lean_nat_add(v___x_277_, v___x_284_);
lean_dec(v___x_284_);
lean_dec(v___x_277_);
return v___x_287_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_worldCost(lean_object* v_W_288_, lean_object* v_A_289_, lean_object* v_S_290_, lean_object* v_G_291_, lean_object* v_m_292_, lean_object* v_p_293_, lean_object* v_w_294_, lean_object* v_x_295_, lean_object* v_x_296_){
_start:
{
lean_object* v___x_297_; 
v___x_297_ = lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg(v_m_292_, v_p_293_, v_w_294_, v_x_295_, v_x_296_);
return v___x_297_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__0(lean_object* v_p_298_, lean_object* v_x_299_){
_start:
{
lean_object* v_eraseCap_300_; lean_object* v___x_301_; 
v_eraseCap_300_ = lean_ctor_get(v_p_298_, 4);
lean_inc(v_eraseCap_300_);
v___x_301_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_301_, 0, v_eraseCap_300_);
return v___x_301_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__0___boxed(lean_object* v_p_302_, lean_object* v_x_303_){
_start:
{
lean_object* v_res_304_; 
v_res_304_ = lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__0(v_p_302_, v_x_303_);
lean_dec(v_x_303_);
lean_dec_ref(v_p_302_);
return v_res_304_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__1(lean_object* v_m_305_, lean_object* v_p_306_, lean_object* v_t_307_, lean_object* v___f_308_, lean_object* v_n_309_, lean_object* v_w_310_){
_start:
{
lean_object* v___x_311_; uint8_t v___x_312_; 
v___x_311_ = lp_agiBlueprint_F4Grounding_Adaptive_worldCost___redArg(v_m_305_, v_p_306_, v_w_310_, v_t_307_, v___f_308_);
v___x_312_ = lean_nat_dec_le(v_n_309_, v___x_311_);
if (v___x_312_ == 0)
{
lean_dec(v___x_311_);
lean_inc(v_n_309_);
return v_n_309_;
}
else
{
return v___x_311_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__1___boxed(lean_object* v_m_313_, lean_object* v_p_314_, lean_object* v_t_315_, lean_object* v___f_316_, lean_object* v_n_317_, lean_object* v_w_318_){
_start:
{
lean_object* v_res_319_; 
v_res_319_ = lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__1(v_m_313_, v_p_314_, v_t_315_, v___f_316_, v_n_317_, v_w_318_);
lean_dec(v_n_317_);
return v_res_319_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg(lean_object* v_m_320_, lean_object* v_inst_321_, lean_object* v_p_322_, lean_object* v_t_323_){
_start:
{
lean_object* v___f_324_; lean_object* v___f_325_; lean_object* v___x_326_; lean_object* v___x_327_; lean_object* v___x_328_; 
lean_inc_ref_n(v_p_322_, 2);
v___f_324_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__0___boxed), 2, 1);
lean_closure_set(v___f_324_, 0, v_p_322_);
lean_inc_ref(v_m_320_);
v___f_325_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg___lam__1___boxed), 6, 4);
lean_closure_set(v___f_325_, 0, v_m_320_);
lean_closure_set(v___f_325_, 1, v_p_322_);
lean_closure_set(v___f_325_, 2, v_t_323_);
lean_closure_set(v___f_325_, 3, v___f_324_);
v___x_326_ = lean_unsigned_to_nat(0u);
v___x_327_ = lp_agiBlueprint_F4Grounding_candidates___redArg(v_inst_321_, v_m_320_, v_p_322_);
v___x_328_ = l_List_foldl___redArg(v___f_325_, v___x_326_, v___x_327_);
return v___x_328_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_treeRisk(lean_object* v_W_329_, lean_object* v_A_330_, lean_object* v_S_331_, lean_object* v_G_332_, lean_object* v_m_333_, lean_object* v_inst_334_, lean_object* v_p_335_, lean_object* v_t_336_){
_start:
{
lean_object* v___x_337_; 
v___x_337_ = lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg(v_m_333_, v_inst_334_, v_p_335_, v_t_336_);
return v___x_337_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_accepted___redArg(lean_object* v_m_338_, lean_object* v_inst_339_, lean_object* v_inst_340_, lean_object* v_p_341_, lean_object* v_budget_342_, lean_object* v_t_343_){
_start:
{
lean_object* v_eraseCap_344_; lean_object* v___x_345_; lean_object* v___x_346_; uint8_t v___x_347_; 
v_eraseCap_344_ = lean_ctor_get(v_p_341_, 4);
v___x_345_ = lean_unsigned_to_nat(1u);
v___x_346_ = lean_nat_add(v_eraseCap_344_, v___x_345_);
lean_inc(v_budget_342_);
lean_inc_ref(v_t_343_);
lean_inc_ref(v_p_341_);
lean_inc_ref(v_m_338_);
v___x_347_ = lp_agiBlueprint_F4Grounding_Adaptive_safe___redArg(v_m_338_, v_inst_340_, v_p_341_, v_t_343_, v_budget_342_, v___x_346_);
if (v___x_347_ == 0)
{
lean_dec_ref(v_t_343_);
lean_dec(v_budget_342_);
lean_dec_ref(v_p_341_);
lean_dec_ref(v_inst_339_);
lean_dec_ref(v_m_338_);
return v___x_347_;
}
else
{
lean_object* v___x_348_; lean_object* v___x_349_; lean_object* v___x_350_; uint8_t v___x_351_; 
lean_inc_ref_n(v_p_341_, 2);
lean_inc_ref_n(v_inst_339_, 2);
lean_inc_ref_n(v_m_338_, 2);
v___x_348_ = lp_agiBlueprint_F4Grounding_Adaptive_treeRisk___redArg(v_m_338_, v_inst_339_, v_p_341_, v_t_343_);
v___x_349_ = lp_agiBlueprint_F4Grounding_choose___redArg(v_inst_339_, v_m_338_, v_p_341_, v_budget_342_);
lean_dec(v_budget_342_);
v___x_350_ = lp_agiBlueprint_F4Grounding_offerRisk___redArg(v_inst_339_, v_m_338_, v_p_341_, v___x_349_);
v___x_351_ = lean_nat_dec_le(v___x_348_, v___x_350_);
lean_dec(v___x_350_);
lean_dec(v___x_348_);
return v___x_351_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_accepted___redArg___boxed(lean_object* v_m_352_, lean_object* v_inst_353_, lean_object* v_inst_354_, lean_object* v_p_355_, lean_object* v_budget_356_, lean_object* v_t_357_){
_start:
{
uint8_t v_res_358_; lean_object* v_r_359_; 
v_res_358_ = lp_agiBlueprint_F4Grounding_Adaptive_accepted___redArg(v_m_352_, v_inst_353_, v_inst_354_, v_p_355_, v_budget_356_, v_t_357_);
v_r_359_ = lean_box(v_res_358_);
return v_r_359_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F4Grounding_Adaptive_accepted(lean_object* v_W_360_, lean_object* v_A_361_, lean_object* v_S_362_, lean_object* v_G_363_, lean_object* v_m_364_, lean_object* v_inst_365_, lean_object* v_inst_366_, lean_object* v_p_367_, lean_object* v_budget_368_, lean_object* v_t_369_){
_start:
{
uint8_t v___x_370_; 
v___x_370_ = lp_agiBlueprint_F4Grounding_Adaptive_accepted___redArg(v_m_364_, v_inst_365_, v_inst_366_, v_p_367_, v_budget_368_, v_t_369_);
return v___x_370_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_accepted___boxed(lean_object* v_W_371_, lean_object* v_A_372_, lean_object* v_S_373_, lean_object* v_G_374_, lean_object* v_m_375_, lean_object* v_inst_376_, lean_object* v_inst_377_, lean_object* v_p_378_, lean_object* v_budget_379_, lean_object* v_t_380_){
_start:
{
uint8_t v_res_381_; lean_object* v_r_382_; 
v_res_381_ = lp_agiBlueprint_F4Grounding_Adaptive_accepted(v_W_371_, v_A_372_, v_S_373_, v_G_374_, v_m_375_, v_inst_376_, v_inst_377_, v_p_378_, v_budget_379_, v_t_380_);
v_r_382_ = lean_box(v_res_381_);
return v_r_382_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_observed___redArg(lean_object* v_tape_383_, lean_object* v_q_384_){
_start:
{
lean_object* v___x_385_; lean_object* v_fst_386_; 
v___x_385_ = lean_apply_1(v_tape_383_, v_q_384_);
v_fst_386_ = lean_ctor_get(v___x_385_, 0);
lean_inc(v_fst_386_);
if (lean_obj_tag(v_fst_386_) == 0)
{
lean_object* v___x_387_; 
lean_dec_ref(v___x_385_);
v___x_387_ = lean_box(0);
return v___x_387_;
}
else
{
lean_object* v_head_388_; uint8_t v___x_389_; 
v_head_388_ = lean_ctor_get(v_fst_386_, 0);
lean_inc(v_head_388_);
lean_dec_ref_known(v_fst_386_, 2);
v___x_389_ = lean_unbox(v_head_388_);
lean_dec(v_head_388_);
if (v___x_389_ == 0)
{
lean_object* v___x_390_; 
lean_dec_ref(v___x_385_);
v___x_390_ = lean_box(0);
return v___x_390_;
}
else
{
lean_object* v_snd_391_; lean_object* v___x_392_; 
v_snd_391_ = lean_ctor_get(v___x_385_, 1);
lean_inc(v_snd_391_);
lean_dec_ref(v___x_385_);
v___x_392_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_392_, 0, v_snd_391_);
return v___x_392_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_observed(lean_object* v_W_393_, lean_object* v_A_394_, lean_object* v_S_395_, lean_object* v_G_396_, lean_object* v_m_397_, lean_object* v_tape_398_, lean_object* v_q_399_){
_start:
{
lean_object* v___x_400_; 
v___x_400_ = lp_agiBlueprint_F4Grounding_Adaptive_observed___redArg(v_tape_398_, v_q_399_);
return v___x_400_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_observed___boxed(lean_object* v_W_401_, lean_object* v_A_402_, lean_object* v_S_403_, lean_object* v_G_404_, lean_object* v_m_405_, lean_object* v_tape_406_, lean_object* v_q_407_){
_start:
{
lean_object* v_res_408_; 
v_res_408_ = lp_agiBlueprint_F4Grounding_Adaptive_observed(v_W_401_, v_A_402_, v_S_403_, v_G_404_, v_m_405_, v_tape_406_, v_q_407_);
lean_dec_ref(v_m_405_);
return v_res_408_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_consume___redArg(lean_object* v_tape_409_, lean_object* v_q_410_, lean_object* v_a_411_){
_start:
{
lean_object* v___x_412_; lean_object* v_fst_413_; lean_object* v_snd_414_; lean_object* v___x_416_; uint8_t v_isShared_417_; uint8_t v_isSharedCheck_425_; 
lean_inc_ref(v_tape_409_);
lean_inc(v_q_410_);
v___x_412_ = lean_apply_1(v_tape_409_, v_q_410_);
v_fst_413_ = lean_ctor_get(v___x_412_, 0);
v_snd_414_ = lean_ctor_get(v___x_412_, 1);
v_isSharedCheck_425_ = !lean_is_exclusive(v___x_412_);
if (v_isSharedCheck_425_ == 0)
{
v___x_416_ = v___x_412_;
v_isShared_417_ = v_isSharedCheck_425_;
goto v_resetjp_415_;
}
else
{
lean_inc(v_snd_414_);
lean_inc(v_fst_413_);
lean_dec(v___x_412_);
v___x_416_ = lean_box(0);
v_isShared_417_ = v_isSharedCheck_425_;
goto v_resetjp_415_;
}
v_resetjp_415_:
{
lean_object* v___y_419_; 
if (lean_obj_tag(v_fst_413_) == 0)
{
v___y_419_ = v_fst_413_;
goto v___jp_418_;
}
else
{
lean_object* v_tail_424_; 
v_tail_424_ = lean_ctor_get(v_fst_413_, 1);
lean_inc(v_tail_424_);
lean_dec_ref_known(v_fst_413_, 2);
v___y_419_ = v_tail_424_;
goto v___jp_418_;
}
v___jp_418_:
{
lean_object* v___x_421_; 
if (v_isShared_417_ == 0)
{
lean_ctor_set(v___x_416_, 0, v___y_419_);
v___x_421_ = v___x_416_;
goto v_reusejp_420_;
}
else
{
lean_object* v_reuseFailAlloc_423_; 
v_reuseFailAlloc_423_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_423_, 0, v___y_419_);
lean_ctor_set(v_reuseFailAlloc_423_, 1, v_snd_414_);
v___x_421_ = v_reuseFailAlloc_423_;
goto v_reusejp_420_;
}
v_reusejp_420_:
{
lean_object* v___x_422_; 
v___x_422_ = lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___redArg(v_tape_409_, v_q_410_, v___x_421_, v_a_411_);
lean_dec_ref(v___x_421_);
lean_dec(v_q_410_);
return v___x_422_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_consume(lean_object* v_W_426_, lean_object* v_A_427_, lean_object* v_S_428_, lean_object* v_G_429_, lean_object* v_m_430_, lean_object* v_tape_431_, lean_object* v_q_432_, lean_object* v_a_433_){
_start:
{
lean_object* v___x_434_; 
v___x_434_ = lp_agiBlueprint_F4Grounding_Adaptive_consume___redArg(v_tape_431_, v_q_432_, v_a_433_);
return v___x_434_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_consume___boxed(lean_object* v_W_435_, lean_object* v_A_436_, lean_object* v_S_437_, lean_object* v_G_438_, lean_object* v_m_439_, lean_object* v_tape_440_, lean_object* v_q_441_, lean_object* v_a_442_){
_start:
{
lean_object* v_res_443_; 
v_res_443_ = lp_agiBlueprint_F4Grounding_Adaptive_consume(v_W_435_, v_A_436_, v_S_437_, v_G_438_, v_m_439_, v_tape_440_, v_q_441_, v_a_442_);
lean_dec_ref(v_m_439_);
return v_res_443_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_charge___redArg(lean_object* v_m_444_, lean_object* v_q_445_, lean_object* v_flags_446_, lean_object* v_s_447_){
_start:
{
lean_object* v_action_448_; lean_object* v_attempts_449_; lean_object* v_spend_450_; lean_object* v___x_452_; uint8_t v_isShared_453_; uint8_t v_isSharedCheck_470_; 
v_action_448_ = lean_ctor_get(v_s_447_, 0);
v_attempts_449_ = lean_ctor_get(v_s_447_, 1);
v_spend_450_ = lean_ctor_get(v_s_447_, 2);
v_isSharedCheck_470_ = !lean_is_exclusive(v_s_447_);
if (v_isSharedCheck_470_ == 0)
{
v___x_452_ = v_s_447_;
v_isShared_453_ = v_isSharedCheck_470_;
goto v_resetjp_451_;
}
else
{
lean_inc(v_spend_450_);
lean_inc(v_attempts_449_);
lean_inc(v_action_448_);
lean_dec(v_s_447_);
v___x_452_ = lean_box(0);
v_isShared_453_ = v_isSharedCheck_470_;
goto v_resetjp_451_;
}
v_resetjp_451_:
{
lean_object* v___y_455_; lean_object* v___y_456_; uint8_t v___x_461_; lean_object* v___y_463_; 
v___x_461_ = l_List_isEmpty___redArg(v_flags_446_);
if (v___x_461_ == 0)
{
lean_object* v___x_468_; 
v___x_468_ = lean_unsigned_to_nat(1u);
v___y_463_ = v___x_468_;
goto v___jp_462_;
}
else
{
lean_object* v___x_469_; 
v___x_469_ = lean_unsigned_to_nat(0u);
v___y_463_ = v___x_469_;
goto v___jp_462_;
}
v___jp_454_:
{
lean_object* v___x_457_; lean_object* v___x_459_; 
v___x_457_ = lean_nat_add(v___y_456_, v_spend_450_);
lean_dec(v_spend_450_);
lean_dec(v___y_456_);
if (v_isShared_453_ == 0)
{
lean_ctor_set(v___x_452_, 2, v___x_457_);
lean_ctor_set(v___x_452_, 1, v___y_455_);
v___x_459_ = v___x_452_;
goto v_reusejp_458_;
}
else
{
lean_object* v_reuseFailAlloc_460_; 
v_reuseFailAlloc_460_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_460_, 0, v_action_448_);
lean_ctor_set(v_reuseFailAlloc_460_, 1, v___y_455_);
lean_ctor_set(v_reuseFailAlloc_460_, 2, v___x_457_);
v___x_459_ = v_reuseFailAlloc_460_;
goto v_reusejp_458_;
}
v_reusejp_458_:
{
return v___x_459_;
}
}
v___jp_462_:
{
lean_object* v___x_464_; 
v___x_464_ = lean_nat_add(v___y_463_, v_attempts_449_);
lean_dec(v_attempts_449_);
if (v___x_461_ == 0)
{
lean_object* v_queryPrice_465_; lean_object* v___x_466_; 
v_queryPrice_465_ = lean_ctor_get(v_m_444_, 6);
lean_inc_ref(v_queryPrice_465_);
lean_dec_ref(v_m_444_);
v___x_466_ = lean_apply_1(v_queryPrice_465_, v_q_445_);
v___y_455_ = v___x_464_;
v___y_456_ = v___x_466_;
goto v___jp_454_;
}
else
{
lean_object* v___x_467_; 
lean_dec(v_q_445_);
lean_dec_ref(v_m_444_);
v___x_467_ = lean_unsigned_to_nat(0u);
v___y_455_ = v___x_464_;
v___y_456_ = v___x_467_;
goto v___jp_454_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_charge___redArg___boxed(lean_object* v_m_471_, lean_object* v_q_472_, lean_object* v_flags_473_, lean_object* v_s_474_){
_start:
{
lean_object* v_res_475_; 
v_res_475_ = lp_agiBlueprint_F4Grounding_Adaptive_charge___redArg(v_m_471_, v_q_472_, v_flags_473_, v_s_474_);
lean_dec(v_flags_473_);
return v_res_475_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_charge(lean_object* v_W_476_, lean_object* v_A_477_, lean_object* v_S_478_, lean_object* v_G_479_, lean_object* v_m_480_, lean_object* v_q_481_, lean_object* v_flags_482_, lean_object* v_s_483_){
_start:
{
lean_object* v___x_484_; 
v___x_484_ = lp_agiBlueprint_F4Grounding_Adaptive_charge___redArg(v_m_480_, v_q_481_, v_flags_482_, v_s_483_);
return v___x_484_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_charge___boxed(lean_object* v_W_485_, lean_object* v_A_486_, lean_object* v_S_487_, lean_object* v_G_488_, lean_object* v_m_489_, lean_object* v_q_490_, lean_object* v_flags_491_, lean_object* v_s_492_){
_start:
{
lean_object* v_res_493_; 
v_res_493_ = lp_agiBlueprint_F4Grounding_Adaptive_charge(v_W_485_, v_A_486_, v_S_487_, v_G_488_, v_m_489_, v_q_490_, v_flags_491_, v_s_492_);
lean_dec(v_flags_491_);
return v_res_493_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_execute___redArg(lean_object* v_m_494_, lean_object* v_x_495_, lean_object* v_x_496_){
_start:
{
if (lean_obj_tag(v_x_495_) == 0)
{
lean_object* v_a_497_; lean_object* v___x_498_; lean_object* v___x_499_; 
lean_dec_ref(v_x_496_);
lean_dec_ref(v_m_494_);
v_a_497_ = lean_ctor_get(v_x_495_, 0);
lean_inc(v_a_497_);
lean_dec_ref_known(v_x_495_, 1);
v___x_498_ = lean_unsigned_to_nat(0u);
v___x_499_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_499_, 0, v_a_497_);
lean_ctor_set(v___x_499_, 1, v___x_498_);
lean_ctor_set(v___x_499_, 2, v___x_498_);
return v___x_499_;
}
else
{
lean_object* v_q_500_; lean_object* v_next_501_; lean_object* v___x_502_; lean_object* v_fst_503_; lean_object* v___x_504_; lean_object* v___x_505_; lean_object* v___x_506_; lean_object* v___x_507_; lean_object* v___x_508_; 
v_q_500_ = lean_ctor_get(v_x_495_, 0);
lean_inc_n(v_q_500_, 4);
v_next_501_ = lean_ctor_get(v_x_495_, 1);
lean_inc_ref(v_next_501_);
lean_dec_ref_known(v_x_495_, 2);
lean_inc_ref_n(v_x_496_, 2);
v___x_502_ = lean_apply_1(v_x_496_, v_q_500_);
v_fst_503_ = lean_ctor_get(v___x_502_, 0);
lean_inc(v_fst_503_);
lean_dec_ref(v___x_502_);
v___x_504_ = lp_agiBlueprint_F4Grounding_Adaptive_observed___redArg(v_x_496_, v_q_500_);
v___x_505_ = lean_apply_1(v_next_501_, v___x_504_);
lean_inc_ref_n(v_m_494_, 2);
v___x_506_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_consume___boxed), 8, 7);
lean_closure_set(v___x_506_, 0, lean_box(0));
lean_closure_set(v___x_506_, 1, lean_box(0));
lean_closure_set(v___x_506_, 2, lean_box(0));
lean_closure_set(v___x_506_, 3, lean_box(0));
lean_closure_set(v___x_506_, 4, v_m_494_);
lean_closure_set(v___x_506_, 5, v_x_496_);
lean_closure_set(v___x_506_, 6, v_q_500_);
v___x_507_ = lp_agiBlueprint_F4Grounding_Adaptive_execute___redArg(v_m_494_, v___x_505_, v___x_506_);
v___x_508_ = lp_agiBlueprint_F4Grounding_Adaptive_charge___redArg(v_m_494_, v_q_500_, v_fst_503_, v___x_507_);
lean_dec(v_fst_503_);
return v___x_508_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_execute(lean_object* v_W_509_, lean_object* v_A_510_, lean_object* v_S_511_, lean_object* v_G_512_, lean_object* v_m_513_, lean_object* v_x_514_, lean_object* v_x_515_){
_start:
{
lean_object* v___x_516_; 
v___x_516_ = lp_agiBlueprint_F4Grounding_Adaptive_execute___redArg(v_m_513_, v_x_514_, v_x_515_);
return v___x_516_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(lean_object* v_m_517_, lean_object* v_x_518_, lean_object* v_x_519_){
_start:
{
if (lean_obj_tag(v_x_518_) == 0)
{
lean_object* v___x_520_; 
lean_dec_ref_known(v_x_518_, 1);
lean_dec_ref(v_x_519_);
lean_dec_ref(v_m_517_);
v___x_520_ = lean_box(0);
return v___x_520_;
}
else
{
lean_object* v_q_521_; lean_object* v_next_522_; lean_object* v___x_524_; uint8_t v_isShared_525_; uint8_t v_isSharedCheck_533_; 
v_q_521_ = lean_ctor_get(v_x_518_, 0);
v_next_522_ = lean_ctor_get(v_x_518_, 1);
v_isSharedCheck_533_ = !lean_is_exclusive(v_x_518_);
if (v_isSharedCheck_533_ == 0)
{
v___x_524_ = v_x_518_;
v_isShared_525_ = v_isSharedCheck_533_;
goto v_resetjp_523_;
}
else
{
lean_inc(v_next_522_);
lean_inc(v_q_521_);
lean_dec(v_x_518_);
v___x_524_ = lean_box(0);
v_isShared_525_ = v_isSharedCheck_533_;
goto v_resetjp_523_;
}
v_resetjp_523_:
{
lean_object* v___x_526_; lean_object* v___x_527_; lean_object* v___x_528_; lean_object* v___x_529_; lean_object* v___x_531_; 
lean_inc_n(v_q_521_, 2);
lean_inc_ref(v_x_519_);
v___x_526_ = lp_agiBlueprint_F4Grounding_Adaptive_observed___redArg(v_x_519_, v_q_521_);
v___x_527_ = lean_apply_1(v_next_522_, v___x_526_);
lean_inc_ref(v_m_517_);
v___x_528_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_consume___boxed), 8, 7);
lean_closure_set(v___x_528_, 0, lean_box(0));
lean_closure_set(v___x_528_, 1, lean_box(0));
lean_closure_set(v___x_528_, 2, lean_box(0));
lean_closure_set(v___x_528_, 3, lean_box(0));
lean_closure_set(v___x_528_, 4, v_m_517_);
lean_closure_set(v___x_528_, 5, v_x_519_);
lean_closure_set(v___x_528_, 6, v_q_521_);
v___x_529_ = lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(v_m_517_, v___x_527_, v___x_528_);
if (v_isShared_525_ == 0)
{
lean_ctor_set(v___x_524_, 1, v___x_529_);
v___x_531_ = v___x_524_;
goto v_reusejp_530_;
}
else
{
lean_object* v_reuseFailAlloc_532_; 
v_reuseFailAlloc_532_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_532_, 0, v_q_521_);
lean_ctor_set(v_reuseFailAlloc_532_, 1, v___x_529_);
v___x_531_ = v_reuseFailAlloc_532_;
goto v_reusejp_530_;
}
v_reusejp_530_:
{
return v___x_531_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_queries(lean_object* v_W_534_, lean_object* v_A_535_, lean_object* v_S_536_, lean_object* v_G_537_, lean_object* v_m_538_, lean_object* v_x_539_, lean_object* v_x_540_){
_start:
{
lean_object* v___x_541_; 
v___x_541_ = lp_agiBlueprint_F4Grounding_Adaptive_queries___redArg(v_m_538_, v_x_539_, v_x_540_);
return v___x_541_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_safe_match__1_splitter___redArg(lean_object* v_x_542_, lean_object* v_x_543_, lean_object* v_x_544_, lean_object* v_h__1_545_, lean_object* v_h__2_546_){
_start:
{
if (lean_obj_tag(v_x_542_) == 0)
{
lean_object* v_a_547_; lean_object* v___x_548_; 
lean_dec(v_h__2_546_);
v_a_547_ = lean_ctor_get(v_x_542_, 0);
lean_inc(v_a_547_);
lean_dec_ref_known(v_x_542_, 1);
v___x_548_ = lean_apply_3(v_h__1_545_, v_a_547_, v_x_543_, v_x_544_);
return v___x_548_;
}
else
{
lean_object* v_q_549_; lean_object* v_next_550_; lean_object* v___x_551_; 
lean_dec(v_h__1_545_);
v_q_549_ = lean_ctor_get(v_x_542_, 0);
lean_inc(v_q_549_);
v_next_550_ = lean_ctor_get(v_x_542_, 1);
lean_inc_ref(v_next_550_);
lean_dec_ref_known(v_x_542_, 2);
v___x_551_ = lean_apply_4(v_h__2_546_, v_q_549_, v_next_550_, v_x_543_, v_x_544_);
return v___x_551_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_safe_match__1_splitter(lean_object* v_W_552_, lean_object* v_A_553_, lean_object* v_S_554_, lean_object* v_G_555_, lean_object* v_m_556_, lean_object* v_motive_557_, lean_object* v_x_558_, lean_object* v_x_559_, lean_object* v_x_560_, lean_object* v_h__1_561_, lean_object* v_h__2_562_){
_start:
{
if (lean_obj_tag(v_x_558_) == 0)
{
lean_object* v_a_563_; lean_object* v___x_564_; 
lean_dec(v_h__2_562_);
v_a_563_ = lean_ctor_get(v_x_558_, 0);
lean_inc(v_a_563_);
lean_dec_ref_known(v_x_558_, 1);
v___x_564_ = lean_apply_3(v_h__1_561_, v_a_563_, v_x_559_, v_x_560_);
return v___x_564_;
}
else
{
lean_object* v_q_565_; lean_object* v_next_566_; lean_object* v___x_567_; 
lean_dec(v_h__1_561_);
v_q_565_ = lean_ctor_get(v_x_558_, 0);
lean_inc(v_q_565_);
v_next_566_ = lean_ctor_get(v_x_558_, 1);
lean_inc_ref(v_next_566_);
lean_dec_ref_known(v_x_558_, 2);
v___x_567_ = lean_apply_4(v_h__2_562_, v_q_565_, v_next_566_, v_x_559_, v_x_560_);
return v___x_567_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_safe_match__1_splitter___boxed(lean_object* v_W_568_, lean_object* v_A_569_, lean_object* v_S_570_, lean_object* v_G_571_, lean_object* v_m_572_, lean_object* v_motive_573_, lean_object* v_x_574_, lean_object* v_x_575_, lean_object* v_x_576_, lean_object* v_h__1_577_, lean_object* v_h__2_578_){
_start:
{
lean_object* v_res_579_; 
v_res_579_ = lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_safe_match__1_splitter(v_W_568_, v_A_569_, v_S_570_, v_G_571_, v_m_572_, v_motive_573_, v_x_574_, v_x_575_, v_x_576_, v_h__1_577_, v_h__2_578_);
lean_dec_ref(v_m_572_);
return v_res_579_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_execute_match__1_splitter___redArg(lean_object* v_x_580_, lean_object* v_x_581_, lean_object* v_h__1_582_, lean_object* v_h__2_583_){
_start:
{
if (lean_obj_tag(v_x_580_) == 0)
{
lean_object* v_a_584_; lean_object* v___x_585_; 
lean_dec(v_h__2_583_);
v_a_584_ = lean_ctor_get(v_x_580_, 0);
lean_inc(v_a_584_);
lean_dec_ref_known(v_x_580_, 1);
v___x_585_ = lean_apply_2(v_h__1_582_, v_a_584_, v_x_581_);
return v___x_585_;
}
else
{
lean_object* v_q_586_; lean_object* v_next_587_; lean_object* v___x_588_; 
lean_dec(v_h__1_582_);
v_q_586_ = lean_ctor_get(v_x_580_, 0);
lean_inc(v_q_586_);
v_next_587_ = lean_ctor_get(v_x_580_, 1);
lean_inc_ref(v_next_587_);
lean_dec_ref_known(v_x_580_, 2);
v___x_588_ = lean_apply_3(v_h__2_583_, v_q_586_, v_next_587_, v_x_581_);
return v___x_588_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_execute_match__1_splitter(lean_object* v_W_589_, lean_object* v_A_590_, lean_object* v_S_591_, lean_object* v_G_592_, lean_object* v_m_593_, lean_object* v_motive_594_, lean_object* v_x_595_, lean_object* v_x_596_, lean_object* v_h__1_597_, lean_object* v_h__2_598_){
_start:
{
if (lean_obj_tag(v_x_595_) == 0)
{
lean_object* v_a_599_; lean_object* v___x_600_; 
lean_dec(v_h__2_598_);
v_a_599_ = lean_ctor_get(v_x_595_, 0);
lean_inc(v_a_599_);
lean_dec_ref_known(v_x_595_, 1);
v___x_600_ = lean_apply_2(v_h__1_597_, v_a_599_, v_x_596_);
return v___x_600_;
}
else
{
lean_object* v_q_601_; lean_object* v_next_602_; lean_object* v___x_603_; 
lean_dec(v_h__1_597_);
v_q_601_ = lean_ctor_get(v_x_595_, 0);
lean_inc(v_q_601_);
v_next_602_ = lean_ctor_get(v_x_595_, 1);
lean_inc_ref(v_next_602_);
lean_dec_ref_known(v_x_595_, 2);
v___x_603_ = lean_apply_3(v_h__2_598_, v_q_601_, v_next_602_, v_x_596_);
return v___x_603_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_execute_match__1_splitter___boxed(lean_object* v_W_604_, lean_object* v_A_605_, lean_object* v_S_606_, lean_object* v_G_607_, lean_object* v_m_608_, lean_object* v_motive_609_, lean_object* v_x_610_, lean_object* v_x_611_, lean_object* v_h__1_612_, lean_object* v_h__2_613_){
_start:
{
lean_object* v_res_614_; 
v_res_614_ = lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_execute_match__1_splitter(v_W_604_, v_A_605_, v_S_606_, v_G_607_, v_m_608_, v_motive_609_, v_x_610_, v_x_611_, v_h__1_612_, v_h__2_613_);
lean_dec_ref(v_m_608_);
return v_res_614_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_worldCost_match__1_splitter___redArg(lean_object* v_x_615_, lean_object* v_x_616_, lean_object* v_h__1_617_, lean_object* v_h__2_618_){
_start:
{
if (lean_obj_tag(v_x_615_) == 0)
{
lean_object* v_a_619_; lean_object* v___x_620_; 
lean_dec(v_h__2_618_);
v_a_619_ = lean_ctor_get(v_x_615_, 0);
lean_inc(v_a_619_);
lean_dec_ref_known(v_x_615_, 1);
v___x_620_ = lean_apply_2(v_h__1_617_, v_a_619_, v_x_616_);
return v___x_620_;
}
else
{
lean_object* v_q_621_; lean_object* v_next_622_; lean_object* v___x_623_; 
lean_dec(v_h__1_617_);
v_q_621_ = lean_ctor_get(v_x_615_, 0);
lean_inc(v_q_621_);
v_next_622_ = lean_ctor_get(v_x_615_, 1);
lean_inc_ref(v_next_622_);
lean_dec_ref_known(v_x_615_, 2);
v___x_623_ = lean_apply_3(v_h__2_618_, v_q_621_, v_next_622_, v_x_616_);
return v___x_623_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_worldCost_match__1_splitter(lean_object* v_W_624_, lean_object* v_A_625_, lean_object* v_S_626_, lean_object* v_G_627_, lean_object* v_m_628_, lean_object* v_motive_629_, lean_object* v_x_630_, lean_object* v_x_631_, lean_object* v_h__1_632_, lean_object* v_h__2_633_){
_start:
{
if (lean_obj_tag(v_x_630_) == 0)
{
lean_object* v_a_634_; lean_object* v___x_635_; 
lean_dec(v_h__2_633_);
v_a_634_ = lean_ctor_get(v_x_630_, 0);
lean_inc(v_a_634_);
lean_dec_ref_known(v_x_630_, 1);
v___x_635_ = lean_apply_2(v_h__1_632_, v_a_634_, v_x_631_);
return v___x_635_;
}
else
{
lean_object* v_q_636_; lean_object* v_next_637_; lean_object* v___x_638_; 
lean_dec(v_h__1_632_);
v_q_636_ = lean_ctor_get(v_x_630_, 0);
lean_inc(v_q_636_);
v_next_637_ = lean_ctor_get(v_x_630_, 1);
lean_inc_ref(v_next_637_);
lean_dec_ref_known(v_x_630_, 2);
v___x_638_ = lean_apply_3(v_h__2_633_, v_q_636_, v_next_637_, v_x_631_);
return v___x_638_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_worldCost_match__1_splitter___boxed(lean_object* v_W_639_, lean_object* v_A_640_, lean_object* v_S_641_, lean_object* v_G_642_, lean_object* v_m_643_, lean_object* v_motive_644_, lean_object* v_x_645_, lean_object* v_x_646_, lean_object* v_h__1_647_, lean_object* v_h__2_648_){
_start:
{
lean_object* v_res_649_; 
v_res_649_ = lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_worldCost_match__1_splitter(v_W_639_, v_A_640_, v_S_641_, v_G_642_, v_m_643_, v_motive_644_, v_x_645_, v_x_646_, v_h__1_647_, v_h__2_648_);
lean_dec_ref(v_m_643_);
return v_res_649_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_run___redArg(lean_object* v_m_650_, lean_object* v_inst_651_, lean_object* v_inst_652_, lean_object* v_p_653_, lean_object* v_b_654_, lean_object* v_t_655_, lean_object* v_tape_656_){
_start:
{
uint8_t v___x_657_; 
lean_inc_ref(v_t_655_);
lean_inc(v_b_654_);
lean_inc_ref(v_p_653_);
lean_inc_ref(v_inst_651_);
lean_inc_ref(v_m_650_);
v___x_657_ = lp_agiBlueprint_F4Grounding_Adaptive_accepted___redArg(v_m_650_, v_inst_651_, v_inst_652_, v_p_653_, v_b_654_, v_t_655_);
if (v___x_657_ == 0)
{
lean_object* v___x_658_; 
lean_dec_ref(v_t_655_);
v___x_658_ = lp_agiBlueprint_F4Grounding_runStep___redArg(v_inst_651_, v_m_650_, v_p_653_, v_b_654_, v_tape_656_);
lean_dec(v_b_654_);
return v___x_658_;
}
else
{
lean_object* v___x_659_; 
lean_dec(v_b_654_);
lean_dec_ref(v_p_653_);
lean_dec_ref(v_inst_651_);
v___x_659_ = lp_agiBlueprint_F4Grounding_Adaptive_execute___redArg(v_m_650_, v_t_655_, v_tape_656_);
return v___x_659_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_run(lean_object* v_W_660_, lean_object* v_A_661_, lean_object* v_S_662_, lean_object* v_G_663_, lean_object* v_m_664_, lean_object* v_inst_665_, lean_object* v_inst_666_, lean_object* v_p_667_, lean_object* v_b_668_, lean_object* v_t_669_, lean_object* v_tape_670_){
_start:
{
lean_object* v___x_671_; 
v___x_671_ = lp_agiBlueprint_F4Grounding_Adaptive_run___redArg(v_m_664_, v_inst_665_, v_inst_666_, v_p_667_, v_b_668_, v_t_669_, v_tape_670_);
return v___x_671_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg___lam__0___boxed(lean_object* v_q_672_, lean_object* v_fallback_673_, lean_object* v_after_674_, lean_object* v_n_675_, lean_object* v_r_676_){
_start:
{
lean_object* v_res_677_; 
v_res_677_ = lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg___lam__0(v_q_672_, v_fallback_673_, v_after_674_, v_n_675_, v_r_676_);
lean_dec(v_n_675_);
return v_res_677_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg(lean_object* v_q_678_, lean_object* v_fallback_679_, lean_object* v_after_680_, lean_object* v_x_681_){
_start:
{
lean_object* v_zero_682_; uint8_t v_isZero_683_; 
v_zero_682_ = lean_unsigned_to_nat(0u);
v_isZero_683_ = lean_nat_dec_eq(v_x_681_, v_zero_682_);
if (v_isZero_683_ == 1)
{
lean_object* v___x_684_; 
lean_dec(v_after_680_);
lean_dec(v_q_678_);
v___x_684_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_684_, 0, v_fallback_679_);
return v___x_684_;
}
else
{
lean_object* v_one_685_; lean_object* v_n_686_; lean_object* v___f_687_; lean_object* v___x_688_; 
v_one_685_ = lean_unsigned_to_nat(1u);
v_n_686_ = lean_nat_sub(v_x_681_, v_one_685_);
lean_inc(v_q_678_);
v___f_687_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg___lam__0___boxed), 5, 4);
lean_closure_set(v___f_687_, 0, v_q_678_);
lean_closure_set(v___f_687_, 1, v_fallback_679_);
lean_closure_set(v___f_687_, 2, v_after_680_);
lean_closure_set(v___f_687_, 3, v_n_686_);
v___x_688_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_688_, 0, v_q_678_);
lean_ctor_set(v___x_688_, 1, v___f_687_);
return v___x_688_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg___lam__0(lean_object* v_q_689_, lean_object* v_fallback_690_, lean_object* v_after_691_, lean_object* v_n_692_, lean_object* v_r_693_){
_start:
{
if (lean_obj_tag(v_r_693_) == 0)
{
lean_object* v___x_694_; 
v___x_694_ = lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg(v_q_689_, v_fallback_690_, v_after_691_, v_n_692_);
return v___x_694_;
}
else
{
lean_object* v_val_695_; lean_object* v___x_697_; uint8_t v_isShared_698_; uint8_t v_isSharedCheck_703_; 
lean_dec(v_fallback_690_);
lean_dec(v_q_689_);
v_val_695_ = lean_ctor_get(v_r_693_, 0);
v_isSharedCheck_703_ = !lean_is_exclusive(v_r_693_);
if (v_isSharedCheck_703_ == 0)
{
v___x_697_ = v_r_693_;
v_isShared_698_ = v_isSharedCheck_703_;
goto v_resetjp_696_;
}
else
{
lean_inc(v_val_695_);
lean_dec(v_r_693_);
v___x_697_ = lean_box(0);
v_isShared_698_ = v_isSharedCheck_703_;
goto v_resetjp_696_;
}
v_resetjp_696_:
{
lean_object* v___x_699_; lean_object* v___x_701_; 
v___x_699_ = lean_apply_1(v_after_691_, v_val_695_);
if (v_isShared_698_ == 0)
{
lean_ctor_set_tag(v___x_697_, 0);
lean_ctor_set(v___x_697_, 0, v___x_699_);
v___x_701_ = v___x_697_;
goto v_reusejp_700_;
}
else
{
lean_object* v_reuseFailAlloc_702_; 
v_reuseFailAlloc_702_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_702_, 0, v___x_699_);
v___x_701_ = v_reuseFailAlloc_702_;
goto v_reusejp_700_;
}
v_reusejp_700_:
{
return v___x_701_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg___boxed(lean_object* v_q_704_, lean_object* v_fallback_705_, lean_object* v_after_706_, lean_object* v_x_707_){
_start:
{
lean_object* v_res_708_; 
v_res_708_ = lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg(v_q_704_, v_fallback_705_, v_after_706_, v_x_707_);
lean_dec(v_x_707_);
return v_res_708_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries(lean_object* v_W_709_, lean_object* v_A_710_, lean_object* v_S_711_, lean_object* v_G_712_, lean_object* v_m_713_, lean_object* v_q_714_, lean_object* v_fallback_715_, lean_object* v_after_716_, lean_object* v_x_717_){
_start:
{
lean_object* v___x_718_; 
v___x_718_ = lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg(v_q_714_, v_fallback_715_, v_after_716_, v_x_717_);
return v___x_718_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_retries___boxed(lean_object* v_W_719_, lean_object* v_A_720_, lean_object* v_S_721_, lean_object* v_G_722_, lean_object* v_m_723_, lean_object* v_q_724_, lean_object* v_fallback_725_, lean_object* v_after_726_, lean_object* v_x_727_){
_start:
{
lean_object* v_res_728_; 
v_res_728_ = lp_agiBlueprint_F4Grounding_Adaptive_retries(v_W_719_, v_A_720_, v_S_721_, v_G_722_, v_m_723_, v_q_724_, v_fallback_725_, v_after_726_, v_x_727_);
lean_dec(v_x_727_);
lean_dec_ref(v_m_723_);
return v_res_728_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg___lam__0(lean_object* v_m_729_, lean_object* v_ws_730_, lean_object* v_val_731_, lean_object* v_goal_732_, lean_object* v_r_733_){
_start:
{
lean_object* v___x_734_; lean_object* v___x_735_; 
lean_inc_ref(v_m_729_);
v___x_734_ = lp_agiBlueprint_F4Grounding_answerCell___redArg(v_m_729_, v_ws_730_, v_val_731_, v_r_733_);
v___x_735_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_729_, v_goal_732_, v___x_734_);
return v___x_735_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg___lam__0___boxed(lean_object* v_m_736_, lean_object* v_ws_737_, lean_object* v_val_738_, lean_object* v_goal_739_, lean_object* v_r_740_){
_start:
{
lean_object* v_res_741_; 
v_res_741_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg___lam__0(v_m_736_, v_ws_737_, v_val_738_, v_goal_739_, v_r_740_);
lean_dec(v_r_740_);
return v_res_741_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg(lean_object* v_m_742_, lean_object* v_inst_743_, lean_object* v_p_744_, lean_object* v_b_745_){
_start:
{
lean_object* v_goal_746_; lean_object* v_eraseCap_747_; lean_object* v_ws_748_; lean_object* v_fallback_749_; lean_object* v___x_750_; 
v_goal_746_ = lean_ctor_get(v_p_744_, 1);
lean_inc_n(v_goal_746_, 2);
v_eraseCap_747_ = lean_ctor_get(v_p_744_, 4);
lean_inc(v_eraseCap_747_);
lean_inc_ref(v_p_744_);
lean_inc_ref_n(v_m_742_, 3);
lean_inc_ref(v_inst_743_);
v_ws_748_ = lp_agiBlueprint_F4Grounding_candidates___redArg(v_inst_743_, v_m_742_, v_p_744_);
lean_inc(v_ws_748_);
v_fallback_749_ = lp_agiBlueprint_F4Grounding_bestAction___redArg(v_m_742_, v_goal_746_, v_ws_748_);
v___x_750_ = lp_agiBlueprint_F4Grounding_choose___redArg(v_inst_743_, v_m_742_, v_p_744_, v_b_745_);
if (lean_obj_tag(v___x_750_) == 0)
{
lean_object* v___x_751_; 
lean_dec(v_ws_748_);
lean_dec(v_eraseCap_747_);
lean_dec(v_goal_746_);
lean_dec_ref(v_m_742_);
v___x_751_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_751_, 0, v_fallback_749_);
return v___x_751_;
}
else
{
lean_object* v_val_752_; lean_object* v___f_753_; lean_object* v___x_754_; lean_object* v___x_755_; lean_object* v___x_756_; 
v_val_752_ = lean_ctor_get(v___x_750_, 0);
lean_inc_n(v_val_752_, 2);
lean_dec_ref_known(v___x_750_, 1);
v___f_753_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg___lam__0___boxed), 5, 4);
lean_closure_set(v___f_753_, 0, v_m_742_);
lean_closure_set(v___f_753_, 1, v_ws_748_);
lean_closure_set(v___f_753_, 2, v_val_752_);
lean_closure_set(v___f_753_, 3, v_goal_746_);
v___x_754_ = lean_unsigned_to_nat(1u);
v___x_755_ = lean_nat_add(v_eraseCap_747_, v___x_754_);
lean_dec(v_eraseCap_747_);
v___x_756_ = lp_agiBlueprint_F4Grounding_Adaptive_retries___redArg(v_val_752_, v_fallback_749_, v___f_753_, v___x_755_);
lean_dec(v___x_755_);
return v___x_756_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg___boxed(lean_object* v_m_757_, lean_object* v_inst_758_, lean_object* v_p_759_, lean_object* v_b_760_){
_start:
{
lean_object* v_res_761_; 
v_res_761_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg(v_m_757_, v_inst_758_, v_p_759_, v_b_760_);
lean_dec(v_b_760_);
return v_res_761_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy(lean_object* v_W_762_, lean_object* v_A_763_, lean_object* v_S_764_, lean_object* v_G_765_, lean_object* v_m_766_, lean_object* v_inst_767_, lean_object* v_p_768_, lean_object* v_b_769_){
_start:
{
lean_object* v___x_770_; 
v___x_770_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg(v_m_766_, v_inst_767_, v_p_768_, v_b_769_);
return v___x_770_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_legacy___boxed(lean_object* v_W_771_, lean_object* v_A_772_, lean_object* v_S_773_, lean_object* v_G_774_, lean_object* v_m_775_, lean_object* v_inst_776_, lean_object* v_p_777_, lean_object* v_b_778_){
_start:
{
lean_object* v_res_779_; 
v_res_779_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy(v_W_771_, v_A_772_, v_S_773_, v_G_774_, v_m_775_, v_inst_776_, v_p_777_, v_b_778_);
lean_dec(v_b_778_);
return v_res_779_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__3_splitter___redArg(lean_object* v_x_780_, lean_object* v_h__1_781_, lean_object* v_h__2_782_){
_start:
{
lean_object* v_zero_783_; uint8_t v_isZero_784_; 
v_zero_783_ = lean_unsigned_to_nat(0u);
v_isZero_784_ = lean_nat_dec_eq(v_x_780_, v_zero_783_);
if (v_isZero_784_ == 1)
{
lean_object* v___x_785_; lean_object* v___x_786_; 
lean_dec(v_h__2_782_);
v___x_785_ = lean_box(0);
v___x_786_ = lean_apply_1(v_h__1_781_, v___x_785_);
return v___x_786_;
}
else
{
lean_object* v_one_787_; lean_object* v_n_788_; lean_object* v___x_789_; 
lean_dec(v_h__1_781_);
v_one_787_ = lean_unsigned_to_nat(1u);
v_n_788_ = lean_nat_sub(v_x_780_, v_one_787_);
v___x_789_ = lean_apply_1(v_h__2_782_, v_n_788_);
return v___x_789_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__3_splitter___redArg___boxed(lean_object* v_x_790_, lean_object* v_h__1_791_, lean_object* v_h__2_792_){
_start:
{
lean_object* v_res_793_; 
v_res_793_ = lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__3_splitter___redArg(v_x_790_, v_h__1_791_, v_h__2_792_);
lean_dec(v_x_790_);
return v_res_793_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__3_splitter(lean_object* v_motive_794_, lean_object* v_x_795_, lean_object* v_h__1_796_, lean_object* v_h__2_797_){
_start:
{
lean_object* v_zero_798_; uint8_t v_isZero_799_; 
v_zero_798_ = lean_unsigned_to_nat(0u);
v_isZero_799_ = lean_nat_dec_eq(v_x_795_, v_zero_798_);
if (v_isZero_799_ == 1)
{
lean_object* v___x_800_; lean_object* v___x_801_; 
lean_dec(v_h__2_797_);
v___x_800_ = lean_box(0);
v___x_801_ = lean_apply_1(v_h__1_796_, v___x_800_);
return v___x_801_;
}
else
{
lean_object* v_one_802_; lean_object* v_n_803_; lean_object* v___x_804_; 
lean_dec(v_h__1_796_);
v_one_802_ = lean_unsigned_to_nat(1u);
v_n_803_ = lean_nat_sub(v_x_795_, v_one_802_);
v___x_804_ = lean_apply_1(v_h__2_797_, v_n_803_);
return v___x_804_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__3_splitter___boxed(lean_object* v_motive_805_, lean_object* v_x_806_, lean_object* v_h__1_807_, lean_object* v_h__2_808_){
_start:
{
lean_object* v_res_809_; 
v_res_809_ = lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__3_splitter(v_motive_805_, v_x_806_, v_h__1_807_, v_h__2_808_);
lean_dec(v_x_806_);
return v_res_809_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__1_splitter___redArg(lean_object* v_r_810_, lean_object* v_h__1_811_, lean_object* v_h__2_812_){
_start:
{
if (lean_obj_tag(v_r_810_) == 0)
{
lean_object* v___x_813_; lean_object* v___x_814_; 
lean_dec(v_h__2_812_);
v___x_813_ = lean_box(0);
v___x_814_ = lean_apply_1(v_h__1_811_, v___x_813_);
return v___x_814_;
}
else
{
lean_object* v_val_815_; lean_object* v___x_816_; 
lean_dec(v_h__1_811_);
v_val_815_ = lean_ctor_get(v_r_810_, 0);
lean_inc(v_val_815_);
lean_dec_ref_known(v_r_810_, 1);
v___x_816_ = lean_apply_1(v_h__2_812_, v_val_815_);
return v___x_816_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__1_splitter(lean_object* v_W_817_, lean_object* v_A_818_, lean_object* v_S_819_, lean_object* v_G_820_, lean_object* v_m_821_, lean_object* v_motive_822_, lean_object* v_r_823_, lean_object* v_h__1_824_, lean_object* v_h__2_825_){
_start:
{
if (lean_obj_tag(v_r_823_) == 0)
{
lean_object* v___x_826_; lean_object* v___x_827_; 
lean_dec(v_h__2_825_);
v___x_826_ = lean_box(0);
v___x_827_ = lean_apply_1(v_h__1_824_, v___x_826_);
return v___x_827_;
}
else
{
lean_object* v_val_828_; lean_object* v___x_829_; 
lean_dec(v_h__1_824_);
v_val_828_ = lean_ctor_get(v_r_823_, 0);
lean_inc(v_val_828_);
lean_dec_ref_known(v_r_823_, 1);
v___x_829_ = lean_apply_1(v_h__2_825_, v_val_828_);
return v___x_829_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__1_splitter___boxed(lean_object* v_W_830_, lean_object* v_A_831_, lean_object* v_S_832_, lean_object* v_G_833_, lean_object* v_m_834_, lean_object* v_motive_835_, lean_object* v_r_836_, lean_object* v_h__1_837_, lean_object* v_h__2_838_){
_start:
{
lean_object* v_res_839_; 
v_res_839_ = lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retries_match__1_splitter(v_W_830_, v_A_831_, v_S_832_, v_G_833_, v_m_834_, v_motive_835_, v_r_836_, v_h__1_837_, v_h__2_838_);
lean_dec_ref(v_m_834_);
return v_res_839_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retry__execution_match__1_splitter___redArg(lean_object* v_x_840_, lean_object* v_h__1_841_, lean_object* v_h__2_842_){
_start:
{
if (lean_obj_tag(v_x_840_) == 0)
{
lean_object* v___x_843_; lean_object* v___x_844_; 
lean_dec(v_h__2_842_);
v___x_843_ = lean_box(0);
v___x_844_ = lean_apply_1(v_h__1_841_, v___x_843_);
return v___x_844_;
}
else
{
lean_object* v_val_845_; lean_object* v___x_846_; 
lean_dec(v_h__1_841_);
v_val_845_ = lean_ctor_get(v_x_840_, 0);
lean_inc(v_val_845_);
lean_dec_ref_known(v_x_840_, 1);
v___x_846_ = lean_apply_1(v_h__2_842_, v_val_845_);
return v___x_846_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_retry__execution_match__1_splitter(lean_object* v_motive_847_, lean_object* v_x_848_, lean_object* v_h__1_849_, lean_object* v_h__2_850_){
_start:
{
if (lean_obj_tag(v_x_848_) == 0)
{
lean_object* v___x_851_; lean_object* v___x_852_; 
lean_dec(v_h__2_850_);
v___x_851_ = lean_box(0);
v___x_852_ = lean_apply_1(v_h__1_849_, v___x_851_);
return v___x_852_;
}
else
{
lean_object* v_val_853_; lean_object* v___x_854_; 
lean_dec(v_h__1_849_);
v_val_853_ = lean_ctor_get(v_x_848_, 0);
lean_inc(v_val_853_);
lean_dec_ref_known(v_x_848_, 1);
v___x_854_ = lean_apply_1(v_h__2_850_, v_val_853_);
return v___x_854_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected___redArg(lean_object* v_m_855_, lean_object* v_inst_856_, lean_object* v_inst_857_, lean_object* v_p_858_, lean_object* v_b_859_, lean_object* v_t_860_){
_start:
{
uint8_t v___x_861_; 
lean_inc_ref(v_t_860_);
lean_inc(v_b_859_);
lean_inc_ref(v_p_858_);
lean_inc_ref(v_inst_856_);
lean_inc_ref(v_m_855_);
v___x_861_ = lp_agiBlueprint_F4Grounding_Adaptive_accepted___redArg(v_m_855_, v_inst_856_, v_inst_857_, v_p_858_, v_b_859_, v_t_860_);
if (v___x_861_ == 0)
{
lean_object* v___x_862_; 
lean_dec_ref(v_t_860_);
v___x_862_ = lp_agiBlueprint_F4Grounding_Adaptive_legacy___redArg(v_m_855_, v_inst_856_, v_p_858_, v_b_859_);
lean_dec(v_b_859_);
return v___x_862_;
}
else
{
lean_dec(v_b_859_);
lean_dec_ref(v_p_858_);
lean_dec_ref(v_inst_856_);
lean_dec_ref(v_m_855_);
return v_t_860_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_selected(lean_object* v_W_863_, lean_object* v_A_864_, lean_object* v_S_865_, lean_object* v_G_866_, lean_object* v_m_867_, lean_object* v_inst_868_, lean_object* v_inst_869_, lean_object* v_p_870_, lean_object* v_b_871_, lean_object* v_t_872_){
_start:
{
lean_object* v___x_873_; 
v___x_873_ = lp_agiBlueprint_F4Grounding_Adaptive_selected___redArg(v_m_867_, v_inst_868_, v_inst_869_, v_p_870_, v_b_871_, v_t_872_);
return v___x_873_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_go___redArg(lean_object* v_inst_874_, lean_object* v_inst_875_, lean_object* v_r_876_, lean_object* v_b_877_){
_start:
{
lean_object* v_model_878_; lean_object* v_packet_879_; lean_object* v_tape_880_; lean_object* v_propose_881_; lean_object* v___x_882_; lean_object* v___x_883_; 
v_model_878_ = lean_ctor_get(v_r_876_, 0);
lean_inc_ref(v_model_878_);
v_packet_879_ = lean_ctor_get(v_r_876_, 1);
lean_inc_ref(v_packet_879_);
v_tape_880_ = lean_ctor_get(v_r_876_, 3);
lean_inc_ref(v_tape_880_);
v_propose_881_ = lean_ctor_get(v_r_876_, 4);
lean_inc_ref(v_propose_881_);
lean_dec_ref(v_r_876_);
lean_inc(v_b_877_);
v___x_882_ = lean_apply_1(v_propose_881_, v_b_877_);
v___x_883_ = lp_agiBlueprint_F4Grounding_Adaptive_run___redArg(v_model_878_, v_inst_874_, v_inst_875_, v_packet_879_, v_b_877_, v___x_882_, v_tape_880_);
return v___x_883_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_go(lean_object* v_W_884_, lean_object* v_A_885_, lean_object* v_S_886_, lean_object* v_G_887_, lean_object* v_inst_888_, lean_object* v_inst_889_, lean_object* v_r_890_, lean_object* v_b_891_){
_start:
{
lean_object* v___x_892_; 
v___x_892_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_go___redArg(v_inst_888_, v_inst_889_, v_r_890_, v_b_891_);
return v___x_892_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_debit___redArg(lean_object* v_inst_893_, lean_object* v_inst_894_, lean_object* v_r_895_, lean_object* v_b_896_){
_start:
{
lean_object* v___x_897_; lean_object* v_spend_898_; 
v___x_897_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_go___redArg(v_inst_893_, v_inst_894_, v_r_895_, v_b_896_);
v_spend_898_ = lean_ctor_get(v___x_897_, 2);
lean_inc(v_spend_898_);
lean_dec_ref(v___x_897_);
return v_spend_898_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_debit(lean_object* v_W_899_, lean_object* v_A_900_, lean_object* v_S_901_, lean_object* v_G_902_, lean_object* v_inst_903_, lean_object* v_inst_904_, lean_object* v_r_905_, lean_object* v_b_906_){
_start:
{
lean_object* v___x_907_; 
v___x_907_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_debit___redArg(v_inst_903_, v_inst_904_, v_r_905_, v_b_906_);
return v___x_907_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_regret___redArg(lean_object* v_inst_908_, lean_object* v_inst_909_, lean_object* v_r_910_, lean_object* v_b_911_){
_start:
{
lean_object* v_model_912_; lean_object* v_packet_913_; lean_object* v_world_914_; lean_object* v_regret_915_; lean_object* v_goal_916_; lean_object* v___x_917_; lean_object* v_action_918_; lean_object* v___x_919_; 
v_model_912_ = lean_ctor_get(v_r_910_, 0);
v_packet_913_ = lean_ctor_get(v_r_910_, 1);
v_world_914_ = lean_ctor_get(v_r_910_, 2);
lean_inc(v_world_914_);
v_regret_915_ = lean_ctor_get(v_model_912_, 4);
lean_inc_ref(v_regret_915_);
v_goal_916_ = lean_ctor_get(v_packet_913_, 1);
lean_inc(v_goal_916_);
v___x_917_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_go___redArg(v_inst_908_, v_inst_909_, v_r_910_, v_b_911_);
v_action_918_ = lean_ctor_get(v___x_917_, 0);
lean_inc(v_action_918_);
lean_dec_ref(v___x_917_);
v___x_919_ = lean_apply_3(v_regret_915_, v_world_914_, v_goal_916_, v_action_918_);
return v___x_919_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_regret(lean_object* v_W_920_, lean_object* v_A_921_, lean_object* v_S_922_, lean_object* v_G_923_, lean_object* v_inst_924_, lean_object* v_inst_925_, lean_object* v_r_926_, lean_object* v_b_927_){
_start:
{
lean_object* v___x_928_; 
v___x_928_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_regret___redArg(v_inst_924_, v_inst_925_, v_r_926_, v_b_927_);
return v___x_928_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate___redArg(lean_object* v_inst_929_, lean_object* v_r_930_, lean_object* v_b_931_){
_start:
{
lean_object* v_model_932_; lean_object* v_packet_933_; lean_object* v___x_934_; lean_object* v___x_935_; 
v_model_932_ = lean_ctor_get(v_r_930_, 0);
lean_inc_ref_n(v_model_932_, 2);
v_packet_933_ = lean_ctor_get(v_r_930_, 1);
lean_inc_ref_n(v_packet_933_, 2);
lean_dec_ref(v_r_930_);
lean_inc_ref(v_inst_929_);
v___x_934_ = lp_agiBlueprint_F4Grounding_choose___redArg(v_inst_929_, v_model_932_, v_packet_933_, v_b_931_);
v___x_935_ = lp_agiBlueprint_F4Grounding_offerRisk___redArg(v_inst_929_, v_model_932_, v_packet_933_, v___x_934_);
return v___x_935_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate___redArg___boxed(lean_object* v_inst_936_, lean_object* v_r_937_, lean_object* v_b_938_){
_start:
{
lean_object* v_res_939_; 
v_res_939_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate___redArg(v_inst_936_, v_r_937_, v_b_938_);
lean_dec(v_b_938_);
return v_res_939_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate(lean_object* v_W_940_, lean_object* v_A_941_, lean_object* v_S_942_, lean_object* v_G_943_, lean_object* v_inst_944_, lean_object* v_r_945_, lean_object* v_b_946_){
_start:
{
lean_object* v___x_947_; 
v___x_947_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate___redArg(v_inst_944_, v_r_945_, v_b_946_);
return v___x_947_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate___boxed(lean_object* v_W_948_, lean_object* v_A_949_, lean_object* v_S_950_, lean_object* v_G_951_, lean_object* v_inst_952_, lean_object* v_r_953_, lean_object* v_b_954_){
_start:
{
lean_object* v_res_955_; 
v_res_955_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate(v_W_948_, v_A_949_, v_S_950_, v_G_951_, v_inst_952_, v_r_953_, v_b_954_);
lean_dec(v_b_954_);
return v_res_955_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_passive___redArg(lean_object* v_inst_956_, lean_object* v_r_957_){
_start:
{
lean_object* v_model_958_; lean_object* v_packet_959_; lean_object* v___x_960_; 
v_model_958_ = lean_ctor_get(v_r_957_, 0);
lean_inc_ref(v_model_958_);
v_packet_959_ = lean_ctor_get(v_r_957_, 1);
lean_inc_ref(v_packet_959_);
lean_dec_ref(v_r_957_);
v___x_960_ = lp_agiBlueprint_F4Grounding_passiveRisk___redArg(v_inst_956_, v_model_958_, v_packet_959_);
return v___x_960_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_passive(lean_object* v_W_961_, lean_object* v_A_962_, lean_object* v_S_963_, lean_object* v_G_964_, lean_object* v_inst_965_, lean_object* v_r_966_){
_start:
{
lean_object* v___x_967_; 
v___x_967_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_passive___redArg(v_inst_965_, v_r_966_);
return v___x_967_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_episode___redArg(lean_object* v_inst_970_, lean_object* v_inst_971_, lean_object* v_x_972_, lean_object* v_x_973_){
_start:
{
if (lean_obj_tag(v_x_973_) == 0)
{
lean_object* v___x_974_; 
lean_dec(v_x_972_);
lean_dec_ref(v_inst_971_);
lean_dec_ref(v_inst_970_);
v___x_974_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_Adaptive_episode___redArg___closed__0));
return v___x_974_;
}
else
{
lean_object* v_head_975_; lean_object* v_tail_976_; lean_object* v___x_977_; lean_object* v___x_978_; lean_object* v_t_979_; lean_object* v_loss_980_; lean_object* v_spend_981_; lean_object* v_regret_982_; lean_object* v_certificate_983_; lean_object* v___x_985_; uint8_t v_isShared_986_; uint8_t v_isSharedCheck_997_; 
v_head_975_ = lean_ctor_get(v_x_973_, 0);
lean_inc_n(v_head_975_, 2);
v_tail_976_ = lean_ctor_get(v_x_973_, 1);
lean_inc(v_tail_976_);
lean_dec_ref_known(v_x_973_, 2);
lean_inc(v_x_972_);
lean_inc_ref_n(v_inst_971_, 2);
lean_inc_ref_n(v_inst_970_, 2);
v___x_977_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_debit___redArg(v_inst_970_, v_inst_971_, v_head_975_, v_x_972_);
v___x_978_ = lean_nat_sub(v_x_972_, v___x_977_);
v_t_979_ = lp_agiBlueprint_F4Grounding_Adaptive_episode___redArg(v_inst_970_, v_inst_971_, v___x_978_, v_tail_976_);
v_loss_980_ = lean_ctor_get(v_t_979_, 0);
v_spend_981_ = lean_ctor_get(v_t_979_, 1);
v_regret_982_ = lean_ctor_get(v_t_979_, 2);
v_certificate_983_ = lean_ctor_get(v_t_979_, 3);
v_isSharedCheck_997_ = !lean_is_exclusive(v_t_979_);
if (v_isSharedCheck_997_ == 0)
{
v___x_985_ = v_t_979_;
v_isShared_986_ = v_isSharedCheck_997_;
goto v_resetjp_984_;
}
else
{
lean_inc(v_certificate_983_);
lean_inc(v_regret_982_);
lean_inc(v_spend_981_);
lean_inc(v_loss_980_);
lean_dec(v_t_979_);
v___x_985_ = lean_box(0);
v_isShared_986_ = v_isSharedCheck_997_;
goto v_resetjp_984_;
}
v_resetjp_984_:
{
lean_object* v___x_987_; lean_object* v___x_988_; lean_object* v___x_989_; lean_object* v___x_990_; lean_object* v___x_991_; lean_object* v___x_992_; lean_object* v___x_993_; lean_object* v___x_995_; 
lean_inc(v_x_972_);
lean_inc(v_head_975_);
lean_inc_ref(v_inst_970_);
v___x_987_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_regret___redArg(v_inst_970_, v_inst_971_, v_head_975_, v_x_972_);
v___x_988_ = lean_nat_add(v___x_987_, v___x_977_);
v___x_989_ = lean_nat_add(v___x_988_, v_loss_980_);
lean_dec(v_loss_980_);
lean_dec(v___x_988_);
v___x_990_ = lean_nat_add(v___x_977_, v_spend_981_);
lean_dec(v_spend_981_);
lean_dec(v___x_977_);
v___x_991_ = lean_nat_add(v___x_987_, v_regret_982_);
lean_dec(v_regret_982_);
lean_dec(v___x_987_);
v___x_992_ = lp_agiBlueprint_F4Grounding_Adaptive_Opportunity_certificate___redArg(v_inst_970_, v_head_975_, v_x_972_);
lean_dec(v_x_972_);
v___x_993_ = lean_nat_add(v___x_992_, v_certificate_983_);
lean_dec(v_certificate_983_);
lean_dec(v___x_992_);
if (v_isShared_986_ == 0)
{
lean_ctor_set(v___x_985_, 3, v___x_993_);
lean_ctor_set(v___x_985_, 2, v___x_991_);
lean_ctor_set(v___x_985_, 1, v___x_990_);
lean_ctor_set(v___x_985_, 0, v___x_989_);
v___x_995_ = v___x_985_;
goto v_reusejp_994_;
}
else
{
lean_object* v_reuseFailAlloc_996_; 
v_reuseFailAlloc_996_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_996_, 0, v___x_989_);
lean_ctor_set(v_reuseFailAlloc_996_, 1, v___x_990_);
lean_ctor_set(v_reuseFailAlloc_996_, 2, v___x_991_);
lean_ctor_set(v_reuseFailAlloc_996_, 3, v___x_993_);
v___x_995_ = v_reuseFailAlloc_996_;
goto v_reusejp_994_;
}
v_reusejp_994_:
{
return v___x_995_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_episode(lean_object* v_W_998_, lean_object* v_A_999_, lean_object* v_S_1000_, lean_object* v_G_1001_, lean_object* v_inst_1002_, lean_object* v_inst_1003_, lean_object* v_x_1004_, lean_object* v_x_1005_){
_start:
{
lean_object* v___x_1006_; 
v___x_1006_ = lp_agiBlueprint_F4Grounding_Adaptive_episode___redArg(v_inst_1002_, v_inst_1003_, v_x_1004_, v_x_1005_);
return v___x_1006_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_episode_match__1_splitter___redArg(lean_object* v_x_1007_, lean_object* v_x_1008_, lean_object* v_h__1_1009_, lean_object* v_h__2_1010_){
_start:
{
if (lean_obj_tag(v_x_1008_) == 0)
{
lean_object* v___x_1011_; 
lean_dec(v_h__2_1010_);
v___x_1011_ = lean_apply_1(v_h__1_1009_, v_x_1007_);
return v___x_1011_;
}
else
{
lean_object* v_head_1012_; lean_object* v_tail_1013_; lean_object* v___x_1014_; 
lean_dec(v_h__1_1009_);
v_head_1012_ = lean_ctor_get(v_x_1008_, 0);
lean_inc(v_head_1012_);
v_tail_1013_ = lean_ctor_get(v_x_1008_, 1);
lean_inc(v_tail_1013_);
lean_dec_ref_known(v_x_1008_, 2);
v___x_1014_ = lean_apply_3(v_h__2_1010_, v_x_1007_, v_head_1012_, v_tail_1013_);
return v___x_1014_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Tree_0__F4Grounding_Adaptive_episode_match__1_splitter(lean_object* v_W_1015_, lean_object* v_A_1016_, lean_object* v_S_1017_, lean_object* v_G_1018_, lean_object* v_motive_1019_, lean_object* v_x_1020_, lean_object* v_x_1021_, lean_object* v_h__1_1022_, lean_object* v_h__2_1023_){
_start:
{
if (lean_obj_tag(v_x_1021_) == 0)
{
lean_object* v___x_1024_; 
lean_dec(v_h__2_1023_);
v___x_1024_ = lean_apply_1(v_h__1_1022_, v_x_1020_);
return v___x_1024_;
}
else
{
lean_object* v_head_1025_; lean_object* v_tail_1026_; lean_object* v___x_1027_; 
lean_dec(v_h__1_1022_);
v_head_1025_ = lean_ctor_get(v_x_1021_, 0);
lean_inc(v_head_1025_);
v_tail_1026_ = lean_ctor_get(v_x_1021_, 1);
lean_inc(v_tail_1026_);
lean_dec_ref_known(v_x_1021_, 2);
v___x_1027_ = lean_apply_3(v_h__2_1023_, v_x_1020_, v_head_1025_, v_tail_1026_);
return v___x_1027_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__0(lean_object* v_q_1028_){
_start:
{
lean_inc(v_q_1028_);
return v_q_1028_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__0___boxed(lean_object* v_q_1029_){
_start:
{
lean_object* v_res_1030_; 
v_res_1030_ = lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__0(v_q_1029_);
lean_dec(v_q_1029_);
return v_res_1030_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__1(lean_object* v___x_1031_, lean_object* v_x_1032_, lean_object* v_x_1033_, lean_object* v_x_1034_){
_start:
{
lean_inc(v___x_1031_);
return v___x_1031_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__1___boxed(lean_object* v___x_1035_, lean_object* v_x_1036_, lean_object* v_x_1037_, lean_object* v_x_1038_){
_start:
{
lean_object* v_res_1039_; 
v_res_1039_ = lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__1(v___x_1035_, v_x_1036_, v_x_1037_, v_x_1038_);
lean_dec(v_x_1038_);
lean_dec(v_x_1037_);
lean_dec(v_x_1036_);
lean_dec(v___x_1035_);
return v_res_1039_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__2(lean_object* v___x_1040_, lean_object* v___x_1041_, lean_object* v___x_1042_, lean_object* v_w_1043_, lean_object* v_x_1044_, lean_object* v_a_1045_){
_start:
{
uint8_t v___x_1046_; 
v___x_1046_ = lean_nat_dec_eq(v_w_1043_, v_a_1045_);
if (v___x_1046_ == 0)
{
lean_object* v___x_1047_; lean_object* v___x_1048_; uint8_t v___x_1049_; 
v___x_1047_ = lean_nat_shiftr(v_w_1043_, v___x_1040_);
v___x_1048_ = lean_nat_shiftr(v_a_1045_, v___x_1040_);
v___x_1049_ = lean_nat_dec_eq(v___x_1047_, v___x_1048_);
lean_dec(v___x_1048_);
lean_dec(v___x_1047_);
if (v___x_1049_ == 0)
{
lean_object* v___x_1050_; 
v___x_1050_ = lean_unsigned_to_nat(12u);
return v___x_1050_;
}
else
{
uint8_t v___x_1051_; 
v___x_1051_ = lean_nat_dec_lt(v_w_1043_, v___x_1041_);
if (v___x_1051_ == 0)
{
lean_object* v___x_1052_; 
v___x_1052_ = lean_unsigned_to_nat(8u);
return v___x_1052_;
}
else
{
lean_object* v___x_1053_; 
v___x_1053_ = lean_unsigned_to_nat(4u);
return v___x_1053_;
}
}
}
else
{
lean_inc(v___x_1042_);
return v___x_1042_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__2___boxed(lean_object* v___x_1054_, lean_object* v___x_1055_, lean_object* v___x_1056_, lean_object* v_w_1057_, lean_object* v_x_1058_, lean_object* v_a_1059_){
_start:
{
lean_object* v_res_1060_; 
v_res_1060_ = lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__2(v___x_1054_, v___x_1055_, v___x_1056_, v_w_1057_, v_x_1058_, v_a_1059_);
lean_dec(v_a_1059_);
lean_dec(v_w_1057_);
lean_dec(v___x_1056_);
lean_dec(v___x_1055_);
lean_dec(v___x_1054_);
return v_res_1060_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__3(lean_object* v___x_1061_, lean_object* v___x_1062_, lean_object* v___x_1063_, lean_object* v_w_1064_, lean_object* v_q_1065_){
_start:
{
uint8_t v___x_1066_; 
v___x_1066_ = lean_nat_dec_eq(v_q_1065_, v___x_1061_);
if (v___x_1066_ == 0)
{
lean_object* v___x_1067_; uint8_t v___x_1068_; 
v___x_1067_ = lean_nat_mod(v_w_1064_, v___x_1062_);
v___x_1068_ = lean_nat_dec_eq(v___x_1067_, v___x_1061_);
lean_dec(v___x_1067_);
if (v___x_1068_ == 0)
{
lean_object* v___x_1069_; 
v___x_1069_ = lean_nat_mod(v___x_1063_, v___x_1062_);
return v___x_1069_;
}
else
{
lean_object* v___x_1070_; 
v___x_1070_ = lean_nat_mod(v___x_1061_, v___x_1062_);
return v___x_1070_;
}
}
else
{
uint8_t v___x_1071_; 
v___x_1071_ = lean_nat_dec_lt(v_w_1064_, v___x_1062_);
if (v___x_1071_ == 0)
{
lean_object* v___x_1072_; 
v___x_1072_ = lean_nat_mod(v___x_1063_, v___x_1062_);
return v___x_1072_;
}
else
{
lean_object* v___x_1073_; 
v___x_1073_ = lean_nat_mod(v___x_1061_, v___x_1062_);
return v___x_1073_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__3___boxed(lean_object* v___x_1074_, lean_object* v___x_1075_, lean_object* v___x_1076_, lean_object* v_w_1077_, lean_object* v_q_1078_){
_start:
{
lean_object* v_res_1079_; 
v_res_1079_ = lp_agiBlueprint_F4Grounding_Adaptive_switchModel___lam__3(v___x_1074_, v___x_1075_, v___x_1076_, v_w_1077_, v_q_1078_);
lean_dec(v_q_1078_);
lean_dec(v_w_1077_);
lean_dec(v___x_1076_);
lean_dec(v___x_1075_);
lean_dec(v___x_1074_);
return v_res_1079_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__1(void){
_start:
{
lean_object* v___x_1129_; lean_object* v___x_1130_; lean_object* v___x_1131_; 
v___x_1129_ = lean_unsigned_to_nat(2u);
v___x_1130_ = lean_unsigned_to_nat(1u);
v___x_1131_ = lean_nat_mod(v___x_1130_, v___x_1129_);
return v___x_1131_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__2(void){
_start:
{
lean_object* v___x_1132_; lean_object* v___x_1133_; 
v___x_1132_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__1, &lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__1_once, _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__1);
v___x_1133_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1133_, 0, v___x_1132_);
return v___x_1133_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0(lean_object* v_r_1138_){
_start:
{
lean_object* v___x_1139_; lean_object* v___x_1140_; uint8_t v___x_1141_; 
v___x_1139_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__0));
v___x_1140_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__2, &lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__2_once, _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__2);
v___x_1141_ = l_Option_instDecidableEq___redArg(v___x_1139_, v_r_1138_, v___x_1140_);
if (v___x_1141_ == 0)
{
lean_object* v___x_1142_; 
v___x_1142_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__3));
return v___x_1142_;
}
else
{
lean_object* v___x_1143_; 
v___x_1143_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__0___closed__4));
return v___x_1143_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__1(lean_object* v___x_1144_, lean_object* v___x_1145_, lean_object* v___x_1146_, lean_object* v_s_1147_){
_start:
{
lean_object* v___x_1148_; lean_object* v___x_1149_; lean_object* v___x_1150_; uint8_t v___x_1151_; 
lean_inc(v___x_1144_);
v___x_1148_ = lean_alloc_closure((void*)(l_instDecidableEqFin___boxed), 3, 1);
lean_closure_set(v___x_1148_, 0, v___x_1144_);
v___x_1149_ = lean_nat_mod(v___x_1145_, v___x_1144_);
lean_dec(v___x_1144_);
v___x_1150_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1150_, 0, v___x_1149_);
v___x_1151_ = l_Option_instDecidableEq___redArg(v___x_1148_, v_s_1147_, v___x_1150_);
if (v___x_1151_ == 0)
{
lean_object* v___x_1152_; 
lean_dec(v___x_1145_);
v___x_1152_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1152_, 0, v___x_1146_);
return v___x_1152_;
}
else
{
lean_object* v___x_1153_; 
lean_dec(v___x_1146_);
v___x_1153_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1153_, 0, v___x_1145_);
return v___x_1153_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__2(lean_object* v___x_1154_, lean_object* v_originalReply_1155_, lean_object* v___x_1156_, lean_object* v___x_1157_, lean_object* v_r_1158_){
_start:
{
if (lean_obj_tag(v_r_1158_) == 0)
{
lean_object* v___x_1159_; 
lean_dec(v___x_1157_);
lean_dec(v___x_1156_);
v___x_1159_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1159_, 0, v___x_1154_);
lean_ctor_set(v___x_1159_, 1, v_originalReply_1155_);
return v___x_1159_;
}
else
{
lean_object* v_val_1160_; lean_object* v___x_1162_; uint8_t v_isShared_1163_; uint8_t v_isSharedCheck_1176_; 
lean_dec_ref(v_originalReply_1155_);
lean_dec(v___x_1154_);
v_val_1160_ = lean_ctor_get(v_r_1158_, 0);
v_isSharedCheck_1176_ = !lean_is_exclusive(v_r_1158_);
if (v_isSharedCheck_1176_ == 0)
{
v___x_1162_ = v_r_1158_;
v_isShared_1163_ = v_isSharedCheck_1176_;
goto v_resetjp_1161_;
}
else
{
lean_inc(v_val_1160_);
lean_dec(v_r_1158_);
v___x_1162_ = lean_box(0);
v_isShared_1163_ = v_isSharedCheck_1176_;
goto v_resetjp_1161_;
}
v_resetjp_1161_:
{
lean_object* v___x_1164_; lean_object* v_replyCount_1165_; lean_object* v___x_1166_; lean_object* v___x_1167_; lean_object* v___x_1168_; uint8_t v___x_1169_; 
v___x_1164_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_Adaptive_switchModel));
v_replyCount_1165_ = lean_ctor_get(v___x_1164_, 7);
v___x_1166_ = lean_unsigned_to_nat(1u);
v___x_1167_ = lean_nat_add(v_replyCount_1165_, v___x_1166_);
v___x_1168_ = lean_nat_mod(v___x_1156_, v___x_1167_);
v___x_1169_ = lean_nat_dec_eq(v_val_1160_, v___x_1168_);
lean_dec(v___x_1168_);
lean_dec(v_val_1160_);
if (v___x_1169_ == 0)
{
lean_object* v___x_1171_; 
lean_dec(v___x_1167_);
lean_dec(v___x_1156_);
if (v_isShared_1163_ == 0)
{
lean_ctor_set_tag(v___x_1162_, 0);
lean_ctor_set(v___x_1162_, 0, v___x_1157_);
v___x_1171_ = v___x_1162_;
goto v_reusejp_1170_;
}
else
{
lean_object* v_reuseFailAlloc_1172_; 
v_reuseFailAlloc_1172_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1172_, 0, v___x_1157_);
v___x_1171_ = v_reuseFailAlloc_1172_;
goto v_reusejp_1170_;
}
v_reusejp_1170_:
{
return v___x_1171_;
}
}
else
{
lean_object* v___f_1173_; lean_object* v___x_1174_; lean_object* v___x_1175_; 
lean_del_object(v___x_1162_);
v___f_1173_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__1), 4, 3);
lean_closure_set(v___f_1173_, 0, v___x_1167_);
lean_closure_set(v___f_1173_, 1, v___x_1166_);
lean_closure_set(v___f_1173_, 2, v___x_1156_);
v___x_1174_ = lean_nat_mod(v___x_1166_, v___x_1157_);
lean_dec(v___x_1157_);
v___x_1175_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1175_, 0, v___x_1174_);
lean_ctor_set(v___x_1175_, 1, v___f_1173_);
return v___x_1175_;
}
}
}
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__1(void){
_start:
{
lean_object* v___x_1178_; lean_object* v___x_1179_; lean_object* v___x_1180_; 
v___x_1178_ = lean_unsigned_to_nat(2u);
v___x_1179_ = lean_unsigned_to_nat(0u);
v___x_1180_ = lean_nat_mod(v___x_1179_, v___x_1178_);
return v___x_1180_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__2(void){
_start:
{
lean_object* v___x_1181_; lean_object* v___x_1182_; lean_object* v_originalReply_1183_; lean_object* v___x_1184_; lean_object* v___f_1185_; 
v___x_1181_ = lean_unsigned_to_nat(2u);
v___x_1182_ = lean_unsigned_to_nat(0u);
v_originalReply_1183_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__0));
v___x_1184_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__1, &lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__1_once, _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__1);
v___f_1185_ = lean_alloc_closure((void*)(lp_agiBlueprint_F4Grounding_Adaptive_switchTree___lam__2), 5, 4);
lean_closure_set(v___f_1185_, 0, v___x_1184_);
lean_closure_set(v___f_1185_, 1, v_originalReply_1183_);
lean_closure_set(v___f_1185_, 2, v___x_1182_);
lean_closure_set(v___f_1185_, 3, v___x_1181_);
return v___f_1185_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__3(void){
_start:
{
lean_object* v___f_1186_; lean_object* v___x_1187_; lean_object* v___x_1188_; 
v___f_1186_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__2, &lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__2_once, _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__2);
v___x_1187_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__1, &lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__1_once, _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__1);
v___x_1188_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1188_, 0, v___x_1187_);
lean_ctor_set(v___x_1188_, 1, v___f_1186_);
return v___x_1188_;
}
}
static lean_object* _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree(void){
_start:
{
lean_object* v___x_1189_; 
v___x_1189_ = lean_obj_once(&lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__3, &lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__3_once, _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree___closed__3);
return v___x_1189_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_switchTape(lean_object* v_q_1198_){
_start:
{
lean_object* v___x_1199_; lean_object* v_reply_1200_; lean_object* v___x_1201_; lean_object* v___x_1202_; lean_object* v___x_1203_; lean_object* v___x_1204_; 
v___x_1199_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_Adaptive_switchModel));
v_reply_1200_ = lean_ctor_get(v___x_1199_, 8);
v___x_1201_ = ((lean_object*)(lp_agiBlueprint_F4Grounding_Adaptive_switchTape___closed__1));
v___x_1202_ = lean_unsigned_to_nat(1u);
lean_inc_ref(v_reply_1200_);
v___x_1203_ = lean_apply_2(v_reply_1200_, v___x_1202_, v_q_1198_);
v___x_1204_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1204_, 0, v___x_1201_);
lean_ctor_set(v___x_1204_, 1, v___x_1203_);
return v___x_1204_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_prepend___redArg(lean_object* v_tape_1205_, lean_object* v_q_1206_, uint8_t v_v_1207_, lean_object* v_a_1208_){
_start:
{
lean_object* v___x_1209_; lean_object* v_fst_1210_; lean_object* v_snd_1211_; lean_object* v___x_1213_; uint8_t v_isShared_1214_; uint8_t v_isSharedCheck_1221_; 
lean_inc_ref(v_tape_1205_);
lean_inc(v_q_1206_);
v___x_1209_ = lean_apply_1(v_tape_1205_, v_q_1206_);
v_fst_1210_ = lean_ctor_get(v___x_1209_, 0);
v_snd_1211_ = lean_ctor_get(v___x_1209_, 1);
v_isSharedCheck_1221_ = !lean_is_exclusive(v___x_1209_);
if (v_isSharedCheck_1221_ == 0)
{
v___x_1213_ = v___x_1209_;
v_isShared_1214_ = v_isSharedCheck_1221_;
goto v_resetjp_1212_;
}
else
{
lean_inc(v_snd_1211_);
lean_inc(v_fst_1210_);
lean_dec(v___x_1209_);
v___x_1213_ = lean_box(0);
v_isShared_1214_ = v_isSharedCheck_1221_;
goto v_resetjp_1212_;
}
v_resetjp_1212_:
{
lean_object* v___x_1215_; lean_object* v___x_1216_; lean_object* v___x_1218_; 
v___x_1215_ = lean_box(v_v_1207_);
v___x_1216_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1216_, 0, v___x_1215_);
lean_ctor_set(v___x_1216_, 1, v_fst_1210_);
if (v_isShared_1214_ == 0)
{
lean_ctor_set(v___x_1213_, 0, v___x_1216_);
v___x_1218_ = v___x_1213_;
goto v_reusejp_1217_;
}
else
{
lean_object* v_reuseFailAlloc_1220_; 
v_reuseFailAlloc_1220_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1220_, 0, v___x_1216_);
lean_ctor_set(v_reuseFailAlloc_1220_, 1, v_snd_1211_);
v___x_1218_ = v_reuseFailAlloc_1220_;
goto v_reusejp_1217_;
}
v_reusejp_1217_:
{
lean_object* v___x_1219_; 
v___x_1219_ = lp_agiBlueprint_F4Grounding_Adaptive_update___at___00F4Grounding_Adaptive_worldCost_spec__0___redArg(v_tape_1205_, v_q_1206_, v___x_1218_, v_a_1208_);
lean_dec_ref(v___x_1218_);
lean_dec(v_q_1206_);
return v___x_1219_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_prepend___redArg___boxed(lean_object* v_tape_1222_, lean_object* v_q_1223_, lean_object* v_v_1224_, lean_object* v_a_1225_){
_start:
{
uint8_t v_v_boxed_1226_; lean_object* v_res_1227_; 
v_v_boxed_1226_ = lean_unbox(v_v_1224_);
v_res_1227_ = lp_agiBlueprint_F4Grounding_Adaptive_prepend___redArg(v_tape_1222_, v_q_1223_, v_v_boxed_1226_, v_a_1225_);
return v_res_1227_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_prepend(lean_object* v_W_1228_, lean_object* v_A_1229_, lean_object* v_S_1230_, lean_object* v_G_1231_, lean_object* v_m_1232_, lean_object* v_tape_1233_, lean_object* v_q_1234_, uint8_t v_v_1235_, lean_object* v_a_1236_){
_start:
{
lean_object* v___x_1237_; 
v___x_1237_ = lp_agiBlueprint_F4Grounding_Adaptive_prepend___redArg(v_tape_1233_, v_q_1234_, v_v_1235_, v_a_1236_);
return v___x_1237_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F4Grounding_Adaptive_prepend___boxed(lean_object* v_W_1238_, lean_object* v_A_1239_, lean_object* v_S_1240_, lean_object* v_G_1241_, lean_object* v_m_1242_, lean_object* v_tape_1243_, lean_object* v_q_1244_, lean_object* v_v_1245_, lean_object* v_a_1246_){
_start:
{
uint8_t v_v_boxed_1247_; lean_object* v_res_1248_; 
v_v_boxed_1247_ = lean_unbox(v_v_1245_);
v_res_1248_ = lp_agiBlueprint_F4Grounding_Adaptive_prepend(v_W_1238_, v_A_1239_, v_S_1240_, v_G_1241_, v_m_1242_, v_tape_1243_, v_q_1244_, v_v_boxed_1247_, v_a_1246_);
lean_dec_ref(v_m_1242_);
return v_res_1248_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F4Episode(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F4Tree(uint8_t builtin) {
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
res = initialize_agiBlueprint_F4Episode(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_agiBlueprint_F4Grounding_Adaptive_switchTree = _init_lp_agiBlueprint_F4Grounding_Adaptive_switchTree();
lean_mark_persistent(lp_agiBlueprint_F4Grounding_Adaptive_switchTree);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
