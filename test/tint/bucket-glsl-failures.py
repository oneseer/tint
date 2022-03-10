#!/usr/bin/python3
import os
import collections

filedict = collections.defaultdict(list)

for root, dirs, files in os.walk("test"):
    for name in files:
        if name.endswith(".expected.glsl"):
            path = os.path.join(root, name)
            file = open(path, "r")
            for line in file:
                if line.startswith("ERROR"):
                    s = line.split(":", 3)
                    errormsg = s[3].rstrip()
                    filedict[errormsg].append(path)
                    break

for key in sorted(filedict, key=lambda key: len(filedict[key]), reverse=True):
    print(len(filedict[key]), "~", key)
