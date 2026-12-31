/* Direct-C eval/apply/builtin tests.  Generated labels in real programs start
   at 1000; these hand-written entries model that interface. */
#include "../rt/uhs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static UhsInfo i_sum3 = { 1000, TAG_FUN, 0, 3, "test-sum3" };
static W f_sum3[1] = { (W)&i_sum3 };
static UhsInfo i_thunk = { 1001, TAG_THUNK, 0, 0, "test-thunk" };
static UhsInfo i_even = { 1002, TAG_FUN, 0, 1, "test-even" };
static W f_even[1] = { (W)&i_even };
static UhsInfo i_return_succ = { 1003, TAG_FUN, 0, 1, "test-return-succ" };
static W f_return_succ[1] = { (W)&i_return_succ };
static UhsInfo i_gc_thunk = { 1004, TAG_THUNK, 0, 0, "test-gc-thunk" };
static UhsInfo i_gc_fun = { 1005, TAG_THUNK, 0, 0, "test-gc-function" };
static UhsInfo i_gc_code = { 1006, TAG_FUN, 0, 1, "test-gc-code" };
static W f_gc_code[1] = { (W)&i_gc_code };
static UhsInfo i_chunk = { 1007, TAG_FUN, 0, 1, "test-chunk" };
static W f_chunk[1] = { (W)&i_chunk };
static UhsInfo i_accept = { 1008, TAG_FUN, 0, 1, "test-accept" };
static W f_accept[1] = { (W)&i_accept };
extern W uhs_fun_sumPacked[], uhs_fun_productPacked[], uhs_fun_countPacked[], uhs_fun_foldPacked[];
extern W uhs_fun_foldMap[];
extern W uhs_fun_foldSelect[], uhs_fun_selectPacked[];
extern W uhs_fun_listTake[], uhs_fun_listDrop[], uhs_fun_listLast[], uhs_fun_lengthTake[];
extern W uhs_fun_listDropWhile[], uhs_fun_lengthWhile[];
extern W uhs_fun_reverseTake[];
extern W uhs_fun_listLookup[], uhs_fun_lookupSuffix[], uhs_fun_listElem[], uhs_fun_listNotElem[];
static UhsInfo i_pair = { 0, 7, 2, 2, "test-pair" };
static UhsInfo i_false = { 0, 4, 0, 0, "False" };
static UhsInfo i_true = { 0, 5, 0, 0, "True" };
static W false_node[1] = { (W)&i_false };
static W true_node[1] = { (W)&i_true };

static int thunk_entries, code_entries, chunk_entries;

void uhs_scan_frames(UhsRT *rt, void (*visit)(W *)) {
  (void)rt;
  (void)visit;
}

W uhs_invoke(UhsRT *rt, int label, W node, int argc, W *argv) {
  (void)node;
  switch (label) {
    case 1000:
      if (argc != 3) uhs_die("sum3 arity");
      return UHS_MKINT(UHS_INTVAL(argv[0]) + UHS_INTVAL(argv[1]) +
                       UHS_INTVAL(argv[2]));
    case 1001:
      thunk_entries++;
      return UHS_MKINT(42);
    case 1002:
      if (argc != 1) uhs_die("even arity");
      return (UHS_INTVAL(argv[0]) % 2) == 0 ? (W)true_node : (W)false_node;
    case 1003:
      if (argc != 1) uhs_die("return-succ arity");
      return uhs_apply(rt, uhs_builtin("return"),
                       UHS_MKINT(UHS_INTVAL(argv[0]) + 1));
    case 1004:
      uhs_gc(rt);
      return UHS_MKINT(42);
    case 1005:
      uhs_gc(rt);
      rt->ar[0] = rt->ar[1] = rt->ar[2] = 0;
      return (W)f_sum3;
    case 1006: {
      W item = argv[0];
      if (argc != 1 || !UHS_ISIMM(item)) uhs_die("expected packed item");
      ++code_entries;
      memset(rt->ar,0,sizeof rt->ar);
      uhs_gc(rt);
      return UHS_MKINT(item >> 2);
    }
    case 1007: {
      W item = argv[0];
      if (argc != 1 || !UHS_ISIMM(item)) uhs_die("expected immediate chunk key");
      ++chunk_entries;
      memset(rt->ar,0,sizeof rt->ar);
      if (chunk_entries % 17 == 0) uhs_gc(rt);
      return UHS_INTVAL(item) ? uhs_mk_cons(rt,item,uhs_mk_nil(rt)) : uhs_mk_nil(rt);
    }
    case 1008:
      memset(rt->ar,0,sizeof rt->ar);
      uhs_gc(rt);
      return (W)true_node;
    default:
      uhs_die("bad generated label");
      return 0;
  }
}

static void check(int condition, const char *message) {
  if (!condition) {
    fprintf(stderr, "runtime_direct_test: %s\n", message);
    exit(1);
  }
}

static intptr_t as_int(UhsRT *rt, W value) {
  value = uhs_eval(rt, value);
  check(UHS_ISIMM(value) && (value & 3) == 1, "expected Int result");
  return UHS_INTVAL(value);
}

static W apply1(UhsRT *rt, W fn, W x) {
  return uhs_apply(rt, fn, x);
}

static W apply2(UhsRT *rt, W fn, W x, W y) {
  W partial, result;
  UhsRoot rf, rx, ry, rp;
  rf.slot = &fn; rf.next = rt->roots; rt->roots = &rf;
  rx.slot = &x; rx.next = rt->roots; rt->roots = &rx;
  ry.slot = &y; ry.next = rt->roots; rt->roots = &ry;
  partial = uhs_apply(rt, fn, x);
  rp.slot = &partial; rp.next = rt->roots; rt->roots = &rp;
  result = uhs_apply(rt, partial, y);
  rt->roots = rp.next;
  rt->roots = ry.next;
  rt->roots = rx.next;
  rt->roots = rf.next;
  return result;
}

static W apply3(UhsRT *rt, W fn, W x, W y, W z) {
  W partial, result;
  UhsRoot rf, rx, ry, rz, rp;
  rf.slot = &fn; rf.next = rt->roots; rt->roots = &rf;
  rx.slot = &x; rx.next = rt->roots; rt->roots = &rx;
  ry.slot = &y; ry.next = rt->roots; rt->roots = &ry;
  rz.slot = &z; rz.next = rt->roots; rt->roots = &rz;
  partial = apply2(rt, fn, x, y);
  rp.slot = &partial; rp.next = rt->roots; rt->roots = &rp;
  result = uhs_apply(rt, partial, z);
  rt->roots = rp.next;
  rt->roots = rz.next;
  rt->roots = ry.next;
  rt->roots = rx.next;
  rt->roots = rf.next;
  return result;
}

static W list_head(UhsRT *rt, W list) {
  return apply1(rt, uhs_builtin("head"), list);
}

static W list_tail(UhsRT *rt, W list) {
  return apply1(rt, uhs_builtin("tail"), list);
}

