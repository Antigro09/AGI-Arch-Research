// Lean compiler output
// Module: F3TreeLower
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
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FrontierBlueprint_runProbe_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FrontierBlueprint_runProbe_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords___redArg(lean_object* v_x_1_, lean_object* v_x_2_){
_start:
{
if (lean_obj_tag(v_x_2_) == 0)
{
lean_object* v_a_3_; lean_object* v___x_4_; lean_object* v___x_5_; lean_object* v___x_6_; lean_object* v___x_7_; 
v_a_3_ = lean_ctor_get(v_x_2_, 0);
lean_inc(v_a_3_);
lean_dec_ref_known(v_x_2_, 1);
v___x_4_ = lean_box(0);
v___x_5_ = lean_apply_1(v_a_3_, v___x_4_);
v___x_6_ = lean_box(0);
v___x_7_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_7_, 0, v___x_5_);
lean_ctor_set(v___x_7_, 1, v___x_6_);
return v___x_7_;
}
else
{
lean_object* v_a_8_; lean_object* v_zero_9_; uint8_t v_isZero_10_; 
v_a_8_ = lean_ctor_get(v_x_2_, 1);
lean_inc_ref(v_a_8_);
lean_dec_ref_known(v_x_2_, 2);
v_zero_9_ = lean_unsigned_to_nat(0u);
v_isZero_10_ = lean_nat_dec_eq(v_x_1_, v_zero_9_);
if (v_isZero_10_ == 1)
{
lean_object* v___x_11_; 
lean_dec_ref(v_a_8_);
v___x_11_ = lean_box(0);
return v___x_11_;
}
else
{
lean_object* v_one_12_; lean_object* v_n_13_; lean_object* v___x_14_; lean_object* v___x_15_; lean_object* v___x_16_; uint8_t v___x_17_; lean_object* v___x_18_; lean_object* v___x_19_; lean_object* v___x_20_; lean_object* v___x_21_; 
v_one_12_ = lean_unsigned_to_nat(1u);
v_n_13_ = lean_nat_sub(v_x_1_, v_one_12_);
v___x_14_ = lean_box(v_isZero_10_);
lean_inc_ref(v_a_8_);
v___x_15_ = lean_apply_1(v_a_8_, v___x_14_);
v___x_16_ = lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords___redArg(v_n_13_, v___x_15_);
v___x_17_ = 1;
v___x_18_ = lean_box(v___x_17_);
v___x_19_ = lean_apply_1(v_a_8_, v___x_18_);
v___x_20_ = lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords___redArg(v_n_13_, v___x_19_);
lean_dec(v_n_13_);
v___x_21_ = l_List_appendTR___redArg(v___x_16_, v___x_20_);
return v___x_21_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords___redArg___boxed(lean_object* v_x_22_, lean_object* v_x_23_){
_start:
{
lean_object* v_res_24_; 
v_res_24_ = lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords___redArg(v_x_22_, v_x_23_);
lean_dec(v_x_22_);
return v_res_24_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords(lean_object* v_n_25_, lean_object* v_x_26_, lean_object* v_x_27_){
_start:
{
lean_object* v___x_28_; 
v___x_28_ = lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords___redArg(v_x_26_, v_x_27_);
return v___x_28_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords___boxed(lean_object* v_n_29_, lean_object* v_x_30_, lean_object* v_x_31_){
_start:
{
lean_object* v_res_32_; 
v_res_32_ = lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords(v_n_29_, v_x_30_, v_x_31_);
lean_dec(v_x_30_);
lean_dec(v_n_29_);
return v_res_32_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords_match__1_splitter___redArg(lean_object* v_x_33_, lean_object* v_x_34_, lean_object* v_h__1_35_, lean_object* v_h__2_36_, lean_object* v_h__3_37_){
_start:
{
if (lean_obj_tag(v_x_34_) == 0)
{
lean_object* v_a_38_; lean_object* v___x_39_; 
lean_dec(v_h__3_37_);
lean_dec(v_h__2_36_);
v_a_38_ = lean_ctor_get(v_x_34_, 0);
lean_inc(v_a_38_);
lean_dec_ref_known(v_x_34_, 1);
v___x_39_ = lean_apply_2(v_h__1_35_, v_x_33_, v_a_38_);
return v___x_39_;
}
else
{
lean_object* v_a_40_; lean_object* v_a_41_; lean_object* v_zero_42_; uint8_t v_isZero_43_; 
lean_dec(v_h__1_35_);
v_a_40_ = lean_ctor_get(v_x_34_, 0);
lean_inc(v_a_40_);
v_a_41_ = lean_ctor_get(v_x_34_, 1);
lean_inc_ref(v_a_41_);
lean_dec_ref_known(v_x_34_, 2);
v_zero_42_ = lean_unsigned_to_nat(0u);
v_isZero_43_ = lean_nat_dec_eq(v_x_33_, v_zero_42_);
if (v_isZero_43_ == 1)
{
lean_object* v___x_44_; 
lean_dec(v_h__3_37_);
lean_dec(v_x_33_);
v___x_44_ = lean_apply_2(v_h__2_36_, v_a_40_, v_a_41_);
return v___x_44_;
}
else
{
lean_object* v_one_45_; lean_object* v_n_46_; lean_object* v___x_47_; 
lean_dec(v_h__2_36_);
v_one_45_ = lean_unsigned_to_nat(1u);
v_n_46_ = lean_nat_sub(v_x_33_, v_one_45_);
lean_dec(v_x_33_);
v___x_47_ = lean_apply_3(v_h__3_37_, v_n_46_, v_a_40_, v_a_41_);
return v___x_47_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords_match__1_splitter(lean_object* v_n_48_, lean_object* v_motive_49_, lean_object* v_x_50_, lean_object* v_x_51_, lean_object* v_h__1_52_, lean_object* v_h__2_53_, lean_object* v_h__3_54_){
_start:
{
if (lean_obj_tag(v_x_51_) == 0)
{
lean_object* v_a_55_; lean_object* v___x_56_; 
lean_dec(v_h__3_54_);
lean_dec(v_h__2_53_);
v_a_55_ = lean_ctor_get(v_x_51_, 0);
lean_inc(v_a_55_);
lean_dec_ref_known(v_x_51_, 1);
v___x_56_ = lean_apply_2(v_h__1_52_, v_x_50_, v_a_55_);
return v___x_56_;
}
else
{
lean_object* v_a_57_; lean_object* v_a_58_; lean_object* v_zero_59_; uint8_t v_isZero_60_; 
lean_dec(v_h__1_52_);
v_a_57_ = lean_ctor_get(v_x_51_, 0);
lean_inc(v_a_57_);
v_a_58_ = lean_ctor_get(v_x_51_, 1);
lean_inc_ref(v_a_58_);
lean_dec_ref_known(v_x_51_, 2);
v_zero_59_ = lean_unsigned_to_nat(0u);
v_isZero_60_ = lean_nat_dec_eq(v_x_50_, v_zero_59_);
if (v_isZero_60_ == 1)
{
lean_object* v___x_61_; 
lean_dec(v_h__3_54_);
lean_dec(v_x_50_);
v___x_61_ = lean_apply_2(v_h__2_53_, v_a_57_, v_a_58_);
return v___x_61_;
}
else
{
lean_object* v_one_62_; lean_object* v_n_63_; lean_object* v___x_64_; 
lean_dec(v_h__2_53_);
v_one_62_ = lean_unsigned_to_nat(1u);
v_n_63_ = lean_nat_sub(v_x_50_, v_one_62_);
lean_dec(v_x_50_);
v___x_64_ = lean_apply_3(v_h__3_54_, v_n_63_, v_a_57_, v_a_58_);
return v___x_64_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords_match__1_splitter___boxed(lean_object* v_n_65_, lean_object* v_motive_66_, lean_object* v_x_67_, lean_object* v_x_68_, lean_object* v_h__1_69_, lean_object* v_h__2_70_, lean_object* v_h__3_71_){
_start:
{
lean_object* v_res_72_; 
v_res_72_ = lp_agiBlueprint___private_F3TreeLower_0__FullFrontier_terminalWords_match__1_splitter(v_n_65_, v_motive_66_, v_x_67_, v_x_68_, v_h__1_69_, v_h__2_70_, v_h__3_71_);
lean_dec(v_n_65_);
return v_res_72_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FrontierBlueprint_runProbe_match__1_splitter___redArg(lean_object* v_x_73_, lean_object* v_x_74_, lean_object* v_h__1_75_, lean_object* v_h__2_76_, lean_object* v_h__3_77_){
_start:
{
if (lean_obj_tag(v_x_74_) == 0)
{
lean_object* v_a_78_; lean_object* v___x_79_; 
lean_dec(v_h__3_77_);
lean_dec(v_h__2_76_);
v_a_78_ = lean_ctor_get(v_x_74_, 0);
lean_inc(v_a_78_);
lean_dec_ref_known(v_x_74_, 1);
v___x_79_ = lean_apply_2(v_h__1_75_, v_x_73_, v_a_78_);
return v___x_79_;
}
else
{
lean_object* v_a_80_; lean_object* v_a_81_; lean_object* v_zero_82_; uint8_t v_isZero_83_; 
lean_dec(v_h__1_75_);
v_a_80_ = lean_ctor_get(v_x_74_, 0);
lean_inc(v_a_80_);
v_a_81_ = lean_ctor_get(v_x_74_, 1);
lean_inc_ref(v_a_81_);
lean_dec_ref_known(v_x_74_, 2);
v_zero_82_ = lean_unsigned_to_nat(0u);
v_isZero_83_ = lean_nat_dec_eq(v_x_73_, v_zero_82_);
if (v_isZero_83_ == 1)
{
lean_object* v___x_84_; 
lean_dec(v_h__3_77_);
lean_dec(v_x_73_);
v___x_84_ = lean_apply_2(v_h__2_76_, v_a_80_, v_a_81_);
return v___x_84_;
}
else
{
lean_object* v_one_85_; lean_object* v_n_86_; lean_object* v___x_87_; 
lean_dec(v_h__2_76_);
v_one_85_ = lean_unsigned_to_nat(1u);
v_n_86_ = lean_nat_sub(v_x_73_, v_one_85_);
lean_dec(v_x_73_);
v___x_87_ = lean_apply_3(v_h__3_77_, v_n_86_, v_a_80_, v_a_81_);
return v___x_87_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F3TreeLower_0__FrontierBlueprint_runProbe_match__1_splitter(lean_object* v_Query_88_, lean_object* v_Reply_89_, lean_object* v_Goal_90_, lean_object* v_Decision_91_, lean_object* v_motive_92_, lean_object* v_x_93_, lean_object* v_x_94_, lean_object* v_h__1_95_, lean_object* v_h__2_96_, lean_object* v_h__3_97_){
_start:
{
if (lean_obj_tag(v_x_94_) == 0)
{
lean_object* v_a_98_; lean_object* v___x_99_; 
lean_dec(v_h__3_97_);
lean_dec(v_h__2_96_);
v_a_98_ = lean_ctor_get(v_x_94_, 0);
lean_inc(v_a_98_);
lean_dec_ref_known(v_x_94_, 1);
v___x_99_ = lean_apply_2(v_h__1_95_, v_x_93_, v_a_98_);
return v___x_99_;
}
else
{
lean_object* v_a_100_; lean_object* v_a_101_; lean_object* v_zero_102_; uint8_t v_isZero_103_; 
lean_dec(v_h__1_95_);
v_a_100_ = lean_ctor_get(v_x_94_, 0);
lean_inc(v_a_100_);
v_a_101_ = lean_ctor_get(v_x_94_, 1);
lean_inc_ref(v_a_101_);
lean_dec_ref_known(v_x_94_, 2);
v_zero_102_ = lean_unsigned_to_nat(0u);
v_isZero_103_ = lean_nat_dec_eq(v_x_93_, v_zero_102_);
if (v_isZero_103_ == 1)
{
lean_object* v___x_104_; 
lean_dec(v_h__3_97_);
lean_dec(v_x_93_);
v___x_104_ = lean_apply_2(v_h__2_96_, v_a_100_, v_a_101_);
return v___x_104_;
}
else
{
lean_object* v_one_105_; lean_object* v_n_106_; lean_object* v___x_107_; 
lean_dec(v_h__2_96_);
v_one_105_ = lean_unsigned_to_nat(1u);
v_n_106_ = lean_nat_sub(v_x_93_, v_one_105_);
lean_dec(v_x_93_);
v___x_107_ = lean_apply_3(v_h__3_97_, v_n_106_, v_a_100_, v_a_101_);
return v___x_107_;
}
}
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F2WordCode(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F3TreeLower(uint8_t builtin) {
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
