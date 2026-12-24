// sst-plugininfra's version strings, normally generated from git. No date or host: builds must be reproducible.

#include <sst/plugininfra/version_information.h>

namespace sst::plugininfra
{
const char *VersionInformation::git_commit_hash{"eb037a7"};
const char *VersionInformation::git_branch{"main"};
const char *VersionInformation::git_tag{""};
const char *VersionInformation::git_implied_display_version{OBXF_VERSION_STR " (WCLAP)"};
const char *VersionInformation::project_version_major{"1"};
const char *VersionInformation::project_version_minor{"1"};
const char *VersionInformation::project_version_patch{"1"};
const char *VersionInformation::project_version_tweak{"0"};
const char *VersionInformation::project_version{OBXF_VERSION_STR};
const char *VersionInformation::project_version_and_hash{OBXF_VERSION_STR ".eb037a7"};
const char *VersionInformation::project_version_full{OBXF_VERSION_STR ".0"};
const char *VersionInformation::cmake_source_dir{""};
const char *VersionInformation::cmake_binary_dir{""};
const char *VersionInformation::cmake_install_prefix{"/"};
const char *VersionInformation::cmake_compiler_id{"Clang"};
const char *VersionInformation::cmake_compiler_version{__clang_version__};
const char *VersionInformation::cmake_compiler{"wasm"};
const char *VersionInformation::cmake_system_name{"wasm"};
const char *VersionInformation::build_date{""};
const char *VersionInformation::build_year{""};
const char *VersionInformation::build_time{""};
const char *VersionInformation::build_host{""};
} // namespace sst::plugininfra