static int bool_value(UhsRT *rt, W value) {
  UhsInfo *info;
  value = uhs_eval(rt, value);
  check(value != 0 && UHS_ISPTR(value), "Bool is a pointer");
  info = *(UhsInfo **)value;
  check(info->tag == 4 || info->tag == 5, "expected Bool result");
  return info->tag == 5;
}

static void check_string(UhsRT *rt, W value, const char *expected) {
  W other;
  UhsRoot rv, ro;
  int equal;
  rv.slot = &value;
  rv.next = rt->roots;
  rt->roots = &rv;
  other = uhs_mk_string(rt, expected);
  ro.slot = &other;
  ro.next = rt->roots;
  rt->roots = &ro;
  equal = bool_value(rt, apply2(rt, uhs_builtin("=="), value, other));
  rt->roots = rv.next;
  check(equal, expected);
}

/* Keep only a suffix alive while walking across allocation boundaries.
   A byte of 0xff must not be sign-extended, and counted strings may contain
   NUL as well as non-BMP characters. */
static void check_strings(UhsRT *rt) {
  static const size_t lengths[] = {1,255,256,257,511,512,513,1023,1024,1025};
  uint32_t chars[1025];
  char octets[1026];
  for (size_t i = 0; i < 1025; ++i) {
    chars[i] = i % 3 == 0 ? 0 : 0x10000u + (uint32_t)i;
    octets[i] = (char)(1 + i % 255);
  }
  octets[1025] = 0;
  W xs = uhs_mk_nil(rt);
  UhsRoot root = {&xs,rt->roots};
  rt->roots = &root;
  check(uhs_mk_chars(rt,NULL,0) == xs && uhs_mk_string(rt,"") == xs,"empty string");
  for (size_t k = 0; k < sizeof lengths / sizeof lengths[0]; ++k) {
    size_t count = lengths[k];
    const char *s = octets + (1025 - count);
    for (int wide = 0; wide <= 1; ++wide) {
      xs = wide ? uhs_mk_chars(rt,chars,count) : uhs_mk_string(rt,s);
      size_t before = rt->alloced;
      check((wide ? uhs_cmp_chars(rt,xs,chars,count,0) : uhs_cmp_string(rt,xs,s,0)) == 0,
            "literal comparison");
      check(rt->alloced == before,"comparison materialized a literal");
      for (size_t i = 0; i < count; ++i) {
        if (i % 127 == 1) uhs_gc(rt);
        uint32_t expected = wide ? chars[i] : (unsigned char)s[i];
        check(xs && UHS_ISPTR(xs) && uhs_info_at((W *)xs)->tag == 2,"string spine");
        check(((W *)xs)[1] == UHS_MKCHAR(expected),"relocated character");
        xs = ((W *)xs)[2];
      }
      check(xs == uhs_mk_nil(rt),"string tail");
    }
  }
  /* Root the shared suffix separately to check identity after relocation.
     The second prefix has only the first prefix as its tail root. */
  W suffix = uhs_mk_string(rt,"done");
  UhsRoot end = {&suffix,rt->roots};
  rt->roots = &end;
  xs = uhs_prepend_chars(rt,chars,1025,suffix);
  xs = uhs_prepend_string(rt,octets,xs);
  for (size_t i = 0; i < 2050; ++i) {
    if (i % 256 == 0) uhs_gc(rt);
    uint32_t c = i < 1025 ? (unsigned char)octets[i] : chars[i-1025];
    check(((W *)xs)[1] == UHS_MKCHAR(c),"appended prefix data");
    xs = ((W *)xs)[2];
  }
  check(xs == suffix,"appended suffix identity");
  rt->roots = root.next;
}

/* Equal contents can come from distinct buffers; a single buffer can
   also be overwritten. Keep old aliases live through collisions and GC. */
static void check_short_strings(UhsRT *rt) {
  W s[4] = {0};
  UhsFrame frame = {rt->frames,s,4};
  rt->frames = &frame;
  char text[] = "aB";
  uint32_t codes[] = {'a','B',0,0x1f680};
  s[0] = uhs_mk_string(rt,text);
  size_t before = rt->alloced;
  s[1] = uhs_mk_chars(rt,codes,2);
  check(s[0] == s[1] && before == rt->alloced,"equal short strings were rebuilt");
  text[0] = 'b'; text[1] = '!';
  s[1] = uhs_mk_string(rt,text);
  s[2] = uhs_mk_chars(rt,codes,4);
  s[3] = uhs_prepend_chars(rt,codes,2,s[1]);
  uhs_gc(rt);
  check(uhs_cmp_string(rt,s[0],"aB",0) == 0,"overwritten short string");
  check(uhs_cmp_string(rt,s[1],"b!",0) == 0,"short string collision");
  check(uhs_cmp_chars(rt,s[2],codes,4,0) == 0,"counted short string");
  check(uhs_cmp_string(rt,s[3],"aBb!",0) == 0,"short string lost suffix");
  s[3] = uhs_mk_chars(rt,codes,4);
  check(uhs_cmp_chars(rt,s[3],codes,4,0) == 0,"stale entry after GC");
  rt->frames = frame.next;
}

/* Entering the first character forces a collection. Its tail must survive
   even when the caller no longer holds the original list. */
static void check_literal_order(UhsRT *rt) {
  const uint32_t text[] = {'*',0,0x1f680};
  W s[2] = {0};
  UhsFrame frame = {rt->frames,s,2};
  rt->frames = &frame;
  s[0] = uhs_mk_chars(rt,text+1,2);
  s[1] = uhs_closure(rt,&i_gc_thunk);
  s[1] = uhs_defer(rt,uhs_builtin("chr"),s[1],0);
  W xs = uhs_mk_cons(rt,s[1],s[0]);
  rt->frames = frame.next;
  check(uhs_cmp_chars(rt,xs,text,3,0) == 0,"literal comparison across GC");
  s[1] = 0; /* the unrooted slot may still refer to the old semispace */
  s[0] = uhs_mk_cons(rt,UHS_MKCHAR(0),uhs_builtin("undefined"));
  rt->frames = &frame;
  s[1] = uhs_closure(rt,&i_gc_thunk);
  s[1] = uhs_defer(rt,uhs_builtin("chr"),s[1],0);
  xs = uhs_mk_cons(rt,s[1],s[0]);
  W suffix = uhs_strip_chars(rt,xs,text,1);
  check(suffix == s[0],"prefix lost the relocated suffix");
  check(uhs_strip_chars(rt,suffix,text+1,1) == uhs_builtin("undefined"),"prefix touched the suffix");
  check(!uhs_strip_chars(rt,suffix,text,1),"prefix mismatch returned a suffix");
  rt->frames = frame.next;
  xs = uhs_mk_cons(rt,uhs_builtin("undefined"),uhs_builtin("undefined"));
  check(uhs_cmp_string(rt,xs,"",0) > 0,"empty literal entered a head");
  xs = uhs_mk_cons(rt,UHS_MKCHAR('a'),uhs_builtin("undefined"));
  check(uhs_cmp_string(rt,xs,"b",0) < 0,"mismatch entered a tail");
  check(uhs_cmp_string(rt,xs,"a",1) == 0,"prefix entered a tail");
}

