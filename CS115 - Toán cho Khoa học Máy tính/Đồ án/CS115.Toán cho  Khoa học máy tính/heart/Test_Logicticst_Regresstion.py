import pandas as pd

data = pd.read_csv("heart.csv", header = 0)

import numpy as np

target = np.array(data.values[:, 13])
print(target)
data = np.array(data.values)


def scale(A):
    max = A.max()
    min = A.min()
    return (A-min)/(max-min)

for i in range(0, 14):
    data[:, i] = scale(data[:, i])
print(data)

w = np.array([0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0])
b = 0
u = 0.3

def sigmoid_func(H):
    return 1.0 / (1.0 + np.exp(-H))


def prob_func(A, i):
    H0 = 0.0
    for k in range(13):
        H0 += A[i, k] * w[k]
    return H0 + b

for i in range(300):
    print(i)
    db = 0
    dW = np.array([0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0])
    for j in range(700):        
        for k in range(13):
            dW[k] += (sigmoid_func(prob_func(data, j)) - data[j, 13]) * data[j, k]
        db += sigmoid_func(prob_func(data, j)) - data[j, 13]
    for j in range(13):
        w[j] -= u * dW[j]/100
    b -= u * db / 100

predicted_result = np.array([])
for i in range(700, 1025):
    if sigmoid_func(prob_func(data, i)) >= 0.5:
        predicted_result = np.append(predicted_result, 1)
    else:
        predicted_result = np.append(predicted_result, 0)

evaluate = np.array([0.0, 0.0, 0.0, 0.0])

TP = FP = FN = TN = 0.0
# Thực hiện đếm số lượng các case của 4 trường hợp trên

for i in range(325):
    if predicted_result[i] == 1 and target[700 + i] == 1:
        TP += 1
    elif predicted_result[i] == 1 and target[700 + i] == 0:
        FP += 1
    elif predicted_result[i] == 0 and target[700 + i] == 0:
        TN += 1
    elif predicted_result[i] == 0 and target[700 + i] == 1:
        FN += 1

evaluate[0] = (TP + TN) / (TP + FP + TN + FN)
evaluate[1] = TP / (TP + FP)
evaluate[2] = TP / (TP + FN)
evaluate[3] = (2 * evaluate[1] * evaluate[2]) / (evaluate[1] + evaluate[2])
print("Accuracy Precision Recall F1: ")
print(evaluate)
print(TP,TN,FN,FP)