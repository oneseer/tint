[[stage(compute)]]
fn foo() {
    var a : i32;
    let b : ptr<function, i32> = &a;
    let c : i32 = 1 + *b;
}
