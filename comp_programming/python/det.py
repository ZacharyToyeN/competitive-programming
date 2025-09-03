# Why is it 15p
# Oh because you have no time

# Sub matrix a - sub matrix b + sub matrix c - sub matrix d
N = int(input()) # Matrix size
matrix = []
for i in range(N):
    matrix.append(list(map(int, input().split())))


def determinant_rec(matrix, total = 0):
    if not matrix:
        return
    if len(matrix) == 1:
        return matrix[0][0] # Only user input

    if len(matrix) == 2:
        return matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0] # 2 x 2 matrix determinant
    for i in range(len(matrix)): # Number of sub matrixs
        top = matrix[0]
        col = []
        sub_matrix = matrix[1:] # Remove the row
        for j in sub_matrix:
            col.append(j[i])
            j.pop(i) # Remove the column
        if i % 2 == 0:
            sign = 1
        else:
            sign = -1
        sub_det = determinant_rec(sub_matrix)
        # Re added so that there are no more copying, less memory
        for count, k in enumerate(sub_matrix):
            k.insert(i, col[count])
        sub_matrix = [top] + sub_matrix
        total = total + (sign * sub_det * matrix[0][i])
    return total

print(determinant_rec(matrix)%(1000000007))
