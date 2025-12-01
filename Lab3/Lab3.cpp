#include <iostream>
#include <vector>
#include <thread>
#include <latch>
#include <syncstream>
#include <chrono>

std::latch la(7);
std::latch lb(7);
std::latch lc(6);
std::latch ld(6);
std::latch le(7);
std::latch lf(4);
std::latch lg(4);
std::latch lh(7);
std::latch li(4);
std::latch lj(9);
std::latch lk(5);

void f(char group, int id) {
    std::osyncstream(std::cout) << "From set " << group << " action " << id << " executed.\n";
}

int main() {
    std::cout << "Calculation started.\n";

    {
        std::vector<std::jthread> threads;
        threads.reserve(5);

        threads.emplace_back([] {
            f('a', 1); la.count_down();
            f('a', 6); la.count_down();

            f('b', 4); lb.count_down();

            la.wait();
            f('d', 2); ld.count_down();

            ld.wait();
            f('g', 1); lg.count_down();

            lg.wait();
            f('j', 1); lj.count_down();

            f('j', 2); lj.count_down();
            f('j', 3); lj.count_down();
            f('j', 4); lj.count_down();
            f('j', 5); lj.count_down();
            f('j', 6); lj.count_down();
            f('j', 7); lj.count_down();
            f('j', 8); lj.count_down();
            f('j', 9); lj.count_down();
            });

        threads.emplace_back([] {
            f('a', 2); la.count_down();
            f('a', 7); la.count_down();

            f('b', 5); lb.count_down();

            la.wait();
            f('d', 3); ld.count_down();

            ld.wait();
            f('g', 2); lg.count_down();

            f('c', 2); lc.count_down();
            f('c', 6); lc.count_down();

            f('h', 4); lh.count_down();

            f('e', 1); le.count_down();
            f('e', 5); le.count_down();

            lb.wait(); lc.wait();
            f('f', 2); lf.count_down();

            le.wait(); lf.wait();
            f('i', 1); li.count_down();

            lh.wait(); li.wait();
            f('k', 1); lk.count_down();
            f('k', 5); lk.count_down();
            });

        threads.emplace_back([] {
            f('a', 3); la.count_down();

            f('b', 1); lb.count_down();
            f('b', 6); lb.count_down();

            la.wait();
            f('d', 4); ld.count_down();

            ld.wait();
            f('g', 3); lg.count_down();

            f('c', 3); lc.count_down();

            f('h', 1); lh.count_down();
            f('h', 5); lh.count_down();

            f('e', 2); le.count_down();
            f('e', 6); le.count_down();

            // Step 11: f depends on b and c
            lb.wait(); lc.wait();
            f('f', 3); lf.count_down();

            le.wait(); lf.wait();
            f('i', 2); li.count_down();

            lh.wait(); li.wait();
            f('k', 2); lk.count_down();
            });

        threads.emplace_back([] {
            f('a', 4); la.count_down();

            f('b', 2); lb.count_down();
            f('b', 7); lb.count_down();

            la.wait();
            f('d', 5); ld.count_down();

            ld.wait();
            f('g', 4); lg.count_down();

            f('c', 4); lc.count_down();

            f('h', 2); lh.count_down();
            f('h', 6); lh.count_down();

            f('e', 3); le.count_down();
            f('e', 7); le.count_down();

            lb.wait(); lc.wait();
            f('f', 4); lf.count_down();

            le.wait(); lf.wait();
            f('i', 3); li.count_down();

            lh.wait(); li.wait();
            f('k', 3); lk.count_down();
            });

        threads.emplace_back([] {
            f('a', 5); la.count_down();

            f('b', 3); lb.count_down();

            la.wait();
            f('d', 1); ld.count_down();
            f('d', 6); ld.count_down();

            f('c', 1); lc.count_down();
            f('c', 5); lc.count_down();

            ld.wait();
            f('h', 3); lh.count_down();
            f('h', 7); lh.count_down();


            f('e', 4); le.count_down();

            lb.wait(); lc.wait();
            f('f', 1); lf.count_down();

            le.wait(); lf.wait();
            f('i', 4); li.count_down();

            lh.wait(); li.wait();
            f('k', 4); lk.count_down();
            });

    } 

    std::cout << "Calculation finished.\n";

    return 0;
}