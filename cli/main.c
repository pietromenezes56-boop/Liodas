#include <stdio.h>
#include <string.h>

#include "os.h"
#include "vm.h"
#include "liodas.h"

int main(int argc, const char* argv[])
{
  if (argc == 2 && strcmp(argv[1], "--help") == 0)
  {
    printf("Usage: liodas [file] [arguments...]\n");
    printf("\n");
    printf("Optional arguments:\n");
    printf("  --help     Show command line usage\n");
    printf("  --version  Show version\n");
    return 0;
  }

  if (argc == 2 && strcmp(argv[1], "--version") == 0)
  {
    printf("liodas %s\n", LIODAS_VERSION_STRING);
    return 0;
  }

  osSetArguments(argc, argv);

  LiodasInterpretResult result;
  if (argc == 1)
  {
    result = runRepl();
  }
  else
  {
    result = runFile(argv[1]);
  }

  // Exit with an error code if the script failed.
  if (result == LIODAS_RESULT_COMPILE_ERROR) return 65; // EX_DATAERR.
  if (result == LIODAS_RESULT_RUNTIME_ERROR) return 70; // EX_SOFTWARE.

  return getExitCode();
}
