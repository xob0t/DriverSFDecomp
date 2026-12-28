"""Field naming rules shared by the parser and offline registry reports."""
import re

PAD = re.compile(r"^(?:m_)?_*pad(?:ding)?(?:_|\d|$)", re.I)
HEX_PAD = re.compile(r"m_pad([A-F][0-9A-F]{1,7})")


def is_padding(field):
    name = field["name"]
    if PAD.match(name):
        return True
    # m_padC0 and m_padCD encode byte offsets. Avoid extending the prefix
    # heuristic to unrelated names or accepting unmeasured suffixes.
    match = HEX_PAD.fullmatch(name)
    return match is not None and field.get("offset") == int(match[1], 16)


# Names that are spelled differently in the portable C headers.
MATH = {"vec3f": "Vec3f", "vec4f": "Vec4f", "mat44f": "Mat44f"}
ENGINE_VIEW = re.compile(r"(?:\w*Engine(?:Directory)?|EngineInstance)$")


def key(name):
    # Only unqualified portable C names use the dsf_ spelling convention.
    if not name.startswith("dsf_") or "::" in name:
        return name
    return MATH.get(name[4:], name[4:])


def engine_view(name, entry):
    # A dedicated owner such as VoiceChatEngine outranks the suffix heuristic.
    return name == "Engine" or (ENGINE_VIEW.fullmatch(name) and not entry.get("symbols")
                                and not any(d["path"].startswith("types/") and
                                            ("fields" in d or d["kind"] == "typedef")
                                            for d in entry.get("definitions", ())))


def portable_headers(types, name):
    """Include records named by portable typedefs without counting a tag twice."""
    headers = []
    for d in types.get(name, {}).get("definitions", []):
        if not d["path"].startswith("types/"):
            continue
        if "fields" in d:
            headers.append(d)
        elif d["kind"] == "typedef":
            target = re.sub(r"^(?:struct|class|union) ", "", d.get("record_target", d["target"]))
            if key(target) == name:
                continue  # The tag is already in this entry.
            for h in types.get(key(target), {}).get("definitions", []):
                if (h["name"] == target and "fields" in h and h["path"].startswith("types/")
                        and h not in headers):
                    headers.append(h)
    return headers
