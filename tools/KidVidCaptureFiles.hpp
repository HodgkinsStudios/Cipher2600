#pragma once
#include <cstdint>
#include <istream>
#include <string>
#include <vector>
namespace cipher2600::capture {
struct Edges { unsigned rate=0; uint64_t duration=0; bool initialHigh=true; std::vector<uint64_t> toggles; };
struct InputEvent { unsigned call=0; uint16_t mask=0; };
struct Voice { unsigned rate=0; std::vector<int16_t> samples; };
// These host-only readers do not invent, interpret, or classify game packets.
// On failure they leave the destination unchanged.
bool readEdges(std::istream& input, Edges& result, std::string& error);
bool readInputs(std::istream& input, unsigned calls, std::vector<InputEvent>& result, std::string& error);
bool readMonoPcm(const std::vector<uint8_t>& bytes, Voice& result, std::string& error);
bool readFile(const std::string& path, size_t limit, std::vector<uint8_t>& result, std::string& error);
}
