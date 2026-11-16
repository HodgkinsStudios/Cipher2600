#include "Cipher2600/RomLoader.hpp"
#include <wx/file.h>
#include <wx/filename.h>
#include <wx/wfstream.h>
#include <wx/zipstrm.h>
#include <memory>
#ifdef CIPHER2600_HAS_LIBARCHIVE
#include <archive.h>
#include <archive_entry.h>
#endif
namespace cipher2600 {
namespace {
constexpr size_t kMaxRom=512*1024;
bool validName(const wxString& name) {
 wxString ext=wxFileName(name).GetExt().Lower();
 return ext=="a26"||ext=="bin"||ext=="rom"||ext=="2600";
}
}
bool loadRomFile(const wxString& file,std::vector<uint8_t>& data,wxString& error) {
 data.clear();wxString ext=wxFileName(file).GetExt().Lower();
 if(ext=="zip") {
     wxFileInputStream input(file);
     if(!input.IsOk()) {error="Cannot open ZIP file";return false;}
     wxZipInputStream zip(input);
     std::unique_ptr<wxZipEntry> entry;
     while((entry.reset(zip.GetNextEntry()),entry)) {
         if(entry->IsDir()||!validName(entry->GetName()))continue;
         if(entry->GetSize()>static_cast<wxFileOffset>(kMaxRom)){error="ROM is too large";return false;}
         uint8_t buffer[4096];
         for(;;) {
             zip.Read(buffer,sizeof(buffer));size_t got=zip.LastRead();
             if(!got)break;
             if(data.size()+got>kMaxRom) {error="Extracted ROM exceeds 512 KiB";return false;}
             data.insert(data.end(),buffer,buffer+got);
         }
         if(!data.empty() && (zip.GetLastError()==wxSTREAM_NO_ERROR || zip.Eof()))return true;
         data.clear();
     }
     error="ZIP contains no readable .a26/.bin/.rom/.2600 entry";
     return false;
 }
#ifdef CIPHER2600_HAS_LIBARCHIVE
 if(ext=="7z") {
     // 7z is optional; libarchive is a cross-platform dependency on Linux/macOS/Windows.
     archive* arc=archive_read_new();
     archive_read_support_filter_all(arc);archive_read_support_format_7zip(arc);
     if(archive_read_open_filename(arc,file.ToUTF8().data(),10240)!=ARCHIVE_OK) {
         error=wxString::FromUTF8(archive_error_string(arc));archive_read_free(arc);return false;
     }
     archive_entry* entry=nullptr;
     bool ok=false;
     while(archive_read_next_header(arc,&entry)==ARCHIVE_OK) {
         wxString name=wxString::FromUTF8(archive_entry_pathname(entry));
         if(!validName(name)||archive_entry_size(entry)>static_cast<la_int64_t>(kMaxRom)) {
             archive_read_data_skip(arc);continue;
         }
         uint8_t buffer[4096];la_ssize_t n;
         while((n=archive_read_data(arc,buffer,sizeof(buffer)))>0) {
             if(data.size()+static_cast<size_t>(n)>kMaxRom) {data.clear();break;}
             data.insert(data.end(),buffer,buffer+n);
         }
         if(n==0&&!data.empty())ok=true;
         break;
     }
     archive_read_free(arc);
     if(ok)return true;
     error="7z archive has no readable ROM or exceeds 512 KiB";return false;
 }
#endif
 if(ext=="7z") {error="7z support requires libarchive development files at build time";return false;}
 if(!validName(file)){error="Expected .a26, .bin, .rom, .2600, .zip or .7z";return false;}
 wxFile raw(file,wxFile::read);
 if(!raw.IsOpened()) {error="Could not open selected ROM";return false;}
 wxFileOffset len=raw.Length();
 if(len<1||len>static_cast<wxFileOffset>(kMaxRom)) {error="ROM exceeds size limit or is empty";return false;}
 data.resize(static_cast<size_t>(len));
 if(raw.Read(data.data(),data.size())!=data.size()) {data.clear();error="Could not read entire ROM";return false;}
 return true;
}
}
