#include "visualization_events.h"
#include <sstream>

namespace av {

void Recorder::emit(const std::string& type, const std::vector<int>& indices, int line,
                    const std::string& message, const std::vector<int>& array) {
    if (!recording_) return;
    events_.push_back({type, indices, array, sorted_, line, comparisons_, swaps_, message, ""});
}

std::string escapeJson(const std::string& text) {
    std::string out;
    for (char c : text) {
        if (c == '"' || c == '\\') out += '\\';
        if (static_cast<unsigned char>(c) >= 0x20) out += c;
    }
    return out;
}

static void writeList(std::ostringstream& out, const std::vector<int>& values) {
    out << '[';
    for (std::size_t i = 0; i < values.size(); ++i) out << (i ? "," : "") << values[i];
    out << ']';
}

std::string Recorder::toJson() const {
    std::ostringstream out;
    out << '[';
    for (std::size_t i = 0; i < events_.size(); ++i) {
        const Event& e = events_[i];
        out << (i ? "," : "") << "{\"type\":\"" << e.type << "\",\"indices\":";
        writeList(out, e.indices);
        out << ",\"array\":";
        writeList(out, e.array);
        out << ",\"sorted\":";
        writeList(out, e.sorted);
        out << ",\"line\":" << e.line << ",\"comparisons\":" << e.comparisons
            << ",\"swaps\":" << e.swaps << ",\"message\":\"" << escapeJson(e.message) << "\"";
        if (!e.view.empty()) out << ",\"view\":" << e.view;
        out << '}';
    }
    out << ']';
    return out.str();
}

} // namespace av