/* Force GC while creating the result, then keep only a suffix and one
   suspended mapped head. Interior cells must be movable independently. */
static void check_list_runs(UhsRT *rt) {
  uint32_t chars[513];
  for (size_t i = 0; i < 513; ++i) chars[i] = 0x10000u + (uint32_t)i;
  W s[4] = {0};
  UhsFrame frame = {rt->frames,s,4};
  rt->frames = &frame;
  s[0] = uhs_mk_chars(rt,chars,513);
  s[1] = uhs_mk_string(rt,"end");
  while (rt->hpLim - rt->hp >= 3) (void)uhs_mk_cons(rt,UHS_MKINT(0),uhs_mk_nil(rt));
  rt->ar[0] = s[0]; rt->ar[1] = s[1];
  size_t before = rt->alloced;
  s[2] = uhs_call_known(rt,uhs_builtin("++"),2);
  s[0] = 0;
  for (size_t i = 0; i < 513; ++i) {
    if (i % 37 == 0) uhs_gc(rt);
    check(list_head(rt,s[2]) == UHS_MKCHAR(chars[i]),"append run order");
    s[2] = list_tail(rt,s[2]);
  }
  check(s[2] == s[1],"append shares suffix");
  check(rt->alloced - before < 4*513,"append allocated a thunk for every tail");

  s[0] = uhs_mk_chars(rt,chars,513);
  int calls = code_entries;
  s[2] = apply2(rt,uhs_builtin("map"),(W)f_gc_code,s[0]);
  s[0] = 0;
  s[3] = list_head(rt,s[2]);
  s[2] = list_tail(rt,s[2]);
  s[2] = apply1(rt,uhs_builtin("reverse"),s[2]);
  uhs_gc(rt);
  check(code_entries == calls,"spine traversal entered mapper");
  for (size_t i = 512; i > 0; --i) {
    check(as_int(rt,list_head(rt,s[2])) == chars[i],"mapped head across GC");
    s[2] = list_tail(rt,s[2]);
  }
  check(s[2] == uhs_mk_nil(rt),"reverse run tail");
  check(as_int(rt,s[3]) == chars[0] && as_int(rt,s[3]) == chars[0],"escaped mapped head");
  check(code_entries == calls + 513,"mapper sharing");
  rt->frames = frame.next;
}

/* Pass the original updated cells to append and map, not the values
   returned by eval. A visible const PAP can move during the reservation. */
static void check_list_identities(UhsRT *rt) {
  W s[4] = {0};
  UhsFrame frame = {rt->frames,s,4};
  rt->frames = &frame;
  s[0] = uhs_mk_string(rt,"abcdefghijklmnopqrstuvwxyz");
  s[1] = uhs_mk_cons(rt,uhs_builtin("id"),uhs_mk_nil(rt));
  s[2] = uhs_defer(rt,uhs_builtin("tail"),s[1],0);
  s[3] = uhs_defer(rt,uhs_builtin("head"),s[1],0);
  check(uhs_eval(rt,s[2]) == uhs_mk_nil(rt),"empty suffix update");
  check(uhs_eval(rt,s[3]) == uhs_builtin("id"),"identity mapper update");
  size_t before = rt->alloced;
  rt->ar[0] = s[0]; rt->ar[1] = s[2];
  check(uhs_call_known(rt,uhs_builtin("++"),2) == s[0],"append copied a complete input");
  rt->ar[0] = s[3]; rt->ar[1] = s[0];
  check(uhs_call_known(rt,uhs_builtin("map"),2) == s[0],"identity map copied a spine");
  check(rt->alloced == before,"identity allocated");

  int calls = thunk_entries;
  s[1] = uhs_closure(rt,&i_thunk);
  s[2] = uhs_apply(rt,uhs_builtin("const"),s[1]);
  while (rt->hpLim - rt->hp >= 3) (void)uhs_mk_cons(rt,UHS_MKINT(0),uhs_mk_nil(rt));
  rt->ar[0] = s[2]; rt->ar[1] = s[0];
  before = rt->alloced;
  s[3] = uhs_call_known(rt,uhs_builtin("map"),2);
  for (int i = 0; i < 26; ++i) {
    if (i == 14) uhs_gc(rt);
    W head = list_head(rt,s[3]);
    check(head == s[1],"constant mapper did not share its captured result");
    s[3] = list_tail(rt,s[3]);
  }
  check(s[3] == uhs_mk_nil(rt) && rt->alloced-before < 4*26,"constant map allocated delayed heads");
  check(thunk_entries == calls && as_int(rt,s[1]) == 42,"constant map forced its result early");
  rt->frames = frame.next;
}

/* Delay calls that complete a PAP, produce one, and apply a unary result.
   The function-valued thunk collects and overwrites its argument array. */
static void check_delayed_calls(UhsRT *rt) {
  W s[3] = {0};
  UhsFrame frame = {rt->frames,s,3};
  rt->frames = &frame;
  s[0] = uhs_apply(rt,(W)f_sum3,UHS_MKINT(10));
  s[1] = uhs_defer(rt,s[0],UHS_MKINT(12),UHS_MKINT(20));
  size_t before = rt->alloced;
  check(as_int(rt,s[1]) == 42 && before == rt->alloced,"deferred PAP merge allocated");
  s[1] = uhs_defer(rt,uhs_builtin("id"),(W)f_even,UHS_MKINT(12));
  check(bool_value(rt,s[1]),"deferred oversaturation");
  s[0] = uhs_closure(rt,&i_gc_fun);
  s[1] = uhs_defer(rt,s[0],UHS_MKINT(12),UHS_MKINT(20));
  s[2] = uhs_eval(rt,s[1]);
  uhs_gc(rt);
  check(uhs_eval(rt,s[1]) == s[2],"deferred partial application not shared");
  check(as_int(rt,uhs_apply(rt,s[2],UHS_MKINT(10))) == 42,"deferred arguments across GC");

  s[0] = uhs_mk_cons(rt,UHS_MKINT(9),uhs_builtin("undefined"));
  rt->ar[0] = uhs_builtin("const"); rt->ar[1] = uhs_builtin("undefined"); rt->ar[2] = s[0];
  before = rt->alloced;
  W result = uhs_call_known(rt,uhs_builtin("foldr"),3);
  check(as_int(rt,result) == 9 && rt->alloced - before <= 4,"foldr allocated an intermediate PAP");
  rt->frames = frame.next;
}

/* Keep the original update cells rather than the return values of eval.
   A pending calculation may become ready through either alias. */
