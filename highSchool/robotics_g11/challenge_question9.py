# Matrix determinant calculator
# Glad isn't not inversing matrices because that's no fun
# matrices are recursion
# https://dmoj.ca/submission/5232303
import copy

# Hard coded
matrix = [
    [-2,  -1,  2, ],
    [2,  1,  4, ],
    [-3,  3, -1,],
]
# matrix = [
#     [12, 12, 12, 12],
#     [54,  4,  3,  3],
#     [ 1,  7,  4,  5],
#     [ 2,  3,  3,  6],
# ]

# Sub matrix a - sub matrix b + sub matrix c - sub matrix d
N = len(matrix) # Matrix size


def determinant_rec(matrix, total = 0):
    # print(total)
    if not matrix:
        return
    if len(matrix) == 1:
        return matrix[0][0] # Only user input

    if len(matrix) == 2:
        # print(matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0])
        return matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0] # 2 x 2 matrix determinant

    for i in range(len(matrix)): # Number of sub matrixs

        sub_matrix = copy.deepcopy(matrix[1:]) # Remove the row
        # print(sub_matrix, matrix)
        for j in sub_matrix:
            j.pop(i) # Remove the column
        if i % 2 == 0:
            sign = 1
        else:
            sign = -1

        sub_det = determinant_rec(sub_matrix)
        # print("sub",sub_det)
        for z in sub_matrix: print(z)
        print("\n\n")
        total = total + (sign * sub_det * matrix[0][i])
        # print("total",total)
    return total

# print(sub_mat(matrix))
print(determinant_rec(matrix))