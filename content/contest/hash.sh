# Hashes a file, ignoring all whitespace and comments. Use for
# verifying that code was correctly typed.
#   sh hash.sh < a.cpp           (whole file)
#   sed -n 5,20p a.cpp | sh hash.sh   (only lines 5-20)
cpp -dD -P -fpreprocessed | tr -d '[:space:]'| md5sum |cut -c-6
