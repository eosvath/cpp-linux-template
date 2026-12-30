#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Makes the mocks of all Linux system calls, and their tests, from mocks/syscalls.def.

    tools/make_syscall_mocks.py            writes the files again
    tools/make_syscall_mocks.py --check    says whether they are up to date, and whether every
                                           number of this machine's kernel headers has a mock

What it makes is kept in the repository, so that building needs no Python:

    mocks/generated/functions.inc   the calls that libc has a function for
    mocks/generated/syscalls.inc    those that are reached by syscall(SYS_name, ...)
    mocks/generated/names.inc       every name that mock_calls() takes
    mocks/wrapped_calls.txt         the linker's options
    tests/mocks/*_test.cpp          each mock called once, every parameter expected
"""

import dataclasses
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
DEFINITIONS = ROOT / "mocks/syscalls.def"
NOTICE = ("// SPDX-License-Identifier: Apache-2.0\n"
          "// Made by tools/make_syscall_mocks.py from mocks/syscalls.def. Change those, not this.\n")

# These never return: the test ends where they are called.
ENDING = {"_exit", "exit", "exit_group"}
# Library functions that give the error number itself, and leave errno alone.
ERROR_AS_RESULT = {"clock_nanosleep", "posix_fadvise", "pthread_kill", "pthread_sigmask"}
# The kernel answers 20 to -19 as 1 to 40, as a negative answer is an error.
NICENESS = {"getpriority", "nice"}
UNSIGNED = {"unsigned int", "uid_t", "gid_t", "mode_t"}  # as a result: such a call cannot fail
NEVER_FAILING = {"getpagesize"}  # declared constant, so the compiler may ask once for all
NULL_ON_FAILURE = {"getcwd"}  # the other pointers are -1 then


@dataclasses.dataclass
class Parameter:
    """One parameter of a call, and what the mock does with it."""

    text: str   # as in the manual page
    name: str
    type: str   # as a C++ parameter has it
    kinds: set  # of: value text in out address function list
    size: str   # C++ for the bytes it is read, when `in` is among the kinds
    count: str  # how many elements the manual page says it has, or ""


@dataclasses.dataclass
class Call:
    line: str
    name: str
    result: str
    parameters: list
    variadic: bool


def split(text):
    """The parameters of a definition: at the commas outside all brackets and comments."""
    parts, depth, at, comment = [], 0, 0, False
    for index, letter in enumerate(text):
        if text.startswith("/*", index) or text.startswith("*/", index):
            comment = text.startswith("/*", index)
        depth += (letter in "([") - (letter in ")]")
        if letter == "," and depth == 0 and not comment:
            parts.append(text[at:index].strip())
            at = index + 1
    return [*parts, text[at:].strip()]


def spaced(kind):
    """`struct x **` from `struct x * *`."""
    return re.sub(r"\*\s+(?=\*)", "*", re.sub(r"\s*\*", " *", kind)).strip()


def parameter_of(text):
    text, _, note = (part.strip() for part in text.partition("/*"))
    note = note.removesuffix("*/").strip()
    if function := re.match(r"(.*)\(\*(\w+)\)(.*)$", text):
        return Parameter(text, function[2], text, {"function"}, "", "")
    base, name, _, count = re.match(r"(.*?)(\w+)(\[(.*)\])?$", text).groups()
    base = base.strip()
    array = text.endswith("]")
    kind = spaced(base + " *") if array else spaced(base)
    if base == "char *const" and array:
        return Parameter(text, name, "char *const *", {"list"}, "", "")
    if "*" not in kind and kind != "caddr_t" and not note:
        return Parameter(text, name, kind, {"function"} if kind == "sighandler_t" else {"value"}, "", "")
    element = base if array else base.removesuffix("*").strip()
    constant = element.startswith("const ")
    plain = element.removeprefix("const ")
    if note.startswith("address"):
        kinds = {"address"} | ({"out"} if "out" in note else set())
    elif note:
        kinds = set(re.findall(r"\b(?:in|out)\b", note.split(":")[0]))
    elif not array and constant and plain == "char":
        kinds = {"text"}
    elif not array and plain == "void":
        kinds = {"address"}
    else:
        kinds = {"in"} if constant else {"out"}
    size = ""
    if "in" in kinds:
        if ":" in note:
            size = note.split(":")[1].strip().removesuffix("bytes").strip()
        elif array:
            size = count if plain in ("void", "char") else f"{count} * sizeof(*{name})"
        else:
            size = f"size_of({name})"
    return Parameter(text, name, kind, kinds, size, count or "")


