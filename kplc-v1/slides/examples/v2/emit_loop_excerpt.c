int consumed = tryOptimize(f, b, p, &c, pc);
if (consumed) {
    pc += consumed - 1;
    continue;
}
