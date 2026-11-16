#pragma once
#include <cstdint>
#include <vector>
#include <wx/string.h>
namespace cipher2600 {
// Native binary, ZIP, and optionally 7z via libarchive.
// Deliberately limited to 512 KiB extracted ROM to prevent archive bombs.
bool loadRomFile(const wxString& file,std::vector<uint8_t>& data,wxString& error);
}
