# v-0008 - This fails because `case 1` finishes without a return, break or fallthrough

fn main() -> void {
    var a:i32 = 1;

    switch (a)
    {
	case 1: { a = 2; }
    }

    return;
}
entry_point vertex = main;