def read_definitions():
    """The calls of each section, and the lines of those that hold none."""
    sections, section = {}, None
    for line in DEFINITIONS.read_text().splitlines():
        line = line.split("#")[0].strip()
        if line.startswith("["):
            section = sections.setdefault(line.strip("[]"), [])
        elif line and section is not None:
            section.append(line)
    calls = {}
    for name in ("functions", "syscall"):
        calls[name] = []
        for line in sections[name]:
            result, called, inside = re.match(r"(.*?)(\w+)\((.*)\);$", line).groups()
            parts = [] if inside == "void" else split(inside)
            calls[name].append(Call(line, called, spaced(result),
                                    [parameter_of(part) for part in parts if part != "..."],
                                    "..." in parts))
    same = [tuple(part.strip() for part in line.split("=")) for line in sections["same"]]
    since = dict(line.split() for line in sections["since"])
    return calls, same, since, sections["none"]


# --- The mocks ---------------------------------------------------------------------------------

def declared(parameter):
    """How a C++ function declares it."""
    if parameter.kinds == {"function"} and "(*" in parameter.type:
        return parameter.type
    return f"{parameter.type} {parameter.name}".replace("* ", "*")


def handed_on(parameter):
    """The parameter as CppUMock gets it."""
    name, lines = parameter.name, []
    if "value" in parameter.kinds:
        lines.append(f'.withParameter("{name}", plain({name}))')
    if "text" in parameter.kinds:
        lines.append(f'.withParameter("{name}", {name})')
    if "in" in parameter.kinds:
        lines.append(f'.withParameter("{name}", bytes({name}), {name} == nullptr ? 0 : {parameter.size})')
    if "address" in parameter.kinds:
        lines.append(f'.withParameter("{name}", address({name}))')
    if "function" in parameter.kinds:
        lines.append(f'.withParameter("{name}", function({name}))')
    if "list" in parameter.kinds:
        lines.append(f'.withParameterOfType("{TEXTS}", "{name}", {name})')
    if "out" in parameter.kinds:
        lines.append(f'.withOutputParameter("{name}", output({name}))')
    return lines


TEXTS = "char *const []"


def body(call, name):
    parameters = ", ".join(declared(one) for one in call.parameters)
    chain = "".join(f"\n        {line}" for one in call.parameters for line in handed_on(one))
    return f'MockActualCall& {name}({parameters}) {{\n    return mock().actualCall("{call.name}"){chain};\n}}\n'


def answered(call, given, of_function):
    """The expression that makes the call's result of CppUMock's answer."""
    if call.name in ENDING:
        return f"end_test({given})"
    if of_function and call.name in ERROR_AS_RESULT:
        return f"error_of({given})"
    if of_function and call.name in NICENESS:
        return f"niceness({given})"
    if of_function and call.name in NULL_ON_FAILURE:
        return f"answer<{call.result}, nullptr>({given})"
    return f"answer<{call.result if of_function else 'long'}>({given})"


def guarded(text, since):
    """Only where libc has the function."""
    if since is None:
        return text
    major, minor = since.split(".")
    return f"#if __GLIBC_PREREQ({major}, {minor})\n{text}#endif\n"


def functions_inc(calls, same, since):
    parts = [NOTICE]
    for call in calls:
        if call.variadic:
            continue  # by hand, in syscall_mocks.cpp
        parameters = ", ".join(declared(one) for one in call.parameters)
        names = ", ".join(one.name for one in call.parameters)
        result = f"{call.result} ".replace("* ", "*")
        parts.append(guarded(
            f"// {call.line}\n{body(call, 'call_' + call.name)}"
            f"WRAPPED({call.name});\n"
            f"{result}__wrap_{call.name}({parameters}) QUIET({call.name}) {{\n"
            f'    if (is_mocked("{call.name}")) {{\n'
            f"        {'return ' if call.result != 'void' else ''}"
            f"{answered(call, f'call_{call.name}({names})', True)};\n    }}\n"
            f"    {'return ' if call.result != 'void' else ''}__real_{call.name}({names});\n}}\n",
            since.get(call.name)))
    parts.append("// Other names of the same functions: with 64-bit offsets, and as _FORTIFY_SOURCE calls them.\n"
                 + "".join(guarded(f"SAME({other}, {name});\n", since.get(other)) for other, name in same))
    return "\n".join(parts)


