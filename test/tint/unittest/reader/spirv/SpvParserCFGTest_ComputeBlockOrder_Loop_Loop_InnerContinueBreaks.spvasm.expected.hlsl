static uint var_1 = 0u;

void main_1() {
  [loop] while (true) {
    if (false) {
    } else {
      break;
    }
    [loop] while (true) {
      if (true) {
      } else {
        break;
      }
      {
        if (false) {
        } else {
          break;
        }
      }
    }
  }
  return;
}

void main() {
  main_1();
  return;
}
