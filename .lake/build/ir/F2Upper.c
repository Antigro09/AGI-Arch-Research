// Lean compiler output
// Module: F2Upper
// Imports: public import Init public meta import Init public import F2WordCode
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
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* l_Fin_succ___redArg(lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
lean_object* lean_nat_pow(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_packWord(lean_object*, lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
uint8_t l_Nat_testBit(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f2Parity___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Parity___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f2Parity(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Parity___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2Parity_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2Parity_match__1_splitter___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2Parity_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2Parity_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_agiBlueprint_FullFrontier_f2PaidRetry___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry___closed__0 = (const lean_object*)&lp_agiBlueprint_FullFrontier_f2PaidRetry___closed__0_value;
static const lean_ctor_object lp_agiBlueprint_FullFrontier_f2PaidRetry___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry___lam__0___closed__0 = (const lean_object*)&lp_agiBlueprint_FullFrontier_f2PaidRetry___lam__0___closed__0_value;
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry___lam__0(lean_object*, uint8_t, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry(lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__3_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__3_splitter___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__3_splitter(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__3_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_runRetry_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_runRetry_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_runRetry_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Encode(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Encode___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Decode(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Decode___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f2Parity___lam__0(lean_object* v_x_1_, lean_object* v_i_2_){
_start:
{
lean_object* v___x_3_; lean_object* v___x_4_; uint8_t v___x_5_; 
v___x_3_ = l_Fin_succ___redArg(v_i_2_);
v___x_4_ = lean_apply_1(v_x_1_, v___x_3_);
v___x_5_ = lean_unbox(v___x_4_);
return v___x_5_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Parity___lam__0___boxed(lean_object* v_x_6_, lean_object* v_i_7_){
_start:
{
uint8_t v_res_8_; lean_object* v_r_9_; 
v_res_8_ = lp_agiBlueprint_FullFrontier_f2Parity___lam__0(v_x_6_, v_i_7_);
lean_dec(v_i_7_);
v_r_9_ = lean_box(v_res_8_);
return v_r_9_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_FullFrontier_f2Parity(lean_object* v_x_10_, lean_object* v_x_11_){
_start:
{
lean_object* v_zero_12_; uint8_t v_isZero_13_; 
v_zero_12_ = lean_unsigned_to_nat(0u);
v_isZero_13_ = lean_nat_dec_eq(v_x_10_, v_zero_12_);
if (v_isZero_13_ == 1)
{
uint8_t v___x_14_; 
lean_dec_ref(v_x_11_);
v___x_14_ = 0;
return v___x_14_;
}
else
{
lean_object* v___f_15_; lean_object* v_one_16_; lean_object* v_n_17_; lean_object* v___x_18_; lean_object* v___x_19_; lean_object* v___x_20_; uint8_t v___x_21_; uint8_t v___x_22_; 
lean_inc_ref(v_x_11_);
v___f_15_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_f2Parity___lam__0___boxed), 2, 1);
lean_closure_set(v___f_15_, 0, v_x_11_);
v_one_16_ = lean_unsigned_to_nat(1u);
v_n_17_ = lean_nat_sub(v_x_10_, v_one_16_);
v___x_18_ = lean_nat_add(v_n_17_, v_one_16_);
v___x_19_ = lean_nat_mod(v_zero_12_, v___x_18_);
lean_dec(v___x_18_);
v___x_20_ = lean_apply_1(v_x_11_, v___x_19_);
v___x_21_ = lp_agiBlueprint_FullFrontier_f2Parity(v_n_17_, v___f_15_);
lean_dec(v_n_17_);
v___x_22_ = lean_unbox(v___x_20_);
if (v___x_22_ == 0)
{
return v___x_21_;
}
else
{
if (v___x_21_ == 0)
{
uint8_t v___x_23_; 
v___x_23_ = lean_unbox(v___x_20_);
return v___x_23_;
}
else
{
return v_isZero_13_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Parity___boxed(lean_object* v_x_24_, lean_object* v_x_25_){
_start:
{
uint8_t v_res_26_; lean_object* v_r_27_; 
v_res_26_ = lp_agiBlueprint_FullFrontier_f2Parity(v_x_24_, v_x_25_);
lean_dec(v_x_24_);
v_r_27_ = lean_box(v_res_26_);
return v_r_27_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2Parity_match__1_splitter___redArg(lean_object* v_x_28_, lean_object* v_x_29_, lean_object* v_h__1_30_, lean_object* v_h__2_31_){
_start:
{
lean_object* v_zero_32_; uint8_t v_isZero_33_; 
v_zero_32_ = lean_unsigned_to_nat(0u);
v_isZero_33_ = lean_nat_dec_eq(v_x_28_, v_zero_32_);
if (v_isZero_33_ == 1)
{
lean_object* v___x_34_; 
lean_dec(v_h__2_31_);
v___x_34_ = lean_apply_1(v_h__1_30_, v_x_29_);
return v___x_34_;
}
else
{
lean_object* v_one_35_; lean_object* v_n_36_; lean_object* v___x_37_; 
lean_dec(v_h__1_30_);
v_one_35_ = lean_unsigned_to_nat(1u);
v_n_36_ = lean_nat_sub(v_x_28_, v_one_35_);
v___x_37_ = lean_apply_2(v_h__2_31_, v_n_36_, v_x_29_);
return v___x_37_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2Parity_match__1_splitter___redArg___boxed(lean_object* v_x_38_, lean_object* v_x_39_, lean_object* v_h__1_40_, lean_object* v_h__2_41_){
_start:
{
lean_object* v_res_42_; 
v_res_42_ = lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2Parity_match__1_splitter___redArg(v_x_38_, v_x_39_, v_h__1_40_, v_h__2_41_);
lean_dec(v_x_38_);
return v_res_42_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2Parity_match__1_splitter(lean_object* v_motive_43_, lean_object* v_x_44_, lean_object* v_x_45_, lean_object* v_h__1_46_, lean_object* v_h__2_47_){
_start:
{
lean_object* v_zero_48_; uint8_t v_isZero_49_; 
v_zero_48_ = lean_unsigned_to_nat(0u);
v_isZero_49_ = lean_nat_dec_eq(v_x_44_, v_zero_48_);
if (v_isZero_49_ == 1)
{
lean_object* v___x_50_; 
lean_dec(v_h__2_47_);
v___x_50_ = lean_apply_1(v_h__1_46_, v_x_45_);
return v___x_50_;
}
else
{
lean_object* v_one_51_; lean_object* v_n_52_; lean_object* v___x_53_; 
lean_dec(v_h__1_46_);
v_one_51_ = lean_unsigned_to_nat(1u);
v_n_52_ = lean_nat_sub(v_x_44_, v_one_51_);
v___x_53_ = lean_apply_2(v_h__2_47_, v_n_52_, v_x_45_);
return v___x_53_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2Parity_match__1_splitter___boxed(lean_object* v_motive_54_, lean_object* v_x_55_, lean_object* v_x_56_, lean_object* v_h__1_57_, lean_object* v_h__2_58_){
_start:
{
lean_object* v_res_59_; 
v_res_59_ = lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2Parity_match__1_splitter(v_motive_54_, v_x_55_, v_x_56_, v_h__1_57_, v_h__2_58_);
lean_dec(v_x_55_);
return v_res_59_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry___lam__0(lean_object* v_n_64_, uint8_t v_parity_65_, lean_object* v_n_66_, uint8_t v_isZero_67_, lean_object* v_x_68_){
_start:
{
if (lean_obj_tag(v_x_68_) == 0)
{
lean_object* v___x_71_; 
v___x_71_ = lp_agiBlueprint_FullFrontier_f2PaidRetry(v_n_64_, v_parity_65_, v_n_66_);
return v___x_71_;
}
else
{
lean_object* v_val_72_; uint8_t v___x_73_; 
v_val_72_ = lean_ctor_get(v_x_68_, 0);
lean_inc(v_val_72_);
lean_dec_ref_known(v_x_68_, 1);
v___x_73_ = lp_agiBlueprint_FullFrontier_f2Parity(v_n_64_, v_val_72_);
lean_dec(v_n_64_);
if (v_parity_65_ == 0)
{
if (v___x_73_ == 0)
{
lean_object* v___x_74_; 
v___x_74_ = lean_alloc_ctor(0, 0, 1);
lean_ctor_set_uint8(v___x_74_, 0, v_isZero_67_);
return v___x_74_;
}
else
{
goto v___jp_69_;
}
}
else
{
if (v___x_73_ == 0)
{
goto v___jp_69_;
}
else
{
lean_object* v___x_75_; 
v___x_75_ = lean_alloc_ctor(0, 0, 1);
lean_ctor_set_uint8(v___x_75_, 0, v_isZero_67_);
return v___x_75_;
}
}
}
v___jp_69_:
{
lean_object* v___x_70_; 
v___x_70_ = ((lean_object*)(lp_agiBlueprint_FullFrontier_f2PaidRetry___lam__0___closed__0));
return v___x_70_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry___lam__0___boxed(lean_object* v_n_76_, lean_object* v_parity_77_, lean_object* v_n_78_, lean_object* v_isZero_79_, lean_object* v_x_80_){
_start:
{
uint8_t v_parity_boxed_81_; uint8_t v_isZero_boxed_82_; lean_object* v_res_83_; 
v_parity_boxed_81_ = lean_unbox(v_parity_77_);
v_isZero_boxed_82_ = lean_unbox(v_isZero_79_);
v_res_83_ = lp_agiBlueprint_FullFrontier_f2PaidRetry___lam__0(v_n_76_, v_parity_boxed_81_, v_n_78_, v_isZero_boxed_82_, v_x_80_);
lean_dec(v_n_78_);
return v_res_83_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry(lean_object* v_n_84_, uint8_t v_parity_85_, lean_object* v_x_86_){
_start:
{
lean_object* v_zero_87_; uint8_t v_isZero_88_; 
v_zero_87_ = lean_unsigned_to_nat(0u);
v_isZero_88_ = lean_nat_dec_eq(v_x_86_, v_zero_87_);
if (v_isZero_88_ == 1)
{
lean_object* v___x_89_; 
lean_dec(v_n_84_);
v___x_89_ = ((lean_object*)(lp_agiBlueprint_FullFrontier_f2PaidRetry___closed__0));
return v___x_89_;
}
else
{
lean_object* v_one_90_; lean_object* v_n_91_; lean_object* v___x_92_; lean_object* v___x_93_; lean_object* v___f_94_; lean_object* v___x_95_; 
v_one_90_ = lean_unsigned_to_nat(1u);
v_n_91_ = lean_nat_sub(v_x_86_, v_one_90_);
v___x_92_ = lean_box(v_parity_85_);
v___x_93_ = lean_box(v_isZero_88_);
v___f_94_ = lean_alloc_closure((void*)(lp_agiBlueprint_FullFrontier_f2PaidRetry___lam__0___boxed), 5, 4);
lean_closure_set(v___f_94_, 0, v_n_84_);
lean_closure_set(v___f_94_, 1, v___x_92_);
lean_closure_set(v___f_94_, 2, v_n_91_);
lean_closure_set(v___f_94_, 3, v___x_93_);
v___x_95_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_95_, 0, v___f_94_);
return v___x_95_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry___boxed(lean_object* v_n_96_, lean_object* v_parity_97_, lean_object* v_x_98_){
_start:
{
uint8_t v_parity_boxed_99_; lean_object* v_res_100_; 
v_parity_boxed_99_ = lean_unbox(v_parity_97_);
v_res_100_ = lp_agiBlueprint_FullFrontier_f2PaidRetry(v_n_96_, v_parity_boxed_99_, v_x_98_);
lean_dec(v_x_98_);
return v_res_100_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__3_splitter___redArg(lean_object* v_x_101_, lean_object* v_h__1_102_, lean_object* v_h__2_103_){
_start:
{
lean_object* v_zero_104_; uint8_t v_isZero_105_; 
v_zero_104_ = lean_unsigned_to_nat(0u);
v_isZero_105_ = lean_nat_dec_eq(v_x_101_, v_zero_104_);
if (v_isZero_105_ == 1)
{
lean_object* v___x_106_; lean_object* v___x_107_; 
lean_dec(v_h__2_103_);
v___x_106_ = lean_box(0);
v___x_107_ = lean_apply_1(v_h__1_102_, v___x_106_);
return v___x_107_;
}
else
{
lean_object* v_one_108_; lean_object* v_n_109_; lean_object* v___x_110_; 
lean_dec(v_h__1_102_);
v_one_108_ = lean_unsigned_to_nat(1u);
v_n_109_ = lean_nat_sub(v_x_101_, v_one_108_);
v___x_110_ = lean_apply_1(v_h__2_103_, v_n_109_);
return v___x_110_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__3_splitter___redArg___boxed(lean_object* v_x_111_, lean_object* v_h__1_112_, lean_object* v_h__2_113_){
_start:
{
lean_object* v_res_114_; 
v_res_114_ = lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__3_splitter___redArg(v_x_111_, v_h__1_112_, v_h__2_113_);
lean_dec(v_x_111_);
return v_res_114_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__3_splitter(lean_object* v_motive_115_, lean_object* v_x_116_, lean_object* v_h__1_117_, lean_object* v_h__2_118_){
_start:
{
lean_object* v_zero_119_; uint8_t v_isZero_120_; 
v_zero_119_ = lean_unsigned_to_nat(0u);
v_isZero_120_ = lean_nat_dec_eq(v_x_116_, v_zero_119_);
if (v_isZero_120_ == 1)
{
lean_object* v___x_121_; lean_object* v___x_122_; 
lean_dec(v_h__2_118_);
v___x_121_ = lean_box(0);
v___x_122_ = lean_apply_1(v_h__1_117_, v___x_121_);
return v___x_122_;
}
else
{
lean_object* v_one_123_; lean_object* v_n_124_; lean_object* v___x_125_; 
lean_dec(v_h__1_117_);
v_one_123_ = lean_unsigned_to_nat(1u);
v_n_124_ = lean_nat_sub(v_x_116_, v_one_123_);
v___x_125_ = lean_apply_1(v_h__2_118_, v_n_124_);
return v___x_125_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__3_splitter___boxed(lean_object* v_motive_126_, lean_object* v_x_127_, lean_object* v_h__1_128_, lean_object* v_h__2_129_){
_start:
{
lean_object* v_res_130_; 
v_res_130_ = lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__3_splitter(v_motive_126_, v_x_127_, v_h__1_128_, v_h__2_129_);
lean_dec(v_x_127_);
return v_res_130_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__1_splitter___redArg(lean_object* v_x_131_, lean_object* v_h__1_132_, lean_object* v_h__2_133_){
_start:
{
if (lean_obj_tag(v_x_131_) == 0)
{
lean_object* v___x_134_; lean_object* v___x_135_; 
lean_dec(v_h__2_133_);
v___x_134_ = lean_box(0);
v___x_135_ = lean_apply_1(v_h__1_132_, v___x_134_);
return v___x_135_;
}
else
{
lean_object* v_val_136_; lean_object* v___x_137_; 
lean_dec(v_h__1_132_);
v_val_136_ = lean_ctor_get(v_x_131_, 0);
lean_inc(v_val_136_);
lean_dec_ref_known(v_x_131_, 1);
v___x_137_ = lean_apply_1(v_h__2_133_, v_val_136_);
return v___x_137_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__1_splitter(lean_object* v_n_138_, lean_object* v_motive_139_, lean_object* v_x_140_, lean_object* v_h__1_141_, lean_object* v_h__2_142_){
_start:
{
if (lean_obj_tag(v_x_140_) == 0)
{
lean_object* v___x_143_; lean_object* v___x_144_; 
lean_dec(v_h__2_142_);
v___x_143_ = lean_box(0);
v___x_144_ = lean_apply_1(v_h__1_141_, v___x_143_);
return v___x_144_;
}
else
{
lean_object* v_val_145_; lean_object* v___x_146_; 
lean_dec(v_h__1_141_);
v_val_145_ = lean_ctor_get(v_x_140_, 0);
lean_inc(v_val_145_);
lean_dec_ref_known(v_x_140_, 1);
v___x_146_ = lean_apply_1(v_h__2_142_, v_val_145_);
return v___x_146_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__1_splitter___boxed(lean_object* v_n_147_, lean_object* v_motive_148_, lean_object* v_x_149_, lean_object* v_h__1_150_, lean_object* v_h__2_151_){
_start:
{
lean_object* v_res_152_; 
v_res_152_ = lp_agiBlueprint___private_F2Upper_0__FullFrontier_f2PaidRetry_match__1_splitter(v_n_147_, v_motive_148_, v_x_149_, v_h__1_150_, v_h__2_151_);
lean_dec(v_n_147_);
return v_res_152_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_runRetry_match__1_splitter___redArg(lean_object* v_x_153_, lean_object* v_x_154_, lean_object* v_h__1_155_, lean_object* v_h__2_156_, lean_object* v_h__3_157_){
_start:
{
if (lean_obj_tag(v_x_154_) == 0)
{
uint8_t v_a_158_; lean_object* v___x_159_; lean_object* v___x_160_; 
lean_dec(v_h__3_157_);
lean_dec(v_h__2_156_);
v_a_158_ = lean_ctor_get_uint8(v_x_154_, 0);
lean_dec_ref_known(v_x_154_, 0);
v___x_159_ = lean_box(v_a_158_);
v___x_160_ = lean_apply_2(v_h__1_155_, v_x_153_, v___x_159_);
return v___x_160_;
}
else
{
lean_dec(v_h__1_155_);
if (lean_obj_tag(v_x_153_) == 0)
{
lean_object* v_a_161_; lean_object* v___x_162_; 
lean_dec(v_h__3_157_);
v_a_161_ = lean_ctor_get(v_x_154_, 0);
lean_inc_ref(v_a_161_);
lean_dec_ref_known(v_x_154_, 1);
v___x_162_ = lean_apply_1(v_h__2_156_, v_a_161_);
return v___x_162_;
}
else
{
lean_object* v_a_163_; lean_object* v_head_164_; lean_object* v_tail_165_; lean_object* v___x_166_; 
lean_dec(v_h__2_156_);
v_a_163_ = lean_ctor_get(v_x_154_, 0);
lean_inc_ref(v_a_163_);
lean_dec_ref_known(v_x_154_, 1);
v_head_164_ = lean_ctor_get(v_x_153_, 0);
lean_inc(v_head_164_);
v_tail_165_ = lean_ctor_get(v_x_153_, 1);
lean_inc(v_tail_165_);
lean_dec_ref_known(v_x_153_, 2);
v___x_166_ = lean_apply_3(v_h__3_157_, v_head_164_, v_tail_165_, v_a_163_);
return v___x_166_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_runRetry_match__1_splitter(lean_object* v_n_167_, lean_object* v_motive_168_, lean_object* v_x_169_, lean_object* v_x_170_, lean_object* v_h__1_171_, lean_object* v_h__2_172_, lean_object* v_h__3_173_){
_start:
{
if (lean_obj_tag(v_x_170_) == 0)
{
uint8_t v_a_174_; lean_object* v___x_175_; lean_object* v___x_176_; 
lean_dec(v_h__3_173_);
lean_dec(v_h__2_172_);
v_a_174_ = lean_ctor_get_uint8(v_x_170_, 0);
lean_dec_ref_known(v_x_170_, 0);
v___x_175_ = lean_box(v_a_174_);
v___x_176_ = lean_apply_2(v_h__1_171_, v_x_169_, v___x_175_);
return v___x_176_;
}
else
{
lean_dec(v_h__1_171_);
if (lean_obj_tag(v_x_169_) == 0)
{
lean_object* v_a_177_; lean_object* v___x_178_; 
lean_dec(v_h__3_173_);
v_a_177_ = lean_ctor_get(v_x_170_, 0);
lean_inc_ref(v_a_177_);
lean_dec_ref_known(v_x_170_, 1);
v___x_178_ = lean_apply_1(v_h__2_172_, v_a_177_);
return v___x_178_;
}
else
{
lean_object* v_a_179_; lean_object* v_head_180_; lean_object* v_tail_181_; lean_object* v___x_182_; 
lean_dec(v_h__2_172_);
v_a_179_ = lean_ctor_get(v_x_170_, 0);
lean_inc_ref(v_a_179_);
lean_dec_ref_known(v_x_170_, 1);
v_head_180_ = lean_ctor_get(v_x_169_, 0);
lean_inc(v_head_180_);
v_tail_181_ = lean_ctor_get(v_x_169_, 1);
lean_inc(v_tail_181_);
lean_dec_ref_known(v_x_169_, 2);
v___x_182_ = lean_apply_3(v_h__3_173_, v_head_180_, v_tail_181_, v_a_179_);
return v___x_182_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_runRetry_match__1_splitter___boxed(lean_object* v_n_183_, lean_object* v_motive_184_, lean_object* v_x_185_, lean_object* v_x_186_, lean_object* v_h__1_187_, lean_object* v_h__2_188_, lean_object* v_h__3_189_){
_start:
{
lean_object* v_res_190_; 
v_res_190_ = lp_agiBlueprint___private_F2Upper_0__FullFrontier_runRetry_match__1_splitter(v_n_183_, v_motive_184_, v_x_185_, v_x_186_, v_h__1_187_, v_h__2_188_, v_h__3_189_);
lean_dec(v_n_183_);
return v_res_190_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Encode(lean_object* v_n_191_, lean_object* v_bits_192_, lean_object* v_w_193_){
_start:
{
uint8_t v___x_194_; 
v___x_194_ = lean_nat_dec_le(v_n_191_, v_bits_192_);
if (v___x_194_ == 0)
{
lean_object* v___x_195_; uint8_t v___x_196_; 
v___x_195_ = lean_unsigned_to_nat(0u);
v___x_196_ = lean_nat_dec_eq(v_bits_192_, v___x_195_);
if (v___x_196_ == 0)
{
uint8_t v___x_197_; 
v___x_197_ = lp_agiBlueprint_FullFrontier_f2Parity(v_n_191_, v_w_193_);
lean_dec(v_n_191_);
if (v___x_197_ == 0)
{
lean_object* v___x_198_; lean_object* v___x_199_; lean_object* v___x_200_; 
v___x_198_ = lean_unsigned_to_nat(2u);
v___x_199_ = lean_nat_pow(v___x_198_, v_bits_192_);
v___x_200_ = lean_nat_mod(v___x_195_, v___x_199_);
lean_dec(v___x_199_);
return v___x_200_;
}
else
{
lean_object* v___x_201_; 
v___x_201_ = lean_unsigned_to_nat(1u);
return v___x_201_;
}
}
else
{
lean_object* v___x_202_; lean_object* v___x_203_; lean_object* v___x_204_; 
lean_dec_ref(v_w_193_);
lean_dec(v_n_191_);
v___x_202_ = lean_unsigned_to_nat(2u);
v___x_203_ = lean_nat_pow(v___x_202_, v_bits_192_);
v___x_204_ = lean_nat_mod(v___x_195_, v___x_203_);
lean_dec(v___x_203_);
return v___x_204_;
}
}
else
{
lean_object* v___x_205_; 
v___x_205_ = lp_agiBlueprint_FullFrontier_packWord(v_n_191_, v_w_193_);
return v___x_205_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Encode___boxed(lean_object* v_n_206_, lean_object* v_bits_207_, lean_object* v_w_208_){
_start:
{
lean_object* v_res_209_; 
v_res_209_ = lp_agiBlueprint_FullFrontier_f2Encode(v_n_206_, v_bits_207_, v_w_208_);
lean_dec(v_bits_207_);
return v_res_209_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode___redArg(lean_object* v_n_210_, lean_object* v_code_211_){
_start:
{
lean_object* v___x_212_; lean_object* v___x_213_; lean_object* v___x_214_; 
v___x_212_ = lean_unsigned_to_nat(2u);
v___x_213_ = lean_nat_pow(v___x_212_, v_n_210_);
v___x_214_ = lean_nat_mod(v_code_211_, v___x_213_);
lean_dec(v___x_213_);
return v___x_214_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode___redArg___boxed(lean_object* v_n_215_, lean_object* v_code_216_){
_start:
{
lean_object* v_res_217_; 
v_res_217_ = lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode___redArg(v_n_215_, v_code_216_);
lean_dec(v_code_216_);
lean_dec(v_n_215_);
return v_res_217_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode(lean_object* v_n_218_, lean_object* v_bits_219_, lean_object* v_code_220_){
_start:
{
lean_object* v___x_221_; 
v___x_221_ = lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode___redArg(v_n_218_, v_code_220_);
return v___x_221_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode___boxed(lean_object* v_n_222_, lean_object* v_bits_223_, lean_object* v_code_224_){
_start:
{
lean_object* v_res_225_; 
v_res_225_ = lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode(v_n_222_, v_bits_223_, v_code_224_);
lean_dec(v_code_224_);
lean_dec(v_bits_223_);
lean_dec(v_n_222_);
return v_res_225_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Decode(lean_object* v_n_226_, lean_object* v_bits_227_, lean_object* v_q_228_, lean_object* v_e_229_, lean_object* v_price_230_, lean_object* v_penalty_231_, lean_object* v_code_232_, lean_object* v_g_233_){
_start:
{
uint8_t v___x_234_; 
v___x_234_ = lean_nat_dec_le(v_n_226_, v_bits_227_);
if (v___x_234_ == 0)
{
lean_object* v___x_235_; uint8_t v___x_236_; 
v___x_235_ = lean_unsigned_to_nat(0u);
v___x_236_ = lean_nat_dec_eq(v_bits_227_, v___x_235_);
if (v___x_236_ == 0)
{
uint8_t v___x_237_; 
v___x_237_ = lean_nat_dec_le(v_q_228_, v_e_229_);
if (v___x_237_ == 0)
{
lean_object* v___x_238_; lean_object* v___x_239_; lean_object* v___x_240_; uint8_t v___x_241_; 
v___x_238_ = lean_unsigned_to_nat(1u);
v___x_239_ = lean_nat_add(v_e_229_, v___x_238_);
v___x_240_ = lean_nat_mul(v___x_239_, v_price_230_);
v___x_241_ = lean_nat_dec_le(v_penalty_231_, v___x_240_);
lean_dec(v___x_240_);
if (v___x_241_ == 0)
{
uint8_t v___x_242_; lean_object* v___x_243_; 
v___x_242_ = lean_nat_dec_eq(v_code_232_, v___x_238_);
v___x_243_ = lp_agiBlueprint_FullFrontier_f2PaidRetry(v_n_226_, v___x_242_, v___x_239_);
lean_dec(v___x_239_);
return v___x_243_;
}
else
{
lean_object* v___x_244_; 
lean_dec(v___x_239_);
lean_dec(v_n_226_);
v___x_244_ = lean_alloc_ctor(0, 0, 1);
lean_ctor_set_uint8(v___x_244_, 0, v___x_237_);
return v___x_244_;
}
}
else
{
lean_object* v___x_245_; 
lean_dec(v_n_226_);
v___x_245_ = lean_alloc_ctor(0, 0, 1);
lean_ctor_set_uint8(v___x_245_, 0, v___x_234_);
return v___x_245_;
}
}
else
{
lean_object* v___x_246_; 
lean_dec(v_n_226_);
v___x_246_ = lean_alloc_ctor(0, 0, 1);
lean_ctor_set_uint8(v___x_246_, 0, v___x_234_);
return v___x_246_;
}
}
else
{
lean_object* v___x_247_; uint8_t v___x_248_; lean_object* v___x_249_; 
v___x_247_ = lp_agiBlueprint___private_F2Upper_0__FullFrontier_lowWordCode___redArg(v_n_226_, v_code_232_);
lean_dec(v_n_226_);
v___x_248_ = l_Nat_testBit(v___x_247_, v_g_233_);
lean_dec(v___x_247_);
v___x_249_ = lean_alloc_ctor(0, 0, 1);
lean_ctor_set_uint8(v___x_249_, 0, v___x_248_);
return v___x_249_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_FullFrontier_f2Decode___boxed(lean_object* v_n_250_, lean_object* v_bits_251_, lean_object* v_q_252_, lean_object* v_e_253_, lean_object* v_price_254_, lean_object* v_penalty_255_, lean_object* v_code_256_, lean_object* v_g_257_){
_start:
{
lean_object* v_res_258_; 
v_res_258_ = lp_agiBlueprint_FullFrontier_f2Decode(v_n_250_, v_bits_251_, v_q_252_, v_e_253_, v_price_254_, v_penalty_255_, v_code_256_, v_g_257_);
lean_dec(v_g_257_);
lean_dec(v_code_256_);
lean_dec(v_penalty_255_);
lean_dec(v_price_254_);
lean_dec(v_e_253_);
lean_dec(v_q_252_);
lean_dec(v_bits_251_);
return v_res_258_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F2WordCode(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F2Upper(uint8_t builtin) {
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
res = initialize_agiBlueprint_F2WordCode(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
