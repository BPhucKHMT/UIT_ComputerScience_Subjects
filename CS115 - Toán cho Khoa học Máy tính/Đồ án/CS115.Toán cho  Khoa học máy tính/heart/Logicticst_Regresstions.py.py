import numpy as np 
import matplotlib.pyplot as plt 
import random

X1 = np.arange(100)
for i in range (100):
    X1[i] = random.randrange(150, 190)
X2 = np.arange(50)
for i in range (50):
    X2[i] = (X1[i]/100)**2 * random.randint(30,40)
X3 = np.arange(50)
for i in range (50, 100):
    for j in range(50):
        X3[j] = (X1[i]/100)**2 * random.randint(10,20)
'''print(X1)
print(X2)
print(X3)'''

X = np.arange(160).reshape(80,2)
Y = []
for i in range (40):
    X[i][0] = X1[i]
    X[i][1] = X2[i]
    Y.append(1)
for i in range (40, 80):
    X[i][0] = X1[i + 10]
    X[i][1] = X3[i - 40]
    Y.append(0)
X_train = np.array(X, dtype = float)
Y_train = np.array(Y)
#print(X_train)
x = np.arange(40).reshape(20,2)
y = []
for i in range (10):
    x[i][0] = X1[i + 40]
    x[i][1] = X2[i + 40]
    y.append(1)
for i in range (10, 20):
    x[i][0] = X1[i + 80]
    x[i][1] = X3[i + 30]
    y.append(0)
X_test = np.array(x, dtype = float)
Y_test = np.array(y)
#print(X_test)

minw = (150/100)**2 * 10
maxw = (190/100)**2 * 40 

for i in range (80):
    X_train[i][0] = (X_train[i][0] - 150) / 40
    X_train[i][1] = (X_train[i][1] - minw) / (maxw - minw) 
for i in range (20):
    X_test[i][0] = (X_test[i][0] - 150) / 40
    X_test[i][1] = (X_test[i][1] - minw) / (maxw - minw) 

#print(X_train)


n = len(Y_train)
w = -1
lr = 0.1 



true_x = []
false_x = []
for i in range (40):
    true_x.append(X_train[i])
for i in range (40,80):
    false_x.append(X_train[i])

plt.scatter(true_x, false_x)
plt.show()


def sigmoid(z):
    return 1.0 / (1 + np.exp(-z))
def predict(X, w):
    z = np.dot(X, w)
    return sigmoid(z)

def phan_chia(p):
    if p >= 0.5:
        return 1
    else:
        return 0


history_cost = []

def Logistics_regresstion(X, w, Y, lr):
    predictions = predict(X, w)
    gd = np.dot(X.T, (predictions - Y))
    gd /= n
    gd *= lr
    w_new = w - gd
    cost = (-Y * np.log(predictions) - (1 - Y) * np.log(1 -predictions))
    history_cost.append(cost.sum()/n)
    print('Cost_Function = ', cost.sum()/n) 
    return w_new


