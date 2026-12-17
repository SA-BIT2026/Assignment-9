/**
 * AEMgr.cpp
 * @author kisslune
 */

#include "AEMgr.h"

using namespace SVF;

AEState AbstractExecutionMgr::test0()
{
    /*
    // A simple example

            int main() {
                int* p;
                int q;
                int* r;
                int x;

                p = malloc();
                q = 5;
                *p = q;
                x = *p;
                assert(x==10);
            }
    */

    AEState as;
    NodeID p = getNodeID("p");
    NodeID q = getNodeID("q");
    NodeID r = getNodeID("r");
    NodeID x = getNodeID("x");
    NodeID malloc = getNodeID("malloc");
    as[p] = AddressValue(getMemObjAddress("malloc"));
    as[q] = IntervalValue(5, 5);
    as.storeValue(p, as[q]);
    as[x] = as.loadValue(p);
    as.printAbstractState();
    return as;
}

AEState AbstractExecutionMgr::test1()
{
    //    int main() {
    //        int a;
    //        int b;
    //        a = 0;
    //        b = a + 1;
    //        assert(b>0);
    //    }
    AEState as;
    NodeID a = getNodeID("a");
    NodeID b = getNodeID("b");
    as[a] = IntervalValue(0, 0);
    as[b] = as[a].getInterval() + IntervalValue(1, 1);
    as.printAbstractState();
    return as;
}

AEState AbstractExecutionMgr::test2()
{
    //    int main() {
    //        int* p;
    //        int q;
    //        int b;
    //
    //        p = malloc;
    //        *p = 0;
    //        q = *p;
    //        *p = 3;
    //        b = *p + 1;
    //        assert(b>3);
    //    }
    AEState as;
    NodeID p = getNodeID("p");
    NodeID q = getNodeID("q");
    NodeID b = getNodeID("b");
    getNodeID("malloc");

    as[p] = AddressValue(getMemObjAddress("malloc"));
    as.storeValue(p, IntervalValue(0, 0));
    as[q] = as.loadValue(p);
    as.storeValue(p, IntervalValue(3, 3));
    as[b] = as.loadValue(p).getInterval() + IntervalValue(1, 1);

    as.printAbstractState();
    return as;
}

AEState AbstractExecutionMgr::test3()
{
    //    int main() {
    //        int** p;
    //        int* q;
    //        int* r;
    //        int x;
    //
    //        p = malloc1(..);
    //        q = malloc2(..);
    //        *p = q;
    //        *q = 10;
    //        r = *p;
    //        x = *r;
    //        assert(x==10);
    //    }
    AEState as;
    NodeID p = getNodeID("p");
    NodeID q = getNodeID("q");
    NodeID r = getNodeID("r");
    NodeID x = getNodeID("x");
    getNodeID("malloc1");
    getNodeID("malloc2");

    as[p] = AddressValue(getMemObjAddress("malloc1"));
    as[q] = AddressValue(getMemObjAddress("malloc2"));
    as.storeValue(p, as[q]);
    as.storeValue(q, IntervalValue(10, 10));
    as[r] = as.loadValue(p);
    as[x] = as.loadValue(r);

    as.printAbstractState();
    return as;
}

AEState AbstractExecutionMgr::test4()
{
    //    int main() {
    //        int* p;
    //        int* x;
    //        int* y;
    //        int a;
    //        int b;
    //        p = malloc;
    //        x = &p[0];
    //        y = &p[1]
    //        *x = 10;
    //        *y = 11;
    //        a = *x;
    //        b = *y;
    //        assert((a + b)>20);
    AEState as;
    NodeID p = getNodeID("p");
    NodeID x = getNodeID("x");
    NodeID y = getNodeID("y");
    NodeID a = getNodeID("a");
    NodeID b = getNodeID("b");

    getNodeID("malloc");
    as[p] = AddressValue(getMemObjAddress("malloc"));
    as[x] = AddressValue(getGepObjAddress("malloc", 0));
    as[y] = AddressValue(getGepObjAddress("malloc", 1));
    as.storeValue(x, IntervalValue(10, 10));
    as.storeValue(y, IntervalValue(11, 11));
    as[a] = as.loadValue(x);
    as[b] = as.loadValue(y);

    as.printAbstractState();
    return as;
}

