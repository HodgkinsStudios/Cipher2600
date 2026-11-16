#include "Cipher2600/MainFrame.hpp"
#include <wx/app.h>
namespace cipher2600 {
class Cipher2600App final : public wxApp {
public:
    bool OnInit() override {
        SetAppName("Cipher2600"); SetVendorName("HodgkinsStudios");
        auto* frame=new MainFrame(); frame->Show(true); return true;
    }
};
}
wxIMPLEMENT_APP(cipher2600::Cipher2600App);
