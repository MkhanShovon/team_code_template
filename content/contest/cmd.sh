# Setup once: chmod +x cmd.sh      Run: ./cmd.sh a
# Compiles a.cpp, runs it with input from in.txt and
# writes the output to out.txt. a.cpp stays normal
# cin/cout code (no freopen) - submit it as it is.
# Compile errors and cerr/debug() still show in terminal.
# e.g. in.txt = "21", a.cpp prints 2*x -> out.txt = "42"
g++ -std=gnu++20 -O2 -Wall -Wextra -Wshadow -o $1 $1.cpp \
  || exit 1
./$1 < in.txt > out.txt
# Finding RE/WA? Compile with checks and run (slower):
#   g++ -std=gnu++20 -g -fsanitize=address,undefined \
#     -D_GLIBCXX_DEBUG -o a a.cpp && ./a < in.txt
# e.g. vector<int> v(5); v[5] -> program stops and prints
#   "out-of-bounds index 5, but container only holds 5"
# Auto-format a.cpp in place (4-space indent):
#   clang-format -i -style="{IndentWidth: 4}" a.cpp
# e.g. "if(x){y++;}" becomes   if (x) {
#                                  y++;
#                              }
