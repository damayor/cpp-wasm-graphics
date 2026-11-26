Simplement correr un C++
    g++ ./obj_parser.cpp -o objparser    
    ./objparser <params>


Para correr el webassembly
Por ahora solo por ahora te funciona desde Shell aparte, no de VSCode!
    Pasos para activarlo
		
    1. cd emsdk/
    2. source ./emsdk_env.sh
    3. emcc -v
    4. y desde ahí te vas a cd ../repositories/cpp-pro/


y despues....?

emcc -O3 --bind obj_parser.cpp -o obj_parser.js -s MODULARIZE=1 -s EXPORT_ES6=1 -s ALLOW_MEMORY_GROWTH=1

emcc ply_parser.cpp \
  -o ply_parser.js \
  -lembind \
  -s MODULARIZE=1 \
  -s EXPORT_NAME="PlyParserModule" \
  -s ALLOW_MEMORY_GROWTH=1