#include "../re/TENSOR/Sequencer.h"
// Execute unchanged historical assertions under an explicit opt-in constructor.
// No historical vector or assertion is rewritten.
struct LogicalSequencer : tensor::Sequencer {
    explicit LogicalSequencer(double rate) : tensor::Sequencer(rate) {
        setPolicy(tensor::MusicalPolicy::LogicalV1);
    }
};
#define Sequencer LogicalSequencer
#define main historicalMain
#ifdef TENSOR_H1B_RESTARTS
#include "test_h1.cpp"
#else
#include "test_b6.cpp"
#endif
#undef main
#undef Sequencer
int main(int argc,char** argv) {
#ifdef TENSOR_H1B_RESTARTS
    (void)argc;(void)argv;
    restartSwing();
    // F02's Legacy assertions intentionally require RNG only at emission.
    // LogicalV1 tests its earlier logical draw in test_h1_b.cpp instead.
    std::printf("LogicalV1 unchanged H1-A Swing assertions checks=%d failures=%d\n",checks,failures);
    return failures?1:0;
#else
    (void)argc;(void)argv;phrasesAndCycles();
    std::puts("LogicalV1 unchanged B6 phrase/cycle assertions PASS");return 0;
#endif
}