static void check_updated_operands(UhsRT *rt) {
  W s[5] = {0};
  UhsFrame frame = {rt->frames,s,5};
  rt->frames = &frame;
  int calls = thunk_entries;
  s[0] = uhs_closure(rt,&i_thunk);
  s[1] = uhs_defer(rt,uhs_builtin("+"),s[0],UHS_MKINT(1));
  check(thunk_entries == calls && !uhs_ready_int(s[1]),"defer entered an unresolved input");
  check(as_int(rt,s[0]) == 42,"first demand on aliased operand");
  check(as_int(rt,s[1]) == 43 && thunk_entries == calls+1,"delayed arithmetic lost sharing");
  size_t before = rt->alloced;
  W v = uhs_defer(rt,uhs_builtin("-"),s[1],s[0]);
  check(v == UHS_MKINT(1) && before == rt->alloced,"updated integers still allocated a thunk");
  s[2] = uhs_mk_cons(rt,UHS_MKINT(0),uhs_mk_nil(rt));
  s[2] = uhs_defer(rt,uhs_builtin("head"),s[2],0);
  check(as_int(rt,s[2]) == 0 && uhs_ready_int(s[2]),"updated zero not recognized");
  s[3] = uhs_defer(rt,uhs_builtin("div"),s[1],s[2]);
  check(s[3] && UHS_ISPTR(s[3]) && uhs_info_at((W *)s[3])->tag == TAG_THUNK,
        "zero divisor was evaluated speculatively");
  s[2] = uhs_mk_int(rt,INT64_MAX);
  s[3] = uhs_mk_cons(rt,s[2],uhs_mk_nil(rt));
  s[3] = uhs_defer(rt,uhs_builtin("head"),s[3],0);
  check(uhs_eval(rt,s[3]) == s[2],"lost boxed input");
  while (rt->hpLim - rt->hp >= 3) (void)uhs_mk_cons(rt,UHS_MKINT(0),uhs_mk_nil(rt));
  s[4] = uhs_defer(rt,uhs_builtin("+"),s[3],v);
  check(uhs_is_int_value(s[4]) && uhs_int_value(s[4]) == INT64_MIN,"boxed arithmetic result");
  /* A cyclic update must not hang a speculative check. Restore the cell
     before handing the heap back to the rest of the test. */
  ((W *)s[0])[1] = s[0];
  check(!uhs_ready_int(s[0]) && !uhs_ready_int(UHS_MKCHAR('a')),"invalid ready Int");
  ((W *)s[0])[1] = UHS_MKINT(42);
  rt->frames = frame.next;
}

/* Roots retain the update cell; heap fields may skip completed updates.
   Exercise the forwarding path, a chain longer than the shortcut limit,
   a cycle with no value, and independently movable zero-payload data. */
static void check_evacuation(UhsRT *rt) {
  static UhsInfo record = {0,10,5,5,"test-record"};
  W s[5] = {0};
  UhsFrame frame = {rt->frames,s,5};
  rt->frames = &frame;
  s[0] = uhs_closure(rt,&i_thunk);
  check(as_int(rt,s[0]) == 42,"update before evacuation");
  UhsInfo *ind = uhs_info_at((W *)s[0]);
  s[1] = s[0];
  s[2] = uhs_closure(rt,&i_true);
  s[3] = uhs_mk_int(rt,INT64_MIN);
  s[4] = uhs_closure(rt,&record);
  /* Construct the links in one reservation so they cannot be shortened
     by collection until all of the fields have been installed. */
  W *links = (W *)uhs_alloc(rt,22);
  for (int i = 0; i < 10; ++i) {
    links[2*i] = (W)ind;
    links[2*i+1] = i == 9 ? s[2] : (W)(links + 2*i + 2);
  }
  links[20] = (W)ind;
  links[21] = (W)(links+20);
  W *p = (W *)s[4];
  p[1] = (W)links; p[2] = s[2]; p[3] = s[3]; p[4] = (W)(links+20); p[5] = s[4];
  for (int i = 0; i < 3; ++i) {
    uhs_gc(rt);
    p = (W *)s[4];
    check(s[0] == s[1] && UHS_ISPTR(s[0]) && uhs_info_at((W *)s[0]) == ind,
          "collector bypassed an update root");
    check(uhs_eval(rt,p[1]) == s[2] && p[2] == s[2] && uhs_info_at((W *)s[2]) == &i_true,
          "indirection chain lost its shared result");
    check(p[3] == s[3] && uhs_int_value(p[3]) == INT64_MIN,"corrupt boxed payload");
    check(((W *)p[4])[1] == p[4] && p[5] == s[4],"collector lost a cycle");
  }
  rt->frames = frame.next;
}

/* Mixed sizes and a cycle. After initialization keep just one interior
   closure; its zero-capture neighbor collects while being updated. */
static void check_group(UhsRT *rt) {
  static UhsInfo two = {1000,TAG_FUN,2,3,"captured pair"};
  static UhsInfo one = {1002,TAG_FUN,1,1,"captured value"};
  W t[5] = {0};
  UhsFrame frame = {rt->frames,t,5};
  rt->frames = &frame;
  t[0] = uhs_mk_string(rt,"shared");
  while (rt->hpLim - rt->hp >= 3) (void)uhs_mk_cons(rt,UHS_MKINT(1),uhs_mk_nil(rt));
  UHS_BIND(1,&one,&two,&i_gc_thunk,&two);
  UHS_CAPTURE(1,t[2]);
  UHS_CAPTURE(2,t[1],t[4]);
  UHS_CAPTURE(4,t[0],t[3]);
  t[0] = t[1] = t[3] = t[4] = 0;
  uhs_gc(rt);
  check(((W *)((W *)t[2])[1])[1] == t[2],"binding group lost its cycle");
  check(as_int(rt,((W *)((W *)t[2])[2])[2]) == 42,"closed group member update");
  check(uhs_cmp_string(rt,((W *)((W *)t[2])[2])[1],"shared",0) == 0,"group capture after update");
  rt->frames = frame.next;
}

/* Demand a long descending progression, keeping an interior suffix alive
   through collections. The head alone should not reserve a full run. */
static void check_ranges(UhsRT *rt) {
  W s[2] = {0};
  UhsFrame frame = {rt->frames,s,2};
  rt->frames = &frame;
  rt->ar[0] = UHS_MKINT(1024); rt->ar[1] = UHS_MKINT(1021); rt->ar[2] = UHS_MKINT(-512);
  size_t before = rt->alloced;
  s[0] = uhs_call_known(rt,uhs_builtin("enumFromThenTo"),3);
  check(rt->alloced - before <= 7,"range allocated ahead on first demand");
  for (int i = 0; i <= 512; ++i) {
    if (i == 11) s[1] = s[0];
    if (i % 13 == 0) uhs_gc(rt);
    check(as_int(rt,list_head(rt,s[0])) == 1024-3*i,"descending range across GC");
    s[0] = list_tail(rt,s[0]);
  }
  check(s[0] == uhs_mk_nil(rt),"range termination");
  check(rt->alloced - before < 4*513,"range allocated a thunk per cell");
  check(as_int(rt,list_head(rt,s[1])) == 991,"interior range suffix");
  rt->frames = frame.next;
}

