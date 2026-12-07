// Lean compiler output
// Module: F4Delivery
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
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Delivery_0__F4Grounding_firstDelivery_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Delivery_0__F4Grounding_firstDelivery_match__1_splitter___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Delivery_0__F4Grounding_firstDelivery_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Delivery_0__F4Grounding_firstDelivery_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Delivery_0__F4Grounding_firstDelivery_match__1_splitter___redArg(lean_object* v_x_1_, lean_object* v_x_2_, lean_object* v_h__1_3_, lean_object* v_h__2_4_, lean_object* v_h__3_5_, lean_object* v_h__4_6_){
_start:
{
lean_object* v_zero_7_; uint8_t v_isZero_8_; 
v_zero_7_ = lean_unsigned_to_nat(0u);
v_isZero_8_ = lean_nat_dec_eq(v_x_2_, v_zero_7_);
if (v_isZero_8_ == 1)
{
lean_object* v___x_9_; 
lean_dec(v_h__4_6_);
lean_dec(v_h__3_5_);
lean_dec(v_h__2_4_);
v___x_9_ = lean_apply_1(v_h__1_3_, v_x_1_);
return v___x_9_;
}
else
{
lean_object* v_one_10_; lean_object* v_n_11_; 
lean_dec(v_h__1_3_);
v_one_10_ = lean_unsigned_to_nat(1u);
v_n_11_ = lean_nat_sub(v_x_2_, v_one_10_);
if (lean_obj_tag(v_x_1_) == 0)
{
lean_object* v___x_12_; 
lean_dec(v_h__4_6_);
lean_dec(v_h__3_5_);
v___x_12_ = lean_apply_1(v_h__2_4_, v_n_11_);
return v___x_12_;
}
else
{
lean_object* v_head_13_; uint8_t v___x_14_; 
lean_dec(v_h__2_4_);
v_head_13_ = lean_ctor_get(v_x_1_, 0);
v___x_14_ = lean_unbox(v_head_13_);
if (v___x_14_ == 0)
{
lean_object* v_tail_15_; lean_object* v___x_16_; 
lean_dec(v_h__3_5_);
v_tail_15_ = lean_ctor_get(v_x_1_, 1);
lean_inc(v_tail_15_);
lean_dec_ref_known(v_x_1_, 2);
v___x_16_ = lean_apply_2(v_h__4_6_, v_tail_15_, v_n_11_);
return v___x_16_;
}
else
{
lean_object* v_tail_17_; lean_object* v___x_18_; 
lean_dec(v_h__4_6_);
v_tail_17_ = lean_ctor_get(v_x_1_, 1);
lean_inc(v_tail_17_);
lean_dec_ref_known(v_x_1_, 2);
v___x_18_ = lean_apply_2(v_h__3_5_, v_tail_17_, v_n_11_);
return v___x_18_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Delivery_0__F4Grounding_firstDelivery_match__1_splitter___redArg___boxed(lean_object* v_x_19_, lean_object* v_x_20_, lean_object* v_h__1_21_, lean_object* v_h__2_22_, lean_object* v_h__3_23_, lean_object* v_h__4_24_){
_start:
{
lean_object* v_res_25_; 
v_res_25_ = lp_agiBlueprint___private_F4Delivery_0__F4Grounding_firstDelivery_match__1_splitter___redArg(v_x_19_, v_x_20_, v_h__1_21_, v_h__2_22_, v_h__3_23_, v_h__4_24_);
lean_dec(v_x_20_);
return v_res_25_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Delivery_0__F4Grounding_firstDelivery_match__1_splitter(lean_object* v_motive_26_, lean_object* v_x_27_, lean_object* v_x_28_, lean_object* v_h__1_29_, lean_object* v_h__2_30_, lean_object* v_h__3_31_, lean_object* v_h__4_32_){
_start:
{
lean_object* v_zero_33_; uint8_t v_isZero_34_; 
v_zero_33_ = lean_unsigned_to_nat(0u);
v_isZero_34_ = lean_nat_dec_eq(v_x_28_, v_zero_33_);
if (v_isZero_34_ == 1)
{
lean_object* v___x_35_; 
lean_dec(v_h__4_32_);
lean_dec(v_h__3_31_);
lean_dec(v_h__2_30_);
v___x_35_ = lean_apply_1(v_h__1_29_, v_x_27_);
return v___x_35_;
}
else
{
lean_object* v_one_36_; lean_object* v_n_37_; 
lean_dec(v_h__1_29_);
v_one_36_ = lean_unsigned_to_nat(1u);
v_n_37_ = lean_nat_sub(v_x_28_, v_one_36_);
if (lean_obj_tag(v_x_27_) == 0)
{
lean_object* v___x_38_; 
lean_dec(v_h__4_32_);
lean_dec(v_h__3_31_);
v___x_38_ = lean_apply_1(v_h__2_30_, v_n_37_);
return v___x_38_;
}
else
{
lean_object* v_head_39_; uint8_t v___x_40_; 
lean_dec(v_h__2_30_);
v_head_39_ = lean_ctor_get(v_x_27_, 0);
v___x_40_ = lean_unbox(v_head_39_);
if (v___x_40_ == 0)
{
lean_object* v_tail_41_; lean_object* v___x_42_; 
lean_dec(v_h__3_31_);
v_tail_41_ = lean_ctor_get(v_x_27_, 1);
lean_inc(v_tail_41_);
lean_dec_ref_known(v_x_27_, 2);
v___x_42_ = lean_apply_2(v_h__4_32_, v_tail_41_, v_n_37_);
return v___x_42_;
}
else
{
lean_object* v_tail_43_; lean_object* v___x_44_; 
lean_dec(v_h__4_32_);
v_tail_43_ = lean_ctor_get(v_x_27_, 1);
lean_inc(v_tail_43_);
lean_dec_ref_known(v_x_27_, 2);
v___x_44_ = lean_apply_2(v_h__3_31_, v_tail_43_, v_n_37_);
return v___x_44_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F4Delivery_0__F4Grounding_firstDelivery_match__1_splitter___boxed(lean_object* v_motive_45_, lean_object* v_x_46_, lean_object* v_x_47_, lean_object* v_h__1_48_, lean_object* v_h__2_49_, lean_object* v_h__3_50_, lean_object* v_h__4_51_){
_start:
{
lean_object* v_res_52_; 
v_res_52_ = lp_agiBlueprint___private_F4Delivery_0__F4Grounding_firstDelivery_match__1_splitter(v_motive_45_, v_x_46_, v_x_47_, v_h__1_48_, v_h__2_49_, v_h__3_50_, v_h__4_51_);
lean_dec(v_x_47_);
return v_res_52_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F4Target(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F4Delivery(uint8_t builtin) {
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
#ifdef __cplusplus
}
#endif
