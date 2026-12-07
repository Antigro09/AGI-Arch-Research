// Lean compiler output
// Module: F1Regret
// Imports: public import Init public meta import Init public import F1Windows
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
lean_object* l_List_getD___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge_match__1_splitter___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge_match__1_splitter___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge_match__1_splitter(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge_match__1_splitter___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge(lean_object* v_labels_1_, lean_object* v_x_2_){
_start:
{
lean_object* v_zero_3_; uint8_t v_isZero_4_; 
v_zero_3_ = lean_unsigned_to_nat(0u);
v_isZero_4_ = lean_nat_dec_eq(v_x_2_, v_zero_3_);
if (v_isZero_4_ == 1)
{
return v_zero_3_;
}
else
{
lean_object* v_one_5_; lean_object* v_n_6_; lean_object* v___x_7_; lean_object* v___x_8_; lean_object* v___x_9_; lean_object* v___x_10_; lean_object* v___x_11_; uint8_t v___x_12_; 
v_one_5_ = lean_unsigned_to_nat(1u);
v_n_6_ = lean_nat_sub(v_x_2_, v_one_5_);
v___x_7_ = lean_box(v_isZero_4_);
lean_inc(v_n_6_);
v___x_8_ = l_List_getD___redArg(v_labels_1_, v_n_6_, v___x_7_);
lean_dec(v___x_7_);
v___x_9_ = lean_nat_add(v_n_6_, v_one_5_);
lean_dec(v_n_6_);
v___x_10_ = lean_box(v_isZero_4_);
v___x_11_ = l_List_getD___redArg(v_labels_1_, v___x_9_, v___x_10_);
lean_dec(v___x_10_);
v___x_12_ = lean_unbox(v___x_8_);
lean_dec(v___x_8_);
if (v___x_12_ == 0)
{
uint8_t v___x_13_; 
v___x_13_ = lean_unbox(v___x_11_);
lean_dec(v___x_11_);
if (v___x_13_ == 0)
{
return v_zero_3_;
}
else
{
return v_one_5_;
}
}
else
{
uint8_t v___x_14_; 
v___x_14_ = lean_unbox(v___x_11_);
lean_dec(v___x_11_);
if (v___x_14_ == 0)
{
return v_one_5_;
}
else
{
return v_zero_3_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge___boxed(lean_object* v_labels_15_, lean_object* v_x_16_){
_start:
{
lean_object* v_res_17_; 
v_res_17_ = lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge(v_labels_15_, v_x_16_);
lean_dec(v_x_16_);
lean_dec(v_labels_15_);
return v_res_17_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge_match__1_splitter___redArg(lean_object* v_x_18_, lean_object* v_h__1_19_, lean_object* v_h__2_20_){
_start:
{
lean_object* v_zero_21_; uint8_t v_isZero_22_; 
v_zero_21_ = lean_unsigned_to_nat(0u);
v_isZero_22_ = lean_nat_dec_eq(v_x_18_, v_zero_21_);
if (v_isZero_22_ == 1)
{
lean_object* v___x_23_; lean_object* v___x_24_; 
lean_dec(v_h__2_20_);
v___x_23_ = lean_box(0);
v___x_24_ = lean_apply_1(v_h__1_19_, v___x_23_);
return v___x_24_;
}
else
{
lean_object* v_one_25_; lean_object* v_n_26_; lean_object* v___x_27_; 
lean_dec(v_h__1_19_);
v_one_25_ = lean_unsigned_to_nat(1u);
v_n_26_ = lean_nat_sub(v_x_18_, v_one_25_);
v___x_27_ = lean_apply_1(v_h__2_20_, v_n_26_);
return v___x_27_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge_match__1_splitter___redArg___boxed(lean_object* v_x_28_, lean_object* v_h__1_29_, lean_object* v_h__2_30_){
_start:
{
lean_object* v_res_31_; 
v_res_31_ = lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge_match__1_splitter___redArg(v_x_28_, v_h__1_29_, v_h__2_30_);
lean_dec(v_x_28_);
return v_res_31_;
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge_match__1_splitter(lean_object* v_motive_32_, lean_object* v_x_33_, lean_object* v_h__1_34_, lean_object* v_h__2_35_){
_start:
{
lean_object* v_zero_36_; uint8_t v_isZero_37_; 
v_zero_36_ = lean_unsigned_to_nat(0u);
v_isZero_37_ = lean_nat_dec_eq(v_x_33_, v_zero_36_);
if (v_isZero_37_ == 1)
{
lean_object* v___x_38_; lean_object* v___x_39_; 
lean_dec(v_h__2_35_);
v___x_38_ = lean_box(0);
v___x_39_ = lean_apply_1(v_h__1_34_, v___x_38_);
return v___x_39_;
}
else
{
lean_object* v_one_40_; lean_object* v_n_41_; lean_object* v___x_42_; 
lean_dec(v_h__1_34_);
v_one_40_ = lean_unsigned_to_nat(1u);
v_n_41_ = lean_nat_sub(v_x_33_, v_one_40_);
v___x_42_ = lean_apply_1(v_h__2_35_, v_n_41_);
return v___x_42_;
}
}
}
LEAN_EXPORT lean_object* lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge_match__1_splitter___boxed(lean_object* v_motive_43_, lean_object* v_x_44_, lean_object* v_h__1_45_, lean_object* v_h__2_46_){
_start:
{
lean_object* v_res_47_; 
v_res_47_ = lp_agiBlueprint___private_F1Regret_0__FullFrontier_edge_match__1_splitter(v_motive_43_, v_x_44_, v_h__1_45_, v_h__2_46_);
lean_dec(v_x_44_);
return v_res_47_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_agiBlueprint_F1Windows(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_agiBlueprint_F1Regret(uint8_t builtin) {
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
res = initialize_agiBlueprint_F1Windows(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