def syscalls_inc(calls, functions):
    known = {call.line: call for call in functions}
    bodies, entries = [], []
    for call in calls:
        name = f"call_{call.name}" if call.line in known else f"syscall_{call.name}"
        arguments = ", ".join(f"a[{index}]" for index in range(len(call.parameters)))
        text = "" if call.line in known else f"// {call.line}\n{body(call, name)}"
        if text:
            bodies.append(f"#ifdef SYS_{call.name}\n{text}#endif\n")
        # An unused parameter needs no name.
        taken = "const Arguments& a" if call.parameters else "const Arguments&"
        entries.append(f"#ifdef SYS_{call.name}\n"
                       f'    {{SYS_{call.name}, "{call.name}", []({taken}) -> long {{'
                       f" return {answered(call, f'{name}({arguments})', False)}; }}}},\n#endif\n")
    return "\n".join([NOTICE, *bodies, "constexpr Numbered numbered[] = {\n" + "".join(entries) + "};\n"])


def names_inc(calls):
    names = sorted({call.name for section in calls.values() for call in section} | {"syscall", "vfork"})
    return NOTICE + "".join(f'"{name}",\n' for name in names)


def wrapped_calls(calls, same):
    names = {call.name for call in calls["functions"]} | {other for other, _ in same}
    names |= {"syscall", "vfork", "__recv_chk", "__recvfrom_chk"}
    return "".join(f"-Wl,--wrap={name}\n" for name in sorted(names))


# --- Their tests ---------------------------------------------------------------------------------

def sample(parameter, index, counts):
    """Lines that set a parameter up, and those that expect it."""
    name, kind = parameter.name, parameter.type
    if "value" in parameter.kinds:
        value = 2 if name in counts else 10 + index
        return ([f"const auto {name} = number<{kind}>({value});"],
                [f'.withParameter("{name}", expected({name}))'], [])
    if "text" in parameter.kinds:
        return [f'const char* const {name} = "the {name}";'], [f'.withParameter("{name}", {name})'], []
    if "list" in parameter.kinds:
        return ([f"const List {name}{{\"one\", \"two\"}};"],
                [f'.withParameterOfType("{TEXTS}", "{name}", {name}.same())'], [])
    if "function" in parameter.kinds:
        kind = re.sub(r"\(\*\w+\)", "(*)", kind)
        return ([f"const auto {name} = reinterpret_cast<{kind}>(nothing);"],
                [f'.withParameter("{name}", nothing)'], [])
    setup = [f"Sample {name}{{{10 + index}}};"]  # in braces, as sigmask() is a macro
    expectations, checks = [], []
    if "in" in parameter.kinds:
        size = parameter.size
        element = re.sub(r"\s*\*$", "", kind)
        if size == f"size_of({name})":
            size = "_NSIG / 8" if element.endswith("sigset_t") else f"sizeof(std::remove_pointer_t<{kind}>)"
        elif size.startswith("size_in("):
            size = f"{name}.sized(24)"
        else:
            size = size.replace(f"sizeof(*{name})", f"sizeof(std::remove_pointer_t<{kind}>)")
            size = re.sub(r"^(\w+) \* ", r"static_cast<std::size_t>(\1) * ", size)
        expectations.append(f'.withParameter("{name}", {name}.before(), {size})')
    if "address" in parameter.kinds:
        constant = "const " if kind.startswith("const ") else ""
        expectations.append(f'.withParameter("{name}", static_cast<{constant}void*>({name}.place()))')
    if "out" in parameter.kinds:
        expectations.append(f'.withOutputParameterReturning("{name}", {name}.after(), Sample::size)')
        checks.append(f"{name}.check_written();")
    return setup, expectations, checks


def test_of(call, of_function):
    if call.name in ENDING or (of_function and call.variadic):
        return ""
    counts = set(re.findall(r"\w+", " ".join(one.count + " " + one.size for one in call.parameters)))
    setup, expectations, checks, arguments = [], [], [], []
    for index, parameter in enumerate(call.parameters):
        one, two, three = sample(parameter, index, counts)
        setup += one
        expectations += two
        checks += three
        given = parameter.name
        if "list" in parameter.kinds or parameter.kinds & {"in", "out", "address"}:
            given = f"{given}.as<{parameter.type}>()"
        arguments.append(given)
    if of_function:
        made = f"::{call.name}({', '.join(arguments)})"
        pointer = call.result.endswith("*") or call.result == "sighandler_t"
    else:
        made = f"::syscall({', '.join([f'SYS_{call.name}', *arguments])})"
        pointer = False
    expected = "".join(f"\n        {line}" for line in expectations)
    lines = ["mock_calls({\"" + call.name + "\"});", *setup]
    failing = (call.result not in UNSIGNED and call.result != "void" or not of_function) \
        and call.name not in NEVER_FAILING
    if call.result == "void" and of_function:
        lines += [f'mock().expectOneCall("{call.name}"){expected};', f"{made};", *checks]
    elif pointer:
        lines += [f'mock().expectOneCall("{call.name}"){expected}\n        .andReturnValue(somewhere());',
                  f"POINTERS_EQUAL(somewhere(), reinterpret_cast<void*>({made}));", *checks]
    else:
        special = of_function and call.name in NICENESS
        lines += [f'mock().expectOneCall("{call.name}"){expected}\n        .andReturnValue(7);',
                  f"LONGS_EQUAL({'13' if special else '7'}, {made});", *checks]
    if failing:
        ignored = ".ignoreOtherParameters()" if call.parameters else ""
        lines.append(f'mock().expectOneCall("{call.name}"){ignored}.andReturnValue(-EPERM);')
        if of_function and call.name in ERROR_AS_RESULT:
            lines.append(f"LONGS_EQUAL(EPERM, {made});")
        else:
            wrong = "nullptr" if call.name in NULL_ON_FAILURE else "reinterpret_cast<void*>(-1)"
            lines += ["errno = 0;",
                      f"POINTERS_EQUAL({wrong}, reinterpret_cast<void*>({made}));" if pointer
                      else f"LONGS_EQUAL(-1, {made});", "LONGS_EQUAL(EPERM, errno);"]
    group = "EveryFunction" if of_function else "EverySyscall"
    inside = "".join(f"    {line}\n" for line in lines)
    return f"TEST({group}, {call.name}) {{\n{inside}}}\n"


def tests(calls, since, of_function):
    group = "EveryFunction" if of_function else "EverySyscall"
    what = "library function" if of_function else "number of syscall()"
    file = "functions" if of_function else "syscalls"
    parts = [NOTICE + f"/** @file {file}_test.cpp @brief Every {what} once, with every parameter expected. */\n"
             '#include "every_call.hpp"\n', f"TEST_GROUP_BASE({group}, WithMockedCalls) {{}};\n"]
    for call in calls:
        if text := test_of(call, of_function):
            parts.append(guarded(text, since.get(call.name)) if of_function
                         else f"#ifdef SYS_{call.name}\n{text}#endif\n")
    return "\n".join(parts)


# --- What is written, and what is checked --------------------------------------------------------

def uncovered(calls, none):
    """The numbers in this machine's headers that have neither a mock nor a reason to have none."""
    known = {call.name for section in calls.values() for call in section} | set(none) | {"vfork"}
    # The file that the compiler takes: the machine's own, or the one that newer machines share.
    include = pathlib.Path("/usr/include")
    header = next(iter([*include.glob("*/asm/unistd_64.h"), include / "asm-generic/unistd.h"]))
    numbers = set(re.findall(r"#define __NR_(\w+)\s+\d", header.read_text()))
    # The shared one also has two that are no calls, and those of 32-bit machines.
    numbers -= {"syscalls", "arch_specific_syscall", "sync_file_range2"}
    numbers = {name for name in numbers if not name.endswith("time64")}
    return sorted(numbers - known)


def main():
    calls, same, since, none = read_definitions()
    files = {
        "mocks/generated/functions.inc": functions_inc(calls["functions"], same, since),
        "mocks/generated/syscalls.inc": syscalls_inc(calls["syscall"], [c for c in calls["functions"] if not c.variadic
                                                                        and c.name not in since]),
        "mocks/generated/names.inc": names_inc(calls),
        "mocks/wrapped_calls.txt": wrapped_calls(calls, same),
        "tests/mocks/functions_test.cpp": tests(calls["functions"], since, True),
        "tests/mocks/syscalls_test.cpp": tests(calls["syscall"], {}, False),
    }
    if sys.argv[1:] == ["--check"]:
        old = [name for name, text in files.items() if (ROOT / name).read_text() != text]
        missing = uncovered(calls, none)
        for name in old:
            print(f"{name} is not up to date: run tools/make_syscall_mocks.py")
        for name in missing:
            print(f"SYS_{name} has no mock: add its definition to mocks/syscalls.def")
        sys.exit(1 if old or missing else 0)
    if sys.argv[1:]:
        sys.exit(__doc__)
    for name, text in files.items():
        (ROOT / name).parent.mkdir(parents=True, exist_ok=True)
        (ROOT / name).write_text(text)
    print(f"{len(calls['functions'])} functions and {len(calls['syscall'])} numbers of syscall()")


if __name__ == "__main__":
    main()
