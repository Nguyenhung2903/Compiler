        int consumed = tryOptimize(f, b, p, &c, pc);
        if (consumed) {
            int next = pc + consumed;
            if (next <= p->end && p->state[next].depth >= 0 && c.depth != p->state[next].depth) {
                fprintf(stderr, "V2: mẫu tối ưu sai tác động stack tại Opcode %d\n", pc); exit(EXIT_FAILURE);
            }
            pc += consumed - 1;
            continue;
        }
