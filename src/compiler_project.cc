#include <iostream>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>

#include "CCodeEmitter.hh"
#include "MyLexer.hh"
#include "Driver.hh"

int 
main(int argc, char* argv[]) {
    
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << std::endl;
        return 1;
    }
    
    std::ifstream input_file(argv[1]);
    if (!input_file.is_open()) {
        std::cerr << "Cannot open input file: " << argv[1] << std::endl;
        return 1;
    }
    
    std::ofstream output_file(argv[2]);
    if (!output_file.is_open()) {
        std::cerr << "Cannot open output file: " << argv[2] << std::endl;
        return 1;
    }
        
    auto lexer = std::make_unique<yy::MyLexer>(input_file, std::cout);
    yy::NumDriver driver(lexer.get());
    driver.parse();
    
    auto ast = driver.get_ast();
    
    input_file.clear();
    input_file.seekg(0);
    std::ostringstream sstr;
    sstr << input_file.rdbuf();

    auto emitter = CCodeEmitter(argv[1], sstr.str());
    ast->accept(emitter);
    output_file << emitter.get_result() << std::endl;
}