// Lean compiler output
// Module: F2StreamInvariant
// Imports: public import Init public meta import Init public import F2OnlineSketch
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
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_replay_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_replay_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_replay_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip___redArg(lean_object* v_w_1_, lean_object* v_i_2_, lean_object* v_j_3_){
_start:
{
uint8_t v___x_4_; 
v___x_4_ = lean_nat_dec_eq(v_j_3_, v_i_2_);
if (v___x_4_ == 0)
{
lean_object* v___x_5_; uint8_t v___x_6_; 
v___x_5_ = lean_apply_1(v_w_1_, v_j_3_);
v___x_6_ = lean_unbox(v___x_5_);
return v___x_6_;
}
else
{
lean_object* v___x_7_; uint8_t v___x_8_; 
v___x_7_ = lean_apply_1(v_w_1_, v_j_3_);
v___x_8_ = lean_unbox(v___x_7_);
if (v___x_8_ == 0)
{
return v___x_4_;
}
else
{
uint8_t v___x_9_; 
v___x_9_ = 0;
return v___x_9_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip___redArg___boxed(lean_object* v_w_10_, lean_object* v_i_11_, lean_object* v_j_12_){
_start:
{
uint8_t v_res_13_; lean_object* v_r_14_; 
v_res_13_ = lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip___redArg(v_w_10_, v_i_11_, v_j_12_);
lean_dec(v_i_11_);
v_r_14_ = lean_box(v_res_13_);
return v_r_14_;
}
}
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip(lean_object* v_n_15_, lean_object* v_w_16_, lean_object* v_i_17_, lean_object* v_j_18_){
_start:
{
uint8_t v___x_19_; 
v___x_19_ = lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip___redArg(v_w_16_, v_i_17_, v_j_18_);
return v___x_19_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip___boxed(lean_object* v_n_20_, lean_object* v_w_21_, lean_object* v_i_22_, lean_object* v_j_23_){
_start:
{
uint8_t v_res_24_; lean_object* v_r_25_; 
v_res_24_ = lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_flip(v_n_20_, v_w_21_, v_i_22_, v_j_23_);
lean_dec(v_i_22_);
lean_dec(v_n_20_);
v_r_25_ = lean_box(v_res_24_);
return v_r_25_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_replay_match__1_splitter___redArg(lean_object* v_fact_26_, lean_object* v_h__1_27_, lean_object* v_h__2_28_){
_start:
{
if (lean_obj_tag(v_fact_26_) == 0)
{
lean_object* v___x_29_; lean_object* v___x_30_; 
lean_dec(v_h__2_28_);
v___x_29_ = lean_box(0);
v___x_30_ = lean_apply_1(v_h__1_27_, v___x_29_);
return v___x_30_;
}
else
{
lean_object* v_val_31_; lean_object* v___x_32_; 
lean_dec(v_h__1_27_);
v_val_31_ = lean_ctor_get(v_fact_26_, 0);
lean_inc(v_val_31_);
lean_dec_ref_known(v_fact_26_, 1);
v___x_32_ = lean_apply_1(v_h__2_28_, v_val_31_);
return v___x_32_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_replay_match__1_splitter(lean_object* v_n_33_, lean_object* v_motive_34_, lean_object* v_fact_35_, lean_object* v_h__1_36_, lean_object* v_h__2_37_){
_start:
{
if (lean_obj_tag(v_fact_35_) == 0)
{
lean_object* v___x_38_; lean_object* v___x_39_; 
lean_dec(v_h__2_37_);
v___x_38_ = lean_box(0);
v___x_39_ = lean_apply_1(v_h__1_36_, v___x_38_);
return v___x_39_;
}
else
{
lean_object* v_val_40_; lean_object* v___x_41_; 
lean_dec(v_h__1_36_);
v_val_40_ = lean_ctor_get(v_fact_35_, 0);
lean_inc(v_val_40_);
lean_dec_ref_known(v_fact_35_, 1);
v___x_41_ = lean_apply_1(v_h__2_37_, v_val_40_);
return v___x_41_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_replay_match__1_splitter___boxed(lean_object* v_n_42_, lean_object* v_motive_43_, lean_object* v_fact_44_, lean_object* v_h__1_45_, lean_object* v_h__2_46_){
_start:
{
lean_object* v_res_47_; 
v_res_47_ = lp_agiBlueprint___private_F2StreamInvariant_0__F2OnlineSketch_replay_match__1_splitter(v_n_42_, v_motive_43_, v_fact_44_, v_h__1_45_, v_h__2_46_);
lean_dec(v_n_42_);
return v_res_47_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F2OnlineSketch(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F2StreamInvariant(uint8_t builtin) {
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
res = initialize_agiBlueprint_F2OnlineSketch(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
