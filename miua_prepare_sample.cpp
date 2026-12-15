#include <fstream>
#include <string>
#include <cstring>
#include <cstdint>

#include "src/readalike_prepr/misc.h"
#include "src/readalike_prepr/phda9_preprocess.h"

int main(int argc, char** argv) {
  if (argc != 3) return 2;
  split4Comp(argv[1]);
  std::ifstream source(".main", std::ios::binary);
  std::ofstream destination(".main_reordered", std::ios::binary);
  destination << source.rdbuf();
  source.close();
  destination.close();
  phda9_prepr();
  cat(".main_phda9prepr", ".intro", ".miua_un1");
  cat(".miua_un1", ".coda", argv[2]);
  return 0;
}
