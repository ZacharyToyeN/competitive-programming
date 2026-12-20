[n:=int(input()),p:=[1]*n,[p.__setitem__(j,0)for i in range(2,n)if p[i] for j in range(i*i,n,i)],[print((str(i-2)+((p[i]+p[i-4])*i>4)*'*'))for i in range(2,n) if p[i-2]*(i>3)]]


n = int(input())
p = [1]*n
for i in range(2, n):
    if p[i]:
        for j in range(i*i, n,i):
            p[j]=0
    print((str(i-2)+((p[i]+p[i-4])*i>4)*'*')*p[i-2]*i>3)

# n = int(input())
# p = [1]*n
# for i in range(2, n):
#     if p[i]:
#         for j in range(i*i, n,i):
#             p[j]=0
#     print((str(i-2)+((p[i]+p[i-4])*i>4)*'*')*p[i-2]*i>3)



# [r:=range,n:=int(input()),p:=[1]*n,[p.__setitem__(j,0)for i in r(2,int(n**.5)+1)if p[i]for j in r(i*i,n,i)],[print(str(i)+((p[i+2]+p[i-2])*i>2)*'*'*p[i]) for i in r(2,n)if p[i]]]
# Updates
# Remove (n+3) -> n because never check over
# r:=range
# true & false -> 1 & 0

# n = int(input())
# p = [True] * (n+3)
# for i in range(2, int(n**0.5)+1):
#     if p[i]:
#         for j in range(i*i, n,i):
#             p[j] = False

# for i in range(2, n):
#     if(p[i]):
#         print(str(i)+(p[i+2] or p[i-2] and i!=2)*'*')











































































































































# def count_pattern_occurrences(x1, y1, x2, y2, pattern, grid):
#     MOD = 10**9 + 7
#     BASE_X = 911382323
#     BASE_Y = 972663749

#     # Precompute powers
#     powX = [1] * (max(x1, x2) + 1)
#     powY = [1] * (max(y1, y2) + 1)
#     for i in range(1, len(powX)):
#         powX[i] = (powX[i-1] * BASE_X) % MOD
#     for i in range(1, len(powY)):
#         powY[i] = (powY[i-1] * BASE_Y) % MOD

#     # Convert chars to ints ('x'->1, 'o'->2)
#     def val(c): return 1 if c == 'x' else 2

#     # Build prefix hash for 2D array
#     def build_hash(mat, w, h):
#         H = [[0]*(w+1) for _ in range(h+1)]
#         for i in range(1, h+1):
#             for j in range(1, w+1):
#                 H[i][j] = (val(mat[i-1][j-1])
#                            + BASE_X * H[i][j-1]
#                            + BASE_Y * H[i-1][j]
#                            - BASE_X * BASE_Y * H[i-1][j-1]) % MOD
#         return H

#     Hgrid = build_hash(grid, x2, y2)
#     Hpat = build_hash(pattern, x1, y1)
#     pattern_hash = Hpat[y1][x1]

#     # Helper: get subgrid hash in O(1)
#     def get_subhash(H, x, y, w, h):
#         # top-left corner (x, y), width=w, height=h
#         res = (H[y+h][x+w]
#                - BASE_X**w % MOD * H[y+h][x]
#                - BASE_Y**h % MOD * H[y][x+w]
#                + (BASE_X**w % MOD) * (BASE_Y**h % MOD) * H[y][x]) % MOD
#         return res

#     # Precompute power tables to avoid recomputation
#     powXw = [1] * (x2 + 1)
#     powYh = [1] * (y2 + 1)
#     for i in range(1, x2 + 1):
#         powXw[i] = (powXw[i-1] * BASE_X) % MOD
#     for i in range(1, y2 + 1):
#         powYh[i] = (powYh[i-1] * BASE_Y) % MOD

#     def get_hash_fast(H, x, y, w, h):
#         res = (H[y+h][x+w]
#                - powXw[w] * H[y+h][x]
#                - powYh[h] * H[y][x+w]
#                + powXw[w] * powYh[h] * H[y][x]) % MOD
#         return res

#     # Count matches
#     count = 0
#     for y in range(y2 - y1 + 1):
#         for x in range(x2 - x1 + 1):
#             if get_hash_fast(Hgrid, x, y, x1, y1) == pattern_hash:
#                 count += 1
#     return count


# # === Example usage ===
# x1, y1, x2, y2 = 4, 4, 10, 10
# pattern = [
#     "oxxo",
#     "xoox",
#     "xoox",
#     "oxxo"
# ]
# grid = [
#     "xxxxxxoxxo",
#     "oxxoooxoox",
#     "xooxxxxoox",
#     "xooxxxoxxo",
#     "oxxoxxxxxx",
#     "ooooxxxxxx",
#     "xxxoxxoxxo",
#     "oooxooxoox",
#     "oooxooxoox",
#     "xxxoxxoxxo"
# ]

# print(count_pattern_occurrences(x1, y1, x2, y2, pattern, grid))
