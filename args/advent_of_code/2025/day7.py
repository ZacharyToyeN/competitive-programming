from aocd import get_data
text = [i.split("\n") for i in get_data(session="53616c7465645f5f2bce1af682117c0ac1625ea687dd1e8225309ed67d0fd9a8aa2761414afa1b5819b2830b49e42d948ced9f2d9c805bc8c61eebaa64911991", day=7, year=2025).split("\n")]

# text = [".......S.......",
# "...............",
# ".......^.......",
# "...............",
# "......^.^......",
# "...............",
# ".....^.^.^.....",
# "...............",
# "....^.^...^....",
# "...............",
# "...^.^...^.^...",
# "...............",
# "..^...^.....^..",
# "...............",
# ".^.^.^.^.^...^.",
# "...............",
# ]
text = [list(text[i][0]) for i in range(len(text))]
ans = 0
for i in range(len(text)):
    for j in range(len(text[i])):
        # print(i,j,text[i][j],)
        if text[i][j] == "S":
            text[i+1][j] = "|"
            # print("ya")
        if i!=0 and text[i][j] == "^" and text[i-1][j] == "|":
            if(j!=0): text[i][j-1] = "|"
            if(j!=len(text[i])-1): text[i][j+1] = "|"
            ans+=1
        if i!=0 and text[i-1][j] == "|" and text[i][j] == ".":
            text[i][j] = "|"
# for i in text:
#     print(i)
# print(text[-1].count("|"))
print(ans)

text = [i.split("\n") for i in get_data(session="53616c7465645f5f2bce1af682117c0ac1625ea687dd1e8225309ed67d0fd9a8aa2761414afa1b5819b2830b49e42d948ced9f2d9c805bc8c61eebaa64911991", day=7, year=2025).split("\n")]

# text = [".......S.......",
# "...............",
# ".......^.......",
# "...............",
# "......^.^......",
# "...............",
# ".....^.^.^.....",
# "...............",
# "....^.^...^....",
# "...............",
# "...^.^...^.^...",
# "...............",
# "..^...^.....^..",
# "...............",
# ".^.^.^.^.^...^.",
# "...............",
# ]
text = [list(text[i][0]) for i in range(len(text))]
for i in range(len(text)):
    for j in range(len(text[i])):
        if text[i][j] == ".":
            text[i][j] = 0

ans = 0
for i in range(len(text)):
    for j in range(len(text[i])):
        # print(i,j,text[i][j],)
        if text[i][j] == "S":
            text[i][j] = 1
            # print("ya")
        if i!=0 and text[i][j] == "^":
            if(j!=0): text[i][j-1] += text[i-1][j]
            if(j!=len(text[i])-1): text[i][j+1] += text[i-1][j]
        if i!=0 and text[i-1][j] != "^" and text[i][j] != "^":
            text[i][j] += text[i-1][j]
# for i in text:
#     print(i)
# print(ans)
for i in range(len(text[-1])):
    if isinstance(text[-1][i], int):
        ans += text[-1][i]
print(ans)