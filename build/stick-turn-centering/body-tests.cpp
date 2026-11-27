#define main UnusedFullFirstPersonSuite
#include "../../tools/first_person_tests.cpp"
#undef main
namespace tr { void VRMenuShutdown() {} }
int main() {
    TestBodyFollower();
    std::printf("PASS: %d focused body regression checks\n", checks);
}
