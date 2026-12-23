import pandas as pd
import numpy as np
import matplotlib as plt 
import random 

read = pd.read_csv('heart.csv', header = 0)
#print(read)

Y = np.array(read.values[:,13])
print(Y.shape)

data = np.array(read.values)
data = np.delete(data, [13], 1)

check = np.ones(1025)
check = check.reshape(-1,1)
data = np.concatenate((data, check), axis = 1)

def scale(A):
    max = A.max()
    min = A.min()
    return (A-min)/(max-min)

for i in range(0, 13):
    data[:, i] = scale(data[:, i])
#print(data)

Y_train = []
Y_test = []
for i in range (700):
    Y_train.append(Y[i])
for i in range (700, 1025):
    Y_test.append(Y[i])
Y_train = np.array(Y_train)
Y_test = np.array(Y_test)

X_train = data[0,:].reshape(1,14)
for i in range (1,700):
    X_train = np.concatenate((X_train, data[i,:].reshape(1,14)))
#print(X_train)

X_test = data[700,:].reshape(1,14)
for i in range (700, 1025):
    X_test = np.concatenate((X_test, data[i,:].reshape(1,14)))
#print(X_test)

history_cost = []
w = []
for i in range (14):
    w.append(random.uniform(1, 10))
#print(w)
lr = 1
n = len(Y_train)

def sigmoid(z):
    return 1.0 / (1 + np.exp(-z))
def predict(X, w):
    z = np.dot(X, w)
    return sigmoid(z)


def Logistics_regresstion(X, w, Y, lr):
    predictions = predict(X, w)
    gd = np.dot(X.T, (predictions - Y))
    gd /= n
    gd *= lr
    w_new = w - gd
    #cost = (-Y * np.log(predictions) - (1 - Y) * np.log(1 -predictions))
    #history_cost.append(cost.sum()/n)
    #print('Cost_Function = ', cost.sum()/n) 
    return w_new

for i in range (500):
    w = Logistics_regresstion(X_train, w, Y_train, lr)

predictions = predict(X_test, w)
for i in range (326):
    if (predictions[i] >= 0.5):
        predictions[i] = 1.
    else:
        predictions[i] = 0.

#print(predictions)
TP = FP = FN = TN = 0.0

for i in range (325):
    if predictions[i] == 1 and Y_test[i] == 1:
        TP += 1
    elif predictions[i] == 1 and Y_test[i] == 0:
        FP += 1
    elif predictions[i] == 0 and Y_test[i] == 1:
        FN += 1
    elif predictions[i] == 0 and Y_test[i] == 0:
        TN += 1

print('True Positive    -- False Positive   -- False Negative   -- True Negative')
print(TP,'    ', FP,'    ',FN,'    ', TN)

Accuracy = (TP + TN) / (TP + TN + FP + FN)
Precision = TP / (TP + FP)
Recall = TP / (TP + FN)
F1 = (Precision * Recall * 2) / (Precision + Recall)

print('Accuracy = ', Accuracy)
print('Precision = ', Precision)
print('Recall = ', Recall)
print('F1 = ', F1)