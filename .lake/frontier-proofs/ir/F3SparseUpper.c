// Lean compiler output
// Module: F3SparseUpper
// Imports: public import Init public meta import Init public import F3Parity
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
lean_object* l_List_reverse___redArg(lean_object*);
uint8_t l_Nat_testBit(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_List_range(lean_object*);
uint8_t l_instDecidableEqList___redArg(lean_object*, lean_object*, lean_object*);
uint8_t lp_agiBlueprint_FrontierBlueprint_mechanismParity(lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_f3Signature_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_f3Signature_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Signature(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Signature___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3Mask___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Mask___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3Mask(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Mask___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FrontierBlueprint_runProbe_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FrontierBlueprint_runProbe_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__0(uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_FullFrontier_f3SyndromeTree___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__0___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullFrontier_f3SyndromeTree___closed__0 = (const lean_object*)&lp_agiBlueprint_FullFrontier_f3SyndromeTree___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SyndromeTree(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__0___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__1(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__1___boxed(lean_object*);
static const lean_closure_object lp_agiBlueprint_FullFrontier_f3SparseLearner___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullFrontier_f3SparseLearner___closed__0 = (const lean_object*)&lp_agiBlueprint_FullFrontier_f3SparseLearner___closed__0_value;
static const lean_closure_object lp_agiBlueprint_FullFrontier_f3SparseLearner___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__1___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_FullFrontier_f3SparseLearner___closed__1 = (const lean_object*)&lp_agiBlueprint_FullFrontier_f3SparseLearner___closed__1_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SparseLearner(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_f3Signature_spec__0(lean_object* v_label_1_, lean_object* v_a_2_, lean_object* v_a_3_){
_start:
{
if (lean_obj_tag(v_a_2_) == 0)
{
lean_object* v___x_4_; 
v___x_4_ = l_List_reverse___redArg(v_a_3_);
return v___x_4_;
}
else
{
lean_object* v_head_5_; lean_object* v_tail_6_; lean_object* v___x_8_; uint8_t v_isShared_9_; uint8_t v_isSharedCheck_16_; 
v_head_5_ = lean_ctor_get(v_a_2_, 0);
v_tail_6_ = lean_ctor_get(v_a_2_, 1);
v_isSharedCheck_16_ = !lean_is_exclusive(v_a_2_);
if (v_isSharedCheck_16_ == 0)
{
v___x_8_ = v_a_2_;
v_isShared_9_ = v_isSharedCheck_16_;
goto v_resetjp_7_;
}
else
{
lean_inc(v_tail_6_);
lean_inc(v_head_5_);
lean_dec(v_a_2_);
v___x_8_ = lean_box(0);
v_isShared_9_ = v_isSharedCheck_16_;
goto v_resetjp_7_;
}
v_resetjp_7_:
{
uint8_t v___x_10_; lean_object* v___x_11_; lean_object* v___x_13_; 
v___x_10_ = l_Nat_testBit(v_label_1_, v_head_5_);
lean_dec(v_head_5_);
v___x_11_ = lean_box(v___x_10_);
if (v_isShared_9_ == 0)
{
lean_ctor_set(v___x_8_, 1, v_a_3_);
lean_ctor_set(v___x_8_, 0, v___x_11_);
v___x_13_ = v___x_8_;
goto v_reusejp_12_;
}
else
{
lean_object* v_reuseFailAlloc_15_; 
v_reuseFailAlloc_15_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_15_, 0, v___x_11_);
lean_ctor_set(v_reuseFailAlloc_15_, 1, v_a_3_);
v___x_13_ = v_reuseFailAlloc_15_;
goto v_reusejp_12_;
}
v_reusejp_12_:
{
v_a_2_ = v_tail_6_;
v_a_3_ = v___x_13_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_f3Signature_spec__0___boxed(lean_object* v_label_17_, lean_object* v_a_18_, lean_object* v_a_19_){
_start:
{
lean_object* v_res_20_; 
v_res_20_ = lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_f3Signature_spec__0(v_label_17_, v_a_18_, v_a_19_);
lean_dec(v_label_17_);
return v_res_20_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Signature(lean_object* v_budget_21_, lean_object* v_label_22_){
_start:
{
lean_object* v___x_23_; lean_object* v___x_24_; lean_object* v___x_25_; 
v___x_23_ = l_List_range(v_budget_21_);
v___x_24_ = lean_box(0);
v___x_25_ = lp_agiBlueprint_List_mapTR_loop___at___00FullFrontier_f3Signature_spec__0(v_label_22_, v___x_23_, v___x_24_);
return v___x_25_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Signature___boxed(lean_object* v_budget_26_, lean_object* v_label_27_){
_start:
{
lean_object* v_res_28_; 
v_res_28_ = lp_agiBlueprint_FullFrontier_f3Signature(v_budget_26_, v_label_27_);
lean_dec(v_label_27_);
return v_res_28_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3Mask___redArg(lean_object* v_label_29_, lean_object* v_representative_30_, lean_object* v_h_31_, lean_object* v_x_32_){
_start:
{
lean_object* v___x_33_; uint8_t v___x_34_; 
lean_inc(v_x_32_);
v___x_33_ = lean_apply_1(v_representative_30_, v_x_32_);
v___x_34_ = lean_unbox(v___x_33_);
if (v___x_34_ == 0)
{
uint8_t v___x_35_; 
lean_dec(v_x_32_);
lean_dec_ref(v_label_29_);
v___x_35_ = lean_unbox(v___x_33_);
return v___x_35_;
}
else
{
lean_object* v___x_36_; uint8_t v___x_37_; 
v___x_36_ = lean_apply_1(v_label_29_, v_x_32_);
v___x_37_ = l_Nat_testBit(v___x_36_, v_h_31_);
lean_dec(v___x_36_);
return v___x_37_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Mask___redArg___boxed(lean_object* v_label_38_, lean_object* v_representative_39_, lean_object* v_h_40_, lean_object* v_x_41_){
_start:
{
uint8_t v_res_42_; lean_object* v_r_43_; 
v_res_42_ = lp_agiBlueprint_FullFrontier_f3Mask___redArg(v_label_38_, v_representative_39_, v_h_40_, v_x_41_);
lean_dec(v_h_40_);
v_r_43_ = lean_box(v_res_42_);
return v_r_43_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3Mask(lean_object* v_n_44_, lean_object* v_label_45_, lean_object* v_representative_46_, lean_object* v_h_47_, lean_object* v_x_48_){
_start:
{
uint8_t v___x_49_; 
v___x_49_ = lp_agiBlueprint_FullFrontier_f3Mask___redArg(v_label_45_, v_representative_46_, v_h_47_, v_x_48_);
return v___x_49_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3Mask___boxed(lean_object* v_n_50_, lean_object* v_label_51_, lean_object* v_representative_52_, lean_object* v_h_53_, lean_object* v_x_54_){
_start:
{
uint8_t v_res_55_; lean_object* v_r_56_; 
v_res_55_ = lp_agiBlueprint_FullFrontier_f3Mask(v_n_50_, v_label_51_, v_representative_52_, v_h_53_, v_x_54_);
lean_dec(v_h_53_);
lean_dec(v_n_50_);
v_r_56_ = lean_box(v_res_55_);
return v_r_56_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__0(lean_object* v_x_57_, lean_object* v_x_58_, lean_object* v___y_59_){
_start:
{
lean_object* v___x_60_; lean_object* v___x_61_; uint8_t v___x_62_; 
v___x_60_ = lean_box(0);
v___x_61_ = lean_apply_2(v_x_57_, v___x_60_, v___y_59_);
v___x_62_ = lean_unbox(v___x_61_);
return v___x_62_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__0___boxed(lean_object* v_x_63_, lean_object* v_x_64_, lean_object* v___y_65_){
_start:
{
uint8_t v_res_66_; lean_object* v_r_67_; 
v_res_66_ = lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__0(v_x_63_, v_x_64_, v___y_65_);
v_r_67_ = lean_box(v_res_66_);
return v_r_67_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__1(lean_object* v_x_68_, lean_object* v_n_69_, lean_object* v_old_70_, lean_object* v___x_71_, uint8_t v_reply_72_, lean_object* v_tail_73_, lean_object* v___y_74_){
_start:
{
uint8_t v___y_76_; uint8_t v___x_85_; 
v___x_85_ = lp_agiBlueprint_FrontierBlueprint_mechanismParity(v_n_69_, v_old_70_, v___x_71_);
if (v_reply_72_ == 0)
{
if (v___x_85_ == 0)
{
goto v___jp_83_;
}
else
{
goto v___jp_81_;
}
}
else
{
if (v___x_85_ == 0)
{
goto v___jp_81_;
}
else
{
goto v___jp_83_;
}
}
v___jp_75_:
{
lean_object* v___x_77_; lean_object* v___x_78_; lean_object* v___x_79_; uint8_t v___x_80_; 
v___x_77_ = lean_box(v___y_76_);
v___x_78_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_78_, 0, v___x_77_);
lean_ctor_set(v___x_78_, 1, v_tail_73_);
v___x_79_ = lean_apply_2(v_x_68_, v___x_78_, v___y_74_);
v___x_80_ = lean_unbox(v___x_79_);
return v___x_80_;
}
v___jp_81_:
{
uint8_t v___x_82_; 
v___x_82_ = 1;
v___y_76_ = v___x_82_;
goto v___jp_75_;
}
v___jp_83_:
{
uint8_t v___x_84_; 
v___x_84_ = 0;
v___y_76_ = v___x_84_;
goto v___jp_75_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__1___boxed(lean_object* v_x_86_, lean_object* v_n_87_, lean_object* v_old_88_, lean_object* v___x_89_, lean_object* v_reply_90_, lean_object* v_tail_91_, lean_object* v___y_92_){
_start:
{
uint8_t v_reply_boxed_93_; uint8_t v_res_94_; lean_object* v_r_95_; 
v_reply_boxed_93_ = lean_unbox(v_reply_90_);
v_res_94_ = lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__1(v_x_86_, v_n_87_, v_old_88_, v___x_89_, v_reply_boxed_93_, v_tail_91_, v___y_92_);
v_r_95_ = lean_box(v_res_94_);
return v_r_95_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__2___boxed(lean_object* v_x_96_, lean_object* v_n_97_, lean_object* v_old_98_, lean_object* v___x_99_, lean_object* v_mask_100_, lean_object* v_tail_101_, lean_object* v_reply_102_){
_start:
{
uint8_t v_reply_boxed_103_; lean_object* v_res_104_; 
v_reply_boxed_103_ = lean_unbox(v_reply_102_);
v_res_104_ = lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__2(v_x_96_, v_n_97_, v_old_98_, v___x_99_, v_mask_100_, v_tail_101_, v_reply_boxed_103_);
return v_res_104_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits(lean_object* v_n_105_, lean_object* v_old_106_, lean_object* v_mask_107_, lean_object* v_x_108_, lean_object* v_x_109_){
_start:
{
if (lean_obj_tag(v_x_108_) == 0)
{
lean_object* v___f_110_; lean_object* v___x_111_; 
lean_dec_ref(v_mask_107_);
lean_dec_ref(v_old_106_);
lean_dec(v_n_105_);
v___f_110_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__0___boxed), 3, 1);
lean_closure_set(v___f_110_, 0, v_x_109_);
v___x_111_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_111_, 0, v___f_110_);
return v___x_111_;
}
else
{
lean_object* v_head_112_; lean_object* v_tail_113_; lean_object* v___x_115_; uint8_t v_isShared_116_; uint8_t v_isSharedCheck_122_; 
v_head_112_ = lean_ctor_get(v_x_108_, 0);
v_tail_113_ = lean_ctor_get(v_x_108_, 1);
v_isSharedCheck_122_ = !lean_is_exclusive(v_x_108_);
if (v_isSharedCheck_122_ == 0)
{
v___x_115_ = v_x_108_;
v_isShared_116_ = v_isSharedCheck_122_;
goto v_resetjp_114_;
}
else
{
lean_inc(v_tail_113_);
lean_inc(v_head_112_);
lean_dec(v_x_108_);
v___x_115_ = lean_box(0);
v_isShared_116_ = v_isSharedCheck_122_;
goto v_resetjp_114_;
}
v_resetjp_114_:
{
lean_object* v___x_117_; lean_object* v___f_118_; lean_object* v___x_120_; 
lean_inc_ref(v_mask_107_);
v___x_117_ = lean_apply_1(v_mask_107_, v_head_112_);
lean_inc_ref(v___x_117_);
v___f_118_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__2___boxed), 7, 6);
lean_closure_set(v___f_118_, 0, v_x_109_);
lean_closure_set(v___f_118_, 1, v_n_105_);
lean_closure_set(v___f_118_, 2, v_old_106_);
lean_closure_set(v___f_118_, 3, v___x_117_);
lean_closure_set(v___f_118_, 4, v_mask_107_);
lean_closure_set(v___f_118_, 5, v_tail_113_);
if (v_isShared_116_ == 0)
{
lean_ctor_set(v___x_115_, 1, v___f_118_);
lean_ctor_set(v___x_115_, 0, v___x_117_);
v___x_120_ = v___x_115_;
goto v_reusejp_119_;
}
else
{
lean_object* v_reuseFailAlloc_121_; 
v_reuseFailAlloc_121_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_121_, 0, v___x_117_);
lean_ctor_set(v_reuseFailAlloc_121_, 1, v___f_118_);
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
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__2(lean_object* v_x_123_, lean_object* v_n_124_, lean_object* v_old_125_, lean_object* v___x_126_, lean_object* v_mask_127_, lean_object* v_tail_128_, uint8_t v_reply_129_){
_start:
{
lean_object* v___x_130_; lean_object* v___f_131_; lean_object* v___x_132_; 
v___x_130_ = lean_box(v_reply_129_);
lean_inc_ref(v_old_125_);
lean_inc(v_n_124_);
v___f_131_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits___lam__1___boxed), 7, 5);
lean_closure_set(v___f_131_, 0, v_x_123_);
lean_closure_set(v___f_131_, 1, v_n_124_);
lean_closure_set(v___f_131_, 2, v_old_125_);
lean_closure_set(v___f_131_, 3, v___x_126_);
lean_closure_set(v___f_131_, 4, v___x_130_);
v___x_132_ = lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits(v_n_124_, v_old_125_, v_mask_127_, v_tail_128_, v___f_131_);
return v___x_132_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits_match__1_splitter___redArg(lean_object* v_x_133_, lean_object* v_x_134_, lean_object* v_h__1_135_, lean_object* v_h__2_136_){
_start:
{
if (lean_obj_tag(v_x_133_) == 0)
{
lean_object* v___x_137_; 
lean_dec(v_h__2_136_);
v___x_137_ = lean_apply_1(v_h__1_135_, v_x_134_);
return v___x_137_;
}
else
{
lean_object* v_head_138_; lean_object* v_tail_139_; lean_object* v___x_140_; 
lean_dec(v_h__1_135_);
v_head_138_ = lean_ctor_get(v_x_133_, 0);
lean_inc(v_head_138_);
v_tail_139_ = lean_ctor_get(v_x_133_, 1);
lean_inc(v_tail_139_);
lean_dec_ref_known(v_x_133_, 2);
v___x_140_ = lean_apply_3(v_h__2_136_, v_head_138_, v_tail_139_, v_x_134_);
return v___x_140_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits_match__1_splitter(lean_object* v_n_141_, lean_object* v_motive_142_, lean_object* v_x_143_, lean_object* v_x_144_, lean_object* v_h__1_145_, lean_object* v_h__2_146_){
_start:
{
if (lean_obj_tag(v_x_143_) == 0)
{
lean_object* v___x_147_; 
lean_dec(v_h__2_146_);
v___x_147_ = lean_apply_1(v_h__1_145_, v_x_144_);
return v___x_147_;
}
else
{
lean_object* v_head_148_; lean_object* v_tail_149_; lean_object* v___x_150_; 
lean_dec(v_h__1_145_);
v_head_148_ = lean_ctor_get(v_x_143_, 0);
lean_inc(v_head_148_);
v_tail_149_ = lean_ctor_get(v_x_143_, 1);
lean_inc(v_tail_149_);
lean_dec_ref_known(v_x_143_, 2);
v___x_150_ = lean_apply_3(v_h__2_146_, v_head_148_, v_tail_149_, v_x_144_);
return v___x_150_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits_match__1_splitter___boxed(lean_object* v_n_151_, lean_object* v_motive_152_, lean_object* v_x_153_, lean_object* v_x_154_, lean_object* v_h__1_155_, lean_object* v_h__2_156_){
_start:
{
lean_object* v_res_157_; 
v_res_157_ = lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits_match__1_splitter(v_n_151_, v_motive_152_, v_x_153_, v_x_154_, v_h__1_155_, v_h__2_156_);
lean_dec(v_n_151_);
return v_res_157_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FrontierBlueprint_runProbe_match__1_splitter___redArg(lean_object* v_x_158_, lean_object* v_x_159_, lean_object* v_h__1_160_, lean_object* v_h__2_161_, lean_object* v_h__3_162_){
_start:
{
if (lean_obj_tag(v_x_159_) == 0)
{
lean_object* v_a_163_; lean_object* v___x_164_; 
lean_dec(v_h__3_162_);
lean_dec(v_h__2_161_);
v_a_163_ = lean_ctor_get(v_x_159_, 0);
lean_inc(v_a_163_);
lean_dec_ref_known(v_x_159_, 1);
v___x_164_ = lean_apply_2(v_h__1_160_, v_x_158_, v_a_163_);
return v___x_164_;
}
else
{
lean_object* v_a_165_; lean_object* v_a_166_; lean_object* v_zero_167_; uint8_t v_isZero_168_; 
lean_dec(v_h__1_160_);
v_a_165_ = lean_ctor_get(v_x_159_, 0);
lean_inc(v_a_165_);
v_a_166_ = lean_ctor_get(v_x_159_, 1);
lean_inc_ref(v_a_166_);
lean_dec_ref_known(v_x_159_, 2);
v_zero_167_ = lean_unsigned_to_nat(0u);
v_isZero_168_ = lean_nat_dec_eq(v_x_158_, v_zero_167_);
if (v_isZero_168_ == 1)
{
lean_object* v___x_169_; 
lean_dec(v_h__3_162_);
lean_dec(v_x_158_);
v___x_169_ = lean_apply_2(v_h__2_161_, v_a_165_, v_a_166_);
return v___x_169_;
}
else
{
lean_object* v_one_170_; lean_object* v_n_171_; lean_object* v___x_172_; 
lean_dec(v_h__2_161_);
v_one_170_ = lean_unsigned_to_nat(1u);
v_n_171_ = lean_nat_sub(v_x_158_, v_one_170_);
lean_dec(v_x_158_);
v___x_172_ = lean_apply_3(v_h__3_162_, v_n_171_, v_a_165_, v_a_166_);
return v___x_172_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3SparseUpper_0__FrontierBlueprint_runProbe_match__1_splitter(lean_object* v_Query_173_, lean_object* v_Reply_174_, lean_object* v_Goal_175_, lean_object* v_Decision_176_, lean_object* v_motive_177_, lean_object* v_x_178_, lean_object* v_x_179_, lean_object* v_h__1_180_, lean_object* v_h__2_181_, lean_object* v_h__3_182_){
_start:
{
if (lean_obj_tag(v_x_179_) == 0)
{
lean_object* v_a_183_; lean_object* v___x_184_; 
lean_dec(v_h__3_182_);
lean_dec(v_h__2_181_);
v_a_183_ = lean_ctor_get(v_x_179_, 0);
lean_inc(v_a_183_);
lean_dec_ref_known(v_x_179_, 1);
v___x_184_ = lean_apply_2(v_h__1_180_, v_x_178_, v_a_183_);
return v___x_184_;
}
else
{
lean_object* v_a_185_; lean_object* v_a_186_; lean_object* v_zero_187_; uint8_t v_isZero_188_; 
lean_dec(v_h__1_180_);
v_a_185_ = lean_ctor_get(v_x_179_, 0);
lean_inc(v_a_185_);
v_a_186_ = lean_ctor_get(v_x_179_, 1);
lean_inc_ref(v_a_186_);
lean_dec_ref_known(v_x_179_, 2);
v_zero_187_ = lean_unsigned_to_nat(0u);
v_isZero_188_ = lean_nat_dec_eq(v_x_178_, v_zero_187_);
if (v_isZero_188_ == 1)
{
lean_object* v___x_189_; 
lean_dec(v_h__3_182_);
lean_dec(v_x_178_);
v___x_189_ = lean_apply_2(v_h__2_181_, v_a_185_, v_a_186_);
return v___x_189_;
}
else
{
lean_object* v_one_190_; lean_object* v_n_191_; lean_object* v___x_192_; 
lean_dec(v_h__2_181_);
v_one_190_ = lean_unsigned_to_nat(1u);
v_n_191_ = lean_nat_sub(v_x_178_, v_one_190_);
lean_dec(v_x_178_);
v___x_192_ = lean_apply_3(v_h__3_182_, v_n_191_, v_a_185_, v_a_186_);
return v___x_192_;
}
}
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__0(uint8_t v___y_193_, uint8_t v___y_194_){
_start:
{
if (v___y_193_ == 0)
{
if (v___y_194_ == 0)
{
uint8_t v___x_195_; 
v___x_195_ = 1;
return v___x_195_;
}
else
{
return v___y_193_;
}
}
else
{
return v___y_194_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__0___boxed(lean_object* v___y_196_, lean_object* v___y_197_){
_start:
{
uint8_t v___y_35__boxed_198_; uint8_t v___y_36__boxed_199_; uint8_t v_res_200_; lean_object* v_r_201_; 
v___y_35__boxed_198_ = lean_unbox(v___y_196_);
v___y_36__boxed_199_ = lean_unbox(v___y_197_);
v_res_200_ = lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__0(v___y_35__boxed_198_, v___y_36__boxed_199_);
v_r_201_ = lean_box(v_res_200_);
return v_r_201_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__1(lean_object* v_label_202_, lean_object* v_budget_203_, lean_object* v___f_204_, lean_object* v_old_205_, lean_object* v_transcript_206_, lean_object* v_x_207_){
_start:
{
lean_object* v___x_208_; lean_object* v___x_209_; uint8_t v___x_210_; 
lean_inc(v_x_207_);
v___x_208_ = lean_apply_1(v_label_202_, v_x_207_);
v___x_209_ = lp_agiBlueprint_FullFrontier_f3Signature(v_budget_203_, v___x_208_);
lean_dec(v___x_208_);
v___x_210_ = l_instDecidableEqList___redArg(v___f_204_, v___x_209_, v_transcript_206_);
if (v___x_210_ == 0)
{
lean_object* v___x_211_; uint8_t v___x_212_; 
v___x_211_ = lean_apply_1(v_old_205_, v_x_207_);
v___x_212_ = lean_unbox(v___x_211_);
return v___x_212_;
}
else
{
lean_object* v___x_213_; uint8_t v___x_214_; 
v___x_213_ = lean_apply_1(v_old_205_, v_x_207_);
v___x_214_ = lean_unbox(v___x_213_);
if (v___x_214_ == 0)
{
return v___x_210_;
}
else
{
uint8_t v___x_215_; 
v___x_215_ = 0;
return v___x_215_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__1___boxed(lean_object* v_label_216_, lean_object* v_budget_217_, lean_object* v___f_218_, lean_object* v_old_219_, lean_object* v_transcript_220_, lean_object* v_x_221_){
_start:
{
uint8_t v_res_222_; lean_object* v_r_223_; 
v_res_222_ = lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__1(v_label_216_, v_budget_217_, v___f_218_, v_old_219_, v_transcript_220_, v_x_221_);
v_r_223_ = lean_box(v_res_222_);
return v_r_223_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SyndromeTree(lean_object* v_n_225_, lean_object* v_budget_226_, lean_object* v_old_227_, lean_object* v_label_228_, lean_object* v_representative_229_){
_start:
{
lean_object* v___f_230_; lean_object* v___f_231_; lean_object* v___x_232_; lean_object* v___x_233_; lean_object* v___x_234_; 
v___f_230_ = ((lean_object*)(lp_agiBlueprint_FullFrontier_f3SyndromeTree___closed__0));
lean_inc_ref(v_old_227_);
lean_inc(v_budget_226_);
lean_inc_ref(v_label_228_);
v___f_231_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_f3SyndromeTree___lam__1___boxed), 6, 4);
lean_closure_set(v___f_231_, 0, v_label_228_);
lean_closure_set(v___f_231_, 1, v_budget_226_);
lean_closure_set(v___f_231_, 2, v___f_230_);
lean_closure_set(v___f_231_, 3, v_old_227_);
lean_inc(v_n_225_);
v___x_232_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_f3Mask___boxed), 5, 3);
lean_closure_set(v___x_232_, 0, v_n_225_);
lean_closure_set(v___x_232_, 1, v_label_228_);
lean_closure_set(v___x_232_, 2, v_representative_229_);
v___x_233_ = l_List_range(v_budget_226_);
v___x_234_ = lp_agiBlueprint___private_F3SparseUpper_0__FullFrontier_askBits(v_n_225_, v_old_227_, v___x_232_, v___x_233_, v___f_231_);
return v___x_234_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__0(lean_object* v_x_235_){
_start:
{
lean_object* v___x_236_; lean_object* v___x_237_; 
v___x_236_ = lean_unsigned_to_nat(1u);
v___x_237_ = lean_nat_add(v_x_235_, v___x_236_);
return v___x_237_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__0___boxed(lean_object* v_x_238_){
_start:
{
lean_object* v_res_239_; 
v_res_239_ = lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__0(v_x_238_);
lean_dec(v_x_238_);
return v_res_239_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__1(lean_object* v_x_240_){
_start:
{
uint8_t v___x_241_; 
v___x_241_ = 1;
return v___x_241_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__1___boxed(lean_object* v_x_242_){
_start:
{
uint8_t v_res_243_; lean_object* v_r_244_; 
v_res_243_ = lp_agiBlueprint_FullFrontier_f3SparseLearner___lam__1(v_x_242_);
lean_dec(v_x_242_);
v_r_244_ = lean_box(v_res_243_);
return v_r_244_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f3SparseLearner(lean_object* v_n_247_, lean_object* v_budget_248_, lean_object* v_old_249_){
_start:
{
lean_object* v___f_250_; lean_object* v___f_251_; lean_object* v___x_252_; 
v___f_250_ = ((lean_object*)(lp_agiBlueprint_FullFrontier_f3SparseLearner___closed__0));
v___f_251_ = ((lean_object*)(lp_agiBlueprint_FullFrontier_f3SparseLearner___closed__1));
v___x_252_ = lp_agiBlueprint_FullFrontier_f3SyndromeTree(v_n_247_, v_budget_248_, v_old_249_, v___f_250_, v___f_251_);
return v___x_252_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F3Parity(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F3SparseUpper(uint8_t builtin) {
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
res = initialize_agiBlueprint_F3Parity(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
