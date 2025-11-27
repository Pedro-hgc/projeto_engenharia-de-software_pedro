#include "../../src/system.h"
#include "../../src/flow.h"
#include "../../src/model.h"
#include <iostream>
#include <cassert>
#include <cmath>

using namespace std;

class FlowLog : public Flow {
private:
    System* p2;
public:
    FlowLog(System* p2 = nullptr) : Flow(), p2(p2) {}

    double equation() override {
        if (!p2) return 0.0;
        double val = p2->getValue();
        return 0.01 * val * (1 - val / 70.0);
    }
};

class FlowExp : public Flow {
public:
    FlowExp() : Flow() {}
    double equation() override {
        if (!getSource()) return 0.0;
        return 0.1 * getSource()->getValue();
    }
};

class FlowTaxa : public Flow {
private:
    double taxa;
public:
    FlowTaxa(double taxa = 0.01) : Flow(), taxa(taxa) {}

    double equation() override {
        if (!getSource()) return 0.0;
        return taxa * getSource()->getValue();
    }
};

void exponentialFuncionalTest() {
    cout << "\nExponential Functional Test\n";

    Model m;
    System pop1(10.0), pop2(0.0);

    FlowExp exp; 

    m.add(&pop1);
    m.add(&pop2);
    m.add(&exp);

    exp.setSource(&pop1);
    exp.setTarget(&pop2);

    m.run(0, 10);
    m.report();

    assert(fabs(pop1.getValue() - 3.4868) < 0.001);
    assert(fabs(pop2.getValue() - 6.5132) < 0.001);

    cout << "Exponential Functional Test passed!\n";
}

void logisticalFuncionalTest() {
    cout << "\nLogistical Functional Test\n";

    Model m;
    System p1(10.0), p2(0.0);

    FlowLog log;

    m.add(&p1);
    m.add(&p2);
    m.add(&log);

    log.setSource(&p1);
    log.setTarget(&p2);

    m.run(0, 10);
    m.report();

    assert(fabs(p1.getValue() - 10.0) < 0.001);
    assert(fabs(p2.getValue() -  0.0) < 0.001);

    cout << "Logistical Functional Test passed!\n";
}

void complexFuncionalTest() {
    cout << "\nComplex Functional Test\n";

    Model m;
    System Q1(100.0), Q2(0.0), Q3(100.0), Q4(0.0), Q5(0.0);

    FlowTaxa f, g, t, u, v, r;

    m.add(&Q1); m.add(&Q2); m.add(&Q3); m.add(&Q4); m.add(&Q5);
    m.add(&f); m.add(&g); m.add(&t); m.add(&u); m.add(&r); m.add(&v);

    f.setSource(&Q1); f.setTarget(&Q2);
    g.setSource(&Q1); g.setTarget(&Q3);
    t.setSource(&Q2); t.setTarget(&Q3);
    u.setSource(&Q3); u.setTarget(&Q4);
    r.setSource(&Q2); r.setTarget(&Q5);
    v.setSource(&Q4); v.setTarget(&Q1);

    m.run(0, 100);
    m.report();
    
    assert(fabs(Q1.getValue() - 31.8513) < 0.001);
    assert(fabs(Q2.getValue() - 18.4003) < 0.001);
    assert(fabs(Q3.getValue() - 77.1143) < 0.001);
    assert(fabs(Q4.getValue() - 56.1728) < 0.001);
    assert(fabs(Q5.getValue() - 16.4612) < 0.001);

    cout << "Complex Functional Test passed\n\n";
}