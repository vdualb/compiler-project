#include "Node.hh"

NodePtr 
make_program_node(yy::location loc, std::vector<NodePtr> stmts) {
    return std::make_unique<ProgramNode>( loc, std::move(stmts) );
}
NodePtr 
make_op_node(yy::location loc, OpType op, NodePtr lhs, NodePtr rhs) {
    return std::make_unique<OpNode>( loc, op, std::move(lhs), std::move(rhs) );
}
NodePtr 
make_print_node(yy::location loc, NodePtr val) {
    return std::make_unique<PrintNode>( loc, std::move(val) );
}
NodePtr 
make_init_node(yy::location loc, std::string lhs, NodePtr rhs) {
    return std::make_unique<InitNode>( loc, lhs, std::move(rhs) );
}
NodePtr
make_int_node(yy::location loc, int val) {
    return std::make_unique<IntNode>( loc, val );
}

NodePtr
make_ident_node(yy::location loc, std::string ident) {
    return std::make_unique<IdentNode>( loc, ident );
}
