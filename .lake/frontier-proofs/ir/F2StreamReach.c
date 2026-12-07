// Lean compiler output
// Module: F2StreamReach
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
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_wordTick(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_wordTick___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_replay_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_replay_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_replay_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_wordTick(lean_object* v_n_1_, lean_object* v_word_2_, lean_object* v_tick_3_){
_start:
{
uint8_t v___x_4_; 
v___x_4_ = lean_nat_dec_lt(v_tick_3_, v_n_1_);
if (v___x_4_ == 0)
{
lean_object* v___x_5_; 
lean_dec(v_tick_3_);
lean_dec_ref(v_word_2_);
v___x_5_ = lean_box(0);
return v___x_5_;
}
else
{
lean_object* v___x_6_; uint8_t v___x_7_; 
lean_inc(v_tick_3_);
v___x_6_ = lean_apply_1(v_word_2_, v_tick_3_);
v___x_7_ = lean_unbox(v___x_6_);
if (v___x_7_ == 0)
{
lean_object* v___x_8_; 
lean_dec(v_tick_3_);
v___x_8_ = lean_box(0);
return v___x_8_;
}
else
{
lean_object* v___x_9_; 
v___x_9_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_9_, 0, v_tick_3_);
return v___x_9_;
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_wordTick___boxed(lean_object* v_n_10_, lean_object* v_word_11_, lean_object* v_tick_12_){
_start:
{
lean_object* v_res_13_; 
v_res_13_ = lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_wordTick(v_n_10_, v_word_11_, v_tick_12_);
lean_dec(v_n_10_);
return v_res_13_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_replay_match__1_splitter___redArg(lean_object* v_fact_14_, lean_object* v_h__1_15_, lean_object* v_h__2_16_){
_start:
{
if (lean_obj_tag(v_fact_14_) == 0)
{
lean_object* v___x_17_; lean_object* v___x_18_; 
lean_dec(v_h__2_16_);
v___x_17_ = lean_box(0);
v___x_18_ = lean_apply_1(v_h__1_15_, v___x_17_);
return v___x_18_;
}
else
{
lean_object* v_val_19_; lean_object* v___x_20_; 
lean_dec(v_h__1_15_);
v_val_19_ = lean_ctor_get(v_fact_14_, 0);
lean_inc(v_val_19_);
lean_dec_ref_known(v_fact_14_, 1);
v___x_20_ = lean_apply_1(v_h__2_16_, v_val_19_);
return v___x_20_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_replay_match__1_splitter(lean_object* v_n_21_, lean_object* v_motive_22_, lean_object* v_fact_23_, lean_object* v_h__1_24_, lean_object* v_h__2_25_){
_start:
{
if (lean_obj_tag(v_fact_23_) == 0)
{
lean_object* v___x_26_; lean_object* v___x_27_; 
lean_dec(v_h__2_25_);
v___x_26_ = lean_box(0);
v___x_27_ = lean_apply_1(v_h__1_24_, v___x_26_);
return v___x_27_;
}
else
{
lean_object* v_val_28_; lean_object* v___x_29_; 
lean_dec(v_h__1_24_);
v_val_28_ = lean_ctor_get(v_fact_23_, 0);
lean_inc(v_val_28_);
lean_dec_ref_known(v_fact_23_, 1);
v___x_29_ = lean_apply_1(v_h__2_25_, v_val_28_);
return v___x_29_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_replay_match__1_splitter___boxed(lean_object* v_n_30_, lean_object* v_motive_31_, lean_object* v_fact_32_, lean_object* v_h__1_33_, lean_object* v_h__2_34_){
_start:
{
lean_object* v_res_35_; 
v_res_35_ = lp_agiBlueprint___private_F2StreamReach_0__F2OnlineSketch_replay_match__1_splitter(v_n_30_, v_motive_31_, v_fact_32_, v_h__1_33_, v_h__2_34_);
lean_dec(v_n_30_);
return v_res_35_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F2OnlineSketch(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F2StreamReach(uint8_t builtin) {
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