/* A shared spine can contain completed updates between cons cells. Force
   GC during the copy, when the collector can shorten those links. */
static void check_slices(UhsRT *rt) {
  W s[4] = {0};
  UhsFrame frame = {rt->frames,s,4};
  rt->frames = &frame;
  s[0] = apply2(rt,uhs_builtin("enumFromTo"),UHS_MKINT(1),UHS_MKINT(65));
  check(as_int(rt,apply1(rt,uhs_builtin("length"),s[0])) == 65,"shared source length");
  s[1] = apply2(rt,(W)uhs_fun_listDrop,UHS_MKINT(63),s[0]);
  s[1] = uhs_eval(rt,s[1]);
  s[2] = uhs_mk_int(rt,INT64_MAX);
  rt->ar[0] = s[2]; rt->ar[1] = s[1];
  size_t before = rt->alloced;
  W suffix = uhs_call_known(rt,(W)uhs_fun_listTake,2);
  check(suffix == s[1] && before == rt->alloced,"take shares a complete suffix");
  rt->ar[0] = UHS_MKINT(33); rt->ar[1] = s[0];
  check(as_int(rt,uhs_call_known(rt,(W)uhs_fun_lengthTake,2)) == 33,"bounded length");
  check(before == rt->alloced,"bounded length copied the spine");

  while (rt->hpLim - rt->hp >= 3) (void)uhs_mk_cons(rt,UHS_MKINT(0),uhs_mk_nil(rt));
  rt->ar[0] = UHS_MKINT(33); rt->ar[1] = s[0];
  s[3] = uhs_call_known(rt,(W)uhs_fun_listTake,2);
  for (int i = 1; i <= 33; ++i) {
    if (i % 16 == 0) uhs_gc(rt);
    check(as_int(rt,list_head(rt,s[3])) == i,"take across relocated batches");
    s[3] = list_tail(rt,s[3]);
  }
  check(s[3] == uhs_mk_nil(rt),"take stops at cut");
  check(as_int(rt,apply1(rt,(W)uhs_fun_listLast,s[0])) == 65,"take changed the original list");
  check(as_int(rt,list_head(rt,s[1])) == 64,"shared drop suffix");

  rt->ar[0] = UHS_MKINT(3); rt->ar[1] = s[0];
  before = rt->alloced;
  s[3] = uhs_call_known(rt,(W)uhs_fun_reverseTake,2);
  check(rt->alloced - before == 9,"reverse copied discarded cells");
  uhs_gc(rt);
  check(as_int(rt,list_head(rt,s[3])) == 65,"reversed window start");
  check(as_int(rt,apply1(rt,(W)uhs_fun_listLast,s[3])) == 63,"reversed window end");

  /* An odd key stops the scan. Neither the length nor the shared suffix
     needs a copy of the accepted prefix or access to the rejected tail. */
  s[0] = uhs_mk_cons(rt,UHS_MKINT(3),uhs_builtin("undefined"));
  s[1] = uhs_mk_cons(rt,UHS_MKINT(2),s[0]);
  rt->ar[0] = (W)f_even; rt->ar[1] = s[1];
  before = rt->alloced;
  check(as_int(rt,uhs_call_known(rt,(W)uhs_fun_lengthWhile,2)) == 1,"predicate prefix length");
  rt->ar[0] = (W)f_even; rt->ar[1] = s[1];
  W rejected = uhs_call_known(rt,(W)uhs_fun_listDropWhile,2);
  check(rejected == s[0] && rt->alloced == before,"dropWhile shares first rejection");
  rt->frames = frame.next;
}

/* The association value and remaining list must survive a collection
   during equality. A hit must leave the value and the next cell lazy. */
static void check_search(UhsRT *rt) {
  W s[4] = {0};
  UhsFrame frame = {rt->frames,s,4};
  rt->frames = &frame;
  int entries = thunk_entries;
  s[0] = uhs_closure(rt,&i_thunk);
  s[1] = uhs_closure(rt,&i_gc_thunk);
  s[2] = uhs_alloc(rt,3);
  ((W *)s[2])[0] = (W)&i_pair;
  ((W *)s[2])[1] = s[1];
  ((W *)s[2])[2] = s[0];
  s[3] = uhs_mk_cons(rt,s[2],uhs_builtin("undefined"));
  rt->ar[0] = UHS_MKINT(42); rt->ar[1] = s[3];
  size_t before = rt->alloced;
  W hit = uhs_call_known(rt,(W)uhs_fun_lookupSuffix,2);
  check(hit == s[3] && before == rt->alloced,"lookup case did not share its hit");
  ((W *)s[2])[1] = UHS_MKINT(42);
  rt->ar[0] = uhs_closure(rt,&i_gc_thunk); rt->ar[1] = s[3];
  rt->ar[2] = uhs_mk_nil(rt); rt->ar[3] = uhs_builtin("id");
  W value = uhs_call_known(rt,(W)uhs_fun_listLookup,4);
  check(value == s[0] && entries == thunk_entries,"lookup entered or copied the value");
  check(as_int(rt,value) == 42 && thunk_entries == entries+1,"lookup lost payload");
  s[1] = uhs_mk_cons(rt,s[0],uhs_builtin("undefined"));
  check(bool_value(rt,apply2(rt,(W)uhs_fun_listElem,UHS_MKINT(42),s[1])),"member entered tail");
  check(bool_value(rt,apply2(rt,(W)uhs_fun_listNotElem,uhs_builtin("undefined"),uhs_mk_nil(rt))),"empty notElem entered key");
  rt->frames = frame.next;
}

static void check_flatten(UhsRT *rt) {
  W s[3] = {0};
  UhsFrame frame = {rt->frames,s,3};
  rt->frames = &frame;
  s[0] = uhs_mk_string(rt,"last");
  s[1] = uhs_mk_cons(rt,s[0],uhs_mk_nil(rt));
  for (int i = 0; i < 1000; ++i) s[1] = uhs_mk_cons(rt,uhs_mk_nil(rt),s[1]);
  size_t before = rt->alloced;
  s[2] = apply1(rt,uhs_builtin("concat"),s[1]);
  check(s[2] == s[0] && before == rt->alloced,"concat copied final chunk or allocated for empty chunks");

  s[1] = uhs_mk_cons(rt,UHS_MKINT(2),uhs_mk_nil(rt));
  s[1] = uhs_mk_cons(rt,UHS_MKINT(1),s[1]);
  for (int i = 0; i < 1000; ++i) s[1] = uhs_mk_cons(rt,UHS_MKINT(0),s[1]);
  rt->ar[0] = (W)f_chunk; rt->ar[1] = s[1];
  s[1] = 0;
  before = rt->alloced;
  s[2] = uhs_call_known(rt,uhs_builtin("concatMap"),2);
  check(as_int(rt,list_head(rt,s[2])) == 1 && chunk_entries == 1001,"concatMap lookahead");
  check(rt->alloced - before < 16,"concatMap allocated per empty chunk");
  s[1] = list_tail(rt,s[2]);
  check(as_int(rt,list_head(rt,s[1])) == 2,"concatMap lost tail across GC");
  check(as_int(rt,list_head(rt,s[1])) == 2 && chunk_entries == 1002,"concatMap repeated a shared callback");
  rt->frames = frame.next;
}

