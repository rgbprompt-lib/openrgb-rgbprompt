#!/usr/bin/env python3
import subprocess, sys, os

def deps(path):
    out = subprocess.check_output(["otool","-L",path], text=True)
    return [l.split()[0] for l in out.splitlines()[1:] if l.strip()]

def rpaths(path):
    out = subprocess.check_output(["otool","-l",path], text=True)
    lines = out.splitlines()
    rp=[]
    for i,l in enumerate(lines):
        if "LC_RPATH" in l:
            for j in range(i+1, min(i+4,len(lines))):
                s=lines[j].strip()
                if s.startswith("path "):
                    rp.append(s.split("path ",1)[1].split(" (offset")[0])
                    break
    return rp

def resolve(ref, loading, main_dir):
    if ref.startswith("/"):
        return ref
    if ref.startswith("@executable_path/"):
        return os.path.normpath(os.path.join(main_dir, ref[len("@executable_path/"):]))
    if ref.startswith("@loader_path/"):
        return os.path.normpath(os.path.join(os.path.dirname(loading), ref[len("@loader_path/"):]))
    if ref.startswith("@rpath/"):
        suffix=ref[len("@rpath/"):]
        bases=[main_dir, os.path.dirname(loading)]
        for b in bases:
            for rp in list(rpaths(loading))+list(rpaths(sys.argv[1])):
                rp2=rp.replace("@executable_path",main_dir).replace("@loader_path",os.path.dirname(loading))
                p=os.path.normpath(os.path.join(rp2,suffix))
                if os.path.exists(p): return p
        return "@UNRESOLVED:"+ref
    return "@UNKNOWN:"+ref

main=os.path.abspath(sys.argv[1])
main_dir=os.path.dirname(main)
root=os.path.abspath(sys.argv[2])
seen=set(); queue=[main]; bad=[]; homebrew=[]
while queue:
    cur=queue.pop(0)
    if cur in seen: continue
    seen.add(cur)
    if not cur.startswith("/System/") and not cur.startswith("/usr/lib/"):
        if not os.path.abspath(cur).startswith(root+os.sep):
            bad.append(cur)
    if "/opt/homebrew" in cur or "/usr/local" in cur:
        homebrew.append(cur)
    for d in deps(cur):
        r=resolve(d,cur,main_dir)
        print(f"{os.path.relpath(cur,root)} -> {d} => {os.path.relpath(r,root) if r.startswith(root) else r}")
        if r.startswith("@UNRESOLVED") or r.startswith("@UNKNOWN"):
            bad.append(cur+" => "+r)
        elif r.startswith("/System/") or r.startswith("/usr/lib/"):
            pass
        elif os.path.exists(r):
            queue.append(r)
        else:
            bad.append(cur+" => "+r)
print("\n=== images in closure ===")
for s in sorted(seen):
    print(os.path.relpath(s,root) if s.startswith(root) else s)
print("\n=== qt check ===")
qt=[p for p in seen if any(k in p.lower() for k in ("qtcore","qtgui","qtwidgets","qtdbus","qt6","qt5","qtquick","qml"))]
print("Qt images:", qt or "NONE")
print("Homebrew-prefixed images:", homebrew or "NONE")
print("Unresolved/out-of-root:", bad or "NONE")
sys.exit(1 if (bad or qt or homebrew) else 0)
