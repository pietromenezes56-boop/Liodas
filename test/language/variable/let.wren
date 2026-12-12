// 'let' declares a mutable variable, like 'var'.
let a = "let"
System.print(a) // expect: let

let b
System.print(b) // expect: null

// 'let' works in local scopes too.
var f = Fn.new {
  let c = 40 + 2
  c = c + 1
  return c
}
System.print(f.call()) // expect: 43
