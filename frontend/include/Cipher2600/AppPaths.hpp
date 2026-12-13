#pragma once
#include <filesystem>
#include <cstdlib>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <pwd.h>
#include <unistd.h>
namespace cipher2600::paths {
namespace fs=std::filesystem;
// Normal desktop output always uses the user's home directory. XDG_DATA_HOME
// is read only as a potential v0.2 migration source, not as an output override.
inline fs::path root(){
    const char* h=std::getenv("HOME");fs::path home=h?h:"";
    if(!home.is_absolute()){auto* pw=getpwuid(getuid());if(pw&&pw->pw_dir)home=pw->pw_dir;}
    if(!home.is_absolute())throw std::runtime_error("Cannot resolve home directory");
    return home/".local/share/HodgkinsStudios/Cipher2600";
}
// Copy only missing regular files. Never follow symlinks or overwrite an
// existing destination. Legacy data remains in place; completed migration
// is marked so intentionally removed files are not restored on every launch.
inline void initialize(){
    const auto dst=root();fs::create_directories(dst);
    const char* x=std::getenv("XDG_DATA_HOME");if(!x||!fs::path(x).is_absolute())return;
    const auto src=fs::path(x)/"HodgkinsStudios/Cipher2600";
    const auto marker=dst/"config/.v030-xdg-migrated";
    std::error_code ec;
    if(src==dst||!fs::is_directory(src,ec)||fs::equivalent(src,dst,ec)||fs::exists(marker,ec))return;
    bool success=true;
    for(const auto* dir:{"config","Saves","SaveState","Screenshots","Videos","TAS","Cheats"}){
        auto base=src/dir;ec.clear();if(!fs::is_directory(base,ec)||fs::is_symlink(base,ec))continue;
        for(auto it=fs::recursive_directory_iterator(base,ec);!ec&&it!=fs::recursive_directory_iterator();it.increment(ec)){
            if(it->is_symlink(ec)){it.disable_recursion_pending();continue;}
            if(!it->is_regular_file(ec))continue;
            const auto target=dst/dir/it->path().lexically_relative(base);
            fs::create_directories(target.parent_path(),ec);if(ec)break;
            fs::copy_file(it->path(),target,fs::copy_options::skip_existing,ec);if(ec)break;
        }
        if(ec){success=false;std::cerr<<"Legacy data migration incomplete for "<<dir<<": "<<ec.message()<<'\n';}
    }
    if(success){fs::create_directories(marker.parent_path(),ec);if(!ec){std::ofstream f(marker);f<<src.string()<<'\n';if(!f)std::cerr<<"Could not mark legacy migration complete\n";}}
}
}
