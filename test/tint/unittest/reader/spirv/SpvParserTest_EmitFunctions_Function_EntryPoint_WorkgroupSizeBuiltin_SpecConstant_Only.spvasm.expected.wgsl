@id(0) override x_3 : u32 = 3u;

@id(1) override x_4 : u32 = 5u;

@id(2) override x_5 : u32 = 7u;

fn comp_main_1() {
  return;
}

@stage(compute) @workgroup_size(3, 5, 7)
fn comp_main() {
  comp_main_1();
}
