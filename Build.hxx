#pragma once

#pragma region INCLUDES_AND_MACROS

#include <algorithm>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <list>
#include <mutex>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

#if defined _WIN32

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#undef UNICODE
#undef _UNICODE

#include <Windows.h>

#elif defined __linux__

#include <linux/limits.h>
#include <sys/param.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>

#else

#error [Platform not supported!]

#endif

#define BS_DEFINE_PROGRAM(FORMULATE_FUNCTION, EXTEND_FUNCTION) \
int main(int argc, char* argv[])                               \
{                                                              \
  BS::ARGUMENT_COUNT = argc;                                   \
  BS::ARGUMENT_ARRAY = argv;                                   \
  BS::FORMULATE = FORMULATE_FUNCTION;                          \
  BS::EXTEND = EXTEND_FUNCTION;                                \
                                                               \
  return BS::Main();                                           \
}

#ifndef BS_MAX_THREAD
#define BS_MAX_THREAD 1
#endif

#pragma endregion

namespace BS
{

struct BinaryModule;
struct SourceModule;

struct Desc;
struct Annex;

class Info;

template<typename T>
using Darr = std::vector<T>;

template<typename T>
using List = std::list<T>;

template<typename T, typename U>
using Umap = std::unordered_map<T, U>;

using Si = signed int;
using Ui = unsigned int;

using Bool = bool;

using Strn = std::string;
using Strv = std::string_view;
using Cstr = const char*;

using Void = void;

using Exst = int;

using Argc = int;
using Arga = char**;

using Fmfn = Void(*)(Desc&);
using Exfn = Void(*)(Annex&);

using Istc = Void(*)();

using Path = std::filesystem::path;

enum PLID : Ui
{
  PLID_WINDOWS = 0,
  PLID_LINUX   = 1
};

enum TCID : Ui
{
  TCID_CLANG = 0,
  TCID_MSVC  = 1,
  TCID_GCC   = 2
};

enum Access : Ui
{
  ACCESS_PUBLIC  = 0,
  ACCESS_PRIVATE = 1
};

enum Config : Ui
{
  CONFIG_DEB = 0,
  CONFIG_REL = 1
};

enum Stage : Ui
{
  STAGE_PRE_ATTACH  = 0,
  STAGE_PRE_DETACH  = 1,
  STAGE_PRE_LAUNCH  = 2,
  STAGE_POST_ATTACH = 3,
  STAGE_POST_DETACH = 4,
  STAGE_POST_LAUNCH = 5
};

enum Hint : Ui
{
  HINT_NORMAL = 0,
  HINT_INFO   = 1,
  HINT_WARN   = 2,
  HINT_ERROR  = 3
};

enum OutputType : Ui
{
  OUTPUT_TYPE_STATIC_LIBRARY = 0,
  OUTPUT_TYPE_SHARED_LIBRARY = 1,
  OUTPUT_TYPE_EXECUTABLE     = 2
};

enum CStandard : Ui
{
  C_STANDARD_DEFAULT = 0,
  C_STANDARD_11      = 1,
  C_STANDARD_17      = 2
};

enum CPPStandard : Ui
{
  CPP_STANDARD_DEFAULT = 0,
  CPP_STANDARD_17      = 1,
  CPP_STANDARD_20      = 2
};

template<typename... A>
inline Void PrintN(Hint hint, Strv message, A&&... arguments);
template<typename... A>
inline Void PrintN(Strv message, A&&... arguments);

template<typename... A>
inline Void PrintL(Hint hint, Strv message, A&&... arguments);
template<typename... A>
inline Void PrintL(Strv message, A&&... arguments);

template<PLID I>
inline constexpr Bool WeOnPLID();

template<TCID I>
inline constexpr Bool WeOnTCID();

inline constexpr Strn GetObjectFileExtension();
inline constexpr Strn GetDependFileExtension();
inline constexpr Strn GetStaticLibraryFileExtension();
inline constexpr Strn GetSharedLibraryFileExtension();
inline constexpr Strn GetExecutableFileExtension();

inline Bool ExecuteChildProcess(Strv command, Strn& output, Exst& code);
inline Bool FindCurrentProgramDirectory(Path& path);
inline Bool FindEnvironmentVariable(Strv name, Strn& value);

inline Void ParseCompilerDiagnosticOutput(
  const Strn& text, Darr<Strn>& infos, Darr<Strn>& warns, Darr<Strn>& errors,
  Darr<Path>* headers
);
inline Void ParseLinkerDiagnosticOutput(
  const Strn& text, Darr<Strn>& infos, Darr<Strn>& warns, Darr<Strn>& errors
);
inline Bool ShouldCompile(Strv source, Strv object, Strv depend, Bool force);
inline Bool ShouldLink(Strv output, const Darr<Strn>& objects, Bool force);
inline Bool HelpCompile(
  Strv command, Darr<Strn>& infos, Darr<Strn>& warns, Darr<Strn>& errors,
  Strv depend
);
inline Bool HelpLink(
  Strv command, Darr<Strn>& infos, Darr<Strn>& warns, Darr<Strn>& errors
);

inline Strn QuoteString(const Strn& string);
inline Strn ConcatStrings(
  const Darr<Strn>& strings, Strv separator, Strv prefix, Bool last_space
);

inline Bool IsPathExists(const Path& checked);
inline Bool IsPathNewer(const Path& checked, const Path& compared);

inline Void Exit(Exst code);

inline Exst Main();

inline Argc ARGUMENT_COUNT{ };
inline Arga ARGUMENT_ARRAY{ };

inline Fmfn FORMULATE{ };
inline Exfn EXTEND{ };

inline Path PROGRAM_PATH{ };

inline const Path BUILD_DIRECTORY{ std::filesystem::absolute(".build") };
inline const Path INT_DIRECTORY{ BUILD_DIRECTORY/"int" };
inline const Path OUT_DIRECTORY{ BUILD_DIRECTORY/"out" };

inline Umap<Config, Strn> CONFIG_STRING{
  { CONFIG_DEB, "deb" }, { CONFIG_REL,  "rel" }
};
inline Umap<Config, Path> CONFIGURED_INT_DIRECTORY{
  { CONFIG_DEB, INT_DIRECTORY/CONFIG_STRING[CONFIG_DEB] },
  { CONFIG_REL, INT_DIRECTORY/CONFIG_STRING[CONFIG_REL] }
};
inline Umap<Config, Path> CONFIGURED_OUT_DIRECTORY{
  { CONFIG_DEB, OUT_DIRECTORY/CONFIG_STRING[CONFIG_DEB] },
  { CONFIG_REL, OUT_DIRECTORY/CONFIG_STRING[CONFIG_REL] }
};

inline constexpr Ui CONFIG_SIZE{ 2 };
inline constexpr Ui ACCESS_SIZE{ 2 };

inline Config STATE_CONFIG{ static_cast<Config>(-1) };

struct BinaryModule
{
  Strn identifier{ };
  Darr<Path> include_paths{ };
  Darr<Path> library_paths{ };
  Darr<Path> pred_targets{ };
};

struct SourceModule
{
  Strn identifier{ };
  Strn output_name{ };
  OutputType output_type{ };
  CStandard c_standard{ };
  CPPStandard cpp_standard{ };
  Darr<Path> source_files{ };
  Umap<Access, Darr<Path>> include_paths{ };
  Umap<Access, Darr<Path>> library_paths{ };
  Umap<Access, Darr<Path>> pred_targets{ };
  struct
  {
    Umap<Access, Darr<Strn>> all{ };
    Umap<Config, Umap<Access, Darr<Strn>>> part{ };
  } definitions{ };
  struct
  {
    Umap<Access, Darr<Strn>> all{ };
    Umap<Config, Umap<Access, Darr<Strn>>> part{ };
  } compiler_flags{ };
  struct
  {
    Umap<Access, Darr<Strn>> all{ };
    Umap<Config, Umap<Access, Darr<Strn>>> part{ };
  } linker_flags{ };
  Darr<BinaryModule*> binary_dependencies{ };
  Darr<SourceModule*> source_dependencies{ };
};

struct Desc
{
  List<BinaryModule> binary_modules{ };
  List<SourceModule> source_modules{ };
};

struct Annex
{
  Umap<Stage, Istc> instructions{ };
};

class Info
{
  public:

  struct CD
  {
    Bool rewritten{ false };
    Strn command{ };
    Strn source{ };
    Strn object{ };
    Strn depend{ };
  };

  struct LD
  {
    Bool rewritten{ false };
    Strn command{ };
    Strn output{ };
    Darr<Strn> objects{ };
  };

  struct Blueprint
  {
    Darr<CD> cds{ };
    Darr<LD> lds{ };
  };

  static inline const Path PATH{ BUILD_DIRECTORY/".build_info" };

  inline Info() = default;

  inline Bool Write()
  {
    std::ofstream file{ PATH, std::ios::binary };

    if (!file.is_open())
    {
      PrintL(HINT_ERROR, "Failed to open info file to write to.");

      return false;
    }

    file.write((char*)&HEADER, sizeof(HEADER));

    for (Ui c = 0; c < CONFIG_SIZE; c++)
    {
      Config config{ static_cast<Config>(c) };

      Ui size{ };

      size = m_blueprints[config].cds.size();

      file.write((char*)&size, sizeof(size));

      for (auto& cd : m_blueprints[config].cds)
      {
        file.write((char*)&cd.rewritten, sizeof(cd.rewritten));

        size = cd.command.size();

        file.write((char*)&size, sizeof(size));
        file.write((char*)cd.command.data(), size);

        size = cd.source.size();

        file.write((char*)&size, sizeof(size));
        file.write((char*)cd.source.data(), size);

        size = cd.object.size();

        file.write((char*)&size, sizeof(size));
        file.write((char*)cd.object.data(), size);

        size = cd.depend.size();

        file.write((char*)&size, sizeof(size));
        file.write((char*)cd.depend.data(), size);
      }

      size = m_blueprints[config].lds.size();

      file.write((char*)&size, sizeof(size));

      for (auto& ld : m_blueprints[config].lds)
      {
        file.write((char*)&ld.rewritten, sizeof(ld.rewritten));

        size = ld.command.size();

        file.write((char*)&size, sizeof(size));
        file.write((char*)ld.command.data(), size);

        size = ld.output.size();

        file.write((char*)&size, sizeof(size));
        file.write((char*)ld.output.data(), size);

        size = ld.objects.size();

        file.write((char*)&size, sizeof(size));

        for (const Strn& object : ld.objects)
        {
          size = object.size();

          file.write((char*)&size, sizeof(size));
          file.write((char*)object.data(), size);
        }
      }
    }

    file.close();

    return true;
  }

