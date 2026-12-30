import csv

with open("weather.csv", "r", encoding="utf-8") as f:
    rows=list(csv.reader(f))[4:] #3 metadata and column headers making 4 total
with open("data.h", "w", encoding="utf-8") as out:
    out.write("{")
    for r in rows:
        if len(r) >= 7 and r[1] != "":
           out.write(','.join(r[1:7]))
           out.write(",\n")
    out.write("};\n")