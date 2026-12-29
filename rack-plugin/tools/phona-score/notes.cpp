// Read the actual Songz compiler's resolved notes, including ties, repeated
// sections, overrides and local tempos. No approximation of its grammar.
#include "ScoreCore.hpp"
#include <iostream>
#include <iomanip>
#include <iterator>

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::string source(std::istreambuf_iterator<char>(std::cin), {});
    const auto s = score::compile(source);
    for (const auto& m : s.messages)
        if (m.error) std::cerr << m.line << ": " << m.text << "\n";
    if (!s.ok()) return 1;
    int lane = s.findLane(score::lower(argv[1]));
    if (lane < 0 || s.lanes[lane].kind != score::LANE_NOTE) {
        std::cerr << "Choose an existing note lane.\n";
        return 1;
    }
    const auto& l = s.lanes[lane];
    std::cout << std::setprecision(15) << s.meterN << " " << s.length << " "
              << l.out + 1 << " " << l.shiftMs << "\n";
    for (const auto& e : s.form)
        std::cout << "section " << e.start << " " << e.end << " " << s.secondsAt(e.start)
                  << " " << s.secondsAt(e.end) << "\n";
    for (const auto& n : l.notes) {
        if (n.midi.size() != 1) {
            std::cerr << "The singer needs a monophonic melody.\n";
            return 1;
        }
        std::cout << "note " << n.on << " " << n.off << " " << n.midi[0] << "\n";
    }
}