  inline Bool Read()
  {
    std::ifstream file{ PATH, std::ios::binary };

    if (!file.is_open())
    {
      PrintL(HINT_ERROR, "Failed to open info file to read from.");

      return false;
    }

    Ui header{ 0 };

    file.read((char*)&header, sizeof(HEADER));

    if (header != HEADER)
    {
      // This would be rare anyway.
      PrintL(HINT_ERROR, "Info file might be corrupted.");

      return false;
    }


    for (Ui c = 0; c < CONFIG_SIZE; c++)
    {
      Config config{ static_cast<Config>(c) };

      Ui cds_size{ 0 };

      file.read((char*)&cds_size, sizeof(cds_size));
      m_blueprints[config].cds.resize(cds_size);

      for (Ui i = 0; i < cds_size; i++)
      {
        auto& cd{ m_blueprints[config].cds[i] };

        file.read((char*)&cd.rewritten, sizeof(cd.rewritten));

        Ui command_size{ 0 };

        file.read((char*)&command_size, sizeof(command_size));
        cd.command.resize(command_size);
        file.read((char*)cd.command.data(), command_size);

        Ui source_size{ 0 };

        file.read((char*)&source_size, sizeof(source_size));
        cd.source.resize(source_size);
        file.read((char*)cd.source.data(), source_size);

        Ui object_size{ 0 };

        file.read((char*)&object_size, sizeof(object_size));
        cd.object.resize(object_size);
        file.read((char*)cd.object.data(), object_size);

        Ui depend_size{ 0 };

        file.read((char*)&depend_size, sizeof(depend_size));
        cd.depend.resize(depend_size);
        file.read((char*)cd.depend.data(), depend_size);
      }

      Ui lds_size{ 0 };

      file.read((char*)&lds_size, sizeof(lds_size));
      m_blueprints[config].lds.resize(lds_size);

      for (Ui  i = 0; i < lds_size; i++)
      {
        auto& ld{ m_blueprints[config].lds[i] };

        file.read((char*)&ld.rewritten, sizeof(ld.rewritten));

        Ui command_size{ 0 };

        file.read((char*)&command_size, sizeof(command_size));
        ld.command.resize(command_size);
        file.read((char*)ld.command.data(), command_size);

        Ui output_size{ 0 };

        file.read((char*)&output_size, sizeof(output_size));
        ld.output.resize(output_size);
        file.read((char*)ld.output.data(), output_size);

        Ui objects_size{ 0 };

        file.read((char*)&objects_size, sizeof(objects_size));
        ld.objects.resize(objects_size);

        for (Ui i = 0; i < objects_size; i++)
        {
          Strn& object{ ld.objects[i] };

          Ui object_size{ 0 };

          file.read((char*)&object_size, sizeof(object_size));
          object.resize(object_size);
          file.read((char*)object.data(), object_size);
        }
      }
    }

    file.close();

    return true;
  }

  inline auto& AcquireBlueprints()
  {
    return m_blueprints;
  }

  private:

  static inline constexpr Ui HEADER{ 0xAFAFB050 };

