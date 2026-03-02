
flex_tgt = custom_target(
  input: 'lexer.l',
  output: ['scanner.cc', 'scanner.hh'],
  command: [flex, '--outfile=@OUTPUT0@', '--header-file=@OUTPUT1@', '@INPUT@',],
)

bison_tgt = custom_target(
  input: 'parser.yy',
  output: ['parser.cc', 'parser.hh', 'location.hh'],
  command: [bison, '-d', '-v', '@INPUT@', '--output=@OUTPUT0@', '--defines=@OUTPUT1@',],
)

parser_headers = [
  'Driver.hh',
  flex_tgt[1],
  bison_tgt[1],
  bison_tgt[2],
]

parser_sources = [
  'Driver.cc',
  flex_tgt[0],
  bison_tgt[0],
]

libparser = static_library('libparser', parser_sources)
parser_dep = declare_dependency(
    sources : [parser_headers],
    link_with : [libparser],
)

sources = [
  'compiler_project.cc',
  'Node.cc'
]

executable(
  'compiler_project',
  sources,
  install : true,
  dependencies : [dependencies, parser_dep],
)