static int byte_calls;
static uint64_t byte_code(UhsRT *rt, uint64_t x) {
  (void)rt;
  ++byte_calls;
  return x;
}

static uint64_t byte_even(UhsRT *rt, uint64_t x) {
  return byte_code(rt,x) % 2 == 0;
}

/* The callback collects on every element, after clobbering the argument
   registers. Only the consumer keeps the packed owner alive. */
static void check_packed_folds(UhsRT *rt) {
  static const UhsByteMap maps[] = {{f_gc_code,byte_code,0},{f_even,byte_even,1},{NULL,NULL,0}};
  uhs_register_byte_maps(maps);
  const uint32_t chars[] = {'x',0,0x3bb,0x20ac,0x1f680};
  W text = apply1(rt,uhs_builtin("textPack"),uhs_mk_chars(rt,chars,5));
  rt->ar[0] = (W)f_gc_code;
  rt->ar[1] = text;
  size_t before = rt->alloced;
  W result = uhs_call_known(rt,(W)uhs_fun_sumPacked,2);
  check(as_int(rt,result) == 'x'+0x3bb+0x20ac+0x1f680,"packed scalar sum across GC");
  check(rt->alloced == before,"packed sum allocated a spine");
  check(byte_calls == 0,"byte worker entered on Unicode text");

  text = apply1(rt,uhs_builtin("textPack"),uhs_mk_chars(rt,chars,5));
  W bytes = apply1(rt,uhs_builtin("encodeUtf8"),text);
  W slice = apply2(rt,uhs_builtin("bytesDrop"),UHS_MKINT(3),bytes);
  rt->ar[0] = uhs_builtin("+");
  rt->ar[1] = UHS_MKINT(7);
  rt->ar[2] = (W)f_gc_code;
  rt->ar[3] = slice;
  result = uhs_call_known(rt,(W)uhs_fun_foldPacked,4);
  check(as_int(rt,result) == 7+0xbb+0xe2+0x82+0xac+0xf0+0x9f+0x9a+0x80,"packed byte fold across GC");

  W xs = apply2(rt,uhs_builtin("enumFromTo"),UHS_MKINT(2),UHS_MKINT(4));
  bytes = apply1(rt,uhs_builtin("bytesPack"),xs);
  UhsRoot owner = {&bytes,rt->roots};
  rt->roots = &owner;
  check(as_int(rt,apply2(rt,(W)uhs_fun_productPacked,(W)f_gc_code,bytes)) == 24,"packed product");
  check(as_int(rt,apply2(rt,(W)uhs_fun_countPacked,(W)f_even,bytes)) == 2,"packed predicate");
  check(byte_calls == 6,"byte worker dispatch");
  rt->roots = owner.next;
  uhs_register_byte_maps(NULL);

  /* The predicate invalidates the argument registers and moves the
     owner before the mapper and cursor resume. */
  rt->ar[0] = uhs_builtin("+"); rt->ar[1] = UHS_MKINT(1);
  rt->ar[2] = (W)f_gc_code; rt->ar[3] = (W)f_accept; rt->ar[4] = bytes;
  result = uhs_call_known(rt,(W)uhs_fun_selectPacked,5);
  check(as_int(rt,result) == 10,"selected byte fold lost its owner");
}

/* An overflowing intermediate would require a box if materialized. The
   mapper moves the remaining spine and clears the registers at every step. */
static void check_list_fold(UhsRT *rt) {
  W row = uhs_mk_cons(rt,UHS_MKINT(42),uhs_mk_nil(rt));
  rt->ar[4] = uhs_mk_cons(rt,row,uhs_mk_nil(rt));
  rt->ar[0] = uhs_builtin("+"); rt->ar[1] = UHS_MKINT(1);
  rt->ar[2] = uhs_builtin("head"); rt->ar[3] = (W)f_accept;
  W selected = uhs_call_known(rt,(W)uhs_fun_foldSelect,5);
  check(as_int(rt,selected) == 43,"selected fold lost its item during predicate GC");
  W xs = uhs_mk_string(rt,"abc");
  rt->ar[3] = xs;
  rt->ar[1] = uhs_mk_int(rt,INT64_MAX);
  rt->ar[0] = uhs_builtin("*");
  rt->ar[2] = (W)f_gc_code;
  size_t before = rt->alloced;
  W result = uhs_call_known(rt,(W)uhs_fun_foldMap,4);
  /* (2^63-1) times an even number wraps to its negation. */
  check(as_int(rt,result) == -'a'*'b'*'c',"strict product across GC");
  check(rt->alloced == before,"strict product boxed an intermediate");
}

/* With a low large-space threshold, force several growth steps and then
   repeated copies at constant capacity. Only one scoped root owns the list. */
static void check_survivors(UhsRT *rt) {
  W xs = uhs_mk_nil(rt);
  UhsRoot root;
  root.slot = &xs; root.next = rt->roots; rt->roots = &root;
  for (int i = 1; i <= 4096; ++i) xs = uhs_mk_cons(rt,UHS_MKINT(i),xs);
  for (int i = 4096; i > 0; --i) {
    if (i % 512 == 0) uhs_gc(rt);
    check(UHS_ISPTR(xs) && xs && ((W *)xs)[1] == UHS_MKINT(i),"corrupt relocated list");
    xs = ((W *)xs)[2];
  }
  check(xs == uhs_mk_nil(rt),"corrupt relocated list tail");
  rt->roots = root.next;
}