  Umap<Config, Blueprint> m_blueprints{ };
};

template<typename... A>
inline Void PrintN(Hint hint, Strv message, A&&... arguments)
{
  static std::mutex MUTEX{ };
  std::scoped_lock lock{ MUTEX };

  constexpr Cstr hint_text_table[3]{ "info", "warn", "errr" };

  Strn formatted_message{
    std::vformat(message, std::make_format_args(arguments...))
  };

  if (hint != HINT_NORMAL)
  {
    std::cout << "> " << hint_text_table[hint - 1] << " : " <<
    formatted_message;
  }
  else
  {
    std::cout << formatted_message;
  }
}

template<typename... A>
inline Void PrintN(Strv message, A&&... arguments)
{
  PrintN(HINT_NORMAL, message, std::forward<A>(arguments)...);
}

template<typename... A>
inline Void PrintL(Hint hint, Strv message, A&&... arguments)
{
  static std::mutex MUTEX{ };
  std::scoped_lock lock{ MUTEX };

  constexpr Cstr hint_text_table[3]{ "info", "warn", "errr" };

  Strn formatted_message{
    std::vformat(message, std::make_format_args(arguments...))
  };

  if (hint != HINT_NORMAL)
  {
    std::cout << "> " << hint_text_table[hint - 1] << " : " <<
    formatted_message << "\n";
  }
  else
  {
    std::cout << formatted_message << "\n";
  }
}

template<typename... A>
inline Void PrintL(Strv message, A&&... arguments)
{
  PrintL(HINT_NORMAL, message, std::forward<A>(arguments)...);
}

template<PLID I>
inline constexpr Bool WeOnPLID()
{
  #if defined _WIN32

  if constexpr (I == PLID_WINDOWS)
  {
    return true;
  }

  #elif defined __linux__

  if constexpr (I == PLID_LINUX)
  {
    return true;
  }

  #endif

  return false;
}

template<TCID I>
inline constexpr Bool WeOnTCID()
{
  #if defined __clang__

  if constexpr (I == TCID_CLANG)
  {
    return true;
  }

  #elif defined _MSC_VER

  if constexpr (I == TCID_MSVC)
  {
    return true;
  }

  #elif defined __GNUC__

  if constexpr (I == TCID_GCC)
  {
    return true;
  }

  #endif

  return false;
}

inline constexpr Strn GetObjectFileExtension()
{
  if constexpr (WeOnTCID<TCID_GCC>())
  {
    return ".o";
  }

  if constexpr (WeOnTCID<TCID_MSVC>())
  {
    return ".obj";
  }

  if constexpr (WeOnTCID<TCID_CLANG>())
  {
    #if defined _MSC_VER

    return ".obj";

    #else

    return ".o";

    #endif
  }

  return "";
}

inline constexpr Strn GetDependFileExtension()
{
  if constexpr (WeOnTCID<TCID_GCC>())
  {
    return ".d";
  }

  if constexpr (WeOnTCID<TCID_MSVC>())
  {
    return ".dpd";
  }

  if constexpr (WeOnTCID<TCID_CLANG>())
  {
    #if defined _MSC_VER

    return ".dpd";

    #else

    return ".d";

    #endif
  }

  return "";
}

inline constexpr Strn GetStaticLibraryFileExtension()
{
  if constexpr (WeOnTCID<TCID_GCC>())
  {
    return ".a";
  }

  if constexpr (WeOnTCID<TCID_MSVC>())
  {
    return ".lib";
  }

  if constexpr (WeOnTCID<TCID_CLANG>())
  {
    #if defined _MSC_VER

    return ".lib";

    #else

    return ".a";

    #endif
  }

  return "";
}

inline constexpr Strn GetSharedLibraryFileExtension()
{
  if constexpr (WeOnPLID<PLID_WINDOWS>())
  {
    return ".dll";
  }

  if constexpr (WeOnPLID<PLID_LINUX>())
  {
    return ".so";
  }

  return "";
}

inline constexpr Strn GetExecutableFileExtension()
{
  if constexpr (WeOnPLID<PLID_WINDOWS>())
  {
    return ".exe";
  }

  if constexpr (WeOnPLID<PLID_LINUX>())
  {
    return "";
  }

  return "";
}

inline Bool ExecuteChildProcess(Strv command, Strn& output, Exst& code)
{
  if (command.empty())
  {
    PrintL(HINT_ERROR, "Can't execute empty command.");

    return false;
  }

  #if defined _WIN32

  HANDLE stdout_read{ };
  HANDLE stdout_write{ };
  HANDLE stdin_read{ };
  HANDLE stdin_write{ };

  SECURITY_ATTRIBUTES security_atributes{ };

  security_atributes.nLength = sizeof(SECURITY_ATTRIBUTES);
  security_atributes.bInheritHandle = TRUE;
  security_atributes.lpSecurityDescriptor = NULL;

  CreatePipe(&stdout_read, &stdout_write, &security_atributes, 0);
  SetHandleInformation(stdout_read, HANDLE_FLAG_INHERIT, 0);

  CreatePipe(&stdin_read, &stdin_write, &security_atributes, 0);
  SetHandleInformation(stdin_write, HANDLE_FLAG_INHERIT, 0);

  PROCESS_INFORMATION process_info{ };
  STARTUPINFO startup_info{ };

  ZeroMemory(&process_info, sizeof(PROCESS_INFORMATION));
  ZeroMemory(&startup_info, sizeof(STARTUPINFO));

  startup_info.cb = sizeof(STARTUPINFO);
  startup_info.hStdError = stdout_write;
  startup_info.hStdOutput = stdout_write;
  startup_info.hStdInput = stdin_read;
  startup_info.dwFlags |= STARTF_USESTDHANDLES;

  if (
    CreateProcessA(
      NULL, (TCHAR*)command.data(), NULL, NULL, TRUE, 0, NULL, NULL,
      &startup_info, &process_info
    ) == 0
  )
  {
    PrintL(HINT_ERROR, "Failed to execute command '{}'.", command);

    return false;
  }

  // We only need to read from stdout, close these shits.
  CloseHandle(process_info.hThread);
  CloseHandle(stdout_write);
  CloseHandle(stdin_read);
  CloseHandle(stdin_write);

  DWORD read{ 0 };
  CHAR chunk[4096]{ };
  BOOL status{ };

  // This part of code is taken from an open source project source code, which
  // I still don't understand how it functions honestly, but I think it takes
  // a chunk of text each iteration.
  while (true)
  {
    status = ReadFile(stdout_read, chunk, sizeof(chunk), &read, NULL);

    if (status == 0 || read == 0)
    {
      break;
    }

    output.append(chunk, read);
  }

  // Remove any carriage return.
  output.erase(
    std::remove(output.begin(), output.end(), '\r'), output.end()
  );

  // Close only after read.
  CloseHandle(stdout_read);

  DWORD exit_code{ };

  WaitForSingleObject(process_info.hProcess, INFINITE);
  GetExitCodeProcess(process_info.hProcess, &exit_code);

  code = static_cast<Exst>(exit_code);

  // Close process.
  CloseHandle(process_info.hProcess);

  return true;

  #elif defined __linux__

  // I'm the worst.

  Strn decomposed_command{ command };
  size_t command_size{ decomposed_command.size() };

  // What the fuck?
  for (Ui i = 0; i < command_size; i++)
  {
    if (decomposed_command[i] == ' ')
    {
      decomposed_command[i] = '\0';
    }
    else if (decomposed_command[i] == '"')
    {
      decomposed_command[i] = '\0';
      i = decomposed_command.find('"', i);
      decomposed_command[i] = '\0';
    }
  }

  Darr<char*> arguments{ };

  arguments.push_back(decomposed_command.data());

  // NOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO!!!
  for (Ui i = 0; i < command_size - 1; i++)
  {
    if (
      decomposed_command[i] == '\0' && decomposed_command[i + 1] != '\0'
    )
    {
      arguments.push_back(&decomposed_command[i] + 1);
    }
  }

  arguments.push_back(nullptr);

  int stdins[2]{ };
  int stdouts[2]{ };

  pipe(stdins);
  pipe(stdouts);

  int status[2]{ };

  pipe(status);
  fcntl(status[1], F_SETFD, FD_CLOEXEC);

  constexpr Ui READ_INDEX{ 0 };
  constexpr Ui WRITE_INDEX{ 1 };

  pid_t pid{ fork() };

  if (pid == 0)
  {
    dup2(stdins[READ_INDEX], STDIN_FILENO);
    dup2(stdouts[WRITE_INDEX], STDOUT_FILENO);
    dup2(stdouts[WRITE_INDEX], STDERR_FILENO);

    close(stdins[READ_INDEX]);
    close(stdins[WRITE_INDEX]);
    close(stdouts[READ_INDEX]);
    close(stdouts[WRITE_INDEX]);

    int result{ execvp(arguments[0], arguments.data()) };

    // These only happened when execvp returns, meaning there's failure.

    int error_number{ errno };
    write(status[1], &error_number, sizeof(error_number));

    exit(result);
  }
  else if (pid >= 0)
  {
    close(status[1]);

    int error_number{ 0 };
    ssize_t count{ read(status[0], &error_number, sizeof(error_number)) };

    // This is silly. We don't even use the error number.
    if (count != 0)
    {
      PrintL(HINT_ERROR, "Failed to execute command '{}'.", command);

      return false;
    }

    close(stdins[READ_INDEX]);
    close(stdins[WRITE_INDEX]);
    close(stdouts[WRITE_INDEX]);

    char chunk[256]{ };

    while (true)
    {
      ssize_t count{ read(stdouts[READ_INDEX], chunk, sizeof(chunk)) };

      output.append(chunk, count);

      if (count > 0)
      {
        continue;
      }
      else
      {
        break;
      }
    }

    close(stdouts[READ_INDEX]);

    // Should this be here or above?
    waitpid(pid, &code, 0);

    return true;
  }
  else
  {
    close(stdins[READ_INDEX]);
    close(stdins[WRITE_INDEX]);
    close(stdouts[READ_INDEX]);
    close(stdouts[WRITE_INDEX]);

    return false;
  }

  #endif

  (void)command;
  (void)output;
  (void)code;

  return false;
}

inline Bool FindCurrentProgramDirectory(Path& path)
{
  #if defined _WIN32

  TCHAR buffer[MAX_PATH]{ 0 };
  DWORD bytes{ GetModuleFileNameA(NULL, buffer, MAX_PATH) };

  path.clear();

  if (bytes > 0)
  {
    path.assign(buffer);

    return true;
  }

  return false;

  #elif defined __linux__

  char buffer[PATH_MAX]{ 0 };
  ssize_t bytes{
    MIN(readlink("/proc/self/exe", buffer, PATH_MAX), PATH_MAX - 1)
  };

  path.clear();

  if (bytes > 0)
  {
    path.assign(buffer);

    return true;
  }

  return false;

  #endif

  (void)path;

  return false;
}

inline Bool FindEnvironmentVariable(Strv name, Strn& value)
{
  if (name.empty())
  {
    PrintL(HINT_ERROR, "Can't find empty environment variable.");

    return false;
  }

  #if defined _WIN32

  // Windows or MSVC (I don't know) make getenv insecure or deprecated for some
  // reason.

  TCHAR buffer[MAX_PATH]{ 0 };

  value.clear();

  if (GetEnvironmentVariableA(name.data(), buffer, MAX_PATH) == 0)
  {
    PrintL(HINT_WARN, "Environment variable '{}' not found.", name);

    return false;
  }

  value.assign(buffer);

  return true;

  #else

  const char* buffer{ getenv(name.data()) };

  value.clear();

  if (buffer == nullptr)
  {
    PrintL(HINT_WARN, "Environment variable '{}' not found.", name);

    return false;
  }

  value.assign(buffer);

  return true;

  #endif

  (void)name;
  (void)value;

  return false;
}

inline Void ParseCompilerDiagnosticOutput(
  const Strn& text, Darr<Strn>& infos, Darr<Strn>& warns, Darr<Strn>& errors,
  Darr<Path>* headers
)
{
  static std::mutex MUTEX{ };
  std::scoped_lock lock{ MUTEX };

  if constexpr (WeOnTCID<TCID_MSVC>())
  {
    std::istringstream stream{ text };
    Strn line{ };

    if (text.empty())
    {
      return;
    }

    while (std::getline(stream, line))
    {
      // Fucking Windows.
      std::replace(line.begin(), line.end(), '\\', '/');

      // Bad, bad, bad, bad, bad.
      if (
        (line.find("Note: including file:") != std::string::npos) &&
        (
          line.find(BUILD_DIRECTORY.parent_path().generic_string()) !=
          std::string::npos
        )
      )
      {
        // 21 is size of that "Note:" string.
        Path include{ line.substr(line.find_first_not_of(" ", 21)) };

        if (headers != nullptr)
        {
          headers->push_back(
            std::filesystem::absolute(include).make_preferred()
          );
        }
      }
      else if (line.find(": note") != std::string::npos)
      {
        infos.push_back(line);
      }
      else if (line.find(": warning") != std::string::npos)
      {
        warns.push_back(line);
      }
      else if (
        (line.find(": error") != std::string::npos) ||
        (line.find(": fatal error") != std::string::npos)
      )
      {
        errors.push_back(line);
      }
      else
      {
        continue;
      }
    }
  }
  else
  {
    std::istringstream stream{ text };
    Strn line{ };

    if (text.empty())
    {
      return;
    }

    // CLANG and GCC have same output, this should be okay.

    Ui last_diagnostic{ 0 };

    while (std::getline(stream, line))
    {
      if constexpr (WeOnPLID<PLID_WINDOWS>())
      {
        // Fucking Windows as always.
        std::replace(line.begin(), line.end(), '\\', '/');
      }

      if (
        (line.find(". ") != std::string::npos) &&
        (
          line.find(BUILD_DIRECTORY.parent_path().generic_string()) !=
          std::string::npos
        )
      )
      {
        Path include{ line.substr(line.find_first_not_of(". ")) };

        if (headers != nullptr)
        {
          headers->push_back(
            std::filesystem::absolute(include).make_preferred()
          );
        }
      }
      else if (line.find(": note: ") != std::string::npos)
      {
        infos.push_back(line);

        last_diagnostic = 1;
      }
      else if (line.find(": warning: ") != std::string::npos)
      {
        warns.push_back(line);

        last_diagnostic = 2;
      }
      else if (
        (line.find(": error: ") != std::string::npos) ||
        (line.find(": fatal error: ") != std::string::npos)
      )
      {
        errors.push_back(line);

        last_diagnostic = 3;
      }
      else if (line.find("|") != std::string::npos)
      {
        // What the fuck is this?!?!
        switch (last_diagnostic)
        {
          case 1:
          {
            infos.back().append(Strn("\n") + line);
          }
          break;

          case 2:
          {
            warns.back().append(Strn("\n") + line);
          }
          break;

          case 3:
          {
            errors.back().append(Strn("\n") + line);
          }
          break;

          default:
          break;
        }
      }
      else
      {
        // Nah, I'm a genius.
        continue;
      }
    }
  }
}

inline Void ParseLinkerDiagnosticOutput(
  const Strn& text, Darr<Strn>& infos, Darr<Strn>& warns, Darr<Strn>& errors
)
{
  if (WeOnTCID<TCID_MSVC>())
  {
    ParseCompilerDiagnosticOutput(text, infos, warns, errors, nullptr);

    return;
  }

  std::istringstream stream{ text };
  Strn line{ };

  while (std::getline(stream, line))
  {
    if constexpr (WeOnPLID<PLID_WINDOWS>())
    {
      // Fucking Windows as always.
      std::replace(line.begin(), line.end(), '\\', '/');
    }

    if (line.find(": note: ") != std::string::npos)
    {
      infos.push_back(line);
    }
    else if (line.find(": warning: ") != std::string::npos)
    {
      warns.push_back(line);
    }
    else if (
      (line.find(": error: ") != std::string::npos) ||
      (line.find(": fatal error: ") != std::string::npos)
    )
    {
      errors.push_back(line);
    }
    else if (line.find("undefined reference"))
    {
      errors.push_back(line);
    }
    else
    {
      continue;
    }
  }
}

inline Bool ShouldCompile(Strv source, Strv object, Strv depend, Bool force)
{
  if (!force)
  {
    if (!IsPathExists(object))
    {
      return true;
    }
    else if (IsPathNewer(source, object))
    {
      return true;
    }
    else if (IsPathExists(depend))
    {
      std::ifstream file{ Path(depend) };
      Strn line{ };

      while (std::getline(file, line))
      {
        if (!IsPathExists(line))
        {
          return false;
        }
        else if (IsPathNewer(Path{ line }, object))
        {
          return true;
        }
      }

      file.close();
    }

    return false;
  }

  return true;
}

inline Bool ShouldLink(Strv output, const Darr<Strn>& objects, Bool force)
{
  if (!force)
  {
    if (!IsPathExists(output))
    {
      return true;
    }

    for (const Strn& object : objects)
    {
      if (!IsPathExists(object))
      {
        return false;
      }
      else if (IsPathNewer(object, output))
      {
        return true;
      }
    }

    return false;
  }

  return true;
}

inline Bool HelpCompile(
  Strv command, Darr<Strn>& infos, Darr<Strn>& warns, Darr<Strn>& errors,
  Strv object, Strv depend
)
{
  Strn output{ };
  Exst code{ 1 };

  if (!ExecuteChildProcess(command, output, code))
  {
    return false;
  }

  Darr<Path> headers{ };

  ParseCompilerDiagnosticOutput(output, infos, warns, errors, &headers);

  if (IsPathExists(object))
  {
    std::ofstream file{ Path(depend) };

    for (const Path& header : headers)
    {
      file << header.generic_string() << "\n";
    }

    file.close();

    // Frick this is dangerous.
    if (code != 0)
    {
      return false;
    }

    return true;
  }
  else if (IsPathExists(depend))
  {
    std::filesystem::remove(Path(depend));
  }

  return false;
}

inline Bool HelpLink(
  Strv command, Darr<Strn>& infos, Darr<Strn>& warns, Darr<Strn>& errors
)
{
  Strn output{ };
  Exst code{ 1 };

  if (!ExecuteChildProcess(command, output, code))
  {
    return false;
  }

  ParseLinkerDiagnosticOutput(output, infos, warns, errors);

  // Posibbly inaccurate.
  if (code == 0)
  {
    return true;
  }

  return false;
}

inline Strn QuoteString(const Strn& string)
{
  return Strn("\"") + string + Strn("\"");
}

inline Strn ConcatStrings(
  const Darr<Strn>& strings, Strv separator, Strv prefix, Bool last_space
)
{
  if (strings.empty())
  {
    return "";
  }

  Strn output{ };

  for (Ui i = 0; i < strings.size(); i++)
  {
    output.append(prefix);
    output.append(strings[i]);

    if (i != strings.size() - 1)
    {
      output.append(separator);
    }
  }

  // This is probably wasted outside the context of making things fancy.
  if (last_space)
  {
    output.append(" ");
  }

  return output;
}

inline Bool IsPathExists(const Path& checked)
{
  if (checked.empty())
  {
    PrintL(HINT_ERROR, "Can't check empty path's existence.");

    return false;
  }

  std::error_code error{ };

  Bool result{ std::filesystem::exists(checked, error) };

  if (error)
  {
    PrintL(
      HINT_ERROR, "Failed to check '{}' existence.", checked.generic_string()
    );
  }

  return result;
}

inline Bool IsPathNewer(const Path& checked, const Path& compared)
{
  if (checked.empty() || compared.empty())
  {
    PrintL(HINT_ERROR, "Can't compare empty path(s)' write time.");

    return false;
  }

  std::error_code error{ };

  auto checked_write_time{ std::filesystem::last_write_time(checked, error) };

  if (error)
  {
    PrintL(
      HINT_ERROR, "Failed to get checked file '{}' timestamp.",
      checked.generic_string()
    );

    return false;
  }

  auto compared_write_time{ std::filesystem::last_write_time(compared, error) };

  if (error)
  {
    PrintL(
      HINT_ERROR, "Failed to get compared file '{}' timestamp.",
      compared.generic_string()
    );

    return false;
  }

  return checked_write_time > compared_write_time;
}

inline Void Exit(Exst code)
{
  // Bye - bye!
  PrintL(HINT_INFO, "Terminated by request.");
  std::exit(code);
}

inline Exst Main()
{
  if (!FindCurrentProgramDirectory(PROGRAM_PATH))
  {
    PrintL(HINT_ERROR, "If this message showed up, then You're screwed.");

    return EXIT_FAILURE;
  }

  // I can actually just use the previously found program path and make
  // everything relative to that, but I decided not to.
  if (PROGRAM_PATH.parent_path() != BUILD_DIRECTORY.parent_path())
  {
    PrintL(HINT_ERROR, "Can't run outside working directory.");

    return EXIT_FAILURE;
  }

  Umap<Strn, Darr<Strn>> valid_command_and_options
  {
    { "help", { "banner" } },
    { "attach", { "database" } },
    { "detach", { "everything" } },
    { "launch", { "deb", "rel" } }
  };

  Strn command{ };
  Darr<Strn> options{ };

  if (ARGUMENT_COUNT > 1)
  {
    command = ARGUMENT_ARRAY[1];

    if (
      std::ranges::none_of(
        valid_command_and_options.begin(), valid_command_and_options.end(),
        [&](const auto& element) -> Bool{ return element.first == command; }
      )
    )
    {
      PrintL(HINT_ERROR, "Invalid command '{}'.", command);

      return EXIT_FAILURE;
    }

    if (ARGUMENT_COUNT > 2)
    {
      Bool stupid_user{ false };
      Ui duplicated{ 0 };

      for (Ui i = 2; i < ARGUMENT_COUNT; i++)
      {
        Strn option{ ARGUMENT_ARRAY[i] };

        if (!option.starts_with("--"))
        {
          PrintL(HINT_ERROR, "All options must starts with '--'.");

          stupid_user = true;
        }

        // I think this should be here. So it may display the '--' error first.
        if (valid_command_and_options[command].empty())
        {
          PrintL(HINT_ERROR, "Command '{}' don't accept options.", command);

          return EXIT_FAILURE;
        }

        // This is fine guys.
        option.erase(0, 2);

        if (
          std::ranges::any_of(
            options.begin(), options.end(),
            [&](const auto& element) -> Bool{ return element == option; }
          )
        )
        {
          if (duplicated != 0)
          {
            continue;
          }

          PrintL(HINT_WARN, "There are duplicated option(s).");

          duplicated++;

          continue;
        }

        options.push_back(std::move(option));
      }

      for (const Strn& option : options)
      {
        if (
          !std::ranges::any_of(
            valid_command_and_options[command].begin(),
            valid_command_and_options[command].end(),
            [&](const auto& element) -> Bool{ return element == option; }
          )
        )
        {

          PrintL(
            HINT_ERROR, "Invalid option '{}' for command '{}'.", option, command
          );

          stupid_user = true;
        }
      }

      if (stupid_user)
      {
        return EXIT_FAILURE;
      }
    }
  }
  else
  {
    PrintL("This is the build system used by this project!");
    PrintL("Try '{} help' for more.", PROGRAM_PATH.filename().generic_string());

    return EXIT_SUCCESS;
  }

  Annex annex{ };

  if (EXTEND != nullptr)
  {
    EXTEND(annex);
  }

  if (command == "help")
  {
    for (const Strn& option : options)
    {
      if (option == "banner")
      {
        PrintL(
          "============================================================\n"
          "============================================================\n"
          "====     ======  ====  ===        ===  =========      ======\n"
          "====  ==  =====  ====  ======  ======  =========  ===   ====\n"
          "====  ==  =====  ====  ======  ======  =========  ====  ====\n"
          "====        ===  ====  ======  ======  =========  ====  ====\n"
          "====  ====  ===  ====  ======  ======  =========  ====  ====\n"
          "====  ====  ===  ====  ======  ======  =========  ===   ====\n"
          "====        ===        ===        ===        ===      ======\n"
          "==================== Not an anti CMake. ====================\n"
          "============================================================\n"
        );
      }
    }

    // Hard coded piece of shit.
    PrintL(
      "Usage : {} COMMAND --OPTIONS...                             \n"
      "                                                            \n"
      "Valid commands :                                            \n"
      "                                                            \n"
      "- help : Display this messages.                             \n"
      "                                                            \n"
      "    Valid option(s) :                                       \n"
      "                                                            \n"
      "    - banner : Display cool banner because why not.         \n"
      "                                                            \n"
      "- attach : Attach build system.                             \n"
      "                                                            \n"
      "    Valid option(s) :                                       \n"
      "                                                            \n"
      "    - database : Generate compile_commands.json database.   \n"
      "                                                            \n"
      "- detach : Detach build system.                             \n"
      "                                                            \n"
      "    Valid option(s) :                                       \n"
      "                                                            \n"
      "    - everything : Remove everything in the build directory.\n"
      "                                                            \n"
      "- launch : Start building.                                  \n"
      "                                                            \n"
      "    Valid option(s) :                                       \n"
      "                                                            \n"
      "    - deb : Build in debug compatible mode.                 \n"
      "    - rel : Build in release optimized mode.               ",
      PROGRAM_PATH.filename().generic_string()
    );
  }
  else if (command == "attach")
  {
    if (annex.instructions[STAGE_PRE_ATTACH] != nullptr)
    {
      annex.instructions[STAGE_PRE_ATTACH]();
    }

    Desc desc{ };

    if (FORMULATE == nullptr)
    {
      PrintL(HINT_ERROR, "Not formulated.");

      return EXIT_FAILURE;
    }
    else
    {
      FORMULATE(desc);
    }

    PrintL(HINT_INFO, "File checks has begun.");

    Bool something_not_found{ false };

    for (const BinaryModule& binary_module : desc.binary_modules)
    {
      if (binary_module.identifier.empty())
      {
        PrintL(
          HINT_ERROR,
          "There's anonymous source module without an identifier at {}.",
          (size_t)&binary_module
        );

        something_not_found = true;
      }

      for (const Path& path : binary_module.include_paths)
      {
        if (!IsPathExists(path))
        {
          PrintL(
            HINT_ERROR,
            "Include path '{}' doesn't exist for binary module '{}'.",
            path.generic_string(), binary_module.identifier
          );

          something_not_found = true;
        }
      }

      for (const Path& path : binary_module.library_paths)
      {
        if (!IsPathExists(path))
        {
          PrintL(
            HINT_ERROR,
            "Library path '{}' doesn't exist for binary module '{}'.",
            path.generic_string(), binary_module.identifier
          );

          something_not_found = true;
        }
      }
    }

    for (const SourceModule& source_module : desc.source_modules)
    {
      if (source_module.identifier.empty())
      {
        PrintL(
          HINT_ERROR,
          "There's anonymous source module without an identifier at {}.",
          (size_t)&source_module
        );

        something_not_found = true;
      }

      for (const Path& file : source_module.source_files)
      {
        if (!IsPathExists(file))
        {
          PrintL(
            HINT_ERROR,
            "Source file '{}' doesn't exist for source module '{}'.",
            file.generic_string(), source_module.identifier
          );

          something_not_found = true;
        }
      }

      for (const auto& pair : source_module.include_paths)
      {
        for (const Path& path : pair.second)
        {
          if (!IsPathExists(path))
          {
            PrintL(
              HINT_ERROR,
              "Include path '{}' doesn't exist for source module '{}'.",
              path.generic_string(), source_module.identifier
            );

            something_not_found = true;
          }
        }
      }

      for (const auto& pair : source_module.library_paths)
      {
        for (const Path& path : pair.second)
        {
          if (!IsPathExists(path))
          {
            PrintL(
              HINT_ERROR,
              "Library path '{}' doesn't exist for source module '{}'.",
              path.generic_string(), source_module.identifier
            );

            something_not_found = true;
          }
        }
      }
    }

    if (something_not_found)
    {
      return EXIT_FAILURE;
    }

    std::error_code error{ };

    PrintL(HINT_INFO, "Build files generation has begun.");

    std::filesystem::create_directory(BUILD_DIRECTORY, error);

    if (error)
    {
      PrintL(HINT_ERROR, "Can't create build directory.");

      return EXIT_FAILURE;
    }

    std::filesystem::create_directory(INT_DIRECTORY, error);

    if (error)
    {
      PrintL(HINT_ERROR, "Can't create intermediate directory.");

      return EXIT_FAILURE;
    }

    std::filesystem::create_directory(
      CONFIGURED_INT_DIRECTORY[CONFIG_DEB], error
    );

    if (error)
    {
      PrintL(HINT_ERROR, "Can't create deb config intermediate directory.");

      return EXIT_FAILURE;
    }

    std::filesystem::create_directory(
      CONFIGURED_INT_DIRECTORY[CONFIG_REL], error
    );

    if (error)
    {
      PrintL(HINT_ERROR, "Can't create rel config intermediate directory.");

      return EXIT_FAILURE;
    }

    std::filesystem::create_directory(OUT_DIRECTORY, error);

    if (error)
    {
      PrintL(HINT_ERROR, "Can't create output directory. {}.");

      return EXIT_FAILURE;
    }

    std::filesystem::create_directory(
      CONFIGURED_OUT_DIRECTORY[CONFIG_DEB], error
    );

    if (error)
    {
      PrintL(HINT_ERROR, "Can't create deb config output directory.");

      return EXIT_FAILURE;
    }

    std::filesystem::create_directory(
        CONFIGURED_OUT_DIRECTORY[CONFIG_REL], error
    );

    if (error)
    {
      PrintL(HINT_ERROR, "Can't create rel config output directory. {}.");

      return EXIT_FAILURE;
    }

    Info info{ };

    auto& blueprints{ info.AcquireBlueprints() };

    for (SourceModule& source_module : desc.source_modules)
    {
      Darr<Strn> include_paths{ };
      Darr<Strn> library_paths{ };

      Darr<Path> pred_targets{ };

      Umap<Config, Darr<Strn>> definitions{ };
      Umap<Config, Darr<Strn>> compiler_flags{ };
      Umap<Config, Darr<Strn>> linker_flags{ };

      for (const auto& pair : source_module.include_paths)
      {
        for (const Path& path : pair.second)
        {
          include_paths.push_back(
            QuoteString(std::filesystem::absolute(path).generic_string())
          );
        }
      }

      for (const auto& pair : source_module.library_paths)
      {
        for (const Path& path : pair.second)
        {
          library_paths.push_back(
            QuoteString(std::filesystem::absolute(path).generic_string())
          );
        }
      }

      for (const auto& pair : source_module.pred_targets)
      {
        for (const Path& path : pair.second)
        {
          pred_targets.push_back(path);
        }
      }

      for (Ui c = 0; c < CONFIG_SIZE; c++)
      {
        Config config{ static_cast<Config>(c) };

        for (Ui a = 0; a < ACCESS_SIZE; a++)
        {
          Access access{ static_cast<Access>(a) };

          definitions[config].insert(
            definitions[config].end(),
            source_module.definitions.all[access].begin(),
            source_module.definitions.all[access].end()
          );
          definitions[config].insert(
            definitions[config].end(),
            source_module.definitions.part[config][access].begin(),
            source_module.definitions.part[config][access].end()
          );
        }
      }

      for (Ui c = 0; c < CONFIG_SIZE; c++)
      {
        Config config{ static_cast<Config>(c) };

        for (Ui a = 0; a < ACCESS_SIZE; a++)
        {
          Access access{ static_cast<Access>(a) };

          compiler_flags[config].insert(
            compiler_flags[config].end(),
            source_module.compiler_flags.all[access].begin(),
            source_module.compiler_flags.all[access].end()
          );
          compiler_flags[config].insert(
            compiler_flags[config].end(),
            source_module.compiler_flags.part[config][access].begin(),
            source_module.compiler_flags.part[config][access].end()
          );
        }
      }

      for (Ui c = 0; c < CONFIG_SIZE; c++)
      {
        Config config{ static_cast<Config>(c) };

        for (Ui a = 0; a < ACCESS_SIZE; a++)
        {
          Access access{ static_cast<Access>(a) };

          linker_flags[config].insert(
            linker_flags[config].end(),
            source_module.linker_flags.all[access].begin(),
            source_module.linker_flags.all[access].end()
          );
          linker_flags[config].insert(
            linker_flags[config].end(),
            source_module.linker_flags.part[config][access].begin(),
            source_module.linker_flags.part[config][access].end()
          );
        }
      }

      for (BinaryModule* dependency : source_module.binary_dependencies)
      {
        for (const Path& path : dependency->include_paths)
        {
          include_paths.push_back(
            QuoteString(std::filesystem::absolute(path).generic_string())
          );
        }

        for (const Path& path : dependency->library_paths)
        {
          library_paths.push_back(
            QuoteString(std::filesystem::absolute(path).generic_string())
          );
        }

        for (const Path& path : dependency->pred_targets)
        {
          pred_targets.push_back(path);
        }
      }

      for (SourceModule* dependency : source_module.source_dependencies)
      {
        for (const Path& path : dependency->include_paths[ACCESS_PUBLIC])
        {
          include_paths.push_back(
            QuoteString(std::filesystem::absolute(path).generic_string())
          );
        }

        for (const Path& path : dependency->library_paths[ACCESS_PUBLIC])
        {
          library_paths.push_back(
            QuoteString(std::filesystem::absolute(path).generic_string())
          );
        }

        for (const Path& path : dependency->pred_targets[ACCESS_PUBLIC])
        {
          pred_targets.push_back(path);
        }

        for (Ui c = 0; c < CONFIG_SIZE; c++)
        {
          Config config{ static_cast<Config>(c) };

          definitions[config].insert(
            definitions[config].end(),
            dependency->definitions.all[ACCESS_PUBLIC].begin(),
            dependency->definitions.all[ACCESS_PUBLIC].end()
          );
          definitions[config].insert(
            definitions[config].end(),
            dependency->definitions.part[config][ACCESS_PUBLIC].begin(),
            dependency->definitions.part[config][ACCESS_PUBLIC].end()
          );
        }

        for (Ui c = 0; c < CONFIG_SIZE; c++)
        {
          Config config{ static_cast<Config>(c) };

          compiler_flags[config].insert(
            compiler_flags[config].end(),
            dependency->compiler_flags.all[ACCESS_PUBLIC].begin(),
            dependency->compiler_flags.all[ACCESS_PUBLIC].end()
          );
          compiler_flags[config].insert(
            compiler_flags[config].end(),
            dependency->compiler_flags.part[config][ACCESS_PUBLIC].begin(),
            dependency->compiler_flags.part[config][ACCESS_PUBLIC].end()
          );
        }

        for (Ui c = 0; c < CONFIG_SIZE; c++)
        {
          Config config{ static_cast<Config>(c) };

          linker_flags[config].insert(
            linker_flags[config].end(),
            dependency->linker_flags.all[ACCESS_PUBLIC].begin(),
            dependency->linker_flags.all[ACCESS_PUBLIC].end()
          );
          linker_flags[config].insert(
            linker_flags[config].end(),
            dependency->linker_flags.part[config][ACCESS_PUBLIC].begin(),
            dependency->linker_flags.part[config][ACCESS_PUBLIC].end()
          );
        }
      }

      if constexpr (WeOnTCID<TCID_CLANG>())
      {
        for (Ui c = 0; c < CONFIG_SIZE; c++)
        {
          Config config{ static_cast<Config>(c) };

          Darr<Strn> accumulated_objects(source_module.source_files.size());

          for (Ui i = 0; i < source_module.source_files.size(); i++)
          {
            Strn compiler_name{ };
            Darr<Strn> required_flags{ "H", "c" };
            Darr<Strn> required_definitions{ };

            const Path& source{ source_module.source_files[i] };

            if (source.extension().empty())
            {
              PrintL(
                HINT_WARN,
                "Source file '{}' in source module '{}' has no file extension.",
                source.generic_string(), source_module.identifier
              );

              continue;
            }
            else if (source.extension() == ".c")
            {
              compiler_name = "clang";

              switch (source_module.c_standard)
              {
                case C_STANDARD_11:
                {
                  required_flags.push_back("std=c11");
                }
                break;

                case C_STANDARD_17:
                {
                  required_flags.push_back("std=c17");
                }
                break;

                default:
                break;
              }
            }
            else if (source.extension() == ".cpp")
            {
              compiler_name = "clang++";

              switch (source_module.cpp_standard)
              {
                case CPP_STANDARD_17:
                {
                  required_flags.push_back("std=c++17");
                }
                break;

                case CPP_STANDARD_20:
                {
                  required_flags.push_back("std=c++20");
                }
                break;

                default:
                break;
              }
            }
            else
            {
              PrintL(
                HINT_WARN,
                "Source file '{}' in source module '{}' has unknown file"
                " extension.",
                source.generic_string(), source_module.identifier
              );

              continue;
            }

            switch (config)
            {
              case CONFIG_DEB:
              {
                required_flags.insert(
                  required_flags.end(),
                  { "g", "O0" }
                );

                #if defined _MSC_VER

                required_flags.push_back("fms-runtime-lib=dll_dbg");

                #endif

                required_definitions.insert(
                  required_definitions.end(),
                  { "_DEBUG" }
                );
              }
              break;

              case CONFIG_REL:
              {
                required_flags.insert(
                  required_flags.end(),
                  { "O2" }
                );
                required_definitions.insert(
                  required_definitions.end(),
                  { "NDEBUG" }
                );
              }
              break;
            }

            if (WeOnPLID<PLID_LINUX>())
            {
              required_flags.push_back("fPIC");
            }

            required_flags.insert(
              required_flags.end(),
              compiler_flags[config].begin(),
              compiler_flags[config].end()
            );

            required_definitions.insert(
              required_definitions.end(),
              definitions[config].begin(),
              definitions[config].end()
            );

            Strn object_base_name{
              source_module.identifier + "." + source.generic_string()
            };
            Strn depend_base_name{ object_base_name };

            std::replace(
              object_base_name.begin(), object_base_name.end(), '/', '.'
            );
            std::replace(
              depend_base_name.begin(), depend_base_name.end(), '/', '.'
            );
            object_base_name.append(GetObjectFileExtension());
            depend_base_name.append(GetDependFileExtension());

            auto& cd{ blueprints[config].cds.emplace_back() };

            const Path config_relative{ CONFIGURED_INT_DIRECTORY[config] };

            cd.source = std::filesystem::absolute(source).generic_string();
            cd.object = (config_relative/object_base_name).generic_string();
            cd.depend = (config_relative/depend_base_name).generic_string();

            accumulated_objects[i] = cd.object;

            required_flags.push_back(Strn("o") + QuoteString(cd.object));

            cd.command = std::format(
              "{} {} {}{}{}",
              compiler_name,
              QuoteString(cd.source),
              ConcatStrings(include_paths, " ", "-I", true),
              ConcatStrings(required_definitions, " ", "-D", true),
              ConcatStrings(required_flags, " ", "-", false)
            );
          }

          Strn linker_name{ };
          Darr<Strn> required_flags{ };

          Strn output_base_name{ source_module.output_name };

          auto& ld{ blueprints[config].lds.emplace_back() };

          ld.objects = std::move(accumulated_objects);

          Darr<Strn> direct_targets{ };
          Darr<Strn> indirect_shits{ };

          const Path config_relative{ CONFIGURED_OUT_DIRECTORY[config] };

          for (SourceModule* dependency : source_module.source_dependencies)
          {
            switch (dependency->output_type)
            {
              case OUTPUT_TYPE_STATIC_LIBRARY:
              {
                direct_targets.push_back(
                  QuoteString(
                    (
                      config_relative/dependency->output_name
                    ).replace_extension(
                      GetStaticLibraryFileExtension()
                    ).generic_string()
                  )
                );
              }
              break;

              case OUTPUT_TYPE_SHARED_LIBRARY:
              {
                if (WeOnPLID<PLID_WINDOWS>())
                {
                  direct_targets.push_back(
                    QuoteString(
                      (
                        config_relative/dependency->output_name
                      ).replace_extension(
                        GetStaticLibraryFileExtension()
                      ).generic_string()
                    )
                  );
                }
                else
                {
                  direct_targets.push_back(
                    QuoteString(
                      (
                        config_relative/dependency->output_name
                      ).replace_extension(
                        GetSharedLibraryFileExtension()
                      ).generic_string()
                    )
                  );
                }
              }
              break;

              case OUTPUT_TYPE_EXECUTABLE:
              {
                PrintL(
                  HINT_WARN,
                  "Source module dependency '{}' of source module '{}' isn't"
                  " linkable."
                );
              }
              break;
            }
          }

          if (source_module.output_type != OUTPUT_TYPE_STATIC_LIBRARY)
          {
            for (const Path& target : pred_targets)
            {
              if (target.has_extension())
              {
                direct_targets.push_back(QuoteString(target.generic_string()));
              }
              else
              {
                indirect_shits.push_back(QuoteString(target.generic_string()));
              }
            }
          }

          Darr<Strn> quoted_objects{ };

          quoted_objects.reserve(ld.objects.size());

          for (const Strn& object : ld.objects)
          {
            quoted_objects.push_back(QuoteString(object));
          }

          switch (source_module.output_type)
          {
            case OUTPUT_TYPE_STATIC_LIBRARY:
            {
              output_base_name.append(GetStaticLibraryFileExtension());
              ld.output = (config_relative/output_base_name).generic_string();

              #if defined _MSC_VER

              linker_name = "llvm-lib";

              required_flags.push_back(Strn("OUT:") + QuoteString(ld.output));

              ld.command = std::format(
                "{} {}{}",
                linker_name,
                ConcatStrings(required_flags, " ", "-", true),
                ConcatStrings(quoted_objects, " ", "", false)
              );

              #else

              linker_name = "llvm-ar";

              required_flags.push_back("rcs");
              required_flags.push_back(QuoteString(ld.output));

              ld.command = std::format(
                "{} {}{}",
                linker_name,
                ConcatStrings(required_flags, " ", "", true),
                ConcatStrings(quoted_objects, " ", "", false)
              );

              #endif
            }
            break;

            case OUTPUT_TYPE_SHARED_LIBRARY:
            {
              output_base_name.append(GetSharedLibraryFileExtension());
              ld.output = (config_relative/output_base_name).generic_string();

              if (
                std::ranges::any_of(
                  blueprints[config].cds.begin(), blueprints[config].cds.end(),
                  [](const auto& element) -> Bool{
                    return Path(element.source).extension() == ".cpp";
                  }
                )
              )
              {
                linker_name = "clang++";
              }
              else
              {
                linker_name = "clang";
              }

              if (config == CONFIG_DEB)
              {
                required_flags.push_back("g");
              }

              required_flags.push_back("shared");
              required_flags.push_back(Strn("o") + QuoteString(ld.output));

              ld.command = std::format(
                "{} {}{}{}{}{}",
                linker_name,
                ConcatStrings(quoted_objects, " ", "", true),
                ConcatStrings(direct_targets, " ", "", true),
                ConcatStrings(library_paths, " ", "-L", true),
                ConcatStrings(indirect_shits, " ", "-l", true),
                ConcatStrings(required_flags, " ", "-", false)
              );
            }
            break;

            case OUTPUT_TYPE_EXECUTABLE:
            {
              output_base_name.append(GetExecutableFileExtension());
              ld.output = (config_relative/output_base_name).generic_string();

              if (
                std::ranges::any_of(
                  blueprints[config].cds.begin(), blueprints[config].cds.end(),
                  [](const auto& element) -> Bool{
                    return Path(element.source).extension() == ".cpp";
                  }
                )
              )
              {
                linker_name = "clang++";
              }
              else
              {
                linker_name = "clang";
              }

              if (config == CONFIG_DEB)
              {
                required_flags.push_back("g");
              }

              required_flags.push_back(Strn("o") + QuoteString(ld.output));

              ld.command = std::format(
                "{} {}{}{}{}{}",
                linker_name,
                ConcatStrings(library_paths, " ", "-L", true),
                ConcatStrings(indirect_shits, " ", "-l", true),
                ConcatStrings(required_flags, " ", "-", true),
                ConcatStrings(quoted_objects, " ", "", true),
                ConcatStrings(direct_targets, " ", "", false)
              );
            }
            break;
          }
        }
      }

      if constexpr (WeOnTCID<TCID_MSVC>())
      {
        for (Ui c = 0; c < CONFIG_SIZE; c++)
        {
          Config config{ static_cast<Config>(c) };

          Darr<Strn> accumulated_objects(source_module.source_files.size());

          for (Ui i = 0; i < source_module.source_files.size(); i++)
          {
            Strn compiler_name{ };
            Darr<Strn> required_flags{ "nologo", "EHsc", "c", "showIncludes" };
            Darr<Strn> required_definitions{ };

            const Path& source{ source_module.source_files[i] };

            if (source.extension().empty())
            {
              PrintL(
                HINT_WARN,
                "Source file '{}' in source module '{}' has no file extension.",
                source.generic_string(), source_module.identifier
              );

              continue;
            }
            else if (source.extension() == ".c")
            {
              compiler_name = "cl";

              switch (source_module.c_standard)
              {
                case C_STANDARD_11:
                {
                  required_flags.push_back("std:c11");
                }
                break;

                case C_STANDARD_17:
                {
                  required_flags.push_back("std:c17");
                }
                break;

                default:
                break;
              }
            }
            else if (source.extension() == ".cpp")
            {
              compiler_name = "cl";

              switch (source_module.cpp_standard)
              {
                case CPP_STANDARD_17:
                {
                  required_flags.push_back("std:c++17");
                }
                break;

                case CPP_STANDARD_20:
                {
                  required_flags.push_back("std:c++20");
                }
                break;

                default:
                break;
              }
            }
            else
            {
              PrintL(
                HINT_WARN,
                "Source file '{}' in source module '{}' has unknown file"
                " extension.",
                source.generic_string(), source_module.identifier
              );

              continue;
            }

            switch (config)
            {
              case CONFIG_DEB:
              {
                required_flags.insert(
                  required_flags.end(),
                  { "Zi", "OD", "MDd", "FS" }
                );

                required_definitions.insert(
                  required_definitions.end(),
                  { "_DEBUG" }
                );
              }
              break;

              case CONFIG_REL:
              {
                required_flags.insert(
                  required_flags.end(),
                  { "O2" }
                );
                required_definitions.insert(
                  required_definitions.end(),
                  { "NDEBUG" }
                );
              }
              break;
            }

            required_flags.insert(
              required_flags.end(),
              compiler_flags[config].begin(),
              compiler_flags[config].end()
            );

            required_definitions.insert(
              required_definitions.end(),
              definitions[config].begin(),
              definitions[config].end()
            );

            Strn object_base_name{
              source_module.identifier + "." + source.generic_string()
            };
            Strn depend_base_name{ object_base_name };

            std::replace(
              object_base_name.begin(), object_base_name.end(), '/', '.'
            );
            std::replace(
              depend_base_name.begin(), depend_base_name.end(), '/', '.'
            );
            object_base_name.append(GetObjectFileExtension());
            depend_base_name.append(GetDependFileExtension());

            auto& cd{ blueprints[config].cds.emplace_back() };

            const Path config_relative{ CONFIGURED_INT_DIRECTORY[config] };

            cd.source = std::filesystem::absolute(source).generic_string();
            cd.object = (config_relative/object_base_name).generic_string();
            cd.depend = (config_relative/depend_base_name).generic_string();

            accumulated_objects[i] = cd.object;

            required_flags.push_back(Strn("Fo") + QuoteString(cd.object));
            required_flags.push_back(
              Strn("Fd") + QuoteString((config_relative/"").generic_string())
            );


            cd.command = std::format(
              "{} {} {}{}{}",
              compiler_name,
              QuoteString(cd.source),
              ConcatStrings(include_paths, " ", "/I", true),
              ConcatStrings(required_definitions, " ", "/D", true),
              ConcatStrings(required_flags, " ", "/", false)
            );
          }

          Strn linker_name{ };
          Darr<Strn> required_flags{ };

          Strn output_base_name{ source_module.output_name };

          auto& ld{ blueprints[config].lds.emplace_back() };

          ld.objects = std::move(accumulated_objects);

          Darr<Strn> direct_targets{ };
          Darr<Strn> indirect_shits{ };

          const Path config_relative{ CONFIGURED_OUT_DIRECTORY[config] };

          for (SourceModule* dependency : source_module.source_dependencies)
          {
            switch (dependency->output_type)
            {
              case OUTPUT_TYPE_STATIC_LIBRARY:
              {
                direct_targets.push_back(
                  QuoteString(
                    (
                      config_relative/dependency->output_name
                    ).replace_extension(
                      GetStaticLibraryFileExtension()
                    ).generic_string()
                  )
                );
              }
              break;

              case OUTPUT_TYPE_SHARED_LIBRARY:
              {
                direct_targets.push_back(
                  QuoteString(
                    (
                      config_relative/dependency->output_name
                    ).replace_extension(
                      GetStaticLibraryFileExtension()
                    ).generic_string()
                  )
                );
              }
              break;

              case OUTPUT_TYPE_EXECUTABLE:
              {
                PrintL(
                  HINT_WARN,
                  "Source module dependency '{}' of source module '{}' isn't"
                  " linkable."
                );
              }
              break;
            }
          }

          if (source_module.output_type != OUTPUT_TYPE_STATIC_LIBRARY)
          {
            for (const Path& target : pred_targets)
            {
              if (target.has_extension())
              {
                direct_targets.push_back(QuoteString(target.generic_string()));
              }
              else
              {
                direct_targets.push_back(QuoteString(
                Path(target).replace_extension(
                  GetStaticLibraryFileExtension()
                ).generic_string()));
              }
            }
          }

          Darr<Strn> quoted_objects{ };

          quoted_objects.reserve(ld.objects.size());

          for (const Strn& object : ld.objects)
          {
            quoted_objects.push_back(QuoteString(object));
          }

          switch (source_module.output_type)
          {
            case OUTPUT_TYPE_STATIC_LIBRARY:
            {
              output_base_name.append(GetStaticLibraryFileExtension());
              ld.output = (config_relative/output_base_name).generic_string();

              linker_name = "lib";

              required_flags.push_back(Strn("OUT:") + QuoteString(ld.output));

              ld.command = std::format(
                "{} {}{}",
                linker_name,
                ConcatStrings(required_flags, " ", "/", true),
                ConcatStrings(quoted_objects, " ", "", false)
              );
            }
            break;

            case OUTPUT_TYPE_SHARED_LIBRARY:
            {
              output_base_name.append(GetSharedLibraryFileExtension());
              ld.output = (config_relative/output_base_name).generic_string();

              linker_name = "link";

              if (config == CONFIG_DEB)
              {
                required_flags.push_back("DEBUG");
              }

              required_flags.push_back("DLL");
              required_flags.push_back(Strn("OUT:") + QuoteString(ld.output));

              ld.command = std::format(
                "{} {}{}{}{}",
                linker_name,
                ConcatStrings(quoted_objects, " ", "", true),
                ConcatStrings(direct_targets, " ", "", true),
                ConcatStrings(library_paths, " ", "/LIBPATH:", true),
                ConcatStrings(required_flags, " ", "/", false)
              );
            }
            break;

            case OUTPUT_TYPE_EXECUTABLE:
            {
              output_base_name.append(GetExecutableFileExtension());
              ld.output = (config_relative/output_base_name).generic_string();

              linker_name = "link";

              if (config == CONFIG_DEB)
              {
                required_flags.push_back("DEBUG");
              }

              required_flags.push_back(Strn("OUT:") + QuoteString(ld.output));

              ld.command = std::format(
                "{} {}{}{}{}",
                linker_name,
                ConcatStrings(quoted_objects, " ", "", true),
                ConcatStrings(direct_targets, " ", "", true),
                ConcatStrings(library_paths, " ", "/LIBPATH:", true),
                ConcatStrings(required_flags, " ", "/", false)
              );
            }
            break;
          }
        }
      }

      if constexpr (WeOnTCID<TCID_GCC>())
      {
        for (Ui c = 0; c < CONFIG_SIZE; c++)
        {
          Config config{ static_cast<Config>(c) };

          Darr<Strn> accumulated_objects(source_module.source_files.size());

          for (Ui i = 0; i < source_module.source_files.size(); i++)
          {
            Strn compiler_name{ };
            Darr<Strn> required_flags{ "H", "c" };
            Darr<Strn> required_definitions{ };

            const Path& source{ source_module.source_files[i] };

            if (source.extension().empty())
            {
              PrintL(
                HINT_WARN,
                "Source file '{}' in source module '{}' has no file extension.",
                source.generic_string(), source_module.identifier
              );

              continue;
            }
            else if (source.extension() == ".c")
            {
              compiler_name = "gcc";

              switch (source_module.c_standard)
              {
                case C_STANDARD_11:
                {
                  required_flags.push_back("std=c11");
                }
                break;

                case C_STANDARD_17:
                {
                  required_flags.push_back("std=c17");
                }
                break;

                default:
                break;
              }
            }
            else if (source.extension() == ".cpp")
            {
              compiler_name = "g++";

              switch (source_module.cpp_standard)
              {
                case CPP_STANDARD_17:
                {
                  required_flags.push_back("std=c++17");
                }
                break;

                case CPP_STANDARD_20:
                {
                  required_flags.push_back("std=c++20");
                }
                break;

                default:
                break;
              }
            }
            else
            {
              PrintL(
                HINT_WARN,
                "Source file '{}' in source module '{}' has unknown file"
                " extension.",
                source.generic_string(), source_module.identifier
              );

              continue;
            }

            switch (config)
            {
              case CONFIG_DEB:
              {
                required_flags.insert(
                  required_flags.end(),
                  { "g", "O0" }
                );

                required_definitions.insert(
                  required_definitions.end(),
                  { "_DEBUG" }
                );
              }
              break;

              case CONFIG_REL:
              {
                required_flags.insert(
                  required_flags.end(),
                  { "O2" }
                );
                required_definitions.insert(
                  required_definitions.end(),
                  { "NDEBUG" }
                );
              }
              break;
            }

            if (WeOnPLID<PLID_LINUX>())
            {
              required_flags.push_back("fPIC");
            }

            required_flags.insert(
              required_flags.end(),
              compiler_flags[config].begin(),
              compiler_flags[config].end()
            );

            required_definitions.insert(
              required_definitions.end(),
              definitions[config].begin(),
              definitions[config].end()
            );

            Strn object_base_name{
              source_module.identifier + "." + source.generic_string()
            };
            Strn depend_base_name{ object_base_name };

            std::replace(
              object_base_name.begin(), object_base_name.end(), '/', '.'
            );
            std::replace(
              depend_base_name.begin(), depend_base_name.end(), '/', '.'
            );
            object_base_name.append(GetObjectFileExtension());
            depend_base_name.append(GetDependFileExtension());

            auto& cd{ blueprints[config].cds.emplace_back() };

            const Path config_relative{ CONFIGURED_INT_DIRECTORY[config] };

            cd.source = std::filesystem::absolute(source).generic_string();
            cd.object = (config_relative/object_base_name).generic_string();
            cd.depend = (config_relative/depend_base_name).generic_string();

            accumulated_objects[i] = cd.object;

            required_flags.push_back(Strn("o") + QuoteString(cd.object));

            cd.command = std::format(
              "{} {} {}{}{}",
              compiler_name,
              QuoteString(cd.source),
              ConcatStrings(include_paths, " ", "-I", true),
              ConcatStrings(required_definitions, " ", "-D", true),
              ConcatStrings(required_flags, " ", "-", false)
            );
          }

          Strn linker_name{ };
          Darr<Strn> required_flags{ };

          Strn output_base_name{ source_module.output_name };

          auto& ld{ blueprints[config].lds.emplace_back() };

          ld.objects = std::move(accumulated_objects);

          Darr<Strn> direct_targets{ };
          Darr<Strn> indirect_shits{ };

          const Path config_relative{ CONFIGURED_OUT_DIRECTORY[config] };

          for (SourceModule* dependency : source_module.source_dependencies)
          {
            switch (dependency->output_type)
            {
              case OUTPUT_TYPE_STATIC_LIBRARY:
              {
                direct_targets.push_back(
                  QuoteString(
                    (
                      config_relative/dependency->output_name
                    ).replace_extension(
                      GetStaticLibraryFileExtension()
                    ).generic_string()
                  )
                );
              }
              break;

              case OUTPUT_TYPE_SHARED_LIBRARY:
              {
                direct_targets.push_back(
                  QuoteString(
                    (
                      config_relative/dependency->output_name
                    ).replace_extension(
                      GetSharedLibraryFileExtension()
                    ).generic_string()
                  )
                );
              }
              break;

              case OUTPUT_TYPE_EXECUTABLE:
              {
                PrintL(
                  HINT_WARN,
                  "Source module dependency '{}' of source module '{}' isn't"
                  " linkable."
                );
              }
              break;
            }
          }

          if (source_module.output_type != OUTPUT_TYPE_STATIC_LIBRARY)
          {
            for (const Path& target : pred_targets)
            {
              if (target.has_extension())
              {
                direct_targets.push_back(QuoteString(target.generic_string()));
              }
              else
              {
                indirect_shits.push_back(QuoteString(target.generic_string()));
              }
            }
          }

          Darr<Strn> quoted_objects{ };

          quoted_objects.reserve(ld.objects.size());

          for (const Strn& object : ld.objects)
          {
            quoted_objects.push_back(QuoteString(object));
          }

          switch (source_module.output_type)
          {
            case OUTPUT_TYPE_STATIC_LIBRARY:
            {
              output_base_name.append(GetStaticLibraryFileExtension());
              ld.output = (config_relative/output_base_name).generic_string();

              linker_name = "ar";

              required_flags.push_back("rcs");
              required_flags.push_back(QuoteString(ld.output));

              ld.command = std::format(
                "{} {}{}",
                linker_name,
                ConcatStrings(required_flags, " ", "", true),
                ConcatStrings(quoted_objects, " ", "", false)
              );
            }
            break;

            case OUTPUT_TYPE_SHARED_LIBRARY:
            {
              output_base_name.append(GetSharedLibraryFileExtension());
              ld.output = (config_relative/output_base_name).generic_string();

              // CLANG does work with only clang, but this guy refuse.
              if (
                std::ranges::any_of(
                  blueprints[config].cds.begin(), blueprints[config].cds.end(),
                  [](const auto& element) -> Bool{
                    return Path(element.source).extension() == ".cpp";
                  }
                )
              )
              {
                linker_name = "g++";
              }
              else
              {
                linker_name = "gcc";
              }

              if (config == CONFIG_DEB)
              {
                required_flags.push_back("g");
              }

              required_flags.push_back("shared");
              required_flags.push_back(Strn("o") + QuoteString(ld.output));

              ld.command = std::format(
                "{} {}{}{}{}{}",
                linker_name,
                ConcatStrings(quoted_objects, " ", "", true),
                ConcatStrings(direct_targets, " ", "", true),
                ConcatStrings(library_paths, " ", "-L", true),
                ConcatStrings(indirect_shits, " ", "-l", true),
                ConcatStrings(required_flags, " ", "-", false)
              );
            }
            break;

            case OUTPUT_TYPE_EXECUTABLE:
            {
              output_base_name.append(GetExecutableFileExtension());
              ld.output = (config_relative/output_base_name).generic_string();

              if (
                std::ranges::any_of(
                  blueprints[config].cds.begin(), blueprints[config].cds.end(),
                  [](const auto& element) -> Bool{
                    return Path(element.source).extension() == ".cpp";
                  }
                )
              )
              {
                linker_name = "g++";
              }
              else
              {
                linker_name = "gcc";
              }

              if (config == CONFIG_DEB)
              {
                required_flags.push_back("g");
              }

              required_flags.push_back(Strn("o") + QuoteString(ld.output));

              ld.command = std::format(
                "{} {}{}{}{}{}",
                linker_name,
                ConcatStrings(library_paths, " ", "-L", true),
                ConcatStrings(indirect_shits, " ", "-l", true),
                ConcatStrings(required_flags, " ", "-", true),
                ConcatStrings(quoted_objects, " ", "", true),
                ConcatStrings(direct_targets, " ", "", false)
              );
            }
            break;
          }
        }
      }
    }

    if (IsPathExists(Info::PATH))
    {
      PrintL(HINT_INFO, "Previous info file will be updated.");

      Info old_info{ };

      old_info.Read();

      auto& old_blueprints{ old_info.AcquireBlueprints() };

      for (Ui c = 0; c < CONFIG_SIZE; c++)
      {
        Config config{ static_cast<Config>(c) };

        auto& new_cds{ blueprints[config].cds };
        auto& old_cds{ old_blueprints[config].cds };

        auto& new_lds{ blueprints[config].lds };
        auto& old_lds{ old_blueprints[config].lds };

        for (auto& cd : new_cds)
        {
          if (
            std::ranges::none_of(
              old_cds.begin(), old_cds.end(),
              [&cd](const auto& element) -> Bool{
                return cd.command == element.command;
              }
            )
          )
          {
            cd.rewritten = true;
          }
        }

        for (auto& ld : new_lds)
        {
          if (
            std::ranges::none_of(
              old_lds.begin(), old_lds.end(),
              [&ld](const auto& element) -> Bool{
                return ld.command == element.command;
              }
            )
          )
          {
            ld.rewritten = true;
          }
        }
      }
    }

    info.Write();

    for (const Strn& option : options)
    {
      if (option == "database")
      {
        std::ofstream database{ BUILD_DIRECTORY/"compile_commands.json" };

        if (!database.is_open())
        {
          PrintL(HINT_ERROR, "Failed to open database file to write to.");
        }

        auto fix_quotation{
          [](const Strn& string) -> Strn{
            Strn fixed_string{ string };
            auto start{ 0 };

            while((start = fixed_string.find("\"", start)) != std::string::npos)
            {
              fixed_string.replace(start, 1, "\\\"");
              start += 2;
            }

            return fixed_string;
          }
        };

        database << "[" << std::endl;

        for (Ui i = 0; i < CONFIG_SIZE; i++)
        {
          Config config{ static_cast<Config>(i) };
          auto& blueprint{ blueprints[config] };

          // This is definitely how you supposed to write JSON, this is one way
          // ticket. Might be okay for now.

          Ui count{ 0 };

          for (const auto& cd : blueprint.cds)
          {
            count++;

            database << "{";

            database << std::endl;
            database << "\"directory\": " <<
            "\"" << fix_quotation(BUILD_DIRECTORY.generic_string()) << "\"";
            database << "," << std::endl;
            database << "\"command\": " <<
            "\"" << fix_quotation(cd.command) << "\"";
            database << "," << std::endl;
            database << "\"file\": " <<
            "\"" << fix_quotation(cd.source) << "\"";
            database << "," << std::endl;
            database << "\"output\": " <<
            "\"" << fix_quotation(cd.object) << "\"";
            database << std::endl;

            database << "}";

            if (count != blueprint.cds.size())
            {
              database << ",";
            }

            database << std::endl;
          }
        }

        database << "]" << std::endl;

        database.close();
      }
    }

    if (annex.instructions[STAGE_POST_ATTACH] != nullptr)
    {
      annex.instructions[STAGE_POST_ATTACH]();
    }

    PrintL(HINT_INFO, "Attachment completed.");
  }
  else if (command == "detach")
  {
    if (annex.instructions[STAGE_PRE_DETACH] != nullptr)
    {
      annex.instructions[STAGE_PRE_DETACH]();
    }

    if (IsPathExists(BUILD_DIRECTORY))
    {
      PrintL(HINT_INFO, "Build files deletion has begun.");

      std::error_code error{ };

      for (Ui c = 0; c < CONFIG_SIZE; c++)
      {
        Config config{ static_cast<Config>(c) };

        for (
          const Path& entry : std::filesystem::directory_iterator(
            CONFIGURED_INT_DIRECTORY[config]
          )
        )
        {
          std::filesystem::remove_all(entry, error);

          if (error)
          {
            PrintL(HINT_ERROR, "Can't delete '{}'.", entry.generic_string());

            return EXIT_FAILURE;
          }
        }

        for (
          const Path& entry : std::filesystem::directory_iterator(
            CONFIGURED_OUT_DIRECTORY[config]
          )
        )
        {
          std::filesystem::remove_all(entry, error);

          if (error)
          {
            PrintL(
              HINT_ERROR, "Can't delete '{}'.", entry.generic_string()
            );

            return EXIT_FAILURE;
          }
        }
      }

      for (const Strn& option : options)
      {
        if (option == "everything")
        {
          std::filesystem::remove_all(BUILD_DIRECTORY, error);

          if (error)
          {
            PrintL(
              HINT_ERROR, "Can't delete '{}'.", BUILD_DIRECTORY.generic_string()
            );

            return EXIT_FAILURE;
          }
        }
      }
    }
    else
    {
      PrintL(HINT_INFO, "Nothing to be detached.");

      return EXIT_SUCCESS;
    }

    if (annex.instructions[STAGE_POST_DETACH] != nullptr)
    {
      annex.instructions[STAGE_POST_DETACH]();
    }

    PrintL(HINT_INFO, "Detachment completed.");
  }
  else if (command == "launch")
  {
    if (!IsPathExists(BUILD_DIRECTORY))
    {
      PrintL(HINT_ERROR, "Build directory doesn't exist.");

      return EXIT_FAILURE;
    }

    if (
      std::ranges::none_of(options.begin(), options.end(),
        [](const auto& element) -> Bool{
          return element == "deb" || element == "rel";
        }
      )
    )
    {
      PrintL(HINT_ERROR, "No config specified.");

      return EXIT_FAILURE;
    }

    if (
      std::ranges::all_of(Darr<Strn>{ "deb", "rel" },
        [&](const auto& element) -> Bool{
          return std::find(
            options.begin(), options.end(), element
          ) != options.end();
        }
      )
    )
    {
      PrintL(HINT_ERROR, "Multiple config specified.");

      return EXIT_FAILURE;
    }

    Config config{ };

    for (Strn& option : options)
    {
      if (option == "deb")
      {
        config = CONFIG_DEB;
      }

      if (option == "rel")
      {
        config = CONFIG_REL;
      }
    }

    if (IsPathNewer(PROGRAM_PATH, Info::PATH))
    {
      PrintL(HINT_INFO, "Program is updated while info file is older.");

      Strn output{ };
      Exst code{ 1 };

      PrintL(HINT_INFO, "Info file will be rewritten.");

      // I mean we can just call attach if it's a function, or using jump hack
      // or something like that, but I'm too lazy, and I haven't sleep yet, so
      // this is what we got.
      ExecuteChildProcess(
        std::format("{} attach", PROGRAM_PATH.generic_string()), output, code
      );

      if (code != EXIT_SUCCESS)
      {
        PrintL(HINT_ERROR, "Failed to rewrite info file.");

        std::istringstream stream{ output };
        Strn line{ };

        while (std::getline(stream, line))
        {
          if (line.find("> errr :") != std::string::npos)
          {
            PrintL("{}", line);
          }
        }

        return EXIT_FAILURE;
      }
    }

    Info info{ };

    info.Read();

    auto& blueprints{ info.AcquireBlueprints() };

    PrintL(
      HINT_INFO, "Build has begun, configuration is '{}'.",
      config == CONFIG_DEB ? "deb" : "rel"
    );

    STATE_CONFIG = config;

    if (annex.instructions[STAGE_PRE_LAUNCH] != nullptr)
    {
      annex.instructions[STAGE_PRE_LAUNCH]();
    }

    Darr<const Strn*> uncompiled_objects{ };

    auto add_uncompiled_object{
      [&uncompiled_objects](const Strn* object) -> Void
      {
        static std::mutex MUTEX{ };
        std::scoped_lock lock{ };

        uncompiled_objects.push_back(object);
      }
    };

    Darr<Info::CD*> cds{ };

    for (auto& cd : blueprints[config].cds)
    {
      if (ShouldCompile(cd.source, cd.object, cd.depend, cd.rewritten))
      {
        cds.push_back(&cd);
      }
    }

    if (cds.empty())
    {
      PrintL(HINT_INFO, "Nothing to be compiled.");
    }
    else
    {
      Ui remaining{ static_cast<Ui>(cds.size()) };
      Ui index{ 0 };

      while (remaining > 0)
      {
        Darr<std::thread> compile_threads{ };

        // I can't verify if this is okay. Seems to be okay tho.
        for (Ui a = 0; a < std::min<Ui>(remaining, BS_MAX_THREAD); a++)
        {
          auto& cd{ cds[index] };

          compile_threads.emplace_back(
            [&]{
              Darr<Strn> compiler_infos{ };
              Darr<Strn> compiler_warns{ };
              Darr<Strn> compiler_errors{ };

              if (
                !HelpCompile(
                  cd->command, compiler_infos, compiler_warns, compiler_errors,
                  cd->object, cd->depend
                )
              )
              {
                PrintL(HINT_ERROR, "Failed to compile '{}'.", cd->source);
                add_uncompiled_object(&cd->object);
              }

              if (!compiler_errors.empty())
              {
                PrintL(
                  HINT_ERROR, "Compier produced error(s) for '{}' :\n{}",
                  cd->source, ConcatStrings(compiler_errors, "\n", "", false)
                );
              }

              if (!compiler_warns.empty())
              {
                PrintL(
                  HINT_WARN, "Compier produced warn(s) for '{}' :\n{}",
                  cd->source, ConcatStrings(compiler_warns, "\n", "", false)
                );
              }

              if (!compiler_infos.empty())
              {
                PrintL(
                  HINT_INFO, "Compier produced info(s) for '{}' :\n{}",
                  cd->source, ConcatStrings(compiler_infos, "\n", "", false)
                );
              }
            }
          );

          std::cout <<
          std::format("\033[2KCompiling... [{}/{}]", index + 1, cds.size()) <<
          "\r" << std::flush;

          index++;
          remaining--;
        }

        for (std::thread& thread : compile_threads)
        {
          thread.join();
        }
      }
    }

    Darr<Info::LD*> lds{ };

    for (auto& ld : blueprints[config].lds)
    {
      if (ShouldLink(ld.output, ld.objects, ld.rewritten))
      {
        lds.push_back(&ld);
      }
    }

    if (lds.empty())
    {
      PrintL(HINT_INFO, "Nothing to be linked.");
    }
    else
    {
      for (Ui i = 0; i < lds.size(); i++)
      {
        auto& ld{ lds[i] };

        Bool next_level{ true };

        for (const Strn& object : ld->objects)
        {
          if (
            std::any_of(
              uncompiled_objects.begin(), uncompiled_objects.end(),
              [&object](const auto* element) -> Bool{
                return object == *element;
              }
            )
          )
          {
            PrintL(HINT_ERROR, "'{}' have bad object(s).", ld->output);

            next_level = false;

            break;
          }
        }

        Darr<Strn> linker_infos{ };
        Darr<Strn> linker_warns{ };
        Darr<Strn> linker_errors{ };

        std::cout <<
        std::format("\033[2KLinking... [{}/{}]", i + 1, lds.size()) <<
        "\r" << std::flush;

        if (next_level)
        {
          if (!HelpLink(ld->command, linker_infos, linker_warns, linker_errors))
          {
            PrintL(HINT_ERROR, "Failed to link '{}'.", ld->output);
          }
        }

        if (!linker_errors.empty())
        {
          PrintL(
            HINT_ERROR, "Linker produced error(s) for '{}' :\n{}",
            ld->output, ConcatStrings(linker_errors, "\n", "", false)
          );
        }

        if (!linker_warns.empty())
        {
          PrintL(
            HINT_WARN, "Linker produced warn(s) for '{}' :\n{}",
            ld->output, ConcatStrings(linker_warns, "\n", "", false)
          );
        }

        if (!linker_infos.empty())
        {
          PrintL(
            HINT_INFO, "Linker produced info(s) for '{}' :\n{}",
            ld->output, ConcatStrings(linker_infos, "\n", "", false)
          );
        }

        if (!next_level)
        {
          PrintL(HINT_ERROR, "Can't continue linking.");

          return EXIT_FAILURE;
        }
      }
    }

    // This progressing that you see is very hacky, it rely on the length of the
    // character to make the console appear cleared correctly, there should be
    // better approach.

    // All right, the above statement is no longer true, it is 7th December 2026
    // and we're using the VT100 escape code '\033[2K' to clear line. Let's pray
    // that everyone support that.

    Bool rewrite_info_file{ false };

    // Why check twice? I don't know, maybe prevent someone from terminating mid
    // process, just my thought, I'm confused.

    if (
      std::ranges::any_of(
        blueprints[config].cds.begin(), blueprints[config].cds.end(),
        [](const auto& element) -> Bool{
          return element.rewritten == true;
        }
      )
    )
    {
      for (auto& cd : blueprints[config].cds)
      {
        cd.rewritten = false;
      }

      rewrite_info_file = true;
    }

    if (
      std::ranges::any_of(
        blueprints[config].lds.begin(), blueprints[config].lds.end(),
        [](const auto& element) -> Bool{
          return element.rewritten == true;
        }
      )
    )
    {
      for (auto& ld : blueprints[config].lds)
      {
        ld.rewritten = false;
      }

      rewrite_info_file = true;
    }

    if (rewrite_info_file)
    {
      info.Write();
    }

    if (annex.instructions[STAGE_POST_LAUNCH] != nullptr)
    {
      annex.instructions[STAGE_POST_LAUNCH]();
    }

    PrintL(HINT_INFO, "Build completed.");
  }
  else
  {
    PrintL(HINT_ERROR, "Unknown error, very fatal.");

    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

}
