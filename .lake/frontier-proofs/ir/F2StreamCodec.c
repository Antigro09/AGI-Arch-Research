// Lean compiler output
// Module: F2StreamCodec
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
lean_object* lean_nat_mul(lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
uint8_t lean_uint8_of_nat(lean_object*);
lean_object* l_List_ofFn___redArg(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F2StreamCodec_0__F2OnlineSketch_digits___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamCodec_0__F2OnlineSketch_digits___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamCodec_0__F2OnlineSketch_digits(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_agiBlueprint___private_F2StreamCodec_0__F2OnlineSketch_digits___lam__0(lean_object* v_value_1_, lean_object* v_i_2_){
_start:
{
lean_object* v___x_3_; lean_object* v___x_4_; lean_object* v___x_5_; uint8_t v___x_6_; 
v___x_3_ = lean_unsigned_to_nat(8u);
v___x_4_ = lean_nat_mul(v___x_3_, v_i_2_);
v___x_5_ = lean_nat_shiftr(v_value_1_, v___x_4_);
lean_dec(v___x_4_);
v___x_6_ = lean_uint8_of_nat(v___x_5_);
lean_dec(v___x_5_);
return v___x_6_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamCodec_0__F2OnlineSketch_digits___lam__0___boxed(lean_object* v_value_7_, lean_object* v_i_8_){
_start:
{
uint8_t v_res_9_; lean_object* v_r_10_; 
v_res_9_ = lp_agiBlueprint___private_F2StreamCodec_0__F2OnlineSketch_digits___lam__0(v_value_7_, v_i_8_);
lean_dec(v_i_8_);
lean_dec(v_value_7_);
v_r_10_ = lean_box(v_res_9_);
return v_r_10_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F2StreamCodec_0__F2OnlineSketch_digits(lean_object* v_width_11_, lean_object* v_value_12_){
_start:
{
lean_object* v___f_13_; lean_object* v___x_14_; 
v___f_13_ = lean_alloc_closure((void*)(lp_agiBlueprint___private_F2StreamCodec_0__F2OnlineSketch_digits___lam__0___boxed), 2, 1);
lean_closure_set(v___f_13_, 0, v_value_12_);
v___x_14_ = l_List_ofFn___redArg(v_width_11_, v___f_13_);
return v___x_14_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F2OnlineSketch(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F2StreamCodec(uint8_t builtin) {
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
