#include "NPRS/Network/FailureSimulator.h"

namespace nprs {

void FailureSimulator::failLink(int a, int b) {
    network_.setLinkUp(a, b, false);
}

void FailureSimulator::restoreLink(int a, int b) {
    network_.setLinkUp(a, b, true);
}

} // namespace nprs