int main(int argc, char **argv) {
  UhsRT rt_storage;
  UhsRT *rt = &rt_storage;
  W pap, value, list, mapped, action, bound, thunk;
  UhsRoot rv, rl, rm, ra, rb, rt_;
  static const char *names[] = {
    "+", "-", "*", "div", "mod", "quot", "rem", "/", "**", "^",
    "==", "/=", "<", "<=", ">", ">=", "min", "max", "&&", "||", "not",
    "negate", "id", "const", "flip", ".", "$", "seq", "++", "!!",
    "head", "tail", "null", "length", "reverse", "concat", "map", "filter",
    "concatMap", "foldr", "and", "or", "fst", "snd", "show", "error",
    "undefined", "ord", "chr", "print", "putStr", "putStrLn", "putChar",
    "getLine", "getChar", "return", ">>=", ">>", "fmap", "enumFrom",
    "enumFromTo", "enumFromThen", "enumFromThenTo"
  };
  size_t i;
  (void)argc;
  (void)argv;
  uhs_main(argc, argv, rt);

  for (i = 0; i < sizeof(names) / sizeof(names[0]); i++)
    check(uhs_builtin(names[i]) != 0, names[i]);
  check(uhs_builtin("otherwise") == 0, "otherwise belongs to the emitter");
  check(uhs_builtin("True") == 0, "constructors belong to the emitter");
  check(uhs_builtin("unknown") == 0, "unknown builtin");

  /* Generated saturation through PAP1 and PAP2, then overapplication via a
     second apply (const id returns a function). */
  pap = uhs_apply(rt, (W)f_sum3, UHS_MKINT(10));
  check((*(UhsInfo **)pap)->tag == TAG_PAP, "FUN underapplication makes PAP");
  check((*(UhsInfo **)pap)->size == 2 && (*(UhsInfo **)pap)->arity == 1,
        "PAP1 layout");
  pap = uhs_apply(rt, pap, UHS_MKINT(20));
  check((*(UhsInfo **)pap)->size == 3 && (*(UhsInfo **)pap)->arity == 2,
        "PAP2 layout");
  check(as_int(rt, uhs_apply(rt, pap, UHS_MKINT(12))) == 42, "PAP saturation");
  value = apply2(rt, uhs_builtin("const"), uhs_builtin("id"), UHS_MKINT(0));
  check(as_int(rt, uhs_apply(rt, value, UHS_MKINT(9))) == 9, "repeated apply");

  rt->ar[0] = UHS_MKINT(12);
  rt->ar[1] = UHS_MKINT(20);
  rt->ar[2] = UHS_MKINT(10);
  size_t before = rt->alloced;
  check(as_int(rt,uhs_apply_many(rt,(W)f_sum3,3,0)) == 42,"indirect saturated call");
  check(before == rt->alloced,"saturated call allocated intermediate PAPs");
  pap = uhs_apply_many(rt,(W)f_sum3,2,0);
  check(uhs_info_at((W *)pap)->arity == 2,"batched partial application");
  check(as_int(rt,uhs_apply(rt,pap,UHS_MKINT(10))) == 42,"batched PAP result");
  pap = uhs_apply(rt,(W)f_sum3,UHS_MKINT(12));
  rt->ar[0] = UHS_MKINT(20);
  rt->ar[1] = UHS_MKINT(10);
  check(as_int(rt,uhs_apply_many(rt,pap,2,0)) == 42,"batched PAP merge");
  thunk = uhs_alloc(rt,2);
  ((W *)thunk)[0] = (W)&i_gc_fun;
  rt->ar[0] = UHS_MKINT(12);
  rt->ar[1] = UHS_MKINT(20);
  rt->ar[2] = UHS_MKINT(10);
  check(as_int(rt,uhs_apply_many(rt,thunk,3,0)) == 42,"arguments survive GC and register clobber");

  thunk = uhs_alloc(rt, 2);
  ((W *)thunk)[0] = (W)&i_thunk;
  ((W *)thunk)[1] = 0;
  rt_.slot = &thunk;
  rt_.next = rt->roots;
  rt->roots = &rt_;
  check(as_int(rt, thunk) == 42 && as_int(rt, thunk) == 42 && thunk_entries == 1,
        "thunk evaluation and IND update");
  check((*(UhsInfo **)thunk)->tag == TAG_IND, "updated thunk has IND info");
  rt->roots = rt_.next;

  /* A moving GC in the entry must leave room for the subsequent IND update. */
  value = uhs_mk_double(rt, 3.5);
  rv.slot = &value; rv.next = rt->roots; rt->roots = &rv;
  thunk = uhs_alloc(rt, 2);
  ((W *)thunk)[0] = (W)&i_gc_thunk;
  ((W *)thunk)[1] = 0;
  rt_.slot = &thunk; rt_.next = rt->roots; rt->roots = &rt_;
  check(as_int(rt, thunk) == 42, "GC during generated thunk entry");
  check(uhs_double_val(value) == 3.5, "IND update does not overwrite next node");
  rt->roots = rv.next;

  check(as_int(rt, apply2(rt, uhs_builtin("+"), UHS_MKINT(20), UHS_MKINT(22))) == 42,
        "+");
  check(as_int(rt, apply2(rt, uhs_builtin("div"), UHS_MKINT(-7), UHS_MKINT(2))) == -4,
        "div floors");
  check(as_int(rt, apply2(rt, uhs_builtin("mod"), UHS_MKINT(-7), UHS_MKINT(2))) == 1,
        "mod follows divisor");
  check(as_int(rt, apply2(rt, uhs_builtin("quot"), UHS_MKINT(-7), UHS_MKINT(2))) == -3,
        "quot truncates");
  check(as_int(rt, apply2(rt, uhs_builtin("rem"), UHS_MKINT(-7), UHS_MKINT(2))) == -1,
        "rem truncates");
  check(as_int(rt, apply2(rt, uhs_builtin("^"), UHS_MKINT(3), UHS_MKINT(4))) == 81,
        "integer power");
  {
    W x = uhs_mk_double(rt, 9.0), y, d;
    UhsRoot rx, ry;
    rx.slot = &x; rx.next = rt->roots; rt->roots = &rx;
    y = uhs_mk_double(rt, 0.5);
    ry.slot = &y; ry.next = rt->roots; rt->roots = &ry;
    d = apply2(rt, uhs_builtin("**"), x, y);
    check(uhs_double_val(uhs_eval(rt, d)) > 2.999999999999 &&
          uhs_double_val(uhs_eval(rt, d)) < 3.000000000001, "double power");
    rt->roots = rx.next;
  }

  list = apply2(rt, uhs_builtin("enumFromTo"), UHS_MKINT(1), UHS_MKINT(5));
  rl.slot = &list;
  rl.next = rt->roots;
  rt->roots = &rl;
  check(as_int(rt, apply1(rt, uhs_builtin("length"), list)) == 5, "enumFromTo/length");
  check(as_int(rt, list_head(rt, apply1(rt, uhs_builtin("reverse"), list))) == 5,
        "reverse/head");
  mapped = apply2(rt, uhs_builtin("map"), uhs_builtin("negate"), list);
  rm.slot = &mapped;
  rm.next = rt->roots;
  rt->roots = &rm;
  check(as_int(rt, list_head(rt, mapped)) == -1, "lazy map head");
  check(as_int(rt, apply1(rt, uhs_builtin("length"), mapped)) == 5, "lazy map tail");
  value = apply2(rt, uhs_builtin("filter"), (W)f_even, list);
  rv.slot = &value;
  rv.next = rt->roots;
  rt->roots = &rv;
  check(as_int(rt, apply1(rt, uhs_builtin("length"), value)) == 2, "filter");
  check(as_int(rt, apply3(rt, uhs_builtin("foldr"), uhs_builtin("+"),
                          UHS_MKINT(0), list)) == 15, "foldr");
  check(as_int(rt, list_head(rt, list_tail(rt, value))) == 4, "filter tail");
  check(as_int(rt, apply2(rt, uhs_builtin("!!"), list, UHS_MKINT(2))) == 3, "!!");
  mapped = apply2(rt, uhs_builtin("++"), value, list);
  check(as_int(rt, apply1(rt, uhs_builtin("length"), mapped)) == 7, "lazy ++");
  mapped = uhs_mk_cons(rt, list, uhs_mk_nil(rt));
  check(as_int(rt, apply1(rt, uhs_builtin("length"),
                          apply1(rt, uhs_builtin("concat"), mapped))) == 5, "concat");
  mapped = apply2(rt, uhs_builtin("map"), (W)f_even, list);
  check(bool_value(rt, apply1(rt, uhs_builtin("or"), mapped)), "or");
  check(!bool_value(rt, apply1(rt, uhs_builtin("and"), mapped)), "and");
  mapped = apply2(rt, uhs_builtin("enumFromTo"), UHS_MKINT(1), UHS_MKINT(1));
  {
    W singleton = apply1(rt, uhs_builtin("const"), mapped);
    UhsRoot rs;
    rs.slot = &singleton; rs.next = rt->roots; rt->roots = &rs;
    value = apply2(rt, uhs_builtin("concatMap"), singleton, list);
    check(as_int(rt, apply1(rt, uhs_builtin("length"), value)) == 5, "concatMap");
    rt->roots = rs.next;
  }

  check(as_int(rt, apply3(rt, uhs_builtin("flip"), uhs_builtin("-"),
                          UHS_MKINT(2), UHS_MKINT(10))) == 8, "flip");
  check(as_int(rt, apply3(rt, uhs_builtin("."), uhs_builtin("negate"),
                          uhs_builtin("negate"), UHS_MKINT(5))) == 5, "composition");
  check(as_int(rt, apply2(rt, uhs_builtin("$"), uhs_builtin("negate"),
                          UHS_MKINT(5))) == -5, "$");
  check(as_int(rt, apply2(rt, uhs_builtin("seq"), UHS_MKINT(1),
                          UHS_MKINT(2))) == 2, "seq");
  check(as_int(rt, apply2(rt, uhs_builtin("min"), UHS_MKINT(3),
                          UHS_MKINT(4))) == 3, "min");
  check(as_int(rt, apply2(rt, uhs_builtin("max"), UHS_MKINT(3),
                          UHS_MKINT(4))) == 4, "max");
  check(bool_value(rt, apply2(rt, uhs_builtin("<"), UHS_MKCHAR('a'),
                              UHS_MKCHAR('b'))), "Char comparison");
  check(as_int(rt, apply1(rt, uhs_builtin("ord"), UHS_MKCHAR('A'))) == 65, "ord");
  check(UHS_CHARVAL(apply1(rt, uhs_builtin("chr"), UHS_MKINT(65))) == 'A', "chr");

  {
    W infinite = apply1(rt, uhs_builtin("enumFrom"), UHS_MKINT(7));
    UhsRoot ri;
    ri.slot = &infinite;
    ri.next = rt->roots;
    rt->roots = &ri;
    check(as_int(rt, list_head(rt, infinite)) == 7, "enumFrom head");
    infinite = list_tail(rt, infinite);
    check(as_int(rt, list_head(rt, infinite)) == 7 + 1, "enumFrom lazy tail");
    check(as_int(rt, apply3(rt, uhs_builtin("foldr"), uhs_builtin("const"),
                            UHS_MKINT(0), infinite)) == 8, "lazy foldr");
    rt->roots = ri.next;
  }

  check_string(rt, apply1(rt, uhs_builtin("show"), UHS_MKINT(-42)), "-42");
  check_string(rt, apply1(rt, uhs_builtin("show"), UHS_MKCHAR('x')), "'x'");
  check_string(rt, apply1(rt, uhs_builtin("show"), uhs_mk_string(rt, "hi")),
               "\"hi\"");
  check(bool_value(rt, apply2(rt, uhs_builtin("=="), uhs_mk_string(rt, "abc"),
                              uhs_mk_string(rt, "abc"))), "structural String equality");

  {
    W pair = uhs_alloc(rt, 3);
    ((W *)pair)[0] = (W)&i_pair;
    ((W *)pair)[1] = UHS_MKINT(11);
    ((W *)pair)[2] = UHS_MKINT(22);
    check(as_int(rt, apply1(rt, uhs_builtin("fst"), pair)) == 11, "fst");
    check(as_int(rt, apply1(rt, uhs_builtin("snd"), pair)) == 22, "snd");
  }

  /* Building an IO action is pure.  The visible output is produced only by
     perform_io, and bind/fmap feed results back through generated closures. */
  action = apply1(rt, uhs_builtin("putStr"), uhs_mk_string(rt, "delayed-io\n"));
  ra.slot = &action;
  ra.next = rt->roots;
  rt->roots = &ra;
  check((*(UhsInfo **)uhs_eval(rt, action))->tag == TAG_FUN, "IO is FUN arity 1");
  check((*(UhsInfo **)uhs_eval(rt, action))->arity == 1, "IO world arity");
  value = uhs_perform_io(rt, action);
  check((*(UhsInfo **)value)->tag == 6, "putStr returns ()");
  action = apply1(rt, uhs_builtin("return"), UHS_MKINT(20));
  bound = apply2(rt, uhs_builtin(">>="), action, (W)f_return_succ);
  rb.slot = &bound;
  rb.next = rt->roots;
  rt->roots = &rb;
  check(as_int(rt, uhs_perform_io(rt, bound)) == 21, "IO return/bind");
  action = apply1(rt, uhs_builtin("return"), UHS_MKINT(5));
  action = apply2(rt, uhs_builtin("fmap"), uhs_builtin("negate"), action);
  check(as_int(rt, uhs_perform_io(rt, action)) == -5, "IO fmap");

  /* Force multiple collections while the top-level list is rooted. */
  list = apply2(rt, uhs_builtin("enumFromTo"), UHS_MKINT(1), UHS_MKINT(20000));
  check(as_int(rt, apply1(rt, uhs_builtin("length"), list)) == 20000, "GC stress");
  uhs_gc(rt);
  check(as_int(rt, list_head(rt, list)) == 1, "root survives explicit GC");

  rt->roots = 0;
  check_packed_folds(rt);
  check_list_fold(rt);
  check_strings(rt);
  check_short_strings(rt);
  check_literal_order(rt);
  check_list_runs(rt);
  check_list_identities(rt);
  check_delayed_calls(rt);
  check_updated_operands(rt);
  check_evacuation(rt);
  check_group(rt);
  check_ranges(rt);
  check_slices(rt);
  check_search(rt);
  check_flatten(rt);
  check_survivors(rt);
  puts("runtime_direct_test: ok");
  return 0;
}
