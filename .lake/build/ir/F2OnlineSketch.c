// Lean compiler output
// Module: F2OnlineSketch
// Imports: public import Init public meta import Init public import F2Upper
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
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_lxor(lean_object*, lean_object*);
lean_object* l_BitVec_ofNat(lean_object*, lean_object*);
lean_object* lean_nat_pow(lean_object*, lean_object*);
lean_object* lean_nat_mod(lean_object*, lean_object*);
lean_object* lean_nat_shiftl(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* lean_array_mk(lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
size_t lean_usize_sub(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* lean_uint8_to_nat(uint8_t);
lean_object* lean_nat_mul(lean_object*, lean_object*);
uint8_t lean_uint8_of_nat(lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_f2PaidRetry(lean_object*, uint8_t, lean_object*);
lean_object* lp_agiBlueprint_FullFrontier_f2Decode(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F2OnlineSketch_replay___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_replay___lam__0___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_agiBlueprint_F2OnlineSketch_replay___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_agiBlueprint_F2OnlineSketch_replay___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_agiBlueprint_F2OnlineSketch_replay___closed__0 = (const lean_object*)&lp_agiBlueprint_F2OnlineSketch_replay___closed__0_value;
LEAN_EXPORT uint8_t lp_agiBlueprint_F2OnlineSketch_replay(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_replay___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_step(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_step___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_resume_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_resume_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_resume(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_resume___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_run(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_run___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_byteWidth(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_byteWidth___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F2OnlineSketch_serialize___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_serialize___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_serialize(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_serialize___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00List_foldrTR___at___00F2OnlineSketch_payloadValue_spec__0_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00List_foldrTR___at___00F2OnlineSketch_payloadValue_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldrTR___at___00F2OnlineSketch_payloadValue_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_payloadValue(lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_parse(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_parse___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_checkpoint(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_checkpoint___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_exactPlan(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_exactPlan___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_wordFacts___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_wordFacts___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_wordFacts(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint_F2OnlineSketch_replay___lam__0(lean_object* v_x_1_){
_start:
{
uint8_t v___x_2_; 
v___x_2_ = 0;
return v___x_2_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_replay___lam__0___boxed(lean_object* v_x_3_){
_start:
{
uint8_t v_res_4_; lean_object* v_r_5_; 
v_res_4_ = lp_agiBlueprint_F2OnlineSketch_replay___lam__0(v_x_3_);
lean_dec(v_x_3_);
v_r_5_ = lean_box(v_res_4_);
return v_r_5_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg___lam__0(lean_object* v_head_6_, lean_object* v_x_7_, lean_object* v___y_8_){
_start:
{
if (lean_obj_tag(v_head_6_) == 0)
{
lean_object* v___x_9_; uint8_t v___x_10_; 
v___x_9_ = lean_apply_1(v_x_7_, v___y_8_);
v___x_10_ = lean_unbox(v___x_9_);
return v___x_10_;
}
else
{
lean_object* v_val_11_; uint8_t v___x_12_; 
v_val_11_ = lean_ctor_get(v_head_6_, 0);
v___x_12_ = lean_nat_dec_eq(v___y_8_, v_val_11_);
if (v___x_12_ == 0)
{
lean_object* v___x_13_; uint8_t v___x_14_; 
v___x_13_ = lean_apply_1(v_x_7_, v___y_8_);
v___x_14_ = lean_unbox(v___x_13_);
return v___x_14_;
}
else
{
lean_object* v___x_15_; uint8_t v___x_16_; 
v___x_15_ = lean_apply_1(v_x_7_, v___y_8_);
v___x_16_ = lean_unbox(v___x_15_);
if (v___x_16_ == 0)
{
return v___x_12_;
}
else
{
uint8_t v___x_17_; 
v___x_17_ = 0;
return v___x_17_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg___lam__0___boxed(lean_object* v_head_18_, lean_object* v_x_19_, lean_object* v___y_20_){
_start:
{
uint8_t v_res_21_; lean_object* v_r_22_; 
v_res_21_ = lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg___lam__0(v_head_18_, v_x_19_, v___y_20_);
lean_dec(v_head_18_);
v_r_22_ = lean_box(v_res_21_);
return v_r_22_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg(lean_object* v_x_23_, lean_object* v_x_24_, lean_object* v___y_25_){
_start:
{
if (lean_obj_tag(v_x_24_) == 0)
{
lean_object* v___x_26_; uint8_t v___x_27_; 
v___x_26_ = lean_apply_1(v_x_23_, v___y_25_);
v___x_27_ = lean_unbox(v___x_26_);
return v___x_27_;
}
else
{
lean_object* v_head_28_; lean_object* v_tail_29_; lean_object* v___f_30_; 
v_head_28_ = lean_ctor_get(v_x_24_, 0);
lean_inc(v_head_28_);
v_tail_29_ = lean_ctor_get(v_x_24_, 1);
lean_inc(v_tail_29_);
lean_dec_ref_known(v_x_24_, 2);
v___f_30_ = lean_alloc_closure((void*)(lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg___lam__0___boxed), 3, 2);
lean_closure_set(v___f_30_, 0, v_head_28_);
lean_closure_set(v___f_30_, 1, v_x_23_);
v_x_23_ = v___f_30_;
v_x_24_ = v_tail_29_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg___boxed(lean_object* v_x_32_, lean_object* v_x_33_, lean_object* v___y_34_){
_start:
{
uint8_t v_res_35_; lean_object* v_r_36_; 
v_res_35_ = lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg(v_x_32_, v_x_33_, v___y_34_);
v_r_36_ = lean_box(v_res_35_);
return v_r_36_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F2OnlineSketch_replay(lean_object* v_n_38_, lean_object* v_facts_39_, lean_object* v_a_40_){
_start:
{
lean_object* v___f_41_; uint8_t v___x_42_; 
v___f_41_ = ((lean_object*)(lp_agiBlueprint_F2OnlineSketch_replay___closed__0));
v___x_42_ = lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg(v___f_41_, v_facts_39_, v_a_40_);
return v___x_42_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_replay___boxed(lean_object* v_n_43_, lean_object* v_facts_44_, lean_object* v_a_45_){
_start:
{
uint8_t v_res_46_; lean_object* v_r_47_; 
v_res_46_ = lp_agiBlueprint_F2OnlineSketch_replay(v_n_43_, v_facts_44_, v_a_45_);
lean_dec(v_n_43_);
v_r_47_ = lean_box(v_res_46_);
return v_r_47_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0(lean_object* v_n_48_, lean_object* v_x_49_, lean_object* v_x_50_, lean_object* v___y_51_){
_start:
{
uint8_t v___x_52_; 
v___x_52_ = lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___redArg(v_x_49_, v_x_50_, v___y_51_);
return v___x_52_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0___boxed(lean_object* v_n_53_, lean_object* v_x_54_, lean_object* v_x_55_, lean_object* v___y_56_){
_start:
{
uint8_t v_res_57_; lean_object* v_r_58_; 
v_res_57_ = lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_replay_spec__0(v_n_53_, v_x_54_, v_x_55_, v___y_56_);
lean_dec(v_n_53_);
v_r_58_ = lean_box(v_res_57_);
return v_r_58_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_step(lean_object* v_n_59_, lean_object* v_bits_60_, lean_object* v_state_61_, lean_object* v_fact_62_){
_start:
{
if (lean_obj_tag(v_fact_62_) == 0)
{
lean_inc(v_state_61_);
return v_state_61_;
}
else
{
lean_object* v_val_63_; uint8_t v___x_64_; 
v_val_63_ = lean_ctor_get(v_fact_62_, 0);
v___x_64_ = lean_nat_dec_le(v_n_59_, v_bits_60_);
if (v___x_64_ == 0)
{
lean_object* v___x_65_; uint8_t v___x_66_; 
v___x_65_ = lean_unsigned_to_nat(0u);
v___x_66_ = lean_nat_dec_eq(v_bits_60_, v___x_65_);
if (v___x_66_ == 0)
{
lean_object* v___x_67_; lean_object* v___x_68_; lean_object* v___x_69_; 
v___x_67_ = lean_unsigned_to_nat(1u);
v___x_68_ = lean_nat_lxor(v_state_61_, v___x_67_);
v___x_69_ = l_BitVec_ofNat(v_bits_60_, v___x_68_);
lean_dec(v___x_68_);
return v___x_69_;
}
else
{
lean_object* v___x_70_; lean_object* v___x_71_; lean_object* v___x_72_; 
v___x_70_ = lean_unsigned_to_nat(2u);
v___x_71_ = lean_nat_pow(v___x_70_, v_bits_60_);
v___x_72_ = lean_nat_mod(v___x_65_, v___x_71_);
lean_dec(v___x_71_);
return v___x_72_;
}
}
else
{
lean_object* v___x_73_; lean_object* v___x_74_; lean_object* v___x_75_; lean_object* v___x_76_; 
v___x_73_ = lean_unsigned_to_nat(1u);
v___x_74_ = lean_nat_shiftl(v___x_73_, v_val_63_);
v___x_75_ = lean_nat_lxor(v_state_61_, v___x_74_);
lean_dec(v___x_74_);
v___x_76_ = l_BitVec_ofNat(v_bits_60_, v___x_75_);
lean_dec(v___x_75_);
return v___x_76_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_step___boxed(lean_object* v_n_77_, lean_object* v_bits_78_, lean_object* v_state_79_, lean_object* v_fact_80_){
_start:
{
lean_object* v_res_81_; 
v_res_81_ = lp_agiBlueprint_F2OnlineSketch_step(v_n_77_, v_bits_78_, v_state_79_, v_fact_80_);
lean_dec(v_fact_80_);
lean_dec(v_state_79_);
lean_dec(v_bits_78_);
lean_dec(v_n_77_);
return v_res_81_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_resume_spec__0(lean_object* v_n_82_, lean_object* v_bits_83_, lean_object* v_x_84_, lean_object* v_x_85_){
_start:
{
if (lean_obj_tag(v_x_85_) == 0)
{
return v_x_84_;
}
else
{
lean_object* v_head_86_; lean_object* v_tail_87_; lean_object* v___x_88_; 
v_head_86_ = lean_ctor_get(v_x_85_, 0);
v_tail_87_ = lean_ctor_get(v_x_85_, 1);
v___x_88_ = lp_agiBlueprint_F2OnlineSketch_step(v_n_82_, v_bits_83_, v_x_84_, v_head_86_);
lean_dec(v_x_84_);
v_x_84_ = v___x_88_;
v_x_85_ = v_tail_87_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_resume_spec__0___boxed(lean_object* v_n_90_, lean_object* v_bits_91_, lean_object* v_x_92_, lean_object* v_x_93_){
_start:
{
lean_object* v_res_94_; 
v_res_94_ = lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_resume_spec__0(v_n_90_, v_bits_91_, v_x_92_, v_x_93_);
lean_dec(v_x_93_);
lean_dec(v_bits_91_);
lean_dec(v_n_90_);
return v_res_94_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_resume(lean_object* v_n_95_, lean_object* v_bits_96_, lean_object* v_state_97_, lean_object* v_facts_98_){
_start:
{
lean_object* v___x_99_; 
v___x_99_ = lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_resume_spec__0(v_n_95_, v_bits_96_, v_state_97_, v_facts_98_);
return v___x_99_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_resume___boxed(lean_object* v_n_100_, lean_object* v_bits_101_, lean_object* v_state_102_, lean_object* v_facts_103_){
_start:
{
lean_object* v_res_104_; 
v_res_104_ = lp_agiBlueprint_F2OnlineSketch_resume(v_n_100_, v_bits_101_, v_state_102_, v_facts_103_);
lean_dec(v_facts_103_);
lean_dec(v_bits_101_);
lean_dec(v_n_100_);
return v_res_104_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_run(lean_object* v_n_105_, lean_object* v_bits_106_, lean_object* v_facts_107_){
_start:
{
lean_object* v___x_108_; lean_object* v___x_109_; lean_object* v___x_110_; lean_object* v___x_111_; lean_object* v___x_112_; 
v___x_108_ = lean_unsigned_to_nat(2u);
v___x_109_ = lean_nat_pow(v___x_108_, v_bits_106_);
v___x_110_ = lean_unsigned_to_nat(0u);
v___x_111_ = lean_nat_mod(v___x_110_, v___x_109_);
lean_dec(v___x_109_);
v___x_112_ = lp_agiBlueprint_List_foldl___at___00F2OnlineSketch_resume_spec__0(v_n_105_, v_bits_106_, v___x_111_, v_facts_107_);
return v___x_112_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_run___boxed(lean_object* v_n_113_, lean_object* v_bits_114_, lean_object* v_facts_115_){
_start:
{
lean_object* v_res_116_; 
v_res_116_ = lp_agiBlueprint_F2OnlineSketch_run(v_n_113_, v_bits_114_, v_facts_115_);
lean_dec(v_facts_115_);
lean_dec(v_bits_114_);
lean_dec(v_n_113_);
return v_res_116_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_byteWidth(lean_object* v_bits_117_){
_start:
{
lean_object* v___x_118_; lean_object* v___x_119_; lean_object* v___x_120_; lean_object* v___x_121_; 
v___x_118_ = lean_unsigned_to_nat(7u);
v___x_119_ = lean_nat_add(v_bits_117_, v___x_118_);
v___x_120_ = lean_unsigned_to_nat(3u);
v___x_121_ = lean_nat_shiftr(v___x_119_, v___x_120_);
lean_dec(v___x_119_);
return v___x_121_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_byteWidth___boxed(lean_object* v_bits_122_){
_start:
{
lean_object* v_res_123_; 
v_res_123_ = lp_agiBlueprint_F2OnlineSketch_byteWidth(v_bits_122_);
lean_dec(v_bits_122_);
return v_res_123_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint_F2OnlineSketch_serialize___lam__0(lean_object* v_state_124_, lean_object* v_j_125_){
_start:
{
lean_object* v___x_126_; lean_object* v___x_127_; lean_object* v___x_128_; uint8_t v___x_129_; 
v___x_126_ = lean_unsigned_to_nat(8u);
v___x_127_ = lean_nat_mul(v___x_126_, v_j_125_);
v___x_128_ = lean_nat_shiftr(v_state_124_, v___x_127_);
lean_dec(v___x_127_);
v___x_129_ = lean_uint8_of_nat(v___x_128_);
lean_dec(v___x_128_);
return v___x_129_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_serialize___lam__0___boxed(lean_object* v_state_130_, lean_object* v_j_131_){
_start:
{
uint8_t v_res_132_; lean_object* v_r_133_; 
v_res_132_ = lp_agiBlueprint_F2OnlineSketch_serialize___lam__0(v_state_130_, v_j_131_);
lean_dec(v_j_131_);
lean_dec(v_state_130_);
v_r_133_ = lean_box(v_res_132_);
return v_r_133_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_serialize(lean_object* v_bits_134_, lean_object* v_state_135_){
_start:
{
lean_object* v___f_136_; lean_object* v___x_137_; lean_object* v___x_138_; 
v___f_136_ = lean_alloc_closure((void*)(lp_agiBlueprint_F2OnlineSketch_serialize___lam__0___boxed), 2, 1);
lean_closure_set(v___f_136_, 0, v_state_135_);
v___x_137_ = lp_agiBlueprint_F2OnlineSketch_byteWidth(v_bits_134_);
v___x_138_ = l_List_ofFn___redArg(v___x_137_, v___f_136_);
return v___x_138_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_serialize___boxed(lean_object* v_bits_139_, lean_object* v_state_140_){
_start:
{
lean_object* v_res_141_; 
v_res_141_ = lp_agiBlueprint_F2OnlineSketch_serialize(v_bits_139_, v_state_140_);
lean_dec(v_bits_139_);
return v_res_141_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00List_foldrTR___at___00F2OnlineSketch_payloadValue_spec__0_spec__0(lean_object* v_as_142_, size_t v_i_143_, size_t v_stop_144_, lean_object* v_b_145_){
_start:
{
uint8_t v___x_146_; 
v___x_146_ = lean_usize_dec_eq(v_i_143_, v_stop_144_);
if (v___x_146_ == 0)
{
size_t v___x_147_; size_t v___x_148_; lean_object* v___x_149_; uint8_t v___x_150_; lean_object* v___x_151_; lean_object* v___x_152_; lean_object* v___x_153_; lean_object* v___x_154_; 
v___x_147_ = ((size_t)1ULL);
v___x_148_ = lean_usize_sub(v_i_143_, v___x_147_);
v___x_149_ = lean_array_uget_borrowed(v_as_142_, v___x_148_);
v___x_150_ = lean_unbox(v___x_149_);
v___x_151_ = lean_uint8_to_nat(v___x_150_);
v___x_152_ = lean_unsigned_to_nat(256u);
v___x_153_ = lean_nat_mul(v___x_152_, v_b_145_);
lean_dec(v_b_145_);
v___x_154_ = lean_nat_add(v___x_151_, v___x_153_);
lean_dec(v___x_153_);
v_i_143_ = v___x_148_;
v_b_145_ = v___x_154_;
goto _start;
}
else
{
return v_b_145_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00List_foldrTR___at___00F2OnlineSketch_payloadValue_spec__0_spec__0___boxed(lean_object* v_as_156_, lean_object* v_i_157_, lean_object* v_stop_158_, lean_object* v_b_159_){
_start:
{
size_t v_i_boxed_160_; size_t v_stop_boxed_161_; lean_object* v_res_162_; 
v_i_boxed_160_ = lean_unbox_usize(v_i_157_);
lean_dec(v_i_157_);
v_stop_boxed_161_ = lean_unbox_usize(v_stop_158_);
lean_dec(v_stop_158_);
v_res_162_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00List_foldrTR___at___00F2OnlineSketch_payloadValue_spec__0_spec__0(v_as_156_, v_i_boxed_160_, v_stop_boxed_161_, v_b_159_);
lean_dec_ref(v_as_156_);
return v_res_162_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_List_foldrTR___at___00F2OnlineSketch_payloadValue_spec__0(lean_object* v_init_163_, lean_object* v_l_164_){
_start:
{
lean_object* v___x_165_; lean_object* v___x_166_; lean_object* v___x_167_; uint8_t v___x_168_; 
v___x_165_ = lean_array_mk(v_l_164_);
v___x_166_ = lean_array_get_size(v___x_165_);
v___x_167_ = lean_unsigned_to_nat(0u);
v___x_168_ = lean_nat_dec_lt(v___x_167_, v___x_166_);
if (v___x_168_ == 0)
{
lean_dec_ref(v___x_165_);
return v_init_163_;
}
else
{
size_t v___x_169_; size_t v___x_170_; lean_object* v___x_171_; 
v___x_169_ = lean_usize_of_nat(v___x_166_);
v___x_170_ = ((size_t)0ULL);
v___x_171_ = lp_agiBlueprint___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00List_foldrTR___at___00F2OnlineSketch_payloadValue_spec__0_spec__0(v___x_165_, v___x_169_, v___x_170_, v_init_163_);
lean_dec_ref(v___x_165_);
return v___x_171_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_payloadValue(lean_object* v_bytes_172_){
_start:
{
lean_object* v___x_173_; lean_object* v___x_174_; 
v___x_173_ = lean_unsigned_to_nat(0u);
v___x_174_ = lp_agiBlueprint_List_foldrTR___at___00F2OnlineSketch_payloadValue_spec__0(v___x_173_, v_bytes_172_);
return v___x_174_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_parse(lean_object* v_bits_175_, lean_object* v_bytes_176_){
_start:
{
lean_object* v___x_177_; lean_object* v___x_178_; uint8_t v___x_179_; 
v___x_177_ = l_List_lengthTR___redArg(v_bytes_176_);
v___x_178_ = lp_agiBlueprint_F2OnlineSketch_byteWidth(v_bits_175_);
v___x_179_ = lean_nat_dec_eq(v___x_177_, v___x_178_);
lean_dec(v___x_178_);
lean_dec(v___x_177_);
if (v___x_179_ == 0)
{
lean_object* v___x_180_; 
lean_dec(v_bytes_176_);
v___x_180_ = lean_box(0);
return v___x_180_;
}
else
{
lean_object* v_value_181_; lean_object* v___x_182_; lean_object* v___x_183_; uint8_t v___x_184_; 
v_value_181_ = lp_agiBlueprint_F2OnlineSketch_payloadValue(v_bytes_176_);
v___x_182_ = lean_unsigned_to_nat(2u);
v___x_183_ = lean_nat_pow(v___x_182_, v_bits_175_);
v___x_184_ = lean_nat_dec_lt(v_value_181_, v___x_183_);
lean_dec(v___x_183_);
if (v___x_184_ == 0)
{
lean_object* v___x_185_; 
lean_dec(v_value_181_);
v___x_185_ = lean_box(0);
return v___x_185_;
}
else
{
lean_object* v___x_186_; 
v___x_186_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_186_, 0, v_value_181_);
return v___x_186_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_parse___boxed(lean_object* v_bits_187_, lean_object* v_bytes_188_){
_start:
{
lean_object* v_res_189_; 
v_res_189_ = lp_agiBlueprint_F2OnlineSketch_parse(v_bits_187_, v_bytes_188_);
lean_dec(v_bits_187_);
return v_res_189_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_checkpoint(lean_object* v_n_190_, lean_object* v_bits_191_, lean_object* v_facts_192_){
_start:
{
lean_object* v___x_193_; lean_object* v___x_194_; 
v___x_193_ = lp_agiBlueprint_F2OnlineSketch_run(v_n_190_, v_bits_191_, v_facts_192_);
v___x_194_ = lp_agiBlueprint_F2OnlineSketch_serialize(v_bits_191_, v___x_193_);
return v___x_194_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_checkpoint___boxed(lean_object* v_n_195_, lean_object* v_bits_196_, lean_object* v_facts_197_){
_start:
{
lean_object* v_res_198_; 
v_res_198_ = lp_agiBlueprint_F2OnlineSketch_checkpoint(v_n_195_, v_bits_196_, v_facts_197_);
lean_dec(v_facts_197_);
lean_dec(v_bits_196_);
lean_dec(v_n_195_);
return v_res_198_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_exactPlan(lean_object* v_n_199_, lean_object* v_bits_200_, lean_object* v_q_201_, lean_object* v_e_202_, lean_object* v_state_203_, lean_object* v_g_204_){
_start:
{
uint8_t v___x_205_; 
v___x_205_ = lean_nat_dec_le(v_n_199_, v_bits_200_);
if (v___x_205_ == 0)
{
lean_object* v___x_206_; uint8_t v___x_207_; lean_object* v___x_208_; lean_object* v___x_209_; 
v___x_206_ = lean_unsigned_to_nat(1u);
v___x_207_ = lean_nat_dec_eq(v_state_203_, v___x_206_);
v___x_208_ = lean_nat_add(v_e_202_, v___x_206_);
v___x_209_ = lp_agiBlueprint_FullFrontier_f2PaidRetry(v_n_199_, v___x_207_, v___x_208_);
lean_dec(v___x_208_);
return v___x_209_;
}
else
{
lean_object* v___x_210_; lean_object* v___x_211_; lean_object* v___x_212_; 
v___x_210_ = lean_unsigned_to_nat(0u);
v___x_211_ = lean_unsigned_to_nat(1u);
v___x_212_ = lp_agiBlueprint_FullFrontier_f2Decode(v_n_199_, v_bits_200_, v_q_201_, v_e_202_, v___x_210_, v___x_211_, v_state_203_, v_g_204_);
return v___x_212_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_exactPlan___boxed(lean_object* v_n_213_, lean_object* v_bits_214_, lean_object* v_q_215_, lean_object* v_e_216_, lean_object* v_state_217_, lean_object* v_g_218_){
_start:
{
lean_object* v_res_219_; 
v_res_219_ = lp_agiBlueprint_F2OnlineSketch_exactPlan(v_n_213_, v_bits_214_, v_q_215_, v_e_216_, v_state_217_, v_g_218_);
lean_dec(v_g_218_);
lean_dec(v_state_217_);
lean_dec(v_e_216_);
lean_dec(v_q_215_);
lean_dec(v_bits_214_);
return v_res_219_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_wordFacts___lam__0(lean_object* v_n_220_, lean_object* v_word_221_, lean_object* v_j_222_){
_start:
{
uint8_t v___x_223_; 
v___x_223_ = lean_nat_dec_lt(v_j_222_, v_n_220_);
if (v___x_223_ == 0)
{
lean_object* v___x_224_; 
lean_dec(v_j_222_);
lean_dec_ref(v_word_221_);
v___x_224_ = lean_box(0);
return v___x_224_;
}
else
{
lean_object* v___x_225_; uint8_t v___x_226_; 
lean_inc(v_j_222_);
v___x_225_ = lean_apply_1(v_word_221_, v_j_222_);
v___x_226_ = lean_unbox(v___x_225_);
if (v___x_226_ == 0)
{
lean_object* v___x_227_; 
lean_dec(v_j_222_);
v___x_227_ = lean_box(0);
return v___x_227_;
}
else
{
lean_object* v___x_228_; 
v___x_228_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_228_, 0, v_j_222_);
return v___x_228_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_wordFacts___lam__0___boxed(lean_object* v_n_229_, lean_object* v_word_230_, lean_object* v_j_231_){
_start:
{
lean_object* v_res_232_; 
v_res_232_ = lp_agiBlueprint_F2OnlineSketch_wordFacts___lam__0(v_n_229_, v_word_230_, v_j_231_);
lean_dec(v_n_229_);
return v_res_232_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint_F2OnlineSketch_wordFacts(lean_object* v_n_233_, lean_object* v_ticks_234_, lean_object* v_word_235_){
_start:
{
lean_object* v___f_236_; lean_object* v___x_237_; 
v___f_236_ = lean_alloc_closure((void*)(lp_agiBlueprint_F2OnlineSketch_wordFacts___lam__0___boxed), 3, 2);
lean_closure_set(v___f_236_, 0, v_n_233_);
lean_closure_set(v___f_236_, 1, v_word_235_);
v___x_237_ = l_List_ofFn___redArg(v_ticks_234_, v___f_236_);
return v___x_237_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F2Upper(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F2OnlineSketch(uint8_t builtin) {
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
res = initialize_agiBlueprint_F2Upper(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
