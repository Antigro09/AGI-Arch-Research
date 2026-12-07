// Lean compiler output
// Module: F3Warm
// Imports: public import Init public meta import Init public import F3SparseUpper public import F3Source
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
lean_object* l_List_eraseDupsBy___redArg(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_f3SyndromeTree(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_beq___at___00List_eraseDups___at___00FullFrontier_f3Rank_spec__0_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_beq___at___00List_eraseDups___at___00FullFrontier_f3Rank_spec__0_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_findIdx_go___at___00List_idxOf___at___00FullFrontier_f3Rank_spec__1_spec__2(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_findIdx_go___at___00List_idxOf___at___00FullFrontier_f3Rank_spec__1_spec__2___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_idxOf___at___00FullFrontier_f3Rank_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_idxOf___at___00FullFrontier_f3Rank_spec__1___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_List_eraseDups___at___00FullFrontier_f3Rank_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_List_beq___at___00List_eraseDups___at___00FullFrontier_f3Rank_spec__0_spec__0___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_List_eraseDups___at___00FullFrontier_f3Rank_spec__0___closed__0 = (const lean_object*)&lp_agiBlueprint_List_eraseDups___at___00FullFrontier_f3Rank_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_List_eraseDups___at___00FullFrontier_f3Rank_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Rank(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3Representative(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Representative___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Learner(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Warm_0__FullFrontier_firstAction(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___redArg(lean_object* v_c_1_, lean_object* v_pub_2_, lean_object* v_x_3_){
_start:
{
lean_object* v_responses_4_; lean_object* v___x_5_; lean_object* v___x_6_; 
v_responses_4_ = lean_ctor_get(v_pub_2_, 0);
lean_inc_ref(v_responses_4_);
lean_dec_ref(v_pub_2_);
v___x_5_ = lean_apply_1(v_responses_4_, v_x_3_);
v___x_6_ = l_List_ofFn___redArg(v_c_1_, v___x_5_);
return v___x_6_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint(lean_object* v_a_7_, lean_object* v_c_8_, lean_object* v_pub_9_, lean_object* v_x_10_){
_start:
{
lean_object* v___x_11_; 
v___x_11_ = lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___redArg(v_c_8_, v_pub_9_, v_x_10_);
return v___x_11_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___boxed(lean_object* v_a_12_, lean_object* v_c_13_, lean_object* v_pub_14_, lean_object* v_x_15_){
_start:
{
lean_object* v_res_16_; 
v_res_16_ = lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint(v_a_12_, v_c_13_, v_pub_14_, v_x_15_);
lean_dec(v_a_12_);
return v_res_16_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_beq___at___00List_eraseDups___at___00FullFrontier_f3Rank_spec__0_spec__0(lean_object* v_x_17_, lean_object* v_x_18_){
_start:
{
if (lean_obj_tag(v_x_17_) == 0)
{
if (lean_obj_tag(v_x_18_) == 0)
{
uint8_t v___x_19_; 
v___x_19_ = 1;
return v___x_19_;
}
else
{
uint8_t v___x_20_; 
v___x_20_ = 0;
return v___x_20_;
}
}
else
{
if (lean_obj_tag(v_x_18_) == 0)
{
uint8_t v___x_21_; 
v___x_21_ = 0;
return v___x_21_;
}
else
{
lean_object* v_head_22_; uint8_t v___x_23_; 
v_head_22_ = lean_ctor_get(v_x_17_, 0);
v___x_23_ = lean_unbox(v_head_22_);
if (v___x_23_ == 0)
{
lean_object* v_head_24_; uint8_t v___x_25_; 
v_head_24_ = lean_ctor_get(v_x_18_, 0);
v___x_25_ = lean_unbox(v_head_24_);
if (v___x_25_ == 0)
{
lean_object* v_tail_26_; lean_object* v_tail_27_; 
v_tail_26_ = lean_ctor_get(v_x_17_, 1);
v_tail_27_ = lean_ctor_get(v_x_18_, 1);
v_x_17_ = v_tail_26_;
v_x_18_ = v_tail_27_;
goto _start;
}
else
{
uint8_t v___x_29_; 
v___x_29_ = lean_unbox(v_head_22_);
return v___x_29_;
}
}
else
{
lean_object* v_head_30_; uint8_t v___x_31_; 
v_head_30_ = lean_ctor_get(v_x_18_, 0);
v___x_31_ = lean_unbox(v_head_30_);
if (v___x_31_ == 0)
{
uint8_t v___x_32_; 
v___x_32_ = lean_unbox(v_head_30_);
return v___x_32_;
}
else
{
lean_object* v_tail_33_; lean_object* v_tail_34_; 
v_tail_33_ = lean_ctor_get(v_x_17_, 1);
v_tail_34_ = lean_ctor_get(v_x_18_, 1);
v_x_17_ = v_tail_33_;
v_x_18_ = v_tail_34_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_beq___at___00List_eraseDups___at___00FullFrontier_f3Rank_spec__0_spec__0___boxed(lean_object* v_x_36_, lean_object* v_x_37_){
_start:
{
uint8_t v_res_38_; lean_object* v_r_39_; 
v_res_38_ = lp_agiBlueprint_List_beq___at___00List_eraseDups___at___00FullFrontier_f3Rank_spec__0_spec__0(v_x_36_, v_x_37_);
lean_dec(v_x_37_);
lean_dec(v_x_36_);
v_r_39_ = lean_box(v_res_38_);
return v_r_39_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_findIdx_go___at___00List_idxOf___at___00FullFrontier_f3Rank_spec__1_spec__2(lean_object* v_a_40_, lean_object* v_a_41_, lean_object* v_a_42_){
_start:
{
if (lean_obj_tag(v_a_41_) == 0)
{
return v_a_42_;
}
else
{
lean_object* v_head_43_; lean_object* v_tail_44_; uint8_t v___x_45_; 
v_head_43_ = lean_ctor_get(v_a_41_, 0);
v_tail_44_ = lean_ctor_get(v_a_41_, 1);
v___x_45_ = lp_agiBlueprint_List_beq___at___00List_eraseDups___at___00FullFrontier_f3Rank_spec__0_spec__0(v_head_43_, v_a_40_);
if (v___x_45_ == 0)
{
lean_object* v___x_46_; lean_object* v___x_47_; 
v___x_46_ = lean_unsigned_to_nat(1u);
v___x_47_ = lean_nat_add(v_a_42_, v___x_46_);
lean_dec(v_a_42_);
v_a_41_ = v_tail_44_;
v_a_42_ = v___x_47_;
goto _start;
}
else
{
return v_a_42_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_findIdx_go___at___00List_idxOf___at___00FullFrontier_f3Rank_spec__1_spec__2___boxed(lean_object* v_a_49_, lean_object* v_a_50_, lean_object* v_a_51_){
_start:
{
lean_object* v_res_52_; 
v_res_52_ = lp_agiBlueprint_List_findIdx_go___at___00List_idxOf___at___00FullFrontier_f3Rank_spec__1_spec__2(v_a_49_, v_a_50_, v_a_51_);
lean_dec(v_a_50_);
lean_dec(v_a_49_);
return v_res_52_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_idxOf___at___00FullFrontier_f3Rank_spec__1(lean_object* v_a_53_, lean_object* v_l_54_){
_start:
{
lean_object* v___x_55_; lean_object* v___x_56_; 
v___x_55_ = lean_unsigned_to_nat(0u);
v___x_56_ = lp_agiBlueprint_List_findIdx_go___at___00List_idxOf___at___00FullFrontier_f3Rank_spec__1_spec__2(v_a_53_, v_l_54_, v___x_55_);
return v___x_56_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_idxOf___at___00FullFrontier_f3Rank_spec__1___boxed(lean_object* v_a_57_, lean_object* v_l_58_){
_start:
{
lean_object* v_res_59_; 
v_res_59_ = lp_agiBlueprint_List_idxOf___at___00FullFrontier_f3Rank_spec__1(v_a_57_, v_l_58_);
lean_dec(v_l_58_);
lean_dec(v_a_57_);
return v_res_59_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_eraseDups___at___00FullFrontier_f3Rank_spec__0(lean_object* v_as_61_){
_start:
{
lean_object* v___f_62_; lean_object* v___x_63_; 
v___f_62_ = ((lean_object*)(lp_agiBlueprint_List_eraseDups___at___00FullFrontier_f3Rank_spec__0___closed__0));
v___x_63_ = l_List_eraseDupsBy___redArg(v___f_62_, v_as_61_);
return v___x_63_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Rank(lean_object* v_a_64_, lean_object* v_c_65_, lean_object* v_pub_66_, lean_object* v_x_67_){
_start:
{
lean_object* v___x_68_; lean_object* v___x_69_; lean_object* v_classes_70_; lean_object* v___x_71_; lean_object* v___x_72_; lean_object* v___x_73_; lean_object* v___x_74_; 
lean_inc_ref(v_pub_66_);
lean_inc(v_c_65_);
lean_inc(v_a_64_);
v___x_68_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___boxed), 4, 3);
lean_closure_set(v___x_68_, 0, v_a_64_);
lean_closure_set(v___x_68_, 1, v_c_65_);
lean_closure_set(v___x_68_, 2, v_pub_66_);
v___x_69_ = l_List_ofFn___redArg(v_a_64_, v___x_68_);
v_classes_70_ = lp_agiBlueprint_List_eraseDups___at___00FullFrontier_f3Rank_spec__0(v___x_69_);
v___x_71_ = lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___redArg(v_c_65_, v_pub_66_, v_x_67_);
v___x_72_ = lp_agiBlueprint_List_idxOf___at___00FullFrontier_f3Rank_spec__1(v___x_71_, v_classes_70_);
lean_dec(v_classes_70_);
lean_dec(v___x_71_);
v___x_73_ = lean_unsigned_to_nat(1u);
v___x_74_ = lean_nat_add(v___x_72_, v___x_73_);
lean_dec(v___x_72_);
return v___x_74_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3Representative(lean_object* v_a_75_, lean_object* v_c_76_, lean_object* v_pub_77_, lean_object* v_x_78_){
_start:
{
lean_object* v___x_79_; lean_object* v_rows_80_; lean_object* v___x_81_; lean_object* v___x_82_; uint8_t v___x_83_; 
lean_inc_ref(v_pub_77_);
lean_inc(v_c_76_);
lean_inc(v_a_75_);
v___x_79_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___boxed), 4, 3);
lean_closure_set(v___x_79_, 0, v_a_75_);
lean_closure_set(v___x_79_, 1, v_c_76_);
lean_closure_set(v___x_79_, 2, v_pub_77_);
v_rows_80_ = l_List_ofFn___redArg(v_a_75_, v___x_79_);
lean_inc(v_x_78_);
v___x_81_ = lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___redArg(v_c_76_, v_pub_77_, v_x_78_);
v___x_82_ = lp_agiBlueprint_List_idxOf___at___00FullFrontier_f3Rank_spec__1(v___x_81_, v_rows_80_);
lean_dec(v_rows_80_);
lean_dec(v___x_81_);
v___x_83_ = lean_nat_dec_eq(v___x_82_, v_x_78_);
lean_dec(v_x_78_);
lean_dec(v___x_82_);
return v___x_83_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Representative___boxed(lean_object* v_a_84_, lean_object* v_c_85_, lean_object* v_pub_86_, lean_object* v_x_87_){
_start:
{
uint8_t v_res_88_; lean_object* v_r_89_; 
v_res_88_ = lp_agiBlueprint_FullFrontier_f3Representative(v_a_84_, v_c_85_, v_pub_86_, v_x_87_);
v_r_89_ = lean_box(v_res_88_);
return v_r_89_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Learner(lean_object* v_a_90_, lean_object* v_c_91_, lean_object* v_budget_92_, lean_object* v_pub_93_){
_start:
{
lean_object* v_oldResponse_94_; lean_object* v___x_95_; lean_object* v___x_96_; lean_object* v___x_97_; 
v_oldResponse_94_ = lean_ctor_get(v_pub_93_, 1);
lean_inc_ref(v_oldResponse_94_);
lean_inc_ref(v_pub_93_);
lean_inc(v_c_91_);
lean_inc_n(v_a_90_, 2);
v___x_95_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_f3Rank), 4, 3);
lean_closure_set(v___x_95_, 0, v_a_90_);
lean_closure_set(v___x_95_, 1, v_c_91_);
lean_closure_set(v___x_95_, 2, v_pub_93_);
v___x_96_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_f3Representative___boxed), 4, 3);
lean_closure_set(v___x_96_, 0, v_a_90_);
lean_closure_set(v___x_96_, 1, v_c_91_);
lean_closure_set(v___x_96_, 2, v_pub_93_);
v___x_97_ = lp_agiBlueprint_FullFrontier_f3SyndromeTree(v_a_90_, v_budget_92_, v_oldResponse_94_, v___x_95_, v___x_96_);
return v___x_97_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3Warm_0__FullFrontier_firstAction(lean_object* v_a_98_, lean_object* v_c_99_, lean_object* v_p_100_, lean_object* v_x_101_){
_start:
{
lean_object* v___x_102_; lean_object* v___x_103_; lean_object* v___x_104_; lean_object* v___x_105_; 
lean_inc_ref(v_p_100_);
lean_inc(v_c_99_);
v___x_102_ = lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___redArg(v_c_99_, v_p_100_, v_x_101_);
lean_inc(v_a_98_);
v___x_103_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F3Warm_0__FullFrontier_fingerprint___boxed), 4, 3);
lean_closure_set(v___x_103_, 0, v_a_98_);
lean_closure_set(v___x_103_, 1, v_c_99_);
lean_closure_set(v___x_103_, 2, v_p_100_);
v___x_104_ = l_List_ofFn___redArg(v_a_98_, v___x_103_);
v___x_105_ = lp_agiBlueprint_List_idxOf___at___00FullFrontier_f3Rank_spec__1(v___x_102_, v___x_104_);
lean_dec(v___x_104_);
lean_dec(v___x_102_);
return v___x_105_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F3SparseUpper(uint8_t builtin);
lean_object* initialize_agiBlueprint_F3Source(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F3Warm(uint8_t builtin) {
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
res = initialize_agiBlueprint_F3SparseUpper(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_agiBlueprint_F3Source(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
