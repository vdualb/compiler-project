#include <memory>
#include <string>

struct ISymbol {
    std::string ident;
    
    ISymbol(std::string ident) : ident(ident) { }
    
    virtual ~ISymbol() {}
};
using SymbolPtr = std::shared_ptr<ISymbol>;

struct IType {
    virtual ~IType() {}
};
using TypePtr = std::shared_ptr<IType>;

struct Variable : public ISymbol {
    TypePtr data_type;
    
    Variable(TypePtr ty, std::string ident)
        : ISymbol(ident), data_type(std::move(ty)) {}
};

enum class SimpleDataTypeEn {
    INT,
    FLOAT,
    CHAR,
    // ...
};
struct SymbolType : public IType {
    ISymbol * type;
};

struct SimpleType : public IType {
    SimpleDataTypeEn type;
    
    SimpleType(SimpleDataTypeEn type) : type(type) {}
};

struct PtrDataType : public IType {
    // ...
};