AEState AbstractExecutionMgr::test5()
{
    //// Struct and pointers
    //
    //    struct A{ int f0; int* f1;};
    //    int main() {
    //       struct A* p;
    //       int* x;
    //       int* q;
    //       int** r;
    //       int* y;
    //       int z;
    //
    //       p = malloc1;
    //       x = malloc2;
    //       *x = 5;
    //       q = &(p->f0);
    //       *q = 10;
    //       r = &(p->f1);
    //       *r = x;
    //       y = *r;
    //       z = *q + *y;
    //       assert(z==15);
    AEState as;
    NodeID p = getNodeID("p");
    NodeID x = getNodeID("x");
    NodeID q = getNodeID("q");
    NodeID r = getNodeID("r");
    NodeID y = getNodeID("y");
    NodeID z = getNodeID("z");

    getNodeID("malloc1");
    getNodeID("malloc2");
    as[p] = AddressValue(getMemObjAddress("malloc1"));
    as[x] = AddressValue(getMemObjAddress("malloc2"));
    as.storeValue(x, IntervalValue(5, 5));
    as[q] = AddressValue(getGepObjAddress("malloc1", 0));
    as.storeValue(q, IntervalValue(10, 10));
    as[r] = AddressValue(getGepObjAddress("malloc1", 1));
    as.storeValue(r, as[x]);
    as[y] = as.loadValue(r);
    as[z] = as.loadValue(q).getInterval() + as.loadValue(y).getInterval();

    as.printAbstractState();
    return as;
}

AEState AbstractExecutionMgr::test6()
{
    //    int main(int arg) {  // arg is an interval  [4, 10]
    //    int a;
    //    int b;
    //    a = arg + 1;
    //    b = 5;
    //    if(a > 10)
    //       b = a;
    //    assert(b>=5);
    //    }
    AEState as;
    NodeID a = getNodeID("a");
    NodeID b = getNodeID("b");
    NodeID arg = getNodeID("arg");

    as[arg] = IntervalValue(4, 10);
    as[a] = as[arg].getInterval() + IntervalValue(1, 1);
    as[b] = IntervalValue(5, 5);

    // Split on a > 10. On the true side a is at least 11; on the false
    // side it is at most 10. Join the two resulting states for b.
    AEState taken = as;
    taken[a].getInterval().meet_with(IntervalValue(11, IntervalValue::plus_infinity()));
    taken[b] = taken[a];

    AEState skipped = as;
    skipped[a].getInterval().meet_with(
        IntervalValue(IntervalValue::minus_infinity(), 10));
    skipped[b] = IntervalValue(5, 5);

    as.joinWith(taken);
    as.joinWith(skipped);

    as.printAbstractState();
    return as;
}

AEState AbstractExecutionMgr::test7()
{
    // int foo(int z) {
    //     k = z;
    //     return k;
    // }
    // int main() {
    //   int x;
    //   int y;
    //   y = foo(2);
    //   x = foo(3);
    //   assert(x== 3 && y==2);
    // }

    AEState as;
    NodeID x = getNodeID("x");
    NodeID y = getNodeID("y");

    // Each call writes a different local copy of k, otherwise the two
    // arguments would be merged into one interval.
    NodeID kFirst = getNodeID("k_first");
    NodeID kSecond = getNodeID("k_second");
    as[kFirst] = IntervalValue(2, 2);
    as[y] = as[kFirst];
    as[kSecond] = IntervalValue(3, 3);
    as[x] = as[kSecond];

    as.printAbstractState();
    return as;
}

AEState AbstractExecutionMgr::test8()
{
    // int main() {
    //    int x;
    //    x=20;
    //    while(x>0) {
    //        x--;
    //    }
    //    assert(x == 0);
    //    return 0;
    // }

    AEState entry_as;
    AEState head_as;
    AEState body_as;
    AEState exit_as;
    u32_t widen_delay = 3;
    NodeID x = getNodeID("x");
    (void) widen_delay;

    entry_as[x] = IntervalValue(20, 20);
    head_as = entry_as;

    // Iterate the loop head to a fixed point. Each pass takes the x > 0
    // branch, decrements x, and joins the result with the entry state. For
    // this descending loop the join alone converges to [0, 20] after widening
    // has been delayed; widening the lower bound to -inf here would lose the
    // fact that x stops at zero.
    for (u32_t iter = 0; iter < 256; ++iter)
    {
        body_as = head_as;
        body_as[x].getInterval().meet_with(
            IntervalValue(1, IntervalValue::plus_infinity()));
        body_as[x] = body_as[x].getInterval() - IntervalValue(1, 1);

        AEState next = entry_as;
        next.joinWith(body_as);
        IntervalValue same = next[x].getInterval() == head_as[x].getInterval();
        if (same.is_numeral() && same.getNumeral() != 0)
        {
            head_as = next;
            break;
        }
        head_as = next;
    }

    // Loop exit takes the false branch of x > 0.
    exit_as = head_as;
    exit_as[x].getInterval().meet_with(
        IntervalValue(IntervalValue::minus_infinity(), 0));

    exit_as.printAbstractState();
    return exit_as;
}
