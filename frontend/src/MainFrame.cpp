#include "Cipher2600/MainFrame.hpp"
#include "Cipher2600/ControllerDialog.hpp"
#include "Cipher2600/RomLoader.hpp"
#include "Cipher2600/VideoLayout.hpp"
#include <wx/dcbuffer.h>
#include <wx/filedlg.h>
#include <wx/image.h>
#include <wx/menu.h>
#include <wx/msgdlg.h>
#include <wx/sizer.h>
#include <SDL.h>
#include <vector>
#include <algorithm>
namespace cipher2600 {
namespace {
enum {ID_LOAD=wxID_HIGHEST+110,ID_RESET,ID_CONTROLLER,ID_TIMER};
class VideoScreen final : public wxPanel {
public:
 explicit VideoScreen(wxWindow* parent,const Core& core):wxPanel(parent,wxID_ANY),core_(core) {
   SetBackgroundStyle(wxBG_STYLE_PAINT);
   Bind(wxEVT_PAINT,&VideoScreen::onPaint,this);
 }
private:
 const Core& core_;
 void onPaint(wxPaintEvent&) {
    wxAutoBufferedPaintDC dc(this);
    dc.SetBackground(*wxBLACK_BRUSH);dc.Clear();
    if(!core_.cartridge().present())return;
    wxImage frame(kVideoWidth,kVideoHeight,false);
    auto* pixels=frame.GetData();
    const auto& fb=core_.tia().framebuffer();
    for(size_t i=0;i<fb.size();++i) {
        pixels[i*3]=static_cast<unsigned char>(fb[i]>>16);
        pixels[i*3+1]=static_cast<unsigned char>(fb[i]>>8);
        pixels[i*3+2]=static_cast<unsigned char>(fb[i]);
    }
    wxSize size=GetClientSize();
    // NTSC 2600 pixels are not square. Earlier code forced a 1:2
    // *display* ratio and made games look unusually tall and narrow.
    const auto rect=fitAtariVideo(size.GetWidth(),size.GetHeight());
    if(rect.width<=0||rect.height<=0)return;
    wxBitmap image(frame.Scale(rect.width,rect.height,wxIMAGE_QUALITY_NEAREST));
    dc.DrawBitmap(image,rect.x,rect.y,false);
 }
};
}
MainFrame::MainFrame():wxFrame(nullptr,wxID_ANY,"Cipher2600 v0.1",wxDefaultPosition,wxSize(960,600)),timer_(this,ID_TIMER){
 auto* menu=new wxMenuBar();auto* file=new wxMenu();
 file->Append(ID_LOAD,"Load 2600 ROM...\tCtrl+O");file->Append(ID_RESET,"Reset");file->AppendSeparator();
 file->Append(wxID_EXIT,"Quit\tCtrl+Q");menu->Append(file,"File");
 auto* config=new wxMenu();config->Append(ID_CONTROLLER,"Controller...");menu->Append(config,"Config");SetMenuBar(menu);
 screen_=new VideoScreen(this,core_);auto* layout=new wxBoxSizer(wxVERTICAL);
 layout->Add(screen_,1,wxEXPAND);SetSizer(layout);SetClientSize(wxSize(960,576));
 Bind(wxEVT_MENU,&MainFrame::onLoad,this,ID_LOAD);Bind(wxEVT_MENU,&MainFrame::onReset,this,ID_RESET);
 Bind(wxEVT_MENU,&MainFrame::onQuit,this,wxID_EXIT);Bind(wxEVT_MENU,&MainFrame::onController,this,ID_CONTROLLER);
 Bind(wxEVT_TIMER,&MainFrame::onTick,this,ID_TIMER);
 Bind(wxEVT_KEY_DOWN,&MainFrame::onKeyDown,this);Bind(wxEVT_KEY_UP,&MainFrame::onKeyUp,this);
 screen_->Bind(wxEVT_KEY_DOWN,&MainFrame::onKeyDown,this);screen_->Bind(wxEVT_KEY_UP,&MainFrame::onKeyUp,this);
 screen_->Bind(wxEVT_KILL_FOCUS,&MainFrame::onLoseFocus,this);
 config_.load();core_.initialize();
 // Non-fatal sound initialization: no audio device should never prevent GUI boot.
 if(SDL_InitSubSystem(SDL_INIT_AUDIO)==0){
    audioInitialized_=true;
    SDL_AudioSpec wanted{};
    // Use a common native device frequency. The Atari PCM core produces a
    // stable 31.4 kHz stream, which must be converted to whatever the
    // host device actually accepted; requesting exact 31.4 kHz can fail.
    wanted.freq=48000;
    wanted.format=AUDIO_S16SYS;wanted.channels=1;wanted.samples=1024;
    SDL_AudioSpec obtained{};
    audioDevice_=SDL_OpenAudioDevice(nullptr,0,&wanted,&obtained,SDL_AUDIO_ALLOW_ANY_CHANGE);
    if(audioDevice_) {
        audioStream_=SDL_NewAudioStream(AUDIO_S16SYS,1,Tia::kAudioSampleRate,
                                       obtained.format,obtained.channels,obtained.freq);
        if(!audioStream_){SDL_CloseAudioDevice(audioDevice_);audioDevice_=0;}
        else SDL_PauseAudioDevice(audioDevice_,0);
    }
 }
 timer_.Start(8);Centre();
 Bind(wxEVT_ACTIVATE,[this](wxActivateEvent& event){if(event.GetActive()&&!dialog_)screen_->SetFocus();event.Skip();});
 screen_->SetFocus();
}
MainFrame::~MainFrame(){
 timer_.Stop();
 if(audioStream_)SDL_FreeAudioStream(audioStream_);
 if(audioDevice_)SDL_CloseAudioDevice(audioDevice_);
 if(audioInitialized_)SDL_QuitSubSystem(SDL_INIT_AUDIO);
 core_.shutdown();
}
void MainFrame::onLoad(wxCommandEvent&) {
 wxFileDialog picker(this,"Select an Atari 2600 ROM",wxEmptyString,wxEmptyString,
  "Atari 2600 ROMs (*.a26;*.bin;*.rom;*.2600;*.zip;*.7z)|*.a26;*.bin;*.rom;*.2600;*.zip;*.7z|Raw ROM (*.a26;*.bin;*.rom;*.2600)|*.a26;*.bin;*.rom;*.2600|Archives (*.zip;*.7z)|*.zip;*.7z|All files (*.*)|*.*",
  wxFD_OPEN|wxFD_FILE_MUST_EXIST);
 // Pause during native file picker, then restore the previous running state.
 const bool wasRunning=core_.state()==Core::State::Running;
 if(wasRunning)core_.pause();
 if(audioDevice_)SDL_ClearQueuedAudio(audioDevice_);
 if(audioStream_)SDL_AudioStreamClear(audioStream_);
 const int choice=picker.ShowModal();
 if(wasRunning)core_.resume();
 if(choice!=wxID_OK)return;
 std::vector<uint8_t> rom;wxString error;
 if(!loadRomFile(picker.GetPath(),rom,error)) {wxMessageBox(error,"ROM loading failed",wxOK|wxICON_ERROR,this);return;}
 std::string reason;
 if(!core_.loadRom(rom,Cartridge::Mapper::None,&reason)) {
   wxMessageBox(wxString::FromUTF8(reason.c_str())+"\nAutomatic detection is conservative; this cartridge may require a mapper override.",
    "Unsupported cartridge",wxOK|wxICON_WARNING,this);return;
 }
 if(audioDevice_)SDL_ClearQueuedAudio(audioDevice_);
 if(audioStream_)SDL_AudioStreamClear(audioStream_);
 pacer_.reset();
 selectedRom_=picker.GetPath();SetTitle("Cipher2600 — "+picker.GetFilename());screen_->Refresh(false);screen_->SetFocus();
}
void MainFrame::onReset(wxCommandEvent&){
 core_.reset();pacer_.reset();if(audioDevice_)SDL_ClearQueuedAudio(audioDevice_);
 if(audioStream_)SDL_AudioStreamClear(audioStream_);
 screen_->Refresh(false);
}
void MainFrame::onQuit(wxCommandEvent&){Close(true);}
void MainFrame::onController(wxCommandEvent&){
 bool wasPaused=core_.state()==Core::State::Paused;
 pacer_.reset();
 core_.pause();if(audioDevice_)SDL_ClearQueuedAudio(audioDevice_);
 if(audioStream_)SDL_AudioStreamClear(audioStream_);inputs_.clearKeyboard();
 {ControllerDialog dialog(this,config_,inputs_);dialog_=&dialog;dialog.ShowModal();dialog_=nullptr;}
 inputs_.clearKeyboard();if(!wasPaused)core_.resume();screen_->SetFocus();
}
void MainFrame::onTick(wxTimerEvent&){
 if(inputs_.ready()){
    SDL_Event event;
    while(SDL_PollEvent(&event)){
       if(inputs_.isDeviceChange(event)){
          inputs_.refreshControllers();if(dialog_)dialog_->updateDeviceStatus();
       }
       if(dialog_)dialog_->handleControllerEvent(event);
    }
 }
 bool pauseNow=inputs_.isPressed(Slot::Pause,config_);
 if(pauseNow&&!pauseHeld_&&!dialog_){
    if(core_.state()==Core::State::Paused)core_.resume();else core_.pause();
    pacer_.reset();if(audioDevice_)SDL_ClearQueuedAudio(audioDevice_);
 if(audioStream_)SDL_AudioStreamClear(audioStream_);
 }
 pauseHeld_=pauseNow;
 if(core_.state()!=Core::State::Running){pacer_.reset();return;}
 const unsigned frames=pacer_.due(FramePacer::Clock::now(),core_.television()==Tia::Television::PAL);
 if(!frames)return;
 core_.setInput(inputs_.sample(config_));
 for(unsigned i=0;i<frames;++i){
    core_.stepFrame();
    auto audio=core_.tiaAudio();
    if(audioDevice_&&audioStream_&&!audio.empty()){
       // SDL converts from the chip's 31.4 kHz mono PCM to host format,
       // including channels and sample-rate conversion. Never pass raw
       // 31.4 kHz bytes to a 48 kHz audio device.
       if(SDL_AudioStreamPut(audioStream_,audio.data(),static_cast<int>(audio.size()*sizeof(int16_t)))==0){
           int ready=SDL_AudioStreamAvailable(audioStream_);
           if(ready>0){
               std::vector<uint8_t> converted(static_cast<size_t>(ready));
               const int got=SDL_AudioStreamGet(audioStream_,converted.data(),ready);
               if(got>0){
                   // Host queue is measured in bytes; cap at 250 ms.
                   const int queueLimit=24000; // approximately 250 ms at 48 kHz/16-bit mono
                   if(SDL_GetQueuedAudioSize(audioDevice_)>static_cast<Uint32>(queueLimit)){
                       SDL_ClearQueuedAudio(audioDevice_);
                       SDL_AudioStreamClear(audioStream_);
                   }
                   SDL_QueueAudio(audioDevice_,converted.data(),static_cast<Uint32>(got));
               }
           }
       }
    }
 }
 screen_->Refresh(false);
}
void MainFrame::onKeyDown(wxKeyEvent& event){inputs_.onKeyDown(event.GetKeyCode());event.Skip();}
void MainFrame::onKeyUp(wxKeyEvent& event){inputs_.onKeyUp(event.GetKeyCode());event.Skip();}
void MainFrame::onLoseFocus(wxFocusEvent& event){inputs_.clearKeyboard();event.Skip();}
}
