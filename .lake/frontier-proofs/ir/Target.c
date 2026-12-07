// Lean compiler output
// Module: Target
// Imports: public import Init public meta import Init public import Std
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
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_get_x3fInternal___redArg(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
lean_object* lean_nat_to_int(lean_object*);
lean_object* lean_int_add(lean_object*, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_List_range(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* l_List_getD___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_List_zipWith___at___00List_zip_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_List_foldl___at___00Array_appendList_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_List_getLastD___redArg(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_int_neg(lean_object*);
uint8_t l_instDecidableEqList___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_List_replicateTR___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_applyEdit___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_applyEdit(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_applyAll___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_applyAll(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg___closed__0;
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_netEdit(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__ArchitectureBlueprint_applyAll_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__ArchitectureBlueprint_applyAll_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runOnline___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runOnline(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runOnline___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_scheduleCost_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_scheduleCost___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_scheduleCost(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_scheduleCost_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_switches___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_switches(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_commit_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_commit_elim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_probe_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_probe_elim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runProbe___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runProbe___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runProbe(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runProbe___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_act_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_act_elim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_sense_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_sense_elim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_recall_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_recall_elim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_revise_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_revise_elim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runHorizon___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runHorizon___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runHorizon(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runHorizon___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_lastArrived___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_lastArrived___redArg___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_lastArrived(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_lastArrived___boxed(lean_object*, lean_object*);
static const lean_array_object lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom___closed__0 = (const lean_object*)&lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_delayedMistakes(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_delayedMistakes___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_delayedMistakesFrom_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_delayedMistakesFrom_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_F1Window_sumBefore(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_F1Window_sumBefore___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_sumBefore_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_sumBefore_match__1_splitter___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_sumBefore_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_sumBefore_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_F1Window_inWindow(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_F1Window_inWindow___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_errorAt(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_errorAt___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_switches_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_switches_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt_match__1_splitter___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail_match__1_splitter___redArg(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail_match__1_splitter___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail_match__1_splitter(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_requestedBit(lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_requestedBit___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorIdx(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorIdx___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_commit_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_commit_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_readOther_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_readOther_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveCost(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveCost___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_mechanismParity___lam__0(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_mechanismParity___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_mechanismParity_spec__0(uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_mechanismParity_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_mechanismParity(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_mechanismParity___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__0___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__1(uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___closed__0 = (const lean_object*)&lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___closed__0_value;
static const lean_closure_object lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__1___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___closed__1 = (const lean_object*)&lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_archiveCost_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_archiveCost_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__0;
static lean_once_cell_t lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__1;
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveParityCode(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveParityCode___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_archiveParityDecode(lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveParityDecode___boxed(lean_object*, lean_object*);
static lean_once_cell_t lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__0;
static lean_once_cell_t lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__1;
static lean_once_cell_t lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__2;
static lean_once_cell_t lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__3;
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveBothCode(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveBothCode___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_archiveBothDecode(lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveBothDecode___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_reportSlots_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_reportSlots_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_agiBlueprint_FullFrontier_reportSlots___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_FullFrontier_reportSlots___closed__0 = (const lean_object*)&lp_agiBlueprint_FullFrontier_reportSlots___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_reportSlots(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_reportSlots___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_Option_instBEq_beq___at___00FullFrontier_majority_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_Option_instBEq_beq___at___00FullFrontier_majority_spec__0___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_majority_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_majority_spec__1___closed__0 = (const lean_object*)&lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_majority_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_majority_spec__1(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_majority(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_majority___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_inferredBit_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_inferredBit(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_inferredBit___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_errors_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_errors_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_errors(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_errors___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_purchases(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_purchases___boxed(lean_object*, lean_object*);
static lean_once_cell_t lp_agiBlueprint_FullFrontier_signedWeight___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullFrontier_signedWeight___closed__0;
static lean_once_cell_t lp_agiBlueprint_FullFrontier_signedWeight___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_agiBlueprint_FullFrontier_signedWeight___closed__1;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_signedWeight(uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_signedWeight___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_writeWeight___redArg(lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_writeWeight___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_writeWeight(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_writeWeight___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_applyWriteLog(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_applyWriteLog___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullFrontier_adapterZero___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 8, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_agiBlueprint_FullFrontier_adapterZero___closed__0 = (const lean_object*)&lp_agiBlueprint_FullFrontier_adapterZero___closed__0_value;
LEAN_EXPORT const lean_object* lp_agiBlueprint_FullFrontier_adapterZero = (const lean_object*)&lp_agiBlueprint_FullFrontier_adapterZero___closed__0_value;
static const lean_array_object lp_agiBlueprint_FullFrontier_adapterStep___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_FullFrontier_adapterStep___closed__0 = (const lean_object*)&lp_agiBlueprint_FullFrontier_adapterStep___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_adapterStep(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_adapterStep___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_arrivedAt(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_arrivedAt___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FullFrontier_streamAdapter_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FullFrontier_streamAdapter_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_streamAdapter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_streamAdapter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_maskedSurvivors___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_maskedSurvivors___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_maskedSurvivors(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_maskedSurvivors___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_commit_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_commit_elim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_commit_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_read_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_read_elim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_read_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullFrontier_runRetry___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_agiBlueprint_FullFrontier_runRetry___closed__0 = (const lean_object*)&lp_agiBlueprint_FullFrontier_runRetry___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_runRetry(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_runRetry___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_frontierValue(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_frontierValue___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_publicOf___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_publicOf(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_publicOf___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_actionEffects___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_actionEffects___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_actionEffects(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_actionEffects___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_sourceSchedule___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_sourceSchedule___lam__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullFrontier_sourceSchedule_spec__0(lean_object*, lean_object*);
static const lean_array_object lp_agiBlueprint_FullFrontier_sourceSchedule___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_agiBlueprint_FullFrontier_sourceSchedule___closed__0 = (const lean_object*)&lp_agiBlueprint_FullFrontier_sourceSchedule___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_sourceSchedule(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_applyEdit___redArg(lean_object* v_inst_1_, lean_object* v_w_2_, lean_object* v_e_3_, lean_object* v_k_4_){
_start:
{
lean_object* v_key_5_; lean_object* v_amount_6_; lean_object* v___x_7_; uint8_t v___x_8_; 
v_key_5_ = lean_ctor_get(v_e_3_, 0);
lean_inc(v_key_5_);
v_amount_6_ = lean_ctor_get(v_e_3_, 1);
lean_inc(v_amount_6_);
lean_dec_ref(v_e_3_);
lean_inc(v_k_4_);
v___x_7_ = lean_apply_2(v_inst_1_, v_k_4_, v_key_5_);
v___x_8_ = lean_unbox(v___x_7_);
if (v___x_8_ == 0)
{
lean_object* v___x_9_; 
lean_dec(v_amount_6_);
v___x_9_ = lean_apply_1(v_w_2_, v_k_4_);
return v___x_9_;
}
else
{
lean_object* v___x_10_; lean_object* v___x_11_; 
v___x_10_ = lean_apply_1(v_w_2_, v_k_4_);
v___x_11_ = lean_int_add(v___x_10_, v_amount_6_);
lean_dec(v_amount_6_);
lean_dec(v___x_10_);
return v___x_11_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_applyEdit(lean_object* v_Key_12_, lean_object* v_inst_13_, lean_object* v_w_14_, lean_object* v_e_15_, lean_object* v_k_16_){
_start:
{
lean_object* v___x_17_; 
v___x_17_ = lp_agiBlueprint_ArchitectureBlueprint_applyEdit___redArg(v_inst_13_, v_w_14_, v_e_15_, v_k_16_);
return v___x_17_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_applyAll___redArg(lean_object* v_inst_18_, lean_object* v_w_19_, lean_object* v_x_20_, lean_object* v_a_21_){
_start:
{
if (lean_obj_tag(v_x_20_) == 0)
{
lean_object* v___x_22_; 
lean_dec_ref(v_inst_18_);
v___x_22_ = lean_apply_1(v_w_19_, v_a_21_);
return v___x_22_;
}
else
{
lean_object* v_head_23_; lean_object* v_tail_24_; lean_object* v___x_25_; 
v_head_23_ = lean_ctor_get(v_x_20_, 0);
lean_inc(v_head_23_);
v_tail_24_ = lean_ctor_get(v_x_20_, 1);
lean_inc(v_tail_24_);
lean_dec_ref_known(v_x_20_, 2);
lean_inc_ref(v_inst_18_);
v___x_25_ = lean_alloc_closure((void*)(lp_agiBlueprint_ArchitectureBlueprint_applyEdit), 5, 4);
lean_closure_set(v___x_25_, 0, lean_box(0));
lean_closure_set(v___x_25_, 1, v_inst_18_);
lean_closure_set(v___x_25_, 2, v_w_19_);
lean_closure_set(v___x_25_, 3, v_head_23_);
v_w_19_ = v___x_25_;
v_x_20_ = v_tail_24_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_applyAll(lean_object* v_Key_27_, lean_object* v_inst_28_, lean_object* v_w_29_, lean_object* v_x_30_, lean_object* v_a_31_){
_start:
{
lean_object* v___x_32_; 
v___x_32_ = lp_agiBlueprint_ArchitectureBlueprint_applyAll___redArg(v_inst_28_, v_w_29_, v_x_30_, v_a_31_);
return v___x_32_;
}
}
static lean_object* _init_lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg___closed__0(void){
_start:
{
lean_object* v___x_33_; lean_object* v___x_34_; 
v___x_33_ = lean_unsigned_to_nat(0u);
v___x_34_ = lean_nat_to_int(v___x_33_);
return v___x_34_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg(lean_object* v_inst_35_, lean_object* v_k_36_, lean_object* v_x_37_){
_start:
{
if (lean_obj_tag(v_x_37_) == 0)
{
lean_object* v___x_38_; 
lean_dec(v_k_36_);
lean_dec_ref(v_inst_35_);
v___x_38_ = lean_obj_once(&lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg___closed__0, &lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg___closed__0_once, _init_lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg___closed__0);
return v___x_38_;
}
else
{
lean_object* v_head_39_; lean_object* v_tail_40_; lean_object* v___y_42_; lean_object* v_key_45_; lean_object* v_amount_46_; lean_object* v___x_47_; uint8_t v___x_48_; 
v_head_39_ = lean_ctor_get(v_x_37_, 0);
lean_inc(v_head_39_);
v_tail_40_ = lean_ctor_get(v_x_37_, 1);
lean_inc(v_tail_40_);
lean_dec_ref_known(v_x_37_, 2);
v_key_45_ = lean_ctor_get(v_head_39_, 0);
lean_inc(v_key_45_);
v_amount_46_ = lean_ctor_get(v_head_39_, 1);
lean_inc(v_amount_46_);
lean_dec(v_head_39_);
lean_inc_ref(v_inst_35_);
lean_inc(v_k_36_);
v___x_47_ = lean_apply_2(v_inst_35_, v_k_36_, v_key_45_);
v___x_48_ = lean_unbox(v___x_47_);
if (v___x_48_ == 0)
{
lean_object* v___x_49_; 
lean_dec(v_amount_46_);
v___x_49_ = lean_obj_once(&lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg___closed__0, &lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg___closed__0_once, _init_lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg___closed__0);
v___y_42_ = v___x_49_;
goto v___jp_41_;
}
else
{
v___y_42_ = v_amount_46_;
goto v___jp_41_;
}
v___jp_41_:
{
lean_object* v___x_43_; lean_object* v___x_44_; 
v___x_43_ = lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg(v_inst_35_, v_k_36_, v_tail_40_);
v___x_44_ = lean_int_add(v___y_42_, v___x_43_);
lean_dec(v___x_43_);
lean_dec(v___y_42_);
return v___x_44_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_ArchitectureBlueprint_netEdit(lean_object* v_Key_50_, lean_object* v_inst_51_, lean_object* v_k_52_, lean_object* v_x_53_){
_start:
{
lean_object* v___x_54_; 
v___x_54_ = lp_agiBlueprint_ArchitectureBlueprint_netEdit___redArg(v_inst_51_, v_k_52_, v_x_53_);
return v___x_54_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__ArchitectureBlueprint_applyAll_match__1_splitter___redArg(lean_object* v_x_55_, lean_object* v_h__1_56_, lean_object* v_h__2_57_){
_start:
{
if (lean_obj_tag(v_x_55_) == 0)
{
lean_object* v___x_58_; lean_object* v___x_59_; 
lean_dec(v_h__2_57_);
v___x_58_ = lean_box(0);
v___x_59_ = lean_apply_1(v_h__1_56_, v___x_58_);
return v___x_59_;
}
else
{
lean_object* v_head_60_; lean_object* v_tail_61_; lean_object* v___x_62_; 
lean_dec(v_h__1_56_);
v_head_60_ = lean_ctor_get(v_x_55_, 0);
lean_inc(v_head_60_);
v_tail_61_ = lean_ctor_get(v_x_55_, 1);
lean_inc(v_tail_61_);
lean_dec_ref_known(v_x_55_, 2);
v___x_62_ = lean_apply_2(v_h__2_57_, v_head_60_, v_tail_61_);
return v___x_62_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__ArchitectureBlueprint_applyAll_match__1_splitter(lean_object* v_Key_63_, lean_object* v_motive_64_, lean_object* v_x_65_, lean_object* v_h__1_66_, lean_object* v_h__2_67_){
_start:
{
if (lean_obj_tag(v_x_65_) == 0)
{
lean_object* v___x_68_; lean_object* v___x_69_; 
lean_dec(v_h__2_67_);
v___x_68_ = lean_box(0);
v___x_69_ = lean_apply_1(v_h__1_66_, v___x_68_);
return v___x_69_;
}
else
{
lean_object* v_head_70_; lean_object* v_tail_71_; lean_object* v___x_72_; 
lean_dec(v_h__1_66_);
v_head_70_ = lean_ctor_get(v_x_65_, 0);
lean_inc(v_head_70_);
v_tail_71_ = lean_ctor_get(v_x_65_, 1);
lean_inc(v_tail_71_);
lean_dec_ref_known(v_x_65_, 2);
v___x_72_ = lean_apply_2(v_h__2_67_, v_head_70_, v_tail_71_);
return v___x_72_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runOnline___redArg(lean_object* v_c_73_, lean_object* v_state_74_, lean_object* v_x_75_){
_start:
{
if (lean_obj_tag(v_x_75_) == 0)
{
lean_object* v___x_76_; lean_object* v___x_77_; 
lean_dec_ref(v_c_73_);
v___x_76_ = lean_unsigned_to_nat(0u);
v___x_77_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_77_, 0, v___x_76_);
lean_ctor_set(v___x_77_, 1, v_state_74_);
return v___x_77_;
}
else
{
lean_object* v_head_78_; lean_object* v_tail_79_; lean_object* v_choose_80_; lean_object* v_learn_81_; lean_object* v_loss_82_; lean_object* v_feedback_83_; lean_object* v_price_84_; lean_object* v_a_85_; lean_object* v___x_86_; lean_object* v___x_87_; lean_object* v___x_88_; lean_object* v_fst_89_; lean_object* v_snd_90_; lean_object* v___x_92_; uint8_t v_isShared_93_; uint8_t v_isSharedCheck_101_; 
v_head_78_ = lean_ctor_get(v_x_75_, 0);
lean_inc(v_head_78_);
v_tail_79_ = lean_ctor_get(v_x_75_, 1);
lean_inc(v_tail_79_);
lean_dec_ref_known(v_x_75_, 2);
v_choose_80_ = lean_ctor_get(v_c_73_, 2);
v_learn_81_ = lean_ctor_get(v_c_73_, 3);
v_loss_82_ = lean_ctor_get(v_head_78_, 0);
lean_inc_ref(v_loss_82_);
v_feedback_83_ = lean_ctor_get(v_head_78_, 1);
lean_inc(v_feedback_83_);
v_price_84_ = lean_ctor_get(v_head_78_, 2);
lean_inc_ref(v_price_84_);
lean_dec(v_head_78_);
lean_inc(v_choose_80_);
lean_inc(v_state_74_);
v_a_85_ = lean_apply_1(v_choose_80_, v_state_74_);
lean_inc_n(v_a_85_, 2);
v___x_86_ = lean_apply_1(v_feedback_83_, v_a_85_);
lean_inc_ref(v_learn_81_);
v___x_87_ = lean_apply_3(v_learn_81_, v_state_74_, v_a_85_, v___x_86_);
v___x_88_ = lp_agiBlueprint_FrontierBlueprint_runOnline___redArg(v_c_73_, v___x_87_, v_tail_79_);
v_fst_89_ = lean_ctor_get(v___x_88_, 0);
v_snd_90_ = lean_ctor_get(v___x_88_, 1);
v_isSharedCheck_101_ = !lean_is_exclusive(v___x_88_);
if (v_isSharedCheck_101_ == 0)
{
v___x_92_ = v___x_88_;
v_isShared_93_ = v_isSharedCheck_101_;
goto v_resetjp_91_;
}
else
{
lean_inc(v_snd_90_);
lean_inc(v_fst_89_);
lean_dec(v___x_88_);
v___x_92_ = lean_box(0);
v_isShared_93_ = v_isSharedCheck_101_;
goto v_resetjp_91_;
}
v_resetjp_91_:
{
lean_object* v___x_94_; lean_object* v___x_95_; lean_object* v___x_96_; lean_object* v___x_97_; lean_object* v___x_99_; 
lean_inc(v_a_85_);
v___x_94_ = lean_apply_1(v_loss_82_, v_a_85_);
v___x_95_ = lean_apply_1(v_price_84_, v_a_85_);
v___x_96_ = lean_nat_add(v___x_94_, v___x_95_);
lean_dec(v___x_95_);
lean_dec(v___x_94_);
v___x_97_ = lean_nat_add(v___x_96_, v_fst_89_);
lean_dec(v_fst_89_);
lean_dec(v___x_96_);
if (v_isShared_93_ == 0)
{
lean_ctor_set(v___x_92_, 0, v___x_97_);
v___x_99_ = v___x_92_;
goto v_reusejp_98_;
}
else
{
lean_object* v_reuseFailAlloc_100_; 
v_reuseFailAlloc_100_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_100_, 0, v___x_97_);
lean_ctor_set(v_reuseFailAlloc_100_, 1, v_snd_90_);
v___x_99_ = v_reuseFailAlloc_100_;
goto v_reusejp_98_;
}
v_reusejp_98_:
{
return v___x_99_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runOnline(lean_object* v_Action_102_, lean_object* v_Feedback_103_, lean_object* v_bits_104_, lean_object* v_coordinates_105_, lean_object* v_c_106_, lean_object* v_state_107_, lean_object* v_x_108_){
_start:
{
lean_object* v___x_109_; 
v___x_109_ = lp_agiBlueprint_FrontierBlueprint_runOnline___redArg(v_c_106_, v_state_107_, v_x_108_);
return v___x_109_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runOnline___boxed(lean_object* v_Action_110_, lean_object* v_Feedback_111_, lean_object* v_bits_112_, lean_object* v_coordinates_113_, lean_object* v_c_114_, lean_object* v_state_115_, lean_object* v_x_116_){
_start:
{
lean_object* v_res_117_; 
v_res_117_ = lp_agiBlueprint_FrontierBlueprint_runOnline(v_Action_110_, v_Feedback_111_, v_bits_112_, v_coordinates_113_, v_c_114_, v_state_115_, v_x_116_);
lean_dec(v_coordinates_113_);
lean_dec(v_bits_112_);
return v_res_117_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_scheduleCost_spec__0___redArg(lean_object* v_x_118_, lean_object* v_x_119_){
_start:
{
if (lean_obj_tag(v_x_119_) == 0)
{
return v_x_118_;
}
else
{
lean_object* v_head_120_; lean_object* v_fst_121_; lean_object* v_tail_122_; lean_object* v_snd_123_; lean_object* v_loss_124_; lean_object* v_price_125_; lean_object* v___x_126_; lean_object* v___x_127_; lean_object* v___x_128_; lean_object* v___x_129_; 
v_head_120_ = lean_ctor_get(v_x_119_, 0);
lean_inc(v_head_120_);
v_fst_121_ = lean_ctor_get(v_head_120_, 0);
lean_inc(v_fst_121_);
v_tail_122_ = lean_ctor_get(v_x_119_, 1);
lean_inc(v_tail_122_);
lean_dec_ref_known(v_x_119_, 2);
v_snd_123_ = lean_ctor_get(v_head_120_, 1);
lean_inc_n(v_snd_123_, 2);
lean_dec(v_head_120_);
v_loss_124_ = lean_ctor_get(v_fst_121_, 0);
lean_inc_ref(v_loss_124_);
v_price_125_ = lean_ctor_get(v_fst_121_, 2);
lean_inc_ref(v_price_125_);
lean_dec(v_fst_121_);
v___x_126_ = lean_apply_1(v_loss_124_, v_snd_123_);
v___x_127_ = lean_nat_add(v_x_118_, v___x_126_);
lean_dec(v___x_126_);
lean_dec(v_x_118_);
v___x_128_ = lean_apply_1(v_price_125_, v_snd_123_);
v___x_129_ = lean_nat_add(v___x_127_, v___x_128_);
lean_dec(v___x_128_);
lean_dec(v___x_127_);
v_x_118_ = v___x_129_;
v_x_119_ = v_tail_122_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_scheduleCost___redArg(lean_object* v_rs_131_, lean_object* v_as_132_){
_start:
{
lean_object* v___x_133_; lean_object* v___x_134_; lean_object* v___x_135_; 
v___x_133_ = lean_unsigned_to_nat(0u);
v___x_134_ = l_List_zipWith___at___00List_zip_spec__0___redArg(v_rs_131_, v_as_132_);
v___x_135_ = lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_scheduleCost_spec__0___redArg(v___x_133_, v___x_134_);
return v___x_135_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_scheduleCost(lean_object* v_Action_136_, lean_object* v_Feedback_137_, lean_object* v_rs_138_, lean_object* v_as_139_){
_start:
{
lean_object* v___x_140_; 
v___x_140_ = lp_agiBlueprint_FrontierBlueprint_scheduleCost___redArg(v_rs_138_, v_as_139_);
return v___x_140_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_scheduleCost_spec__0(lean_object* v_Action_141_, lean_object* v_Feedback_142_, lean_object* v_x_143_, lean_object* v_x_144_){
_start:
{
lean_object* v___x_145_; 
v___x_145_ = lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_scheduleCost_spec__0___redArg(v_x_143_, v_x_144_);
return v___x_145_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_switches___redArg(lean_object* v_inst_146_, lean_object* v_x_147_){
_start:
{
if (lean_obj_tag(v_x_147_) == 0)
{
lean_object* v___x_148_; 
lean_dec_ref(v_inst_146_);
v___x_148_ = lean_unsigned_to_nat(0u);
return v___x_148_;
}
else
{
lean_object* v_head_149_; lean_object* v_tail_150_; lean_object* v___y_152_; 
v_head_149_ = lean_ctor_get(v_x_147_, 0);
lean_inc(v_head_149_);
v_tail_150_ = lean_ctor_get(v_x_147_, 1);
lean_inc(v_tail_150_);
lean_dec_ref_known(v_x_147_, 2);
if (lean_obj_tag(v_tail_150_) == 0)
{
lean_object* v___x_155_; 
lean_dec(v_head_149_);
lean_dec_ref(v_inst_146_);
v___x_155_ = lean_unsigned_to_nat(0u);
return v___x_155_;
}
else
{
lean_object* v_head_156_; lean_object* v___x_157_; uint8_t v___x_158_; 
v_head_156_ = lean_ctor_get(v_tail_150_, 0);
lean_inc_ref(v_inst_146_);
lean_inc(v_head_156_);
v___x_157_ = lean_apply_2(v_inst_146_, v_head_149_, v_head_156_);
v___x_158_ = lean_unbox(v___x_157_);
if (v___x_158_ == 0)
{
lean_object* v___x_159_; 
v___x_159_ = lean_unsigned_to_nat(1u);
v___y_152_ = v___x_159_;
goto v___jp_151_;
}
else
{
lean_object* v___x_160_; 
v___x_160_ = lean_unsigned_to_nat(0u);
v___y_152_ = v___x_160_;
goto v___jp_151_;
}
}
v___jp_151_:
{
lean_object* v___x_153_; lean_object* v___x_154_; 
v___x_153_ = lp_agiBlueprint_FrontierBlueprint_switches___redArg(v_inst_146_, v_tail_150_);
v___x_154_ = lean_nat_add(v___y_152_, v___x_153_);
lean_dec(v___x_153_);
return v___x_154_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_switches(lean_object* v_Action_161_, lean_object* v_inst_162_, lean_object* v_x_163_){
_start:
{
lean_object* v___x_164_; 
v___x_164_ = lp_agiBlueprint_FrontierBlueprint_switches___redArg(v_inst_162_, v_x_163_);
return v___x_164_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx___redArg(lean_object* v_x_165_){
_start:
{
if (lean_obj_tag(v_x_165_) == 0)
{
lean_object* v___x_166_; 
v___x_166_ = lean_unsigned_to_nat(0u);
return v___x_166_;
}
else
{
lean_object* v___x_167_; 
v___x_167_ = lean_unsigned_to_nat(1u);
return v___x_167_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx___redArg___boxed(lean_object* v_x_168_){
_start:
{
lean_object* v_res_169_; 
v_res_169_ = lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx___redArg(v_x_168_);
lean_dec_ref(v_x_168_);
return v_res_169_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx(lean_object* v_Query_170_, lean_object* v_Reply_171_, lean_object* v_Goal_172_, lean_object* v_Decision_173_, lean_object* v_x_174_){
_start:
{
lean_object* v___x_175_; 
v___x_175_ = lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx___redArg(v_x_174_);
return v___x_175_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx___boxed(lean_object* v_Query_176_, lean_object* v_Reply_177_, lean_object* v_Goal_178_, lean_object* v_Decision_179_, lean_object* v_x_180_){
_start:
{
lean_object* v_res_181_; 
v_res_181_ = lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorIdx(v_Query_176_, v_Reply_177_, v_Goal_178_, v_Decision_179_, v_x_180_);
lean_dec_ref(v_x_180_);
return v_res_181_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim___redArg(lean_object* v_t_182_, lean_object* v_k_183_){
_start:
{
if (lean_obj_tag(v_t_182_) == 0)
{
lean_object* v_a_184_; lean_object* v___x_185_; 
v_a_184_ = lean_ctor_get(v_t_182_, 0);
lean_inc(v_a_184_);
lean_dec_ref_known(v_t_182_, 1);
v___x_185_ = lean_apply_1(v_k_183_, v_a_184_);
return v___x_185_;
}
else
{
lean_object* v_a_186_; lean_object* v_a_187_; lean_object* v___x_188_; 
v_a_186_ = lean_ctor_get(v_t_182_, 0);
lean_inc(v_a_186_);
v_a_187_ = lean_ctor_get(v_t_182_, 1);
lean_inc_ref(v_a_187_);
lean_dec_ref_known(v_t_182_, 2);
v___x_188_ = lean_apply_2(v_k_183_, v_a_186_, v_a_187_);
return v___x_188_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim(lean_object* v_Query_189_, lean_object* v_Reply_190_, lean_object* v_Goal_191_, lean_object* v_Decision_192_, lean_object* v_motive_193_, lean_object* v_ctorIdx_194_, lean_object* v_t_195_, lean_object* v_h_196_, lean_object* v_k_197_){
_start:
{
lean_object* v___x_198_; 
v___x_198_ = lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim___redArg(v_t_195_, v_k_197_);
return v___x_198_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim___boxed(lean_object* v_Query_199_, lean_object* v_Reply_200_, lean_object* v_Goal_201_, lean_object* v_Decision_202_, lean_object* v_motive_203_, lean_object* v_ctorIdx_204_, lean_object* v_t_205_, lean_object* v_h_206_, lean_object* v_k_207_){
_start:
{
lean_object* v_res_208_; 
v_res_208_ = lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim(v_Query_199_, v_Reply_200_, v_Goal_201_, v_Decision_202_, v_motive_203_, v_ctorIdx_204_, v_t_205_, v_h_206_, v_k_207_);
lean_dec(v_ctorIdx_204_);
return v_res_208_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_commit_elim___redArg(lean_object* v_t_209_, lean_object* v_commit_210_){
_start:
{
lean_object* v___x_211_; 
v___x_211_ = lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim___redArg(v_t_209_, v_commit_210_);
return v___x_211_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_commit_elim(lean_object* v_Query_212_, lean_object* v_Reply_213_, lean_object* v_Goal_214_, lean_object* v_Decision_215_, lean_object* v_motive_216_, lean_object* v_t_217_, lean_object* v_h_218_, lean_object* v_commit_219_){
_start:
{
lean_object* v___x_220_; 
v___x_220_ = lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim___redArg(v_t_217_, v_commit_219_);
return v___x_220_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_probe_elim___redArg(lean_object* v_t_221_, lean_object* v_probe_222_){
_start:
{
lean_object* v___x_223_; 
v___x_223_ = lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim___redArg(v_t_221_, v_probe_222_);
return v___x_223_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ProbeTree_probe_elim(lean_object* v_Query_224_, lean_object* v_Reply_225_, lean_object* v_Goal_226_, lean_object* v_Decision_227_, lean_object* v_motive_228_, lean_object* v_t_229_, lean_object* v_h_230_, lean_object* v_probe_231_){
_start:
{
lean_object* v___x_232_; 
v___x_232_ = lp_agiBlueprint_FrontierBlueprint_ProbeTree_ctorElim___redArg(v_t_229_, v_probe_231_);
return v___x_232_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runProbe___redArg(lean_object* v_p_233_, lean_object* v_w_234_, lean_object* v_g_235_, lean_object* v_x_236_, lean_object* v_x_237_){
_start:
{
if (lean_obj_tag(v_x_237_) == 0)
{
lean_object* v_a_238_; lean_object* v___x_240_; uint8_t v_isShared_241_; uint8_t v_isSharedCheck_248_; 
v_a_238_ = lean_ctor_get(v_x_237_, 0);
v_isSharedCheck_248_ = !lean_is_exclusive(v_x_237_);
if (v_isSharedCheck_248_ == 0)
{
v___x_240_ = v_x_237_;
v_isShared_241_ = v_isSharedCheck_248_;
goto v_resetjp_239_;
}
else
{
lean_inc(v_a_238_);
lean_dec(v_x_237_);
v___x_240_ = lean_box(0);
v_isShared_241_ = v_isSharedCheck_248_;
goto v_resetjp_239_;
}
v_resetjp_239_:
{
lean_object* v_regret_242_; lean_object* v___x_243_; lean_object* v___x_244_; lean_object* v___x_246_; 
v_regret_242_ = lean_ctor_get(v_p_233_, 2);
lean_inc_ref(v_regret_242_);
lean_dec_ref(v_p_233_);
lean_inc(v_g_235_);
v___x_243_ = lean_apply_1(v_a_238_, v_g_235_);
v___x_244_ = lean_apply_3(v_regret_242_, v_w_234_, v_g_235_, v___x_243_);
if (v_isShared_241_ == 0)
{
lean_ctor_set_tag(v___x_240_, 1);
lean_ctor_set(v___x_240_, 0, v___x_244_);
v___x_246_ = v___x_240_;
goto v_reusejp_245_;
}
else
{
lean_object* v_reuseFailAlloc_247_; 
v_reuseFailAlloc_247_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_247_, 0, v___x_244_);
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
lean_object* v_a_249_; lean_object* v_a_250_; lean_object* v_zero_251_; uint8_t v_isZero_252_; 
v_a_249_ = lean_ctor_get(v_x_237_, 0);
lean_inc(v_a_249_);
v_a_250_ = lean_ctor_get(v_x_237_, 1);
lean_inc_ref(v_a_250_);
lean_dec_ref_known(v_x_237_, 2);
v_zero_251_ = lean_unsigned_to_nat(0u);
v_isZero_252_ = lean_nat_dec_eq(v_x_236_, v_zero_251_);
if (v_isZero_252_ == 1)
{
lean_object* v___x_253_; 
lean_dec_ref(v_a_250_);
lean_dec(v_a_249_);
lean_dec(v_g_235_);
lean_dec(v_w_234_);
lean_dec_ref(v_p_233_);
v___x_253_ = lean_box(0);
return v___x_253_;
}
else
{
lean_object* v_answer_254_; lean_object* v_price_255_; lean_object* v_one_256_; lean_object* v_n_257_; lean_object* v___x_258_; lean_object* v___x_259_; lean_object* v___x_260_; 
v_answer_254_ = lean_ctor_get(v_p_233_, 0);
v_price_255_ = lean_ctor_get(v_p_233_, 1);
lean_inc_ref(v_price_255_);
v_one_256_ = lean_unsigned_to_nat(1u);
v_n_257_ = lean_nat_sub(v_x_236_, v_one_256_);
lean_inc(v_answer_254_);
lean_inc(v_a_249_);
lean_inc(v_w_234_);
v___x_258_ = lean_apply_2(v_answer_254_, v_w_234_, v_a_249_);
v___x_259_ = lean_apply_1(v_a_250_, v___x_258_);
v___x_260_ = lp_agiBlueprint_FrontierBlueprint_runProbe___redArg(v_p_233_, v_w_234_, v_g_235_, v_n_257_, v___x_259_);
lean_dec(v_n_257_);
if (lean_obj_tag(v___x_260_) == 0)
{
lean_dec_ref(v_price_255_);
lean_dec(v_a_249_);
return v___x_260_;
}
else
{
lean_object* v_val_261_; lean_object* v___x_263_; uint8_t v_isShared_264_; uint8_t v_isSharedCheck_270_; 
v_val_261_ = lean_ctor_get(v___x_260_, 0);
v_isSharedCheck_270_ = !lean_is_exclusive(v___x_260_);
if (v_isSharedCheck_270_ == 0)
{
v___x_263_ = v___x_260_;
v_isShared_264_ = v_isSharedCheck_270_;
goto v_resetjp_262_;
}
else
{
lean_inc(v_val_261_);
lean_dec(v___x_260_);
v___x_263_ = lean_box(0);
v_isShared_264_ = v_isSharedCheck_270_;
goto v_resetjp_262_;
}
v_resetjp_262_:
{
lean_object* v___x_265_; lean_object* v___x_266_; lean_object* v___x_268_; 
v___x_265_ = lean_apply_1(v_price_255_, v_a_249_);
v___x_266_ = lean_nat_add(v_val_261_, v___x_265_);
lean_dec(v___x_265_);
lean_dec(v_val_261_);
if (v_isShared_264_ == 0)
{
lean_ctor_set(v___x_263_, 0, v___x_266_);
v___x_268_ = v___x_263_;
goto v_reusejp_267_;
}
else
{
lean_object* v_reuseFailAlloc_269_; 
v_reuseFailAlloc_269_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_269_, 0, v___x_266_);
v___x_268_ = v_reuseFailAlloc_269_;
goto v_reusejp_267_;
}
v_reusejp_267_:
{
return v___x_268_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runProbe___redArg___boxed(lean_object* v_p_271_, lean_object* v_w_272_, lean_object* v_g_273_, lean_object* v_x_274_, lean_object* v_x_275_){
_start:
{
lean_object* v_res_276_; 
v_res_276_ = lp_agiBlueprint_FrontierBlueprint_runProbe___redArg(v_p_271_, v_w_272_, v_g_273_, v_x_274_, v_x_275_);
lean_dec(v_x_274_);
return v_res_276_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runProbe(lean_object* v_World_277_, lean_object* v_Query_278_, lean_object* v_Reply_279_, lean_object* v_Goal_280_, lean_object* v_Decision_281_, lean_object* v_p_282_, lean_object* v_w_283_, lean_object* v_g_284_, lean_object* v_x_285_, lean_object* v_x_286_){
_start:
{
lean_object* v___x_287_; 
v___x_287_ = lp_agiBlueprint_FrontierBlueprint_runProbe___redArg(v_p_282_, v_w_283_, v_g_284_, v_x_285_, v_x_286_);
return v___x_287_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runProbe___boxed(lean_object* v_World_288_, lean_object* v_Query_289_, lean_object* v_Reply_290_, lean_object* v_Goal_291_, lean_object* v_Decision_292_, lean_object* v_p_293_, lean_object* v_w_294_, lean_object* v_g_295_, lean_object* v_x_296_, lean_object* v_x_297_){
_start:
{
lean_object* v_res_298_; 
v_res_298_ = lp_agiBlueprint_FrontierBlueprint_runProbe(v_World_288_, v_Query_289_, v_Reply_290_, v_Goal_291_, v_Decision_292_, v_p_293_, v_w_294_, v_g_295_, v_x_296_, v_x_297_);
lean_dec(v_x_296_);
return v_res_298_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx___redArg(lean_object* v_x_299_){
_start:
{
switch(lean_obj_tag(v_x_299_))
{
case 0:
{
lean_object* v___x_300_; 
v___x_300_ = lean_unsigned_to_nat(0u);
return v___x_300_;
}
case 1:
{
lean_object* v___x_301_; 
v___x_301_ = lean_unsigned_to_nat(1u);
return v___x_301_;
}
case 2:
{
lean_object* v___x_302_; 
v___x_302_ = lean_unsigned_to_nat(2u);
return v___x_302_;
}
default: 
{
lean_object* v___x_303_; 
v___x_303_ = lean_unsigned_to_nat(3u);
return v___x_303_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx___redArg___boxed(lean_object* v_x_304_){
_start:
{
lean_object* v_res_305_; 
v_res_305_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx___redArg(v_x_304_);
lean_dec_ref(v_x_304_);
return v_res_305_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx(lean_object* v_Action_306_, lean_object* v_Probe_307_, lean_object* v_Recall_308_, lean_object* v_Revision_309_, lean_object* v_x_310_){
_start:
{
lean_object* v___x_311_; 
v___x_311_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx___redArg(v_x_310_);
return v___x_311_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx___boxed(lean_object* v_Action_312_, lean_object* v_Probe_313_, lean_object* v_Recall_314_, lean_object* v_Revision_315_, lean_object* v_x_316_){
_start:
{
lean_object* v_res_317_; 
v_res_317_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorIdx(v_Action_312_, v_Probe_313_, v_Recall_314_, v_Revision_315_, v_x_316_);
lean_dec_ref(v_x_316_);
return v_res_317_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(lean_object* v_t_318_, lean_object* v_k_319_){
_start:
{
lean_object* v_a_320_; lean_object* v___x_321_; 
v_a_320_ = lean_ctor_get(v_t_318_, 0);
lean_inc(v_a_320_);
lean_dec_ref(v_t_318_);
v___x_321_ = lean_apply_1(v_k_319_, v_a_320_);
return v___x_321_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorElim(lean_object* v_Action_322_, lean_object* v_Probe_323_, lean_object* v_Recall_324_, lean_object* v_Revision_325_, lean_object* v_motive_326_, lean_object* v_ctorIdx_327_, lean_object* v_t_328_, lean_object* v_h_329_, lean_object* v_k_330_){
_start:
{
lean_object* v___x_331_; 
v___x_331_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(v_t_328_, v_k_330_);
return v___x_331_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___boxed(lean_object* v_Action_332_, lean_object* v_Probe_333_, lean_object* v_Recall_334_, lean_object* v_Revision_335_, lean_object* v_motive_336_, lean_object* v_ctorIdx_337_, lean_object* v_t_338_, lean_object* v_h_339_, lean_object* v_k_340_){
_start:
{
lean_object* v_res_341_; 
v_res_341_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorElim(v_Action_332_, v_Probe_333_, v_Recall_334_, v_Revision_335_, v_motive_336_, v_ctorIdx_337_, v_t_338_, v_h_339_, v_k_340_);
lean_dec(v_ctorIdx_337_);
return v_res_341_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_act_elim___redArg(lean_object* v_t_342_, lean_object* v_act_343_){
_start:
{
lean_object* v___x_344_; 
v___x_344_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(v_t_342_, v_act_343_);
return v___x_344_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_act_elim(lean_object* v_Action_345_, lean_object* v_Probe_346_, lean_object* v_Recall_347_, lean_object* v_Revision_348_, lean_object* v_motive_349_, lean_object* v_t_350_, lean_object* v_h_351_, lean_object* v_act_352_){
_start:
{
lean_object* v___x_353_; 
v___x_353_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(v_t_350_, v_act_352_);
return v___x_353_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_sense_elim___redArg(lean_object* v_t_354_, lean_object* v_sense_355_){
_start:
{
lean_object* v___x_356_; 
v___x_356_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(v_t_354_, v_sense_355_);
return v___x_356_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_sense_elim(lean_object* v_Action_357_, lean_object* v_Probe_358_, lean_object* v_Recall_359_, lean_object* v_Revision_360_, lean_object* v_motive_361_, lean_object* v_t_362_, lean_object* v_h_363_, lean_object* v_sense_364_){
_start:
{
lean_object* v___x_365_; 
v___x_365_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(v_t_362_, v_sense_364_);
return v___x_365_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_recall_elim___redArg(lean_object* v_t_366_, lean_object* v_recall_367_){
_start:
{
lean_object* v___x_368_; 
v___x_368_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(v_t_366_, v_recall_367_);
return v___x_368_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_recall_elim(lean_object* v_Action_369_, lean_object* v_Probe_370_, lean_object* v_Recall_371_, lean_object* v_Revision_372_, lean_object* v_motive_373_, lean_object* v_t_374_, lean_object* v_h_375_, lean_object* v_recall_376_){
_start:
{
lean_object* v___x_377_; 
v___x_377_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(v_t_374_, v_recall_376_);
return v___x_377_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_revise_elim___redArg(lean_object* v_t_378_, lean_object* v_revise_379_){
_start:
{
lean_object* v___x_380_; 
v___x_380_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(v_t_378_, v_revise_379_);
return v___x_380_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_Move_revise_elim(lean_object* v_Action_381_, lean_object* v_Probe_382_, lean_object* v_Recall_383_, lean_object* v_Revision_384_, lean_object* v_motive_385_, lean_object* v_t_386_, lean_object* v_h_387_, lean_object* v_revise_388_){
_start:
{
lean_object* v___x_389_; 
v___x_389_ = lp_agiBlueprint_FrontierBlueprint_Move_ctorElim___redArg(v_t_386_, v_revise_388_);
return v___x_389_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runHorizon___redArg(lean_object* v_p_390_, lean_object* v_policy_391_, lean_object* v_x_392_, lean_object* v_x_393_, lean_object* v_x_394_){
_start:
{
lean_object* v_zero_395_; uint8_t v_isZero_396_; 
v_zero_395_ = lean_unsigned_to_nat(0u);
v_isZero_396_ = lean_nat_dec_eq(v_x_392_, v_zero_395_);
if (v_isZero_396_ == 1)
{
lean_dec(v_x_394_);
lean_dec(v_x_393_);
lean_dec(v_policy_391_);
lean_dec_ref(v_p_390_);
return v_zero_395_;
}
else
{
lean_object* v_observe_397_; lean_object* v_transition_398_; lean_object* v___x_399_; lean_object* v_cmd_400_; lean_object* v___x_401_; lean_object* v_fst_402_; lean_object* v_snd_403_; lean_object* v___x_405_; uint8_t v_isShared_406_; uint8_t v_isSharedCheck_416_; 
v_observe_397_ = lean_ctor_get(v_p_390_, 0);
v_transition_398_ = lean_ctor_get(v_p_390_, 1);
lean_inc(v_observe_397_);
lean_inc(v_x_393_);
v___x_399_ = lean_apply_1(v_observe_397_, v_x_393_);
lean_inc(v_policy_391_);
lean_inc(v_x_394_);
v_cmd_400_ = lean_apply_2(v_policy_391_, v___x_399_, v_x_394_);
lean_inc_ref(v_transition_398_);
lean_inc(v_cmd_400_);
v___x_401_ = lean_apply_2(v_transition_398_, v_x_393_, v_cmd_400_);
v_fst_402_ = lean_ctor_get(v___x_401_, 0);
v_snd_403_ = lean_ctor_get(v___x_401_, 1);
v_isSharedCheck_416_ = !lean_is_exclusive(v___x_401_);
if (v_isSharedCheck_416_ == 0)
{
v___x_405_ = v___x_401_;
v_isShared_406_ = v_isSharedCheck_416_;
goto v_resetjp_404_;
}
else
{
lean_inc(v_snd_403_);
lean_inc(v_fst_402_);
lean_dec(v___x_401_);
v___x_405_ = lean_box(0);
v_isShared_406_ = v_isSharedCheck_416_;
goto v_resetjp_404_;
}
v_resetjp_404_:
{
lean_object* v_one_407_; lean_object* v_n_408_; lean_object* v___x_409_; lean_object* v___x_411_; 
v_one_407_ = lean_unsigned_to_nat(1u);
v_n_408_ = lean_nat_sub(v_x_392_, v_one_407_);
lean_inc(v_observe_397_);
lean_inc(v_fst_402_);
v___x_409_ = lean_apply_1(v_observe_397_, v_fst_402_);
if (v_isShared_406_ == 0)
{
lean_ctor_set(v___x_405_, 1, v___x_409_);
lean_ctor_set(v___x_405_, 0, v_cmd_400_);
v___x_411_ = v___x_405_;
goto v_reusejp_410_;
}
else
{
lean_object* v_reuseFailAlloc_415_; 
v_reuseFailAlloc_415_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_415_, 0, v_cmd_400_);
lean_ctor_set(v_reuseFailAlloc_415_, 1, v___x_409_);
v___x_411_ = v_reuseFailAlloc_415_;
goto v_reusejp_410_;
}
v_reusejp_410_:
{
lean_object* v___x_412_; lean_object* v___x_413_; lean_object* v___x_414_; 
v___x_412_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_412_, 0, v___x_411_);
lean_ctor_set(v___x_412_, 1, v_x_394_);
v___x_413_ = lp_agiBlueprint_FrontierBlueprint_runHorizon___redArg(v_p_390_, v_policy_391_, v_n_408_, v_fst_402_, v___x_412_);
lean_dec(v_n_408_);
v___x_414_ = lean_nat_add(v_snd_403_, v___x_413_);
lean_dec(v___x_413_);
lean_dec(v_snd_403_);
return v___x_414_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runHorizon___redArg___boxed(lean_object* v_p_417_, lean_object* v_policy_418_, lean_object* v_x_419_, lean_object* v_x_420_, lean_object* v_x_421_){
_start:
{
lean_object* v_res_422_; 
v_res_422_ = lp_agiBlueprint_FrontierBlueprint_runHorizon___redArg(v_p_417_, v_policy_418_, v_x_419_, v_x_420_, v_x_421_);
lean_dec(v_x_419_);
return v_res_422_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runHorizon(lean_object* v_State_423_, lean_object* v_Command_424_, lean_object* v_Observation_425_, lean_object* v_p_426_, lean_object* v_policy_427_, lean_object* v_x_428_, lean_object* v_x_429_, lean_object* v_x_430_){
_start:
{
lean_object* v___x_431_; 
v___x_431_ = lp_agiBlueprint_FrontierBlueprint_runHorizon___redArg(v_p_426_, v_policy_427_, v_x_428_, v_x_429_, v_x_430_);
return v___x_431_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_runHorizon___boxed(lean_object* v_State_432_, lean_object* v_Command_433_, lean_object* v_Observation_434_, lean_object* v_p_435_, lean_object* v_policy_436_, lean_object* v_x_437_, lean_object* v_x_438_, lean_object* v_x_439_){
_start:
{
lean_object* v_res_440_; 
v_res_440_ = lp_agiBlueprint_FrontierBlueprint_runHorizon(v_State_432_, v_Command_433_, v_Observation_434_, v_p_435_, v_policy_436_, v_x_437_, v_x_438_, v_x_439_);
lean_dec(v_x_437_);
return v_res_440_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_lastArrived___redArg(lean_object* v_arrived_441_){
_start:
{
uint8_t v___x_442_; lean_object* v___x_443_; lean_object* v___x_444_; uint8_t v___x_445_; 
v___x_442_ = 0;
v___x_443_ = lean_box(v___x_442_);
v___x_444_ = l_List_getLastD___redArg(v_arrived_441_, v___x_443_);
lean_dec(v___x_443_);
v___x_445_ = lean_unbox(v___x_444_);
lean_dec(v___x_444_);
return v___x_445_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_lastArrived___redArg___boxed(lean_object* v_arrived_446_){
_start:
{
uint8_t v_res_447_; lean_object* v_r_448_; 
v_res_447_ = lp_agiBlueprint_FrontierBlueprint_lastArrived___redArg(v_arrived_446_);
lean_dec(v_arrived_446_);
v_r_448_ = lean_box(v_res_447_);
return v_r_448_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_lastArrived(lean_object* v_x_449_, lean_object* v_arrived_450_){
_start:
{
uint8_t v___x_451_; 
v___x_451_ = lp_agiBlueprint_FrontierBlueprint_lastArrived___redArg(v_arrived_450_);
return v___x_451_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_lastArrived___boxed(lean_object* v_x_452_, lean_object* v_arrived_453_){
_start:
{
uint8_t v_res_454_; lean_object* v_r_455_; 
v_res_454_ = lp_agiBlueprint_FrontierBlueprint_lastArrived(v_x_452_, v_arrived_453_);
lean_dec(v_arrived_453_);
lean_dec(v_x_452_);
v_r_455_ = lean_box(v_res_454_);
return v_r_455_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom(lean_object* v_predict_458_, lean_object* v_delay_459_, lean_object* v_x_460_, lean_object* v_x_461_){
_start:
{
if (lean_obj_tag(v_x_461_) == 0)
{
lean_object* v___x_462_; 
lean_dec(v_x_460_);
lean_dec_ref(v_predict_458_);
v___x_462_ = lean_unsigned_to_nat(0u);
return v___x_462_;
}
else
{
lean_object* v_head_463_; lean_object* v_tail_464_; lean_object* v___x_466_; uint8_t v_isShared_467_; uint8_t v_isSharedCheck_489_; 
v_head_463_ = lean_ctor_get(v_x_461_, 0);
v_tail_464_ = lean_ctor_get(v_x_461_, 1);
v_isSharedCheck_489_ = !lean_is_exclusive(v_x_461_);
if (v_isSharedCheck_489_ == 0)
{
v___x_466_ = v_x_461_;
v_isShared_467_ = v_isSharedCheck_489_;
goto v_resetjp_465_;
}
else
{
lean_inc(v_tail_464_);
lean_inc(v_head_463_);
lean_dec(v_x_461_);
v___x_466_ = lean_box(0);
v_isShared_467_ = v_isSharedCheck_489_;
goto v_resetjp_465_;
}
v_resetjp_465_:
{
lean_object* v___y_469_; lean_object* v___x_481_; lean_object* v___x_482_; lean_object* v___x_483_; lean_object* v_arrived_484_; lean_object* v_guess_485_; uint8_t v___x_486_; 
v___x_481_ = l_List_lengthTR___redArg(v_x_460_);
v___x_482_ = lean_nat_sub(v___x_481_, v_delay_459_);
v___x_483_ = ((lean_object*)(lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom___closed__0));
lean_inc(v_x_460_);
v_arrived_484_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v_x_460_, v_x_460_, v___x_482_, v___x_483_);
lean_inc_ref(v_predict_458_);
v_guess_485_ = lean_apply_2(v_predict_458_, v___x_481_, v_arrived_484_);
v___x_486_ = lean_unbox(v_guess_485_);
if (v___x_486_ == 0)
{
uint8_t v___x_487_; 
v___x_487_ = lean_unbox(v_head_463_);
if (v___x_487_ == 0)
{
goto v___jp_479_;
}
else
{
goto v___jp_477_;
}
}
else
{
uint8_t v___x_488_; 
v___x_488_ = lean_unbox(v_head_463_);
if (v___x_488_ == 0)
{
goto v___jp_477_;
}
else
{
goto v___jp_479_;
}
}
v___jp_468_:
{
lean_object* v___x_470_; lean_object* v___x_472_; 
v___x_470_ = lean_box(0);
if (v_isShared_467_ == 0)
{
lean_ctor_set(v___x_466_, 1, v___x_470_);
v___x_472_ = v___x_466_;
goto v_reusejp_471_;
}
else
{
lean_object* v_reuseFailAlloc_476_; 
v_reuseFailAlloc_476_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_476_, 0, v_head_463_);
lean_ctor_set(v_reuseFailAlloc_476_, 1, v___x_470_);
v___x_472_ = v_reuseFailAlloc_476_;
goto v_reusejp_471_;
}
v_reusejp_471_:
{
lean_object* v___x_473_; lean_object* v___x_474_; lean_object* v___x_475_; 
v___x_473_ = l_List_appendTR___redArg(v_x_460_, v___x_472_);
v___x_474_ = lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom(v_predict_458_, v_delay_459_, v___x_473_, v_tail_464_);
v___x_475_ = lean_nat_add(v___y_469_, v___x_474_);
lean_dec(v___x_474_);
return v___x_475_;
}
}
v___jp_477_:
{
lean_object* v___x_478_; 
v___x_478_ = lean_unsigned_to_nat(1u);
v___y_469_ = v___x_478_;
goto v___jp_468_;
}
v___jp_479_:
{
lean_object* v___x_480_; 
v___x_480_ = lean_unsigned_to_nat(0u);
v___y_469_ = v___x_480_;
goto v___jp_468_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom___boxed(lean_object* v_predict_490_, lean_object* v_delay_491_, lean_object* v_x_492_, lean_object* v_x_493_){
_start:
{
lean_object* v_res_494_; 
v_res_494_ = lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom(v_predict_490_, v_delay_491_, v_x_492_, v_x_493_);
lean_dec(v_delay_491_);
return v_res_494_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_delayedMistakes(lean_object* v_predict_495_, lean_object* v_delay_496_, lean_object* v_labels_497_){
_start:
{
lean_object* v___x_498_; lean_object* v___x_499_; 
v___x_498_ = lean_box(0);
v___x_499_ = lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom(v_predict_495_, v_delay_496_, v___x_498_, v_labels_497_);
return v___x_499_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_delayedMistakes___boxed(lean_object* v_predict_500_, lean_object* v_delay_501_, lean_object* v_labels_502_){
_start:
{
lean_object* v_res_503_; 
v_res_503_ = lp_agiBlueprint_FrontierBlueprint_delayedMistakes(v_predict_500_, v_delay_501_, v_labels_502_);
lean_dec(v_delay_501_);
return v_res_503_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_delayedMistakesFrom_match__1_splitter___redArg(lean_object* v_x_504_, lean_object* v_x_505_, lean_object* v_h__1_506_, lean_object* v_h__2_507_){
_start:
{
if (lean_obj_tag(v_x_505_) == 0)
{
lean_object* v___x_508_; 
lean_dec(v_h__2_507_);
v___x_508_ = lean_apply_1(v_h__1_506_, v_x_504_);
return v___x_508_;
}
else
{
lean_object* v_head_509_; lean_object* v_tail_510_; lean_object* v___x_511_; 
lean_dec(v_h__1_506_);
v_head_509_ = lean_ctor_get(v_x_505_, 0);
lean_inc(v_head_509_);
v_tail_510_ = lean_ctor_get(v_x_505_, 1);
lean_inc(v_tail_510_);
lean_dec_ref_known(v_x_505_, 2);
v___x_511_ = lean_apply_3(v_h__2_507_, v_x_504_, v_head_509_, v_tail_510_);
return v___x_511_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_delayedMistakesFrom_match__1_splitter(lean_object* v_motive_512_, lean_object* v_x_513_, lean_object* v_x_514_, lean_object* v_h__1_515_, lean_object* v_h__2_516_){
_start:
{
if (lean_obj_tag(v_x_514_) == 0)
{
lean_object* v___x_517_; 
lean_dec(v_h__2_516_);
v___x_517_ = lean_apply_1(v_h__1_515_, v_x_513_);
return v___x_517_;
}
else
{
lean_object* v_head_518_; lean_object* v_tail_519_; lean_object* v___x_520_; 
lean_dec(v_h__1_515_);
v_head_518_ = lean_ctor_get(v_x_514_, 0);
lean_inc(v_head_518_);
v_tail_519_ = lean_ctor_get(v_x_514_, 1);
lean_inc(v_tail_519_);
lean_dec_ref_known(v_x_514_, 2);
v___x_520_ = lean_apply_3(v_h__2_516_, v_x_513_, v_head_518_, v_tail_519_);
return v___x_520_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_F1Window_sumBefore(lean_object* v_x_521_, lean_object* v_x_522_){
_start:
{
lean_object* v_zero_523_; uint8_t v_isZero_524_; 
v_zero_523_ = lean_unsigned_to_nat(0u);
v_isZero_524_ = lean_nat_dec_eq(v_x_521_, v_zero_523_);
if (v_isZero_524_ == 1)
{
lean_dec_ref(v_x_522_);
return v_zero_523_;
}
else
{
lean_object* v_one_525_; lean_object* v_n_526_; lean_object* v___x_527_; lean_object* v___x_528_; lean_object* v___x_529_; 
v_one_525_ = lean_unsigned_to_nat(1u);
v_n_526_ = lean_nat_sub(v_x_521_, v_one_525_);
lean_inc_ref(v_x_522_);
v___x_527_ = lp_agiBlueprint_FrontierBlueprint_F1Window_sumBefore(v_n_526_, v_x_522_);
v___x_528_ = lean_apply_1(v_x_522_, v_n_526_);
v___x_529_ = lean_nat_add(v___x_527_, v___x_528_);
lean_dec(v___x_528_);
lean_dec(v___x_527_);
return v___x_529_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_F1Window_sumBefore___boxed(lean_object* v_x_530_, lean_object* v_x_531_){
_start:
{
lean_object* v_res_532_; 
v_res_532_ = lp_agiBlueprint_FrontierBlueprint_F1Window_sumBefore(v_x_530_, v_x_531_);
lean_dec(v_x_530_);
return v_res_532_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_sumBefore_match__1_splitter___redArg(lean_object* v_x_533_, lean_object* v_x_534_, lean_object* v_h__1_535_, lean_object* v_h__2_536_){
_start:
{
lean_object* v_zero_537_; uint8_t v_isZero_538_; 
v_zero_537_ = lean_unsigned_to_nat(0u);
v_isZero_538_ = lean_nat_dec_eq(v_x_533_, v_zero_537_);
if (v_isZero_538_ == 1)
{
lean_object* v___x_539_; 
lean_dec(v_h__2_536_);
v___x_539_ = lean_apply_1(v_h__1_535_, v_x_534_);
return v___x_539_;
}
else
{
lean_object* v_one_540_; lean_object* v_n_541_; lean_object* v___x_542_; 
lean_dec(v_h__1_535_);
v_one_540_ = lean_unsigned_to_nat(1u);
v_n_541_ = lean_nat_sub(v_x_533_, v_one_540_);
v___x_542_ = lean_apply_2(v_h__2_536_, v_n_541_, v_x_534_);
return v___x_542_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_sumBefore_match__1_splitter___redArg___boxed(lean_object* v_x_543_, lean_object* v_x_544_, lean_object* v_h__1_545_, lean_object* v_h__2_546_){
_start:
{
lean_object* v_res_547_; 
v_res_547_ = lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_sumBefore_match__1_splitter___redArg(v_x_543_, v_x_544_, v_h__1_545_, v_h__2_546_);
lean_dec(v_x_543_);
return v_res_547_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_sumBefore_match__1_splitter(lean_object* v_motive_548_, lean_object* v_x_549_, lean_object* v_x_550_, lean_object* v_h__1_551_, lean_object* v_h__2_552_){
_start:
{
lean_object* v_zero_553_; uint8_t v_isZero_554_; 
v_zero_553_ = lean_unsigned_to_nat(0u);
v_isZero_554_ = lean_nat_dec_eq(v_x_549_, v_zero_553_);
if (v_isZero_554_ == 1)
{
lean_object* v___x_555_; 
lean_dec(v_h__2_552_);
v___x_555_ = lean_apply_1(v_h__1_551_, v_x_550_);
return v___x_555_;
}
else
{
lean_object* v_one_556_; lean_object* v_n_557_; lean_object* v___x_558_; 
lean_dec(v_h__1_551_);
v_one_556_ = lean_unsigned_to_nat(1u);
v_n_557_ = lean_nat_sub(v_x_549_, v_one_556_);
v___x_558_ = lean_apply_2(v_h__2_552_, v_n_557_, v_x_550_);
return v___x_558_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_sumBefore_match__1_splitter___boxed(lean_object* v_motive_559_, lean_object* v_x_560_, lean_object* v_x_561_, lean_object* v_h__1_562_, lean_object* v_h__2_563_){
_start:
{
lean_object* v_res_564_; 
v_res_564_ = lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_sumBefore_match__1_splitter(v_motive_559_, v_x_560_, v_x_561_, v_h__1_562_, v_h__2_563_);
lean_dec(v_x_560_);
return v_res_564_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_F1Window_inWindow(lean_object* v_s_565_, lean_object* v_w_566_, lean_object* v_t_567_){
_start:
{
uint8_t v___x_568_; 
v___x_568_ = lean_nat_dec_le(v_s_565_, v_t_567_);
if (v___x_568_ == 0)
{
lean_object* v___x_569_; 
v___x_569_ = lean_unsigned_to_nat(0u);
return v___x_569_;
}
else
{
lean_object* v___x_570_; uint8_t v___x_571_; 
v___x_570_ = lean_nat_add(v_s_565_, v_w_566_);
v___x_571_ = lean_nat_dec_lt(v_t_567_, v___x_570_);
lean_dec(v___x_570_);
if (v___x_571_ == 0)
{
lean_object* v___x_572_; 
v___x_572_ = lean_unsigned_to_nat(0u);
return v___x_572_;
}
else
{
lean_object* v___x_573_; 
v___x_573_ = lean_unsigned_to_nat(1u);
return v___x_573_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_F1Window_inWindow___boxed(lean_object* v_s_574_, lean_object* v_w_575_, lean_object* v_t_576_){
_start:
{
lean_object* v_res_577_; 
v_res_577_ = lp_agiBlueprint_FrontierBlueprint_F1Window_inWindow(v_s_574_, v_w_575_, v_t_576_);
lean_dec(v_t_576_);
lean_dec(v_w_575_);
lean_dec(v_s_574_);
return v_res_577_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_errorAt(lean_object* v_predict_578_, lean_object* v_delay_579_, lean_object* v_labels_580_, lean_object* v_t_581_){
_start:
{
lean_object* v___x_582_; lean_object* v___x_583_; lean_object* v___x_584_; lean_object* v___x_585_; lean_object* v___x_586_; uint8_t v___y_588_; lean_object* v___x_592_; 
v___x_582_ = lean_nat_sub(v_t_581_, v_delay_579_);
v___x_583_ = lean_unsigned_to_nat(0u);
v___x_584_ = ((lean_object*)(lp_agiBlueprint_FrontierBlueprint_delayedMistakesFrom___closed__0));
lean_inc(v_labels_580_);
v___x_585_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v_labels_580_, v_labels_580_, v___x_582_, v___x_584_);
lean_inc(v_t_581_);
v___x_586_ = lean_apply_2(v_predict_578_, v_t_581_, v___x_585_);
v___x_592_ = l_List_get_x3fInternal___redArg(v_labels_580_, v_t_581_);
lean_dec(v_labels_580_);
if (lean_obj_tag(v___x_592_) == 0)
{
uint8_t v___x_593_; 
v___x_593_ = 0;
v___y_588_ = v___x_593_;
goto v___jp_587_;
}
else
{
lean_object* v_val_594_; uint8_t v___x_595_; 
v_val_594_ = lean_ctor_get(v___x_592_, 0);
lean_inc(v_val_594_);
lean_dec_ref_known(v___x_592_, 1);
v___x_595_ = lean_unbox(v_val_594_);
lean_dec(v_val_594_);
v___y_588_ = v___x_595_;
goto v___jp_587_;
}
v___jp_587_:
{
uint8_t v___x_589_; 
v___x_589_ = lean_unbox(v___x_586_);
if (v___x_589_ == 0)
{
if (v___y_588_ == 0)
{
return v___x_583_;
}
else
{
lean_object* v___x_590_; 
v___x_590_ = lean_unsigned_to_nat(1u);
return v___x_590_;
}
}
else
{
if (v___y_588_ == 0)
{
lean_object* v___x_591_; 
v___x_591_ = lean_unsigned_to_nat(1u);
return v___x_591_;
}
else
{
return v___x_583_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_errorAt___boxed(lean_object* v_predict_596_, lean_object* v_delay_597_, lean_object* v_labels_598_, lean_object* v_t_599_){
_start:
{
lean_object* v_res_600_; 
v_res_600_ = lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_errorAt(v_predict_596_, v_delay_597_, v_labels_598_, v_t_599_);
lean_dec(v_delay_597_);
return v_res_600_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt(lean_object* v_labels_601_, lean_object* v_x_602_){
_start:
{
uint8_t v___y_604_; lean_object* v___y_605_; uint8_t v___y_606_; lean_object* v_zero_609_; uint8_t v_isZero_610_; 
v_zero_609_ = lean_unsigned_to_nat(0u);
v_isZero_610_ = lean_nat_dec_eq(v_x_602_, v_zero_609_);
if (v_isZero_610_ == 1)
{
return v_zero_609_;
}
else
{
lean_object* v_one_611_; lean_object* v_n_612_; uint8_t v___y_614_; lean_object* v___x_619_; 
v_one_611_ = lean_unsigned_to_nat(1u);
v_n_612_ = lean_nat_sub(v_x_602_, v_one_611_);
lean_inc(v_n_612_);
v___x_619_ = l_List_get_x3fInternal___redArg(v_labels_601_, v_n_612_);
if (lean_obj_tag(v___x_619_) == 0)
{
v___y_614_ = v_isZero_610_;
goto v___jp_613_;
}
else
{
lean_object* v_val_620_; uint8_t v___x_621_; 
v_val_620_ = lean_ctor_get(v___x_619_, 0);
lean_inc(v_val_620_);
lean_dec_ref_known(v___x_619_, 1);
v___x_621_ = lean_unbox(v_val_620_);
lean_dec(v_val_620_);
v___y_614_ = v___x_621_;
goto v___jp_613_;
}
v___jp_613_:
{
lean_object* v___x_615_; lean_object* v___x_616_; 
v___x_615_ = lean_nat_add(v_n_612_, v_one_611_);
lean_dec(v_n_612_);
v___x_616_ = l_List_get_x3fInternal___redArg(v_labels_601_, v___x_615_);
if (lean_obj_tag(v___x_616_) == 0)
{
v___y_604_ = v___y_614_;
v___y_605_ = v_one_611_;
v___y_606_ = v_isZero_610_;
goto v___jp_603_;
}
else
{
lean_object* v_val_617_; uint8_t v___x_618_; 
v_val_617_ = lean_ctor_get(v___x_616_, 0);
lean_inc(v_val_617_);
lean_dec_ref_known(v___x_616_, 1);
v___x_618_ = lean_unbox(v_val_617_);
lean_dec(v_val_617_);
v___y_604_ = v___y_614_;
v___y_605_ = v_one_611_;
v___y_606_ = v___x_618_;
goto v___jp_603_;
}
}
}
v___jp_603_:
{
if (v___y_604_ == 0)
{
if (v___y_606_ == 0)
{
lean_object* v___x_607_; 
v___x_607_ = lean_unsigned_to_nat(0u);
return v___x_607_;
}
else
{
lean_inc(v___y_605_);
return v___y_605_;
}
}
else
{
if (v___y_606_ == 0)
{
lean_inc(v___y_605_);
return v___y_605_;
}
else
{
lean_object* v___x_608_; 
v___x_608_ = lean_unsigned_to_nat(0u);
return v___x_608_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt___boxed(lean_object* v_labels_622_, lean_object* v_x_623_){
_start:
{
lean_object* v_res_624_; 
v_res_624_ = lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt(v_labels_622_, v_x_623_);
lean_dec(v_x_623_);
lean_dec(v_labels_622_);
return v_res_624_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_switches_match__1_splitter___redArg(lean_object* v_x_625_, lean_object* v_h__1_626_, lean_object* v_h__2_627_, lean_object* v_h__3_628_){
_start:
{
if (lean_obj_tag(v_x_625_) == 0)
{
lean_object* v___x_629_; lean_object* v___x_630_; 
lean_dec(v_h__3_628_);
lean_dec(v_h__2_627_);
v___x_629_ = lean_box(0);
v___x_630_ = lean_apply_1(v_h__1_626_, v___x_629_);
return v___x_630_;
}
else
{
lean_object* v_tail_631_; 
lean_dec(v_h__1_626_);
v_tail_631_ = lean_ctor_get(v_x_625_, 1);
if (lean_obj_tag(v_tail_631_) == 0)
{
lean_object* v_head_632_; lean_object* v___x_633_; 
lean_dec(v_h__3_628_);
v_head_632_ = lean_ctor_get(v_x_625_, 0);
lean_inc(v_head_632_);
lean_dec_ref_known(v_x_625_, 2);
v___x_633_ = lean_apply_1(v_h__2_627_, v_head_632_);
return v___x_633_;
}
else
{
lean_object* v_head_634_; lean_object* v_head_635_; lean_object* v_tail_636_; lean_object* v___x_637_; 
lean_inc_ref(v_tail_631_);
lean_dec(v_h__2_627_);
v_head_634_ = lean_ctor_get(v_x_625_, 0);
lean_inc(v_head_634_);
lean_dec_ref_known(v_x_625_, 2);
v_head_635_ = lean_ctor_get(v_tail_631_, 0);
lean_inc(v_head_635_);
v_tail_636_ = lean_ctor_get(v_tail_631_, 1);
lean_inc(v_tail_636_);
lean_dec_ref_known(v_tail_631_, 2);
v___x_637_ = lean_apply_3(v_h__3_628_, v_head_634_, v_head_635_, v_tail_636_);
return v___x_637_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_switches_match__1_splitter(lean_object* v_Action_638_, lean_object* v_motive_639_, lean_object* v_x_640_, lean_object* v_h__1_641_, lean_object* v_h__2_642_, lean_object* v_h__3_643_){
_start:
{
if (lean_obj_tag(v_x_640_) == 0)
{
lean_object* v___x_644_; lean_object* v___x_645_; 
lean_dec(v_h__3_643_);
lean_dec(v_h__2_642_);
v___x_644_ = lean_box(0);
v___x_645_ = lean_apply_1(v_h__1_641_, v___x_644_);
return v___x_645_;
}
else
{
lean_object* v_tail_646_; 
lean_dec(v_h__1_641_);
v_tail_646_ = lean_ctor_get(v_x_640_, 1);
if (lean_obj_tag(v_tail_646_) == 0)
{
lean_object* v_head_647_; lean_object* v___x_648_; 
lean_dec(v_h__3_643_);
v_head_647_ = lean_ctor_get(v_x_640_, 0);
lean_inc(v_head_647_);
lean_dec_ref_known(v_x_640_, 2);
v___x_648_ = lean_apply_1(v_h__2_642_, v_head_647_);
return v___x_648_;
}
else
{
lean_object* v_head_649_; lean_object* v_head_650_; lean_object* v_tail_651_; lean_object* v___x_652_; 
lean_inc_ref(v_tail_646_);
lean_dec(v_h__2_642_);
v_head_649_ = lean_ctor_get(v_x_640_, 0);
lean_inc(v_head_649_);
lean_dec_ref_known(v_x_640_, 2);
v_head_650_ = lean_ctor_get(v_tail_646_, 0);
lean_inc(v_head_650_);
v_tail_651_ = lean_ctor_get(v_tail_646_, 1);
lean_inc(v_tail_651_);
lean_dec_ref_known(v_tail_646_, 2);
v___x_652_ = lean_apply_3(v_h__3_643_, v_head_649_, v_head_650_, v_tail_651_);
return v___x_652_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt_match__1_splitter___redArg(lean_object* v_x_653_, lean_object* v_h__1_654_, lean_object* v_h__2_655_){
_start:
{
lean_object* v_zero_656_; uint8_t v_isZero_657_; 
v_zero_656_ = lean_unsigned_to_nat(0u);
v_isZero_657_ = lean_nat_dec_eq(v_x_653_, v_zero_656_);
if (v_isZero_657_ == 1)
{
lean_object* v___x_658_; lean_object* v___x_659_; 
lean_dec(v_h__2_655_);
v___x_658_ = lean_box(0);
v___x_659_ = lean_apply_1(v_h__1_654_, v___x_658_);
return v___x_659_;
}
else
{
lean_object* v_one_660_; lean_object* v_n_661_; lean_object* v___x_662_; 
lean_dec(v_h__1_654_);
v_one_660_ = lean_unsigned_to_nat(1u);
v_n_661_ = lean_nat_sub(v_x_653_, v_one_660_);
v___x_662_ = lean_apply_1(v_h__2_655_, v_n_661_);
return v___x_662_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt_match__1_splitter___redArg___boxed(lean_object* v_x_663_, lean_object* v_h__1_664_, lean_object* v_h__2_665_){
_start:
{
lean_object* v_res_666_; 
v_res_666_ = lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt_match__1_splitter___redArg(v_x_663_, v_h__1_664_, v_h__2_665_);
lean_dec(v_x_663_);
return v_res_666_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt_match__1_splitter(lean_object* v_motive_667_, lean_object* v_x_668_, lean_object* v_h__1_669_, lean_object* v_h__2_670_){
_start:
{
lean_object* v_zero_671_; uint8_t v_isZero_672_; 
v_zero_671_ = lean_unsigned_to_nat(0u);
v_isZero_672_ = lean_nat_dec_eq(v_x_668_, v_zero_671_);
if (v_isZero_672_ == 1)
{
lean_object* v___x_673_; lean_object* v___x_674_; 
lean_dec(v_h__2_670_);
v___x_673_ = lean_box(0);
v___x_674_ = lean_apply_1(v_h__1_669_, v___x_673_);
return v___x_674_;
}
else
{
lean_object* v_one_675_; lean_object* v_n_676_; lean_object* v___x_677_; 
lean_dec(v_h__1_669_);
v_one_675_ = lean_unsigned_to_nat(1u);
v_n_676_ = lean_nat_sub(v_x_668_, v_one_675_);
v___x_677_ = lean_apply_1(v_h__2_670_, v_n_676_);
return v___x_677_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt_match__1_splitter___boxed(lean_object* v_motive_678_, lean_object* v_x_679_, lean_object* v_h__1_680_, lean_object* v_h__2_681_){
_start:
{
lean_object* v_res_682_; 
v_res_682_ = lp_agiBlueprint___private_Target_0__FrontierBlueprint_F1Window_switchAt_match__1_splitter(v_motive_678_, v_x_679_, v_h__1_680_, v_h__2_681_);
lean_dec(v_x_679_);
return v_res_682_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail(lean_object* v_predict_683_, lean_object* v_padding_684_, lean_object* v_x_685_, lean_object* v_x_686_, uint8_t v_x_687_){
_start:
{
lean_object* v_zero_688_; uint8_t v_isZero_689_; 
v_zero_688_ = lean_unsigned_to_nat(0u);
v_isZero_689_ = lean_nat_dec_eq(v_x_685_, v_zero_688_);
if (v_isZero_689_ == 1)
{
lean_object* v___x_690_; lean_object* v___x_691_; 
lean_dec(v_x_686_);
lean_dec_ref(v_predict_683_);
v___x_690_ = lean_box(v_x_687_);
v___x_691_ = l_List_replicateTR___redArg(v_padding_684_, v___x_690_);
return v___x_691_;
}
else
{
lean_object* v_one_692_; lean_object* v_n_693_; uint8_t v___y_695_; lean_object* v___x_703_; lean_object* v___x_704_; uint8_t v___x_705_; 
v_one_692_ = lean_unsigned_to_nat(1u);
v_n_693_ = lean_nat_sub(v_x_685_, v_one_692_);
v___x_703_ = l_List_lengthTR___redArg(v_x_686_);
lean_inc_ref(v_predict_683_);
lean_inc(v_x_686_);
v___x_704_ = lean_apply_2(v_predict_683_, v___x_703_, v_x_686_);
v___x_705_ = lean_unbox(v___x_704_);
if (v___x_705_ == 0)
{
uint8_t v___x_706_; 
v___x_706_ = 1;
v___y_695_ = v___x_706_;
goto v___jp_694_;
}
else
{
v___y_695_ = v_isZero_689_;
goto v___jp_694_;
}
v___jp_694_:
{
lean_object* v___x_696_; lean_object* v___x_697_; lean_object* v___x_698_; lean_object* v___x_699_; lean_object* v___x_700_; lean_object* v___x_701_; lean_object* v___x_702_; 
v___x_696_ = lean_box(0);
v___x_697_ = lean_box(v___y_695_);
v___x_698_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_698_, 0, v___x_697_);
lean_ctor_set(v___x_698_, 1, v___x_696_);
v___x_699_ = l_List_appendTR___redArg(v_x_686_, v___x_698_);
v___x_700_ = lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail(v_predict_683_, v_padding_684_, v_n_693_, v___x_699_, v___y_695_);
lean_dec(v_n_693_);
v___x_701_ = lean_box(v___y_695_);
v___x_702_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_702_, 0, v___x_701_);
lean_ctor_set(v___x_702_, 1, v___x_700_);
return v___x_702_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail___boxed(lean_object* v_predict_707_, lean_object* v_padding_708_, lean_object* v_x_709_, lean_object* v_x_710_, lean_object* v_x_711_){
_start:
{
uint8_t v_x_53__boxed_712_; lean_object* v_res_713_; 
v_x_53__boxed_712_ = lean_unbox(v_x_711_);
v_res_713_ = lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail(v_predict_707_, v_padding_708_, v_x_709_, v_x_710_, v_x_53__boxed_712_);
lean_dec(v_x_709_);
return v_res_713_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail_match__1_splitter___redArg(lean_object* v_x_714_, lean_object* v_x_715_, uint8_t v_x_716_, lean_object* v_h__1_717_, lean_object* v_h__2_718_){
_start:
{
lean_object* v_zero_719_; uint8_t v_isZero_720_; 
v_zero_719_ = lean_unsigned_to_nat(0u);
v_isZero_720_ = lean_nat_dec_eq(v_x_714_, v_zero_719_);
if (v_isZero_720_ == 1)
{
lean_object* v___x_721_; lean_object* v___x_722_; 
lean_dec(v_h__2_718_);
v___x_721_ = lean_box(v_x_716_);
v___x_722_ = lean_apply_2(v_h__1_717_, v_x_715_, v___x_721_);
return v___x_722_;
}
else
{
lean_object* v_one_723_; lean_object* v_n_724_; lean_object* v___x_725_; lean_object* v___x_726_; 
lean_dec(v_h__1_717_);
v_one_723_ = lean_unsigned_to_nat(1u);
v_n_724_ = lean_nat_sub(v_x_714_, v_one_723_);
v___x_725_ = lean_box(v_x_716_);
v___x_726_ = lean_apply_3(v_h__2_718_, v_n_724_, v_x_715_, v___x_725_);
return v___x_726_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail_match__1_splitter___redArg___boxed(lean_object* v_x_727_, lean_object* v_x_728_, lean_object* v_x_729_, lean_object* v_h__1_730_, lean_object* v_h__2_731_){
_start:
{
uint8_t v_x_28__boxed_732_; lean_object* v_res_733_; 
v_x_28__boxed_732_ = lean_unbox(v_x_729_);
v_res_733_ = lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail_match__1_splitter___redArg(v_x_727_, v_x_728_, v_x_28__boxed_732_, v_h__1_730_, v_h__2_731_);
lean_dec(v_x_727_);
return v_res_733_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail_match__1_splitter(lean_object* v_motive_734_, lean_object* v_x_735_, lean_object* v_x_736_, uint8_t v_x_737_, lean_object* v_h__1_738_, lean_object* v_h__2_739_){
_start:
{
lean_object* v_zero_740_; uint8_t v_isZero_741_; 
v_zero_740_ = lean_unsigned_to_nat(0u);
v_isZero_741_ = lean_nat_dec_eq(v_x_735_, v_zero_740_);
if (v_isZero_741_ == 1)
{
lean_object* v___x_742_; lean_object* v___x_743_; 
lean_dec(v_h__2_739_);
v___x_742_ = lean_box(v_x_737_);
v___x_743_ = lean_apply_2(v_h__1_738_, v_x_736_, v___x_742_);
return v___x_743_;
}
else
{
lean_object* v_one_744_; lean_object* v_n_745_; lean_object* v___x_746_; lean_object* v___x_747_; 
lean_dec(v_h__1_738_);
v_one_744_ = lean_unsigned_to_nat(1u);
v_n_745_ = lean_nat_sub(v_x_735_, v_one_744_);
v___x_746_ = lean_box(v_x_737_);
v___x_747_ = lean_apply_3(v_h__2_739_, v_n_745_, v_x_736_, v___x_746_);
return v___x_747_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail_match__1_splitter___boxed(lean_object* v_motive_748_, lean_object* v_x_749_, lean_object* v_x_750_, lean_object* v_x_751_, lean_object* v_h__1_752_, lean_object* v_h__2_753_){
_start:
{
uint8_t v_x_47__boxed_754_; lean_object* v_res_755_; 
v_x_47__boxed_754_ = lean_unbox(v_x_751_);
v_res_755_ = lp_agiBlueprint___private_Target_0__FrontierBlueprint_opposedTail_match__1_splitter(v_motive_748_, v_x_749_, v_x_750_, v_x_47__boxed_754_, v_h__1_752_, v_h__2_753_);
lean_dec(v_x_749_);
return v_res_755_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_requestedBit(lean_object* v_w_756_, uint8_t v_g_757_){
_start:
{
if (v_g_757_ == 0)
{
lean_object* v_fst_758_; uint8_t v___x_759_; 
v_fst_758_ = lean_ctor_get(v_w_756_, 0);
v___x_759_ = lean_unbox(v_fst_758_);
return v___x_759_;
}
else
{
lean_object* v_snd_760_; uint8_t v___x_761_; 
v_snd_760_ = lean_ctor_get(v_w_756_, 1);
v___x_761_ = lean_unbox(v_snd_760_);
return v___x_761_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_requestedBit___boxed(lean_object* v_w_762_, lean_object* v_g_763_){
_start:
{
uint8_t v_g_boxed_764_; uint8_t v_res_765_; lean_object* v_r_766_; 
v_g_boxed_764_ = lean_unbox(v_g_763_);
v_res_765_ = lp_agiBlueprint_FrontierBlueprint_requestedBit(v_w_762_, v_g_boxed_764_);
lean_dec_ref(v_w_762_);
v_r_766_ = lean_box(v_res_765_);
return v_r_766_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorIdx(lean_object* v_x_767_){
_start:
{
if (lean_obj_tag(v_x_767_) == 0)
{
lean_object* v___x_768_; 
v___x_768_ = lean_unsigned_to_nat(0u);
return v___x_768_;
}
else
{
lean_object* v___x_769_; 
v___x_769_ = lean_unsigned_to_nat(1u);
return v___x_769_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorIdx___boxed(lean_object* v_x_770_){
_start:
{
lean_object* v_res_771_; 
v_res_771_ = lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorIdx(v_x_770_);
lean_dec_ref(v_x_770_);
return v_res_771_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim___redArg(lean_object* v_t_772_, lean_object* v_k_773_){
_start:
{
if (lean_obj_tag(v_t_772_) == 0)
{
uint8_t v_a_774_; lean_object* v___x_775_; lean_object* v___x_776_; 
v_a_774_ = lean_ctor_get_uint8(v_t_772_, 0);
lean_dec_ref_known(v_t_772_, 0);
v___x_775_ = lean_box(v_a_774_);
v___x_776_ = lean_apply_1(v_k_773_, v___x_775_);
return v___x_776_;
}
else
{
lean_object* v_a_777_; lean_object* v___x_778_; 
v_a_777_ = lean_ctor_get(v_t_772_, 0);
lean_inc_ref(v_a_777_);
lean_dec_ref_known(v_t_772_, 1);
v___x_778_ = lean_apply_1(v_k_773_, v_a_777_);
return v___x_778_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim(lean_object* v_motive_779_, lean_object* v_ctorIdx_780_, lean_object* v_t_781_, lean_object* v_h_782_, lean_object* v_k_783_){
_start:
{
lean_object* v___x_784_; 
v___x_784_ = lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim___redArg(v_t_781_, v_k_783_);
return v___x_784_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim___boxed(lean_object* v_motive_785_, lean_object* v_ctorIdx_786_, lean_object* v_t_787_, lean_object* v_h_788_, lean_object* v_k_789_){
_start:
{
lean_object* v_res_790_; 
v_res_790_ = lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim(v_motive_785_, v_ctorIdx_786_, v_t_787_, v_h_788_, v_k_789_);
lean_dec(v_ctorIdx_786_);
return v_res_790_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_commit_elim___redArg(lean_object* v_t_791_, lean_object* v_commit_792_){
_start:
{
lean_object* v___x_793_; 
v___x_793_ = lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim___redArg(v_t_791_, v_commit_792_);
return v___x_793_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_commit_elim(lean_object* v_motive_794_, lean_object* v_t_795_, lean_object* v_h_796_, lean_object* v_commit_797_){
_start:
{
lean_object* v___x_798_; 
v___x_798_ = lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim___redArg(v_t_795_, v_commit_797_);
return v___x_798_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_readOther_elim___redArg(lean_object* v_t_799_, lean_object* v_readOther_800_){
_start:
{
lean_object* v___x_801_; 
v___x_801_ = lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim___redArg(v_t_799_, v_readOther_800_);
return v___x_801_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_ArchivePlan_readOther_elim(lean_object* v_motive_802_, lean_object* v_t_803_, lean_object* v_h_804_, lean_object* v_readOther_805_){
_start:
{
lean_object* v___x_806_; 
v___x_806_ = lp_agiBlueprint_FrontierBlueprint_ArchivePlan_ctorElim___redArg(v_t_803_, v_readOther_805_);
return v___x_806_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveCost(lean_object* v_price_807_, lean_object* v_penalty_808_, lean_object* v_w_809_, uint8_t v_g_810_, lean_object* v_x_811_){
_start:
{
if (lean_obj_tag(v_x_811_) == 0)
{
uint8_t v_a_812_; uint8_t v___x_813_; 
v_a_812_ = lean_ctor_get_uint8(v_x_811_, 0);
lean_dec_ref_known(v_x_811_, 0);
v___x_813_ = lp_agiBlueprint_FrontierBlueprint_requestedBit(v_w_809_, v_g_810_);
if (v_a_812_ == 0)
{
if (v___x_813_ == 0)
{
lean_object* v___x_814_; 
v___x_814_ = lean_unsigned_to_nat(0u);
return v___x_814_;
}
else
{
lean_inc(v_penalty_808_);
return v_penalty_808_;
}
}
else
{
if (v___x_813_ == 0)
{
lean_inc(v_penalty_808_);
return v_penalty_808_;
}
else
{
lean_object* v___x_815_; 
v___x_815_ = lean_unsigned_to_nat(0u);
return v___x_815_;
}
}
}
else
{
lean_object* v_a_816_; uint8_t v___y_818_; 
v_a_816_ = lean_ctor_get(v_x_811_, 0);
lean_inc_ref(v_a_816_);
lean_dec_ref_known(v_x_811_, 1);
if (v_g_810_ == 0)
{
uint8_t v___x_826_; 
v___x_826_ = 1;
v___y_818_ = v___x_826_;
goto v___jp_817_;
}
else
{
uint8_t v___x_827_; 
v___x_827_ = 0;
v___y_818_ = v___x_827_;
goto v___jp_817_;
}
v___jp_817_:
{
uint8_t v___x_819_; lean_object* v___x_820_; lean_object* v___x_821_; uint8_t v___x_822_; uint8_t v___x_823_; 
v___x_819_ = lp_agiBlueprint_FrontierBlueprint_requestedBit(v_w_809_, v___y_818_);
v___x_820_ = lean_box(v___x_819_);
v___x_821_ = lean_apply_1(v_a_816_, v___x_820_);
v___x_822_ = lp_agiBlueprint_FrontierBlueprint_requestedBit(v_w_809_, v_g_810_);
v___x_823_ = lean_unbox(v___x_821_);
if (v___x_823_ == 0)
{
if (v___x_822_ == 0)
{
lean_inc(v_price_807_);
return v_price_807_;
}
else
{
lean_object* v___x_824_; 
v___x_824_ = lean_nat_add(v_price_807_, v_penalty_808_);
return v___x_824_;
}
}
else
{
if (v___x_822_ == 0)
{
lean_object* v___x_825_; 
v___x_825_ = lean_nat_add(v_price_807_, v_penalty_808_);
return v___x_825_;
}
else
{
lean_inc(v_price_807_);
return v_price_807_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveCost___boxed(lean_object* v_price_828_, lean_object* v_penalty_829_, lean_object* v_w_830_, lean_object* v_g_831_, lean_object* v_x_832_){
_start:
{
uint8_t v_g_boxed_833_; lean_object* v_res_834_; 
v_g_boxed_833_ = lean_unbox(v_g_831_);
v_res_834_ = lp_agiBlueprint_FrontierBlueprint_archiveCost(v_price_828_, v_penalty_829_, v_w_830_, v_g_boxed_833_, v_x_832_);
lean_dec_ref(v_w_830_);
lean_dec(v_penalty_829_);
lean_dec(v_price_828_);
return v_res_834_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_mechanismParity___lam__0(lean_object* v_target_835_, uint8_t v___x_836_, lean_object* v_mask_837_, lean_object* v_i_838_){
_start:
{
lean_object* v___x_839_; uint8_t v___x_840_; 
lean_inc(v_i_838_);
v___x_839_ = lean_apply_1(v_target_835_, v_i_838_);
v___x_840_ = lean_unbox(v___x_839_);
if (v___x_840_ == 0)
{
lean_dec(v_i_838_);
lean_dec_ref(v_mask_837_);
return v___x_836_;
}
else
{
lean_object* v___x_841_; uint8_t v___x_842_; 
v___x_841_ = lean_apply_1(v_mask_837_, v_i_838_);
v___x_842_ = lean_unbox(v___x_841_);
return v___x_842_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_mechanismParity___lam__0___boxed(lean_object* v_target_843_, lean_object* v___x_844_, lean_object* v_mask_845_, lean_object* v_i_846_){
_start:
{
uint8_t v___x_89__boxed_847_; uint8_t v_res_848_; lean_object* v_r_849_; 
v___x_89__boxed_847_ = lean_unbox(v___x_844_);
v_res_848_ = lp_agiBlueprint_FrontierBlueprint_mechanismParity___lam__0(v_target_843_, v___x_89__boxed_847_, v_mask_845_, v_i_846_);
v_r_849_ = lean_box(v_res_848_);
return v_r_849_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_mechanismParity_spec__0(uint8_t v_x_850_, lean_object* v_x_851_){
_start:
{
if (lean_obj_tag(v_x_851_) == 0)
{
return v_x_850_;
}
else
{
lean_object* v_head_852_; lean_object* v_tail_853_; 
v_head_852_ = lean_ctor_get(v_x_851_, 0);
v_tail_853_ = lean_ctor_get(v_x_851_, 1);
if (v_x_850_ == 0)
{
uint8_t v___x_860_; 
v___x_860_ = lean_unbox(v_head_852_);
if (v___x_860_ == 0)
{
goto v___jp_857_;
}
else
{
goto v___jp_854_;
}
}
else
{
uint8_t v___x_861_; 
v___x_861_ = lean_unbox(v_head_852_);
if (v___x_861_ == 0)
{
goto v___jp_854_;
}
else
{
goto v___jp_857_;
}
}
v___jp_854_:
{
uint8_t v___x_855_; 
v___x_855_ = 1;
v_x_850_ = v___x_855_;
v_x_851_ = v_tail_853_;
goto _start;
}
v___jp_857_:
{
uint8_t v___x_858_; 
v___x_858_ = 0;
v_x_850_ = v___x_858_;
v_x_851_ = v_tail_853_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_mechanismParity_spec__0___boxed(lean_object* v_x_862_, lean_object* v_x_863_){
_start:
{
uint8_t v_x_100__boxed_864_; uint8_t v_res_865_; lean_object* v_r_866_; 
v_x_100__boxed_864_ = lean_unbox(v_x_862_);
v_res_865_ = lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_mechanismParity_spec__0(v_x_100__boxed_864_, v_x_863_);
lean_dec(v_x_863_);
v_r_866_ = lean_box(v_res_865_);
return v_r_866_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_mechanismParity(lean_object* v_n_867_, lean_object* v_target_868_, lean_object* v_mask_869_){
_start:
{
uint8_t v___x_870_; lean_object* v___x_871_; lean_object* v___f_872_; lean_object* v___x_873_; uint8_t v___x_874_; 
v___x_870_ = 0;
v___x_871_ = lean_box(v___x_870_);
v___f_872_ = lean_alloc_closure((void*)(lp_agiBlueprint_FrontierBlueprint_mechanismParity___lam__0___boxed), 4, 3);
lean_closure_set(v___f_872_, 0, v_target_868_);
lean_closure_set(v___f_872_, 1, v___x_871_);
lean_closure_set(v___f_872_, 2, v_mask_869_);
v___x_873_ = l_List_ofFn___redArg(v_n_867_, v___f_872_);
v___x_874_ = lp_agiBlueprint_List_foldl___at___00FrontierBlueprint_mechanismParity_spec__0(v___x_870_, v___x_873_);
lean_dec(v___x_873_);
return v___x_874_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_mechanismParity___boxed(lean_object* v_n_875_, lean_object* v_target_876_, lean_object* v_mask_877_){
_start:
{
uint8_t v_res_878_; lean_object* v_r_879_; 
v_res_878_ = lp_agiBlueprint_FrontierBlueprint_mechanismParity(v_n_875_, v_target_876_, v_mask_877_);
v_r_879_ = lean_box(v_res_878_);
return v_r_879_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__0(lean_object* v_x_880_){
_start:
{
lean_object* v___x_881_; 
v___x_881_ = lean_unsigned_to_nat(0u);
return v___x_881_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__0___boxed(lean_object* v_x_882_){
_start:
{
lean_object* v_res_883_; 
v_res_883_ = lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__0(v_x_882_);
lean_dec_ref(v_x_882_);
return v_res_883_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__1(uint8_t v___y_884_, uint8_t v___y_885_){
_start:
{
if (v___y_884_ == 0)
{
if (v___y_885_ == 0)
{
uint8_t v___x_886_; 
v___x_886_ = 1;
return v___x_886_;
}
else
{
return v___y_884_;
}
}
else
{
return v___y_885_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__1___boxed(lean_object* v___y_887_, lean_object* v___y_888_){
_start:
{
uint8_t v___y_51__boxed_889_; uint8_t v___y_52__boxed_890_; uint8_t v_res_891_; lean_object* v_r_892_; 
v___y_51__boxed_889_ = lean_unbox(v___y_887_);
v___y_52__boxed_890_ = lean_unbox(v___y_888_);
v_res_891_ = lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__1(v___y_51__boxed_889_, v___y_52__boxed_890_);
v_r_892_ = lean_box(v_res_891_);
return v_r_892_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__2(lean_object* v_n_893_, lean_object* v___f_894_, lean_object* v_w_895_, lean_object* v_x_896_, lean_object* v_prediction_897_){
_start:
{
lean_object* v___x_898_; lean_object* v___x_899_; uint8_t v___x_900_; 
lean_inc(v_n_893_);
v___x_898_ = l_List_ofFn___redArg(v_n_893_, v_w_895_);
v___x_899_ = l_List_ofFn___redArg(v_n_893_, v_prediction_897_);
v___x_900_ = l_instDecidableEqList___redArg(v___f_894_, v___x_898_, v___x_899_);
if (v___x_900_ == 0)
{
lean_object* v___x_901_; 
v___x_901_ = lean_unsigned_to_nat(1u);
return v___x_901_;
}
else
{
lean_object* v___x_902_; 
v___x_902_ = lean_unsigned_to_nat(0u);
return v___x_902_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem(lean_object* v_n_905_){
_start:
{
lean_object* v___f_906_; lean_object* v___f_907_; lean_object* v___f_908_; lean_object* v___x_909_; lean_object* v___x_910_; 
v___f_906_ = ((lean_object*)(lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___closed__0));
v___f_907_ = ((lean_object*)(lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___closed__1));
lean_inc(v_n_905_);
v___f_908_ = lean_alloc_closure((void*)(lp_agiBlueprint_FrontierBlueprint_parityMechanismProblem___lam__2), 5, 2);
lean_closure_set(v___f_908_, 0, v_n_905_);
lean_closure_set(v___f_908_, 1, v___f_907_);
v___x_909_ = lean_alloc_closure((void*)(lp_agiBlueprint_FrontierBlueprint_mechanismParity___boxed), 3, 1);
lean_closure_set(v___x_909_, 0, v_n_905_);
v___x_910_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_910_, 0, v___x_909_);
lean_ctor_set(v___x_910_, 1, v___f_906_);
lean_ctor_set(v___x_910_, 2, v___f_908_);
return v___x_910_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_archiveCost_match__1_splitter___redArg(lean_object* v_x_911_, lean_object* v_h__1_912_, lean_object* v_h__2_913_){
_start:
{
if (lean_obj_tag(v_x_911_) == 0)
{
uint8_t v_a_914_; lean_object* v___x_915_; lean_object* v___x_916_; 
lean_dec(v_h__2_913_);
v_a_914_ = lean_ctor_get_uint8(v_x_911_, 0);
lean_dec_ref_known(v_x_911_, 0);
v___x_915_ = lean_box(v_a_914_);
v___x_916_ = lean_apply_1(v_h__1_912_, v___x_915_);
return v___x_916_;
}
else
{
lean_object* v_a_917_; lean_object* v___x_918_; 
lean_dec(v_h__1_912_);
v_a_917_ = lean_ctor_get(v_x_911_, 0);
lean_inc_ref(v_a_917_);
lean_dec_ref_known(v_x_911_, 1);
v___x_918_ = lean_apply_1(v_h__2_913_, v_a_917_);
return v___x_918_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Target_0__FrontierBlueprint_archiveCost_match__1_splitter(lean_object* v_motive_919_, lean_object* v_x_920_, lean_object* v_h__1_921_, lean_object* v_h__2_922_){
_start:
{
if (lean_obj_tag(v_x_920_) == 0)
{
uint8_t v_a_923_; lean_object* v___x_924_; lean_object* v___x_925_; 
lean_dec(v_h__2_922_);
v_a_923_ = lean_ctor_get_uint8(v_x_920_, 0);
lean_dec_ref_known(v_x_920_, 0);
v___x_924_ = lean_box(v_a_923_);
v___x_925_ = lean_apply_1(v_h__1_921_, v___x_924_);
return v___x_925_;
}
else
{
lean_object* v_a_926_; lean_object* v___x_927_; 
lean_dec(v_h__1_921_);
v_a_926_ = lean_ctor_get(v_x_920_, 0);
lean_inc_ref(v_a_926_);
lean_dec_ref_known(v_x_920_, 1);
v___x_927_ = lean_apply_1(v_h__2_922_, v_a_926_);
return v___x_927_;
}
}
}
static lean_object* _init_lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__0(void){
_start:
{
lean_object* v___x_928_; lean_object* v___x_929_; lean_object* v___x_930_; 
v___x_928_ = lean_unsigned_to_nat(2u);
v___x_929_ = lean_unsigned_to_nat(1u);
v___x_930_ = lean_nat_mod(v___x_929_, v___x_928_);
return v___x_930_;
}
}
static lean_object* _init_lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__1(void){
_start:
{
lean_object* v___x_931_; lean_object* v___x_932_; lean_object* v___x_933_; 
v___x_931_ = lean_unsigned_to_nat(2u);
v___x_932_ = lean_unsigned_to_nat(0u);
v___x_933_ = lean_nat_mod(v___x_932_, v___x_931_);
return v___x_933_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveParityCode(lean_object* v_w_934_){
_start:
{
lean_object* v_fst_939_; uint8_t v___x_940_; 
v_fst_939_ = lean_ctor_get(v_w_934_, 0);
v___x_940_ = lean_unbox(v_fst_939_);
if (v___x_940_ == 0)
{
lean_object* v_snd_941_; uint8_t v___x_942_; 
v_snd_941_ = lean_ctor_get(v_w_934_, 1);
v___x_942_ = lean_unbox(v_snd_941_);
if (v___x_942_ == 0)
{
goto v___jp_937_;
}
else
{
goto v___jp_935_;
}
}
else
{
lean_object* v_snd_943_; uint8_t v___x_944_; 
v_snd_943_ = lean_ctor_get(v_w_934_, 1);
v___x_944_ = lean_unbox(v_snd_943_);
if (v___x_944_ == 0)
{
goto v___jp_935_;
}
else
{
goto v___jp_937_;
}
}
v___jp_935_:
{
lean_object* v___x_936_; 
v___x_936_ = lean_obj_once(&lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__0, &lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__0_once, _init_lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__0);
return v___x_936_;
}
v___jp_937_:
{
lean_object* v___x_938_; 
v___x_938_ = lean_obj_once(&lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__1, &lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__1_once, _init_lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__1);
return v___x_938_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveParityCode___boxed(lean_object* v_w_945_){
_start:
{
lean_object* v_res_946_; 
v_res_946_ = lp_agiBlueprint_FrontierBlueprint_archiveParityCode(v_w_945_);
lean_dec_ref(v_w_945_);
return v_res_946_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_archiveParityDecode(lean_object* v_code_947_, uint8_t v_other_948_){
_start:
{
uint8_t v___y_950_; lean_object* v___x_953_; uint8_t v___x_954_; 
v___x_953_ = lean_obj_once(&lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__0, &lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__0_once, _init_lp_agiBlueprint_FrontierBlueprint_archiveParityCode___closed__0);
v___x_954_ = lean_nat_dec_eq(v_code_947_, v___x_953_);
if (v___x_954_ == 0)
{
if (v_other_948_ == 0)
{
return v_other_948_;
}
else
{
v___y_950_ = v___x_954_;
goto v___jp_949_;
}
}
else
{
v___y_950_ = v_other_948_;
goto v___jp_949_;
}
v___jp_949_:
{
if (v___y_950_ == 0)
{
uint8_t v___x_951_; 
v___x_951_ = 1;
return v___x_951_;
}
else
{
uint8_t v___x_952_; 
v___x_952_ = 0;
return v___x_952_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveParityDecode___boxed(lean_object* v_code_955_, lean_object* v_other_956_){
_start:
{
uint8_t v_other_boxed_957_; uint8_t v_res_958_; lean_object* v_r_959_; 
v_other_boxed_957_ = lean_unbox(v_other_956_);
v_res_958_ = lp_agiBlueprint_FrontierBlueprint_archiveParityDecode(v_code_955_, v_other_boxed_957_);
lean_dec(v_code_955_);
v_r_959_ = lean_box(v_res_958_);
return v_r_959_;
}
}
static lean_object* _init_lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__0(void){
_start:
{
lean_object* v___x_960_; lean_object* v___x_961_; lean_object* v___x_962_; 
v___x_960_ = lean_unsigned_to_nat(4u);
v___x_961_ = lean_unsigned_to_nat(0u);
v___x_962_ = lean_nat_mod(v___x_961_, v___x_960_);
return v___x_962_;
}
}
static lean_object* _init_lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__1(void){
_start:
{
lean_object* v___x_963_; lean_object* v___x_964_; lean_object* v___x_965_; 
v___x_963_ = lean_unsigned_to_nat(4u);
v___x_964_ = lean_unsigned_to_nat(1u);
v___x_965_ = lean_nat_mod(v___x_964_, v___x_963_);
return v___x_965_;
}
}
static lean_object* _init_lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__2(void){
_start:
{
lean_object* v___x_966_; lean_object* v___x_967_; lean_object* v___x_968_; 
v___x_966_ = lean_unsigned_to_nat(4u);
v___x_967_ = lean_unsigned_to_nat(2u);
v___x_968_ = lean_nat_mod(v___x_967_, v___x_966_);
return v___x_968_;
}
}
static lean_object* _init_lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__3(void){
_start:
{
lean_object* v___x_969_; lean_object* v___x_970_; lean_object* v___x_971_; 
v___x_969_ = lean_unsigned_to_nat(4u);
v___x_970_ = lean_unsigned_to_nat(3u);
v___x_971_ = lean_nat_mod(v___x_970_, v___x_969_);
return v___x_971_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveBothCode(lean_object* v_x_972_){
_start:
{
lean_object* v_fst_973_; uint8_t v___x_974_; 
v_fst_973_ = lean_ctor_get(v_x_972_, 0);
v___x_974_ = lean_unbox(v_fst_973_);
if (v___x_974_ == 0)
{
lean_object* v_snd_975_; uint8_t v___x_976_; 
v_snd_975_ = lean_ctor_get(v_x_972_, 1);
v___x_976_ = lean_unbox(v_snd_975_);
if (v___x_976_ == 0)
{
lean_object* v___x_977_; 
v___x_977_ = lean_obj_once(&lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__0, &lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__0_once, _init_lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__0);
return v___x_977_;
}
else
{
lean_object* v___x_978_; 
v___x_978_ = lean_obj_once(&lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__1, &lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__1_once, _init_lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__1);
return v___x_978_;
}
}
else
{
lean_object* v_snd_979_; uint8_t v___x_980_; 
v_snd_979_ = lean_ctor_get(v_x_972_, 1);
v___x_980_ = lean_unbox(v_snd_979_);
if (v___x_980_ == 0)
{
lean_object* v___x_981_; 
v___x_981_ = lean_obj_once(&lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__2, &lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__2_once, _init_lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__2);
return v___x_981_;
}
else
{
lean_object* v___x_982_; 
v___x_982_ = lean_obj_once(&lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__3, &lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__3_once, _init_lp_agiBlueprint_FrontierBlueprint_archiveBothCode___closed__3);
return v___x_982_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveBothCode___boxed(lean_object* v_x_983_){
_start:
{
lean_object* v_res_984_; 
v_res_984_ = lp_agiBlueprint_FrontierBlueprint_archiveBothCode(v_x_983_);
lean_dec_ref(v_x_983_);
return v_res_984_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FrontierBlueprint_archiveBothDecode(lean_object* v_code_985_, uint8_t v_g_986_){
_start:
{
if (v_g_986_ == 0)
{
lean_object* v___x_987_; uint8_t v___x_988_; 
v___x_987_ = lean_unsigned_to_nat(2u);
v___x_988_ = lean_nat_dec_le(v___x_987_, v_code_985_);
return v___x_988_;
}
else
{
lean_object* v___x_989_; lean_object* v___x_990_; lean_object* v___x_991_; uint8_t v___x_992_; 
v___x_989_ = lean_unsigned_to_nat(2u);
v___x_990_ = lean_nat_mod(v_code_985_, v___x_989_);
v___x_991_ = lean_unsigned_to_nat(1u);
v___x_992_ = lean_nat_dec_eq(v___x_990_, v___x_991_);
lean_dec(v___x_990_);
return v___x_992_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FrontierBlueprint_archiveBothDecode___boxed(lean_object* v_code_993_, lean_object* v_g_994_){
_start:
{
uint8_t v_g_boxed_995_; uint8_t v_res_996_; lean_object* v_r_997_; 
v_g_boxed_995_ = lean_unbox(v_g_994_);
v_res_996_ = lp_agiBlueprint_FrontierBlueprint_archiveBothDecode(v_code_993_, v_g_boxed_995_);
lean_dec(v_code_993_);
v_r_997_ = lean_box(v_res_996_);
return v_r_997_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_reportSlots_spec__0(lean_object* v_stride_998_, lean_object* v_a_999_, lean_object* v_a_1000_){
_start:
{
if (lean_obj_tag(v_a_999_) == 0)
{
lean_object* v___x_1001_; 
v___x_1001_ = l_List_reverse___redArg(v_a_1000_);
return v___x_1001_;
}
else
{
lean_object* v_head_1002_; lean_object* v_tail_1003_; lean_object* v___x_1005_; uint8_t v_isShared_1006_; uint8_t v_isSharedCheck_1015_; 
v_head_1002_ = lean_ctor_get(v_a_999_, 0);
v_tail_1003_ = lean_ctor_get(v_a_999_, 1);
v_isSharedCheck_1015_ = !lean_is_exclusive(v_a_999_);
if (v_isSharedCheck_1015_ == 0)
{
v___x_1005_ = v_a_999_;
v_isShared_1006_ = v_isSharedCheck_1015_;
goto v_resetjp_1004_;
}
else
{
lean_inc(v_tail_1003_);
lean_inc(v_head_1002_);
lean_dec(v_a_999_);
v___x_1005_ = lean_box(0);
v_isShared_1006_ = v_isSharedCheck_1015_;
goto v_resetjp_1004_;
}
v_resetjp_1004_:
{
lean_object* v___x_1007_; lean_object* v___x_1008_; uint8_t v___x_1009_; 
v___x_1007_ = lean_nat_mod(v_head_1002_, v_stride_998_);
v___x_1008_ = lean_unsigned_to_nat(0u);
v___x_1009_ = lean_nat_dec_eq(v___x_1007_, v___x_1008_);
lean_dec(v___x_1007_);
if (v___x_1009_ == 0)
{
lean_del_object(v___x_1005_);
lean_dec(v_head_1002_);
v_a_999_ = v_tail_1003_;
goto _start;
}
else
{
lean_object* v___x_1012_; 
if (v_isShared_1006_ == 0)
{
lean_ctor_set(v___x_1005_, 1, v_a_1000_);
v___x_1012_ = v___x_1005_;
goto v_reusejp_1011_;
}
else
{
lean_object* v_reuseFailAlloc_1014_; 
v_reuseFailAlloc_1014_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1014_, 0, v_head_1002_);
lean_ctor_set(v_reuseFailAlloc_1014_, 1, v_a_1000_);
v___x_1012_ = v_reuseFailAlloc_1014_;
goto v_reusejp_1011_;
}
v_reusejp_1011_:
{
v_a_999_ = v_tail_1003_;
v_a_1000_ = v___x_1012_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_reportSlots_spec__0___boxed(lean_object* v_stride_1016_, lean_object* v_a_1017_, lean_object* v_a_1018_){
_start:
{
lean_object* v_res_1019_; 
v_res_1019_ = lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_reportSlots_spec__0(v_stride_1016_, v_a_1017_, v_a_1018_);
lean_dec(v_stride_1016_);
return v_res_1019_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_reportSlots(lean_object* v_stride_1022_, lean_object* v_delay_1023_, lean_object* v_width_1024_, lean_object* v_t_1025_){
_start:
{
lean_object* v___x_1026_; lean_object* v___x_1027_; lean_object* v___x_1028_; lean_object* v___x_1029_; lean_object* v___x_1030_; lean_object* v___x_1031_; lean_object* v___x_1032_; lean_object* v___x_1033_; 
v___x_1026_ = lean_nat_sub(v_t_1025_, v_delay_1023_);
v___x_1027_ = l_List_range(v___x_1026_);
v___x_1028_ = lean_box(0);
v___x_1029_ = lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_reportSlots_spec__0(v_stride_1022_, v___x_1027_, v___x_1028_);
v___x_1030_ = l_List_reverse___redArg(v___x_1029_);
v___x_1031_ = ((lean_object*)(lp_agiBlueprint_FullFrontier_reportSlots___closed__0));
lean_inc(v___x_1030_);
v___x_1032_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v___x_1030_, v___x_1030_, v_width_1024_, v___x_1031_);
lean_dec(v___x_1030_);
v___x_1033_ = l_List_reverse___redArg(v___x_1032_);
return v___x_1033_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_reportSlots___boxed(lean_object* v_stride_1034_, lean_object* v_delay_1035_, lean_object* v_width_1036_, lean_object* v_t_1037_){
_start:
{
lean_object* v_res_1038_; 
v_res_1038_ = lp_agiBlueprint_FullFrontier_reportSlots(v_stride_1034_, v_delay_1035_, v_width_1036_, v_t_1037_);
lean_dec(v_t_1037_);
lean_dec(v_delay_1035_);
lean_dec(v_stride_1034_);
return v_res_1038_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_Option_instBEq_beq___at___00FullFrontier_majority_spec__0(lean_object* v_x_1039_, lean_object* v_x_1040_){
_start:
{
if (lean_obj_tag(v_x_1039_) == 0)
{
if (lean_obj_tag(v_x_1040_) == 0)
{
uint8_t v___x_1041_; 
v___x_1041_ = 1;
return v___x_1041_;
}
else
{
uint8_t v___x_1042_; 
v___x_1042_ = 0;
return v___x_1042_;
}
}
else
{
if (lean_obj_tag(v_x_1040_) == 0)
{
uint8_t v___x_1043_; 
v___x_1043_ = 0;
return v___x_1043_;
}
else
{
lean_object* v_val_1044_; uint8_t v___x_1045_; 
v_val_1044_ = lean_ctor_get(v_x_1039_, 0);
v___x_1045_ = lean_unbox(v_val_1044_);
if (v___x_1045_ == 0)
{
lean_object* v_val_1046_; uint8_t v___x_1047_; 
v_val_1046_ = lean_ctor_get(v_x_1040_, 0);
v___x_1047_ = lean_unbox(v_val_1046_);
if (v___x_1047_ == 0)
{
uint8_t v___x_1048_; 
v___x_1048_ = 1;
return v___x_1048_;
}
else
{
uint8_t v___x_1049_; 
v___x_1049_ = lean_unbox(v_val_1044_);
return v___x_1049_;
}
}
else
{
lean_object* v_val_1050_; uint8_t v___x_1051_; 
v_val_1050_ = lean_ctor_get(v_x_1040_, 0);
v___x_1051_ = lean_unbox(v_val_1050_);
return v___x_1051_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_Option_instBEq_beq___at___00FullFrontier_majority_spec__0___boxed(lean_object* v_x_1052_, lean_object* v_x_1053_){
_start:
{
uint8_t v_res_1054_; lean_object* v_r_1055_; 
v_res_1054_ = lp_agiBlueprint_Option_instBEq_beq___at___00FullFrontier_majority_spec__0(v_x_1052_, v_x_1053_);
lean_dec(v_x_1053_);
lean_dec(v_x_1052_);
v_r_1055_ = lean_box(v_res_1054_);
return v_r_1055_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_majority_spec__1(lean_object* v_a_1059_, lean_object* v_a_1060_){
_start:
{
if (lean_obj_tag(v_a_1059_) == 0)
{
lean_object* v___x_1061_; 
v___x_1061_ = l_List_reverse___redArg(v_a_1060_);
return v___x_1061_;
}
else
{
lean_object* v_head_1062_; lean_object* v_tail_1063_; lean_object* v___x_1065_; uint8_t v_isShared_1066_; uint8_t v_isSharedCheck_1074_; 
v_head_1062_ = lean_ctor_get(v_a_1059_, 0);
v_tail_1063_ = lean_ctor_get(v_a_1059_, 1);
v_isSharedCheck_1074_ = !lean_is_exclusive(v_a_1059_);
if (v_isSharedCheck_1074_ == 0)
{
v___x_1065_ = v_a_1059_;
v_isShared_1066_ = v_isSharedCheck_1074_;
goto v_resetjp_1064_;
}
else
{
lean_inc(v_tail_1063_);
lean_inc(v_head_1062_);
lean_dec(v_a_1059_);
v___x_1065_ = lean_box(0);
v_isShared_1066_ = v_isSharedCheck_1074_;
goto v_resetjp_1064_;
}
v_resetjp_1064_:
{
lean_object* v___x_1067_; uint8_t v___x_1068_; 
v___x_1067_ = ((lean_object*)(lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_majority_spec__1___closed__0));
v___x_1068_ = lp_agiBlueprint_Option_instBEq_beq___at___00FullFrontier_majority_spec__0(v_head_1062_, v___x_1067_);
if (v___x_1068_ == 0)
{
lean_del_object(v___x_1065_);
lean_dec(v_head_1062_);
v_a_1059_ = v_tail_1063_;
goto _start;
}
else
{
lean_object* v___x_1071_; 
if (v_isShared_1066_ == 0)
{
lean_ctor_set(v___x_1065_, 1, v_a_1060_);
v___x_1071_ = v___x_1065_;
goto v_reusejp_1070_;
}
else
{
lean_object* v_reuseFailAlloc_1073_; 
v_reuseFailAlloc_1073_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1073_, 0, v_head_1062_);
lean_ctor_set(v_reuseFailAlloc_1073_, 1, v_a_1060_);
v___x_1071_ = v_reuseFailAlloc_1073_;
goto v_reusejp_1070_;
}
v_reusejp_1070_:
{
v_a_1059_ = v_tail_1063_;
v_a_1060_ = v___x_1071_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_majority(lean_object* v_votes_1075_){
_start:
{
lean_object* v___x_1076_; lean_object* v___x_1077_; lean_object* v___x_1078_; lean_object* v___x_1079_; lean_object* v___x_1080_; lean_object* v___x_1081_; uint8_t v___x_1082_; 
v___x_1076_ = l_List_lengthTR___redArg(v_votes_1075_);
v___x_1077_ = lean_unsigned_to_nat(2u);
v___x_1078_ = lean_box(0);
v___x_1079_ = lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_majority_spec__1(v_votes_1075_, v___x_1078_);
v___x_1080_ = l_List_lengthTR___redArg(v___x_1079_);
lean_dec(v___x_1079_);
v___x_1081_ = lean_nat_mul(v___x_1077_, v___x_1080_);
lean_dec(v___x_1080_);
v___x_1082_ = lean_nat_dec_lt(v___x_1076_, v___x_1081_);
lean_dec(v___x_1081_);
lean_dec(v___x_1076_);
return v___x_1082_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_majority___boxed(lean_object* v_votes_1083_){
_start:
{
uint8_t v_res_1084_; lean_object* v_r_1085_; 
v_res_1084_ = lp_agiBlueprint_FullFrontier_majority(v_votes_1083_);
v_r_1085_ = lean_box(v_res_1084_);
return v_r_1085_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_inferredBit_spec__0(lean_object* v_report_1086_, lean_object* v_a_1087_, lean_object* v_a_1088_){
_start:
{
if (lean_obj_tag(v_a_1087_) == 0)
{
lean_object* v___x_1089_; 
lean_dec_ref(v_report_1086_);
v___x_1089_ = l_List_reverse___redArg(v_a_1088_);
return v___x_1089_;
}
else
{
lean_object* v_head_1090_; lean_object* v_tail_1091_; lean_object* v___x_1093_; uint8_t v_isShared_1094_; uint8_t v_isSharedCheck_1100_; 
v_head_1090_ = lean_ctor_get(v_a_1087_, 0);
v_tail_1091_ = lean_ctor_get(v_a_1087_, 1);
v_isSharedCheck_1100_ = !lean_is_exclusive(v_a_1087_);
if (v_isSharedCheck_1100_ == 0)
{
v___x_1093_ = v_a_1087_;
v_isShared_1094_ = v_isSharedCheck_1100_;
goto v_resetjp_1092_;
}
else
{
lean_inc(v_tail_1091_);
lean_inc(v_head_1090_);
lean_dec(v_a_1087_);
v___x_1093_ = lean_box(0);
v_isShared_1094_ = v_isSharedCheck_1100_;
goto v_resetjp_1092_;
}
v_resetjp_1092_:
{
lean_object* v___x_1095_; lean_object* v___x_1097_; 
lean_inc_ref(v_report_1086_);
v___x_1095_ = lean_apply_1(v_report_1086_, v_head_1090_);
if (v_isShared_1094_ == 0)
{
lean_ctor_set(v___x_1093_, 1, v_a_1088_);
lean_ctor_set(v___x_1093_, 0, v___x_1095_);
v___x_1097_ = v___x_1093_;
goto v_reusejp_1096_;
}
else
{
lean_object* v_reuseFailAlloc_1099_; 
v_reuseFailAlloc_1099_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1099_, 0, v___x_1095_);
lean_ctor_set(v_reuseFailAlloc_1099_, 1, v_a_1088_);
v___x_1097_ = v_reuseFailAlloc_1099_;
goto v_reusejp_1096_;
}
v_reusejp_1096_:
{
v_a_1087_ = v_tail_1091_;
v_a_1088_ = v___x_1097_;
goto _start;
}
}
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_inferredBit(lean_object* v_stride_1101_, lean_object* v_delay_1102_, lean_object* v_width_1103_, lean_object* v_t_1104_, lean_object* v_report_1105_){
_start:
{
lean_object* v_slots_1106_; lean_object* v___x_1107_; uint8_t v___x_1108_; 
lean_inc(v_width_1103_);
v_slots_1106_ = lp_agiBlueprint_FullFrontier_reportSlots(v_stride_1101_, v_delay_1102_, v_width_1103_, v_t_1104_);
v___x_1107_ = l_List_lengthTR___redArg(v_slots_1106_);
v___x_1108_ = lean_nat_dec_eq(v___x_1107_, v_width_1103_);
lean_dec(v_width_1103_);
lean_dec(v___x_1107_);
if (v___x_1108_ == 0)
{
lean_dec(v_slots_1106_);
lean_dec_ref(v_report_1105_);
return v___x_1108_;
}
else
{
lean_object* v___x_1109_; lean_object* v___x_1110_; uint8_t v___x_1111_; 
v___x_1109_ = lean_box(0);
v___x_1110_ = lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_inferredBit_spec__0(v_report_1105_, v_slots_1106_, v___x_1109_);
v___x_1111_ = lp_agiBlueprint_FullFrontier_majority(v___x_1110_);
return v___x_1111_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_inferredBit___boxed(lean_object* v_stride_1112_, lean_object* v_delay_1113_, lean_object* v_width_1114_, lean_object* v_t_1115_, lean_object* v_report_1116_){
_start:
{
uint8_t v_res_1117_; lean_object* v_r_1118_; 
v_res_1117_ = lp_agiBlueprint_FullFrontier_inferredBit(v_stride_1112_, v_delay_1113_, v_width_1114_, v_t_1115_, v_report_1116_);
lean_dec(v_t_1115_);
lean_dec(v_delay_1113_);
lean_dec(v_stride_1112_);
v_r_1118_ = lean_box(v_res_1117_);
return v_r_1118_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_errors_spec__0(lean_object* v_s_1119_, lean_object* v_stride_1120_, lean_object* v_delay_1121_, lean_object* v_width_1122_, lean_object* v_a_1123_, lean_object* v_a_1124_){
_start:
{
if (lean_obj_tag(v_a_1123_) == 0)
{
lean_object* v___x_1125_; 
lean_dec(v_width_1122_);
lean_dec_ref(v_s_1119_);
v___x_1125_ = l_List_reverse___redArg(v_a_1124_);
return v___x_1125_;
}
else
{
lean_object* v_head_1126_; lean_object* v_tail_1127_; lean_object* v___x_1129_; uint8_t v_isShared_1130_; uint8_t v_isSharedCheck_1147_; 
v_head_1126_ = lean_ctor_get(v_a_1123_, 0);
v_tail_1127_ = lean_ctor_get(v_a_1123_, 1);
v_isSharedCheck_1147_ = !lean_is_exclusive(v_a_1123_);
if (v_isSharedCheck_1147_ == 0)
{
v___x_1129_ = v_a_1123_;
v_isShared_1130_ = v_isSharedCheck_1147_;
goto v_resetjp_1128_;
}
else
{
lean_inc(v_tail_1127_);
lean_inc(v_head_1126_);
lean_dec(v_a_1123_);
v___x_1129_ = lean_box(0);
v_isShared_1130_ = v_isSharedCheck_1147_;
goto v_resetjp_1128_;
}
v_resetjp_1128_:
{
uint8_t v___y_1132_; lean_object* v_truth_1138_; lean_object* v_report_1139_; uint8_t v___x_1140_; uint8_t v___x_1141_; lean_object* v___x_1142_; lean_object* v___x_1143_; 
v_truth_1138_ = lean_ctor_get(v_s_1119_, 0);
v_report_1139_ = lean_ctor_get(v_s_1119_, 1);
lean_inc_ref(v_report_1139_);
lean_inc(v_width_1122_);
v___x_1140_ = lp_agiBlueprint_FullFrontier_inferredBit(v_stride_1120_, v_delay_1121_, v_width_1122_, v_head_1126_, v_report_1139_);
v___x_1141_ = 0;
v___x_1142_ = lean_box(v___x_1141_);
lean_inc(v_head_1126_);
v___x_1143_ = l_List_getD___redArg(v_truth_1138_, v_head_1126_, v___x_1142_);
lean_dec(v___x_1142_);
if (v___x_1140_ == 0)
{
uint8_t v___x_1144_; 
v___x_1144_ = lean_unbox(v___x_1143_);
lean_dec(v___x_1143_);
if (v___x_1144_ == 0)
{
lean_del_object(v___x_1129_);
lean_dec(v_head_1126_);
v_a_1123_ = v_tail_1127_;
goto _start;
}
else
{
v___y_1132_ = v___x_1140_;
goto v___jp_1131_;
}
}
else
{
uint8_t v___x_1146_; 
v___x_1146_ = lean_unbox(v___x_1143_);
lean_dec(v___x_1143_);
v___y_1132_ = v___x_1146_;
goto v___jp_1131_;
}
v___jp_1131_:
{
if (v___y_1132_ == 0)
{
lean_object* v___x_1134_; 
if (v_isShared_1130_ == 0)
{
lean_ctor_set(v___x_1129_, 1, v_a_1124_);
v___x_1134_ = v___x_1129_;
goto v_reusejp_1133_;
}
else
{
lean_object* v_reuseFailAlloc_1136_; 
v_reuseFailAlloc_1136_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1136_, 0, v_head_1126_);
lean_ctor_set(v_reuseFailAlloc_1136_, 1, v_a_1124_);
v___x_1134_ = v_reuseFailAlloc_1136_;
goto v_reusejp_1133_;
}
v_reusejp_1133_:
{
v_a_1123_ = v_tail_1127_;
v_a_1124_ = v___x_1134_;
goto _start;
}
}
else
{
lean_del_object(v___x_1129_);
lean_dec(v_head_1126_);
v_a_1123_ = v_tail_1127_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_errors_spec__0___boxed(lean_object* v_s_1148_, lean_object* v_stride_1149_, lean_object* v_delay_1150_, lean_object* v_width_1151_, lean_object* v_a_1152_, lean_object* v_a_1153_){
_start:
{
lean_object* v_res_1154_; 
v_res_1154_ = lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_errors_spec__0(v_s_1148_, v_stride_1149_, v_delay_1150_, v_width_1151_, v_a_1152_, v_a_1153_);
lean_dec(v_delay_1150_);
lean_dec(v_stride_1149_);
return v_res_1154_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_errors(lean_object* v_s_1155_, lean_object* v_stride_1156_, lean_object* v_delay_1157_, lean_object* v_width_1158_, lean_object* v_t_1159_){
_start:
{
lean_object* v___x_1160_; lean_object* v___x_1161_; lean_object* v___x_1162_; lean_object* v___x_1163_; 
v___x_1160_ = l_List_range(v_t_1159_);
v___x_1161_ = lean_box(0);
v___x_1162_ = lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_errors_spec__0(v_s_1155_, v_stride_1156_, v_delay_1157_, v_width_1158_, v___x_1160_, v___x_1161_);
v___x_1163_ = l_List_lengthTR___redArg(v___x_1162_);
lean_dec(v___x_1162_);
return v___x_1163_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_errors___boxed(lean_object* v_s_1164_, lean_object* v_stride_1165_, lean_object* v_delay_1166_, lean_object* v_width_1167_, lean_object* v_t_1168_){
_start:
{
lean_object* v_res_1169_; 
v_res_1169_ = lp_agiBlueprint_FullFrontier_errors(v_s_1164_, v_stride_1165_, v_delay_1166_, v_width_1167_, v_t_1168_);
lean_dec(v_delay_1166_);
lean_dec(v_stride_1165_);
return v_res_1169_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_purchases(lean_object* v_stride_1170_, lean_object* v_t_1171_){
_start:
{
lean_object* v___x_1172_; lean_object* v___x_1173_; lean_object* v___x_1174_; lean_object* v___x_1175_; 
v___x_1172_ = l_List_range(v_t_1171_);
v___x_1173_ = lean_box(0);
v___x_1174_ = lp_agiBlueprint_List_filterTR_loop___at___00FullFrontier_reportSlots_spec__0(v_stride_1170_, v___x_1172_, v___x_1173_);
v___x_1175_ = l_List_lengthTR___redArg(v___x_1174_);
lean_dec(v___x_1174_);
return v___x_1175_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_purchases___boxed(lean_object* v_stride_1176_, lean_object* v_t_1177_){
_start:
{
lean_object* v_res_1178_; 
v_res_1178_ = lp_agiBlueprint_FullFrontier_purchases(v_stride_1176_, v_t_1177_);
lean_dec(v_stride_1176_);
return v_res_1178_;
}
}
static lean_object* _init_lp_agiBlueprint_FullFrontier_signedWeight___closed__0(void){
_start:
{
lean_object* v___x_1179_; lean_object* v___x_1180_; 
v___x_1179_ = lean_unsigned_to_nat(1u);
v___x_1180_ = lean_nat_to_int(v___x_1179_);
return v___x_1180_;
}
}
static lean_object* _init_lp_agiBlueprint_FullFrontier_signedWeight___closed__1(void){
_start:
{
lean_object* v___x_1181_; lean_object* v___x_1182_; 
v___x_1181_ = lean_obj_once(&lp_agiBlueprint_FullFrontier_signedWeight___closed__0, &lp_agiBlueprint_FullFrontier_signedWeight___closed__0_once, _init_lp_agiBlueprint_FullFrontier_signedWeight___closed__0);
v___x_1182_ = lean_int_neg(v___x_1181_);
return v___x_1182_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_signedWeight(uint8_t v_b_1183_){
_start:
{
if (v_b_1183_ == 0)
{
lean_object* v___x_1184_; 
v___x_1184_ = lean_obj_once(&lp_agiBlueprint_FullFrontier_signedWeight___closed__1, &lp_agiBlueprint_FullFrontier_signedWeight___closed__1_once, _init_lp_agiBlueprint_FullFrontier_signedWeight___closed__1);
return v___x_1184_;
}
else
{
lean_object* v___x_1185_; 
v___x_1185_ = lean_obj_once(&lp_agiBlueprint_FullFrontier_signedWeight___closed__0, &lp_agiBlueprint_FullFrontier_signedWeight___closed__0_once, _init_lp_agiBlueprint_FullFrontier_signedWeight___closed__0);
return v___x_1185_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_signedWeight___boxed(lean_object* v_b_1186_){
_start:
{
uint8_t v_b_boxed_1187_; lean_object* v_res_1188_; 
v_b_boxed_1187_ = lean_unbox(v_b_1186_);
v_res_1188_ = lp_agiBlueprint_FullFrontier_signedWeight(v_b_boxed_1187_);
return v_res_1188_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_writeWeight___redArg(lean_object* v_w_1189_, lean_object* v_k_1190_, uint8_t v_b_1191_, lean_object* v_j_1192_){
_start:
{
uint8_t v___x_1193_; 
v___x_1193_ = lean_nat_dec_eq(v_j_1192_, v_k_1190_);
if (v___x_1193_ == 0)
{
lean_object* v___x_1194_; uint8_t v___x_1195_; 
v___x_1194_ = lean_apply_1(v_w_1189_, v_j_1192_);
v___x_1195_ = lean_unbox(v___x_1194_);
return v___x_1195_;
}
else
{
lean_dec(v_j_1192_);
lean_dec_ref(v_w_1189_);
return v_b_1191_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_writeWeight___redArg___boxed(lean_object* v_w_1196_, lean_object* v_k_1197_, lean_object* v_b_1198_, lean_object* v_j_1199_){
_start:
{
uint8_t v_b_boxed_1200_; uint8_t v_res_1201_; lean_object* v_r_1202_; 
v_b_boxed_1200_ = lean_unbox(v_b_1198_);
v_res_1201_ = lp_agiBlueprint_FullFrontier_writeWeight___redArg(v_w_1196_, v_k_1197_, v_b_boxed_1200_, v_j_1199_);
lean_dec(v_k_1197_);
v_r_1202_ = lean_box(v_res_1201_);
return v_r_1202_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_writeWeight(lean_object* v_n_1203_, lean_object* v_w_1204_, lean_object* v_k_1205_, uint8_t v_b_1206_, lean_object* v_j_1207_){
_start:
{
uint8_t v___x_1208_; 
v___x_1208_ = lp_agiBlueprint_FullFrontier_writeWeight___redArg(v_w_1204_, v_k_1205_, v_b_1206_, v_j_1207_);
return v___x_1208_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_writeWeight___boxed(lean_object* v_n_1209_, lean_object* v_w_1210_, lean_object* v_k_1211_, lean_object* v_b_1212_, lean_object* v_j_1213_){
_start:
{
uint8_t v_b_boxed_1214_; uint8_t v_res_1215_; lean_object* v_r_1216_; 
v_b_boxed_1214_ = lean_unbox(v_b_1212_);
v_res_1215_ = lp_agiBlueprint_FullFrontier_writeWeight(v_n_1209_, v_w_1210_, v_k_1211_, v_b_boxed_1214_, v_j_1213_);
lean_dec(v_k_1211_);
lean_dec(v_n_1209_);
v_r_1216_ = lean_box(v_res_1215_);
return v_r_1216_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg___lam__0(lean_object* v_head_1217_, lean_object* v_x_1218_, lean_object* v___y_1219_){
_start:
{
lean_object* v_fst_1220_; lean_object* v_snd_1221_; uint8_t v___x_1222_; uint8_t v___x_1223_; 
v_fst_1220_ = lean_ctor_get(v_head_1217_, 0);
v_snd_1221_ = lean_ctor_get(v_head_1217_, 1);
v___x_1222_ = lean_unbox(v_snd_1221_);
v___x_1223_ = lp_agiBlueprint_FullFrontier_writeWeight___redArg(v_x_1218_, v_fst_1220_, v___x_1222_, v___y_1219_);
return v___x_1223_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg___lam__0___boxed(lean_object* v_head_1224_, lean_object* v_x_1225_, lean_object* v___y_1226_){
_start:
{
uint8_t v_res_1227_; lean_object* v_r_1228_; 
v_res_1227_ = lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg___lam__0(v_head_1224_, v_x_1225_, v___y_1226_);
lean_dec_ref(v_head_1224_);
v_r_1228_ = lean_box(v_res_1227_);
return v_r_1228_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg(lean_object* v_x_1229_, lean_object* v_x_1230_, lean_object* v___y_1231_){
_start:
{
if (lean_obj_tag(v_x_1230_) == 0)
{
lean_object* v___x_1232_; uint8_t v___x_1233_; 
v___x_1232_ = lean_apply_1(v_x_1229_, v___y_1231_);
v___x_1233_ = lean_unbox(v___x_1232_);
return v___x_1233_;
}
else
{
lean_object* v_head_1234_; lean_object* v_tail_1235_; lean_object* v___f_1236_; 
v_head_1234_ = lean_ctor_get(v_x_1230_, 0);
lean_inc(v_head_1234_);
v_tail_1235_ = lean_ctor_get(v_x_1230_, 1);
lean_inc(v_tail_1235_);
lean_dec_ref_known(v_x_1230_, 2);
v___f_1236_ = lean_alloc_closure((void*)(lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg___lam__0___boxed), 3, 2);
lean_closure_set(v___f_1236_, 0, v_head_1234_);
lean_closure_set(v___f_1236_, 1, v_x_1229_);
v_x_1229_ = v___f_1236_;
v_x_1230_ = v_tail_1235_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg___boxed(lean_object* v_x_1238_, lean_object* v_x_1239_, lean_object* v___y_1240_){
_start:
{
uint8_t v_res_1241_; lean_object* v_r_1242_; 
v_res_1241_ = lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg(v_x_1238_, v_x_1239_, v___y_1240_);
v_r_1242_ = lean_box(v_res_1241_);
return v_r_1242_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_applyWriteLog(lean_object* v_n_1243_, lean_object* v_w_1244_, lean_object* v_log_1245_, lean_object* v_a_1246_){
_start:
{
uint8_t v___x_1247_; 
v___x_1247_ = lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg(v_w_1244_, v_log_1245_, v_a_1246_);
return v___x_1247_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_applyWriteLog___boxed(lean_object* v_n_1248_, lean_object* v_w_1249_, lean_object* v_log_1250_, lean_object* v_a_1251_){
_start:
{
uint8_t v_res_1252_; lean_object* v_r_1253_; 
v_res_1252_ = lp_agiBlueprint_FullFrontier_applyWriteLog(v_n_1248_, v_w_1249_, v_log_1250_, v_a_1251_);
lean_dec(v_n_1248_);
v_r_1253_ = lean_box(v_res_1252_);
return v_r_1253_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0(lean_object* v_n_1254_, lean_object* v_x_1255_, lean_object* v_x_1256_, lean_object* v___y_1257_){
_start:
{
uint8_t v___x_1258_; 
v___x_1258_ = lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___redArg(v_x_1255_, v_x_1256_, v___y_1257_);
return v___x_1258_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0___boxed(lean_object* v_n_1259_, lean_object* v_x_1260_, lean_object* v_x_1261_, lean_object* v___y_1262_){
_start:
{
uint8_t v_res_1263_; lean_object* v_r_1264_; 
v_res_1263_ = lp_agiBlueprint_List_foldl___at___00FullFrontier_applyWriteLog_spec__0(v_n_1259_, v_x_1260_, v_x_1261_, v___y_1262_);
lean_dec(v_n_1259_);
v_r_1264_ = lean_box(v_res_1263_);
return v_r_1264_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_adapterStep(lean_object* v_width_1271_, lean_object* v_st_1272_, lean_object* v_arrived_1273_){
_start:
{
if (lean_obj_tag(v_arrived_1273_) == 0)
{
lean_dec(v_width_1271_);
return v_st_1272_;
}
else
{
lean_object* v_val_1274_; lean_object* v_votes_1275_; uint8_t v_weight_1276_; lean_object* v___x_1278_; uint8_t v_isShared_1279_; uint8_t v_isSharedCheck_1296_; 
v_val_1274_ = lean_ctor_get(v_arrived_1273_, 0);
v_votes_1275_ = lean_ctor_get(v_st_1272_, 0);
v_weight_1276_ = lean_ctor_get_uint8(v_st_1272_, sizeof(void*)*1);
v_isSharedCheck_1296_ = !lean_is_exclusive(v_st_1272_);
if (v_isSharedCheck_1296_ == 0)
{
v___x_1278_ = v_st_1272_;
v_isShared_1279_ = v_isSharedCheck_1296_;
goto v_resetjp_1277_;
}
else
{
lean_inc(v_votes_1275_);
lean_dec(v_st_1272_);
v___x_1278_ = lean_box(0);
v_isShared_1279_ = v_isSharedCheck_1296_;
goto v_resetjp_1277_;
}
v_resetjp_1277_:
{
lean_object* v___x_1280_; lean_object* v___x_1281_; lean_object* v___x_1282_; lean_object* v___x_1283_; lean_object* v___x_1284_; lean_object* v___x_1285_; lean_object* v_votes_1286_; lean_object* v___x_1287_; uint8_t v___x_1288_; 
v___x_1280_ = lean_box(0);
lean_inc(v_val_1274_);
v___x_1281_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1281_, 0, v_val_1274_);
lean_ctor_set(v___x_1281_, 1, v___x_1280_);
v___x_1282_ = l_List_appendTR___redArg(v_votes_1275_, v___x_1281_);
v___x_1283_ = l_List_reverse___redArg(v___x_1282_);
v___x_1284_ = ((lean_object*)(lp_agiBlueprint_FullFrontier_adapterStep___closed__0));
lean_inc(v_width_1271_);
lean_inc(v___x_1283_);
v___x_1285_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v___x_1283_, v___x_1283_, v_width_1271_, v___x_1284_);
lean_dec(v___x_1283_);
v_votes_1286_ = l_List_reverse___redArg(v___x_1285_);
v___x_1287_ = l_List_lengthTR___redArg(v_votes_1286_);
v___x_1288_ = lean_nat_dec_eq(v___x_1287_, v_width_1271_);
lean_dec(v_width_1271_);
lean_dec(v___x_1287_);
if (v___x_1288_ == 0)
{
lean_object* v___x_1290_; 
if (v_isShared_1279_ == 0)
{
lean_ctor_set(v___x_1278_, 0, v_votes_1286_);
v___x_1290_ = v___x_1278_;
goto v_reusejp_1289_;
}
else
{
lean_object* v_reuseFailAlloc_1291_; 
v_reuseFailAlloc_1291_ = lean_alloc_ctor(0, 1, 1);
lean_ctor_set(v_reuseFailAlloc_1291_, 0, v_votes_1286_);
lean_ctor_set_uint8(v_reuseFailAlloc_1291_, sizeof(void*)*1, v_weight_1276_);
v___x_1290_ = v_reuseFailAlloc_1291_;
goto v_reusejp_1289_;
}
v_reusejp_1289_:
{
return v___x_1290_;
}
}
else
{
uint8_t v___x_1292_; lean_object* v___x_1294_; 
lean_inc(v_votes_1286_);
v___x_1292_ = lp_agiBlueprint_FullFrontier_majority(v_votes_1286_);
if (v_isShared_1279_ == 0)
{
lean_ctor_set(v___x_1278_, 0, v_votes_1286_);
v___x_1294_ = v___x_1278_;
goto v_reusejp_1293_;
}
else
{
lean_object* v_reuseFailAlloc_1295_; 
v_reuseFailAlloc_1295_ = lean_alloc_ctor(0, 1, 1);
lean_ctor_set(v_reuseFailAlloc_1295_, 0, v_votes_1286_);
v___x_1294_ = v_reuseFailAlloc_1295_;
goto v_reusejp_1293_;
}
v_reusejp_1293_:
{
lean_ctor_set_uint8(v___x_1294_, sizeof(void*)*1, v___x_1292_);
return v___x_1294_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_adapterStep___boxed(lean_object* v_width_1297_, lean_object* v_st_1298_, lean_object* v_arrived_1299_){
_start:
{
lean_object* v_res_1300_; 
v_res_1300_ = lp_agiBlueprint_FullFrontier_adapterStep(v_width_1297_, v_st_1298_, v_arrived_1299_);
lean_dec(v_arrived_1299_);
return v_res_1300_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_arrivedAt(lean_object* v_stride_1301_, lean_object* v_delay_1302_, lean_object* v_report_1303_, lean_object* v_clock_1304_){
_start:
{
uint8_t v___x_1305_; 
v___x_1305_ = lean_nat_dec_lt(v_delay_1302_, v_clock_1304_);
if (v___x_1305_ == 0)
{
lean_object* v___x_1306_; 
lean_dec_ref(v_report_1303_);
v___x_1306_ = lean_box(0);
return v___x_1306_;
}
else
{
lean_object* v___x_1307_; lean_object* v___x_1308_; lean_object* v_i_1309_; lean_object* v___x_1310_; lean_object* v___x_1311_; uint8_t v___x_1312_; 
v___x_1307_ = lean_nat_sub(v_clock_1304_, v_delay_1302_);
v___x_1308_ = lean_unsigned_to_nat(1u);
v_i_1309_ = lean_nat_sub(v___x_1307_, v___x_1308_);
lean_dec(v___x_1307_);
v___x_1310_ = lean_nat_mod(v_i_1309_, v_stride_1301_);
v___x_1311_ = lean_unsigned_to_nat(0u);
v___x_1312_ = lean_nat_dec_eq(v___x_1310_, v___x_1311_);
lean_dec(v___x_1310_);
if (v___x_1312_ == 0)
{
lean_object* v___x_1313_; 
lean_dec(v_i_1309_);
lean_dec_ref(v_report_1303_);
v___x_1313_ = lean_box(0);
return v___x_1313_;
}
else
{
lean_object* v___x_1314_; lean_object* v___x_1315_; 
v___x_1314_ = lean_apply_1(v_report_1303_, v_i_1309_);
v___x_1315_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1315_, 0, v___x_1314_);
return v___x_1315_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_arrivedAt___boxed(lean_object* v_stride_1316_, lean_object* v_delay_1317_, lean_object* v_report_1318_, lean_object* v_clock_1319_){
_start:
{
lean_object* v_res_1320_; 
v_res_1320_ = lp_agiBlueprint_FullFrontier_arrivedAt(v_stride_1316_, v_delay_1317_, v_report_1318_, v_clock_1319_);
lean_dec(v_clock_1319_);
lean_dec(v_delay_1317_);
lean_dec(v_stride_1316_);
return v_res_1320_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FullFrontier_streamAdapter_spec__0(lean_object* v_stride_1321_, lean_object* v_delay_1322_, lean_object* v_report_1323_, lean_object* v_width_1324_, lean_object* v_x_1325_, lean_object* v_x_1326_){
_start:
{
if (lean_obj_tag(v_x_1326_) == 0)
{
lean_dec(v_width_1324_);
lean_dec_ref(v_report_1323_);
return v_x_1325_;
}
else
{
lean_object* v_head_1327_; lean_object* v_tail_1328_; lean_object* v___x_1329_; lean_object* v___x_1330_; 
v_head_1327_ = lean_ctor_get(v_x_1326_, 0);
v_tail_1328_ = lean_ctor_get(v_x_1326_, 1);
lean_inc_ref(v_report_1323_);
v___x_1329_ = lp_agiBlueprint_FullFrontier_arrivedAt(v_stride_1321_, v_delay_1322_, v_report_1323_, v_head_1327_);
lean_inc(v_width_1324_);
v___x_1330_ = lp_agiBlueprint_FullFrontier_adapterStep(v_width_1324_, v_x_1325_, v___x_1329_);
lean_dec(v___x_1329_);
v_x_1325_ = v___x_1330_;
v_x_1326_ = v_tail_1328_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00FullFrontier_streamAdapter_spec__0___boxed(lean_object* v_stride_1332_, lean_object* v_delay_1333_, lean_object* v_report_1334_, lean_object* v_width_1335_, lean_object* v_x_1336_, lean_object* v_x_1337_){
_start:
{
lean_object* v_res_1338_; 
v_res_1338_ = lp_agiBlueprint_List_foldl___at___00FullFrontier_streamAdapter_spec__0(v_stride_1332_, v_delay_1333_, v_report_1334_, v_width_1335_, v_x_1336_, v_x_1337_);
lean_dec(v_x_1337_);
lean_dec(v_delay_1333_);
lean_dec(v_stride_1332_);
return v_res_1338_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_streamAdapter(lean_object* v_stride_1339_, lean_object* v_delay_1340_, lean_object* v_width_1341_, lean_object* v_t_1342_, lean_object* v_report_1343_){
_start:
{
lean_object* v___x_1344_; lean_object* v___x_1345_; lean_object* v___x_1346_; lean_object* v___x_1347_; lean_object* v___x_1348_; 
v___x_1344_ = ((lean_object*)(lp_agiBlueprint_FullFrontier_adapterZero));
v___x_1345_ = lean_unsigned_to_nat(1u);
v___x_1346_ = lean_nat_add(v_t_1342_, v___x_1345_);
v___x_1347_ = l_List_range(v___x_1346_);
v___x_1348_ = lp_agiBlueprint_List_foldl___at___00FullFrontier_streamAdapter_spec__0(v_stride_1339_, v_delay_1340_, v_report_1343_, v_width_1341_, v___x_1344_, v___x_1347_);
lean_dec(v___x_1347_);
return v___x_1348_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_streamAdapter___boxed(lean_object* v_stride_1349_, lean_object* v_delay_1350_, lean_object* v_width_1351_, lean_object* v_t_1352_, lean_object* v_report_1353_){
_start:
{
lean_object* v_res_1354_; 
v_res_1354_ = lp_agiBlueprint_FullFrontier_streamAdapter(v_stride_1349_, v_delay_1350_, v_width_1351_, v_t_1352_, v_report_1353_);
lean_dec(v_t_1352_);
lean_dec(v_delay_1350_);
lean_dec(v_stride_1349_);
return v_res_1354_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_maskedSurvivors___redArg(lean_object* v_w_1355_, lean_object* v_g_1356_, lean_object* v_i_1357_){
_start:
{
uint8_t v___x_1358_; 
v___x_1358_ = lean_nat_dec_eq(v_i_1357_, v_g_1356_);
if (v___x_1358_ == 0)
{
lean_object* v___x_1359_; uint8_t v___x_1360_; 
v___x_1359_ = lean_apply_1(v_w_1355_, v_i_1357_);
v___x_1360_ = lean_unbox(v___x_1359_);
return v___x_1360_;
}
else
{
uint8_t v___x_1361_; 
lean_dec(v_i_1357_);
lean_dec_ref(v_w_1355_);
v___x_1361_ = 0;
return v___x_1361_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_maskedSurvivors___redArg___boxed(lean_object* v_w_1362_, lean_object* v_g_1363_, lean_object* v_i_1364_){
_start:
{
uint8_t v_res_1365_; lean_object* v_r_1366_; 
v_res_1365_ = lp_agiBlueprint_FullFrontier_maskedSurvivors___redArg(v_w_1362_, v_g_1363_, v_i_1364_);
lean_dec(v_g_1363_);
v_r_1366_ = lean_box(v_res_1365_);
return v_r_1366_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_maskedSurvivors(lean_object* v_n_1367_, lean_object* v_w_1368_, lean_object* v_g_1369_, lean_object* v_i_1370_){
_start:
{
uint8_t v___x_1371_; 
v___x_1371_ = lp_agiBlueprint_FullFrontier_maskedSurvivors___redArg(v_w_1368_, v_g_1369_, v_i_1370_);
return v___x_1371_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_maskedSurvivors___boxed(lean_object* v_n_1372_, lean_object* v_w_1373_, lean_object* v_g_1374_, lean_object* v_i_1375_){
_start:
{
uint8_t v_res_1376_; lean_object* v_r_1377_; 
v_res_1376_ = lp_agiBlueprint_FullFrontier_maskedSurvivors(v_n_1372_, v_w_1373_, v_g_1374_, v_i_1375_);
lean_dec(v_g_1374_);
lean_dec(v_n_1372_);
v_r_1377_ = lean_box(v_res_1376_);
return v_r_1377_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx___redArg(lean_object* v_x_1378_){
_start:
{
if (lean_obj_tag(v_x_1378_) == 0)
{
lean_object* v___x_1379_; 
v___x_1379_ = lean_unsigned_to_nat(0u);
return v___x_1379_;
}
else
{
lean_object* v___x_1380_; 
v___x_1380_ = lean_unsigned_to_nat(1u);
return v___x_1380_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx___redArg___boxed(lean_object* v_x_1381_){
_start:
{
lean_object* v_res_1382_; 
v_res_1382_ = lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx___redArg(v_x_1381_);
lean_dec_ref(v_x_1381_);
return v_res_1382_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx(lean_object* v_n_1383_, lean_object* v_x_1384_){
_start:
{
lean_object* v___x_1385_; 
v___x_1385_ = lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx___redArg(v_x_1384_);
return v___x_1385_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx___boxed(lean_object* v_n_1386_, lean_object* v_x_1387_){
_start:
{
lean_object* v_res_1388_; 
v_res_1388_ = lp_agiBlueprint_FullFrontier_RetryPlan_ctorIdx(v_n_1386_, v_x_1387_);
lean_dec_ref(v_x_1387_);
lean_dec(v_n_1386_);
return v_res_1388_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim___redArg(lean_object* v_t_1389_, lean_object* v_k_1390_){
_start:
{
if (lean_obj_tag(v_t_1389_) == 0)
{
uint8_t v_a_1391_; lean_object* v___x_1392_; lean_object* v___x_1393_; 
v_a_1391_ = lean_ctor_get_uint8(v_t_1389_, 0);
lean_dec_ref_known(v_t_1389_, 0);
v___x_1392_ = lean_box(v_a_1391_);
v___x_1393_ = lean_apply_1(v_k_1390_, v___x_1392_);
return v___x_1393_;
}
else
{
lean_object* v_a_1394_; lean_object* v___x_1395_; 
v_a_1394_ = lean_ctor_get(v_t_1389_, 0);
lean_inc_ref(v_a_1394_);
lean_dec_ref_known(v_t_1389_, 1);
v___x_1395_ = lean_apply_1(v_k_1390_, v_a_1394_);
return v___x_1395_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim(lean_object* v_n_1396_, lean_object* v_motive_1397_, lean_object* v_ctorIdx_1398_, lean_object* v_t_1399_, lean_object* v_h_1400_, lean_object* v_k_1401_){
_start:
{
lean_object* v___x_1402_; 
v___x_1402_ = lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim___redArg(v_t_1399_, v_k_1401_);
return v___x_1402_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim___boxed(lean_object* v_n_1403_, lean_object* v_motive_1404_, lean_object* v_ctorIdx_1405_, lean_object* v_t_1406_, lean_object* v_h_1407_, lean_object* v_k_1408_){
_start:
{
lean_object* v_res_1409_; 
v_res_1409_ = lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim(v_n_1403_, v_motive_1404_, v_ctorIdx_1405_, v_t_1406_, v_h_1407_, v_k_1408_);
lean_dec(v_ctorIdx_1405_);
lean_dec(v_n_1403_);
return v_res_1409_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_commit_elim___redArg(lean_object* v_t_1410_, lean_object* v_commit_1411_){
_start:
{
lean_object* v___x_1412_; 
v___x_1412_ = lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim___redArg(v_t_1410_, v_commit_1411_);
return v___x_1412_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_commit_elim(lean_object* v_n_1413_, lean_object* v_motive_1414_, lean_object* v_t_1415_, lean_object* v_h_1416_, lean_object* v_commit_1417_){
_start:
{
lean_object* v___x_1418_; 
v___x_1418_ = lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim___redArg(v_t_1415_, v_commit_1417_);
return v___x_1418_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_commit_elim___boxed(lean_object* v_n_1419_, lean_object* v_motive_1420_, lean_object* v_t_1421_, lean_object* v_h_1422_, lean_object* v_commit_1423_){
_start:
{
lean_object* v_res_1424_; 
v_res_1424_ = lp_agiBlueprint_FullFrontier_RetryPlan_commit_elim(v_n_1419_, v_motive_1420_, v_t_1421_, v_h_1422_, v_commit_1423_);
lean_dec(v_n_1419_);
return v_res_1424_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_read_elim___redArg(lean_object* v_t_1425_, lean_object* v_read_1426_){
_start:
{
lean_object* v___x_1427_; 
v___x_1427_ = lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim___redArg(v_t_1425_, v_read_1426_);
return v___x_1427_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_read_elim(lean_object* v_n_1428_, lean_object* v_motive_1429_, lean_object* v_t_1430_, lean_object* v_h_1431_, lean_object* v_read_1432_){
_start:
{
lean_object* v___x_1433_; 
v___x_1433_ = lp_agiBlueprint_FullFrontier_RetryPlan_ctorElim___redArg(v_t_1430_, v_read_1432_);
return v___x_1433_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_RetryPlan_read_elim___boxed(lean_object* v_n_1434_, lean_object* v_motive_1435_, lean_object* v_t_1436_, lean_object* v_h_1437_, lean_object* v_read_1438_){
_start:
{
lean_object* v_res_1439_; 
v_res_1439_ = lp_agiBlueprint_FullFrontier_RetryPlan_read_elim(v_n_1434_, v_motive_1435_, v_t_1436_, v_h_1437_, v_read_1438_);
lean_dec(v_n_1434_);
return v_res_1439_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_runRetry(lean_object* v_n_1442_, lean_object* v_w_1443_, lean_object* v_g_1444_, lean_object* v_price_1445_, lean_object* v_penalty_1446_, lean_object* v_x_1447_, lean_object* v_x_1448_){
_start:
{
if (lean_obj_tag(v_x_1448_) == 0)
{
uint8_t v_a_1451_; lean_object* v___x_1452_; 
lean_dec(v_n_1442_);
v_a_1451_ = lean_ctor_get_uint8(v_x_1448_, 0);
lean_dec_ref_known(v_x_1448_, 0);
v___x_1452_ = lean_apply_1(v_w_1443_, v_g_1444_);
if (v_a_1451_ == 0)
{
uint8_t v___x_1453_; 
v___x_1453_ = lean_unbox(v___x_1452_);
if (v___x_1453_ == 0)
{
lean_dec(v_penalty_1446_);
goto v___jp_1449_;
}
else
{
lean_object* v___x_1454_; 
v___x_1454_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1454_, 0, v_penalty_1446_);
return v___x_1454_;
}
}
else
{
uint8_t v___x_1455_; 
v___x_1455_ = lean_unbox(v___x_1452_);
if (v___x_1455_ == 0)
{
lean_object* v___x_1456_; 
v___x_1456_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1456_, 0, v_penalty_1446_);
return v___x_1456_;
}
else
{
lean_dec(v_penalty_1446_);
goto v___jp_1449_;
}
}
}
else
{
if (lean_obj_tag(v_x_1447_) == 0)
{
lean_object* v___x_1457_; 
lean_dec_ref_known(v_x_1448_, 1);
lean_dec(v_penalty_1446_);
lean_dec(v_g_1444_);
lean_dec_ref(v_w_1443_);
lean_dec(v_n_1442_);
v___x_1457_ = lean_box(0);
return v___x_1457_;
}
else
{
lean_object* v_a_1458_; lean_object* v___x_1460_; uint8_t v_isShared_1461_; uint8_t v_isSharedCheck_1483_; 
v_a_1458_ = lean_ctor_get(v_x_1448_, 0);
v_isSharedCheck_1483_ = !lean_is_exclusive(v_x_1448_);
if (v_isSharedCheck_1483_ == 0)
{
v___x_1460_ = v_x_1448_;
v_isShared_1461_ = v_isSharedCheck_1483_;
goto v_resetjp_1459_;
}
else
{
lean_inc(v_a_1458_);
lean_dec(v_x_1448_);
v___x_1460_ = lean_box(0);
v_isShared_1461_ = v_isSharedCheck_1483_;
goto v_resetjp_1459_;
}
v_resetjp_1459_:
{
lean_object* v_head_1462_; lean_object* v_tail_1463_; lean_object* v___y_1465_; uint8_t v___x_1477_; 
v_head_1462_ = lean_ctor_get(v_x_1447_, 0);
v_tail_1463_ = lean_ctor_get(v_x_1447_, 1);
v___x_1477_ = lean_unbox(v_head_1462_);
if (v___x_1477_ == 0)
{
lean_object* v___x_1478_; lean_object* v___x_1480_; 
lean_inc(v_g_1444_);
lean_inc_ref(v_w_1443_);
lean_inc(v_n_1442_);
v___x_1478_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_maskedSurvivors___boxed), 4, 3);
lean_closure_set(v___x_1478_, 0, v_n_1442_);
lean_closure_set(v___x_1478_, 1, v_w_1443_);
lean_closure_set(v___x_1478_, 2, v_g_1444_);
if (v_isShared_1461_ == 0)
{
lean_ctor_set(v___x_1460_, 0, v___x_1478_);
v___x_1480_ = v___x_1460_;
goto v_reusejp_1479_;
}
else
{
lean_object* v_reuseFailAlloc_1481_; 
v_reuseFailAlloc_1481_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1481_, 0, v___x_1478_);
v___x_1480_ = v_reuseFailAlloc_1481_;
goto v_reusejp_1479_;
}
v_reusejp_1479_:
{
v___y_1465_ = v___x_1480_;
goto v___jp_1464_;
}
}
else
{
lean_object* v___x_1482_; 
lean_del_object(v___x_1460_);
v___x_1482_ = lean_box(0);
v___y_1465_ = v___x_1482_;
goto v___jp_1464_;
}
v___jp_1464_:
{
lean_object* v___x_1466_; lean_object* v___x_1467_; 
v___x_1466_ = lean_apply_1(v_a_1458_, v___y_1465_);
v___x_1467_ = lp_agiBlueprint_FullFrontier_runRetry(v_n_1442_, v_w_1443_, v_g_1444_, v_price_1445_, v_penalty_1446_, v_tail_1463_, v___x_1466_);
if (lean_obj_tag(v___x_1467_) == 0)
{
return v___x_1467_;
}
else
{
lean_object* v_val_1468_; lean_object* v___x_1470_; uint8_t v_isShared_1471_; uint8_t v_isSharedCheck_1476_; 
v_val_1468_ = lean_ctor_get(v___x_1467_, 0);
v_isSharedCheck_1476_ = !lean_is_exclusive(v___x_1467_);
if (v_isSharedCheck_1476_ == 0)
{
v___x_1470_ = v___x_1467_;
v_isShared_1471_ = v_isSharedCheck_1476_;
goto v_resetjp_1469_;
}
else
{
lean_inc(v_val_1468_);
lean_dec(v___x_1467_);
v___x_1470_ = lean_box(0);
v_isShared_1471_ = v_isSharedCheck_1476_;
goto v_resetjp_1469_;
}
v_resetjp_1469_:
{
lean_object* v___x_1472_; lean_object* v___x_1474_; 
v___x_1472_ = lean_nat_add(v_val_1468_, v_price_1445_);
lean_dec(v_val_1468_);
if (v_isShared_1471_ == 0)
{
lean_ctor_set(v___x_1470_, 0, v___x_1472_);
v___x_1474_ = v___x_1470_;
goto v_reusejp_1473_;
}
else
{
lean_object* v_reuseFailAlloc_1475_; 
v_reuseFailAlloc_1475_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1475_, 0, v___x_1472_);
v___x_1474_ = v_reuseFailAlloc_1475_;
goto v_reusejp_1473_;
}
v_reusejp_1473_:
{
return v___x_1474_;
}
}
}
}
}
}
}
v___jp_1449_:
{
lean_object* v___x_1450_; 
v___x_1450_ = ((lean_object*)(lp_agiBlueprint_FullFrontier_runRetry___closed__0));
return v___x_1450_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_runRetry___boxed(lean_object* v_n_1484_, lean_object* v_w_1485_, lean_object* v_g_1486_, lean_object* v_price_1487_, lean_object* v_penalty_1488_, lean_object* v_x_1489_, lean_object* v_x_1490_){
_start:
{
lean_object* v_res_1491_; 
v_res_1491_ = lp_agiBlueprint_FullFrontier_runRetry(v_n_1484_, v_w_1485_, v_g_1486_, v_price_1487_, v_penalty_1488_, v_x_1489_, v_x_1490_);
lean_dec(v_x_1489_);
lean_dec(v_price_1487_);
return v_res_1491_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_frontierValue(lean_object* v_n_1492_, lean_object* v_bits_1493_, lean_object* v_q_1494_, lean_object* v_e_1495_, lean_object* v_price_1496_, lean_object* v_penalty_1497_){
_start:
{
uint8_t v___x_1498_; 
v___x_1498_ = lean_nat_dec_le(v_n_1492_, v_bits_1493_);
if (v___x_1498_ == 0)
{
lean_object* v___x_1499_; uint8_t v___x_1500_; 
v___x_1499_ = lean_unsigned_to_nat(0u);
v___x_1500_ = lean_nat_dec_eq(v_bits_1493_, v___x_1499_);
if (v___x_1500_ == 0)
{
uint8_t v___x_1501_; 
v___x_1501_ = lean_nat_dec_le(v_q_1494_, v_e_1495_);
if (v___x_1501_ == 0)
{
lean_object* v___x_1502_; lean_object* v___x_1503_; lean_object* v___x_1504_; uint8_t v___x_1505_; 
v___x_1502_ = lean_unsigned_to_nat(1u);
v___x_1503_ = lean_nat_add(v_e_1495_, v___x_1502_);
v___x_1504_ = lean_nat_mul(v___x_1503_, v_price_1496_);
lean_dec(v___x_1503_);
v___x_1505_ = lean_nat_dec_le(v_penalty_1497_, v___x_1504_);
if (v___x_1505_ == 0)
{
return v___x_1504_;
}
else
{
lean_dec(v___x_1504_);
lean_inc(v_penalty_1497_);
return v_penalty_1497_;
}
}
else
{
lean_inc(v_penalty_1497_);
return v_penalty_1497_;
}
}
else
{
lean_inc(v_penalty_1497_);
return v_penalty_1497_;
}
}
else
{
lean_object* v___x_1506_; 
v___x_1506_ = lean_unsigned_to_nat(0u);
return v___x_1506_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_frontierValue___boxed(lean_object* v_n_1507_, lean_object* v_bits_1508_, lean_object* v_q_1509_, lean_object* v_e_1510_, lean_object* v_price_1511_, lean_object* v_penalty_1512_){
_start:
{
lean_object* v_res_1513_; 
v_res_1513_ = lp_agiBlueprint_FullFrontier_frontierValue(v_n_1507_, v_bits_1508_, v_q_1509_, v_e_1510_, v_price_1511_, v_penalty_1512_);
lean_dec(v_penalty_1512_);
lean_dec(v_price_1511_);
lean_dec(v_e_1510_);
lean_dec(v_q_1509_);
lean_dec(v_bits_1508_);
lean_dec(v_n_1507_);
return v_res_1513_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__0(lean_object* v_s_1514_, lean_object* v_x_1515_, lean_object* v___y_1516_){
_start:
{
lean_object* v_group_1517_; lean_object* v_signature_1518_; lean_object* v___x_1519_; lean_object* v___x_1520_; uint8_t v___x_1521_; 
v_group_1517_ = lean_ctor_get(v_s_1514_, 0);
lean_inc_ref(v_group_1517_);
v_signature_1518_ = lean_ctor_get(v_s_1514_, 1);
lean_inc_ref(v_signature_1518_);
lean_dec_ref(v_s_1514_);
v___x_1519_ = lean_apply_1(v_group_1517_, v_x_1515_);
v___x_1520_ = lean_apply_2(v_signature_1518_, v___x_1519_, v___y_1516_);
v___x_1521_ = lean_unbox(v___x_1520_);
return v___x_1521_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__0___boxed(lean_object* v_s_1522_, lean_object* v_x_1523_, lean_object* v___y_1524_){
_start:
{
uint8_t v_res_1525_; lean_object* v_r_1526_; 
v_res_1525_ = lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__0(v_s_1522_, v_x_1523_, v___y_1524_);
v_r_1526_ = lean_box(v_res_1525_);
return v_r_1526_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__1(lean_object* v_s_1527_, lean_object* v_x_1528_){
_start:
{
lean_object* v_group_1529_; lean_object* v_oldEffect_1530_; lean_object* v___x_1531_; lean_object* v___x_1532_; uint8_t v___x_1533_; 
v_group_1529_ = lean_ctor_get(v_s_1527_, 0);
lean_inc_ref(v_group_1529_);
v_oldEffect_1530_ = lean_ctor_get(v_s_1527_, 2);
lean_inc_ref(v_oldEffect_1530_);
lean_dec_ref(v_s_1527_);
v___x_1531_ = lean_apply_1(v_group_1529_, v_x_1528_);
v___x_1532_ = lean_apply_1(v_oldEffect_1530_, v___x_1531_);
v___x_1533_ = lean_unbox(v___x_1532_);
return v___x_1533_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__1___boxed(lean_object* v_s_1534_, lean_object* v_x_1535_){
_start:
{
uint8_t v_res_1536_; lean_object* v_r_1537_; 
v_res_1536_ = lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__1(v_s_1534_, v_x_1535_);
v_r_1537_ = lean_box(v_res_1536_);
return v_r_1537_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_publicOf___redArg(lean_object* v_s_1538_){
_start:
{
lean_object* v___f_1539_; lean_object* v___f_1540_; lean_object* v___x_1541_; 
lean_inc_ref(v_s_1538_);
v___f_1539_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__0___boxed), 3, 1);
lean_closure_set(v___f_1539_, 0, v_s_1538_);
v___f_1540_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_publicOf___redArg___lam__1___boxed), 2, 1);
lean_closure_set(v___f_1540_, 0, v_s_1538_);
v___x_1541_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1541_, 0, v___f_1539_);
lean_ctor_set(v___x_1541_, 1, v___f_1540_);
return v___x_1541_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_publicOf(lean_object* v_a_1542_, lean_object* v_k_1543_, lean_object* v_c_1544_, lean_object* v_s_1545_){
_start:
{
lean_object* v___x_1546_; 
v___x_1546_ = lp_agiBlueprint_FullFrontier_publicOf___redArg(v_s_1545_);
return v___x_1546_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_publicOf___boxed(lean_object* v_a_1547_, lean_object* v_k_1548_, lean_object* v_c_1549_, lean_object* v_s_1550_){
_start:
{
lean_object* v_res_1551_; 
v_res_1551_ = lp_agiBlueprint_FullFrontier_publicOf(v_a_1547_, v_k_1548_, v_c_1549_, v_s_1550_);
lean_dec(v_c_1549_);
lean_dec(v_k_1548_);
lean_dec(v_a_1547_);
return v_res_1551_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_actionEffects___redArg(lean_object* v_s_1552_, lean_object* v_w_1553_, lean_object* v_x_1554_){
_start:
{
lean_object* v_group_1555_; lean_object* v___x_1556_; lean_object* v___x_1557_; uint8_t v___x_1558_; 
v_group_1555_ = lean_ctor_get(v_s_1552_, 0);
lean_inc_ref(v_group_1555_);
lean_dec_ref(v_s_1552_);
v___x_1556_ = lean_apply_1(v_group_1555_, v_x_1554_);
v___x_1557_ = lean_apply_1(v_w_1553_, v___x_1556_);
v___x_1558_ = lean_unbox(v___x_1557_);
return v___x_1558_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_actionEffects___redArg___boxed(lean_object* v_s_1559_, lean_object* v_w_1560_, lean_object* v_x_1561_){
_start:
{
uint8_t v_res_1562_; lean_object* v_r_1563_; 
v_res_1562_ = lp_agiBlueprint_FullFrontier_actionEffects___redArg(v_s_1559_, v_w_1560_, v_x_1561_);
v_r_1563_ = lean_box(v_res_1562_);
return v_r_1563_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_actionEffects(lean_object* v_a_1564_, lean_object* v_k_1565_, lean_object* v_c_1566_, lean_object* v_s_1567_, lean_object* v_w_1568_, lean_object* v_x_1569_){
_start:
{
uint8_t v___x_1570_; 
v___x_1570_ = lp_agiBlueprint_FullFrontier_actionEffects___redArg(v_s_1567_, v_w_1568_, v_x_1569_);
return v___x_1570_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_actionEffects___boxed(lean_object* v_a_1571_, lean_object* v_k_1572_, lean_object* v_c_1573_, lean_object* v_s_1574_, lean_object* v_w_1575_, lean_object* v_x_1576_){
_start:
{
uint8_t v_res_1577_; lean_object* v_r_1578_; 
v_res_1577_ = lp_agiBlueprint_FullFrontier_actionEffects(v_a_1571_, v_k_1572_, v_c_1573_, v_s_1574_, v_w_1575_, v_x_1576_);
lean_dec(v_c_1573_);
lean_dec(v_k_1572_);
lean_dec(v_a_1571_);
v_r_1578_ = lean_box(v_res_1577_);
return v_r_1578_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_sourceSchedule___lam__0(lean_object* v_x_1579_, lean_object* v_j_1580_){
_start:
{
lean_object* v___x_1581_; lean_object* v___x_1582_; 
v___x_1581_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1581_, 0, v_j_1580_);
v___x_1582_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1582_, 0, v_x_1579_);
lean_ctor_set(v___x_1582_, 1, v___x_1581_);
return v___x_1582_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_sourceSchedule___lam__1(lean_object* v_c_1583_, lean_object* v_x_1584_){
_start:
{
lean_object* v___f_1585_; lean_object* v___x_1586_; lean_object* v___x_1587_; lean_object* v___x_1588_; lean_object* v___x_1589_; 
lean_inc(v_x_1584_);
v___f_1585_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_sourceSchedule___lam__0), 2, 1);
lean_closure_set(v___f_1585_, 0, v_x_1584_);
v___x_1586_ = lean_box(0);
v___x_1587_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1587_, 0, v_x_1584_);
lean_ctor_set(v___x_1587_, 1, v___x_1586_);
v___x_1588_ = l_List_ofFn___redArg(v_c_1583_, v___f_1585_);
v___x_1589_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1589_, 0, v___x_1587_);
lean_ctor_set(v___x_1589_, 1, v___x_1588_);
return v___x_1589_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullFrontier_sourceSchedule_spec__0(lean_object* v_a_1590_, lean_object* v_a_1591_){
_start:
{
if (lean_obj_tag(v_a_1590_) == 0)
{
lean_object* v___x_1592_; 
v___x_1592_ = lean_array_to_list(v_a_1591_);
return v___x_1592_;
}
else
{
lean_object* v_head_1593_; lean_object* v_tail_1594_; lean_object* v___x_1595_; 
v_head_1593_ = lean_ctor_get(v_a_1590_, 0);
lean_inc(v_head_1593_);
v_tail_1594_ = lean_ctor_get(v_a_1590_, 1);
lean_inc(v_tail_1594_);
lean_dec_ref_known(v_a_1590_, 2);
v___x_1595_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_1591_, v_head_1593_);
v_a_1590_ = v_tail_1594_;
v_a_1591_ = v___x_1595_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_sourceSchedule(lean_object* v_a_1599_, lean_object* v_c_1600_){
_start:
{
lean_object* v___f_1601_; lean_object* v___x_1602_; lean_object* v___x_1603_; lean_object* v___x_1604_; 
v___f_1601_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_sourceSchedule___lam__1), 2, 1);
lean_closure_set(v___f_1601_, 0, v_c_1600_);
v___x_1602_ = l_List_ofFn___redArg(v_a_1599_, v___f_1601_);
v___x_1603_ = ((lean_object*)(lp_agiBlueprint_FullFrontier_sourceSchedule___closed__0));
v___x_1604_ = lp_agiBlueprint___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00FullFrontier_sourceSchedule_spec__0(v___x_1602_, v___x_1603_);
return v___x_1604_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Std(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_Target(uint8_t builtin) {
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
res = initialize_Std(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
