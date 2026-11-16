#pragma once
#include <string>
class wxString {
public:
    wxString()=default;
    wxString(const char* s):value_(s?s:""){}
    static wxString FromUTF8(const char* s){return wxString(s);}
    template<typename...Args> static wxString Format(const char* format,Args&&...){return wxString(format);}
private:
    std::string value_;
};
