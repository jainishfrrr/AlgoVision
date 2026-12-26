// Event interface shared by every algorithm. The frontend only ever sees these events.
#pragma once
#include <string>
#include <vector>

namespace av {

struct Event {
    std::string type;         // start, compare, swap, write, sorted, found, visit, ...
    std::vector<int> indices; // array positions or grid cells involved
    std::vector<int> array;   // array snapshot (empty for graph events)
    std::vector<int> sorted;  // indices already in final position
    int line = -1;            // pseudocode line to highlight (0-based)
    int comparisons = 0;
    int swaps = 0;            // swaps, or writes for merge sort
    std::string message;
    std::string view;       // JSON panels for table and board problems
};

// Records events. With recording off it only counts, which is how timing runs work.
class Recorder {
public:
    explicit Recorder(bool recording = true) : recording_(recording) {}
    void emit(const std::string& type, const std::vector<int>& indices, int line,
              const std::string& message, const std::vector<int>& array = {});
    // Records a panel snapshot. `build` runs only when recording.
    template <typename Build>
    void frame(const std::string& type, int line, const std::string& message, Build build) {
        if (!recording_) return;
        events_.push_back({type, {}, {}, {}, line, comparisons_, swaps_, message, build()});
    }
    void compared() { ++comparisons_; }
    void swapped() { ++swaps_; }
    void markSorted(int index) { sorted_.push_back(index); }
    bool recording() const { return recording_; }
    int comparisons() const { return comparisons_; }
    int swaps() const { return swaps_; }
    const std::vector<Event>& events() const { return events_; }
    std::string toJson() const; // JSON array of events

private:
    bool recording_;
    int comparisons_ = 0;
    int swaps_ = 0;
    std::vector<int> sorted_;
    std::vector<Event> events_;
};

std::string escapeJson(const std::string& text);

} // namespace av
