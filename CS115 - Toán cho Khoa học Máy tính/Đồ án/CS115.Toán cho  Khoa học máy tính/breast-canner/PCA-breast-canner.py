# Load libraries
import pandas as pd
from sklearn.tree import DecisionTreeClassifier # Import Decision Tree Classifier
from sklearn.model_selection import train_test_split # Import train_test_split function
from sklearn import metrics #Import scikit-learn metrics module for accuracy calculation
import numpy as np
import matplotlib as plt 
import random 
from sklearn import neighbors, datasets
from sklearn.decomposition import PCA # Applying PCA function on training
from sklearn.linear_model import LogisticRegression  # Fitting Logistic Regression To the training set

read = pd.read_csv('breast-cancer.csv', header = 0)
#print(read)

data = np.array(read.values)
x = data[:569,2:32]
x = np.array(x, dtype = float)
#print(x)

y = data[:569,1:2]
#print(x.shape)
#print(y)
for i in range (569):
    if y[i][0] == 'M':
        y[i][0] = 1
    else:
        y[i][0] = 0
y = np.array(y, dtype = float)
y = np.array(y[:,0])
#print(y.T)
#print(y.shape)

check = np.ones(569)
#print(check.shape)
check = check.reshape(-1,1)
#print(check.shape)
x = np.concatenate((x, check), axis = 1)
#print(x.shape)

def scale(A):
    max = A.max()
    min = A.min()
    return (A-min)/(max-min)

for i in range(0, 13):
    x[:, i] = scale(x[:, i])
#print(x)
#print(x.shape)

X_train, X_test, Y_train, Y_test = train_test_split(x, y, test_size=0.3, shuffle=True)
#print('X_train : ')
#print(X_train.shape)
#print('')
#print('X_test : ')
#print(X_test.shape)
#print('')
#print('y_train : ')
#print(Y_train.shape)
#print('')
#print('y_test : ')
#print(Y_test.shape)

pca = PCA(n_components = 10)
  
X_train = pca.fit_transform(X_train)
X_test = pca.transform(X_test)
  
explained_variance = pca.explained_variance_ratio_

''' 
classifier = LogisticRegression(random_state = 0)

classifier.fit(X_train, Y_train)

y_pred = classifier.predict(X_test)

print("Accuracy:",metrics.accuracy_score(Y_test, y_pred))
'''

''' 
# Create Decision Tree classifer object
clf = DecisionTreeClassifier()

# Train Decision Tree Classifer
clf = clf.fit(X_train,Y_train)

#Predict the response for test dataset
y_pred = clf.predict(X_test)

print("Accuracy:",metrics.accuracy_score(Y_test, y_pred))
'''

''' 
# Create Decision Tree classifer object
clf = DecisionTreeClassifier(criterion="entropy", max_depth=3)

# Train Decision Tree Classifer
clf = clf.fit(X_train,Y_train)

#Predict the response for test dataset
y_pred = clf.predict(X_test)

# Model Accuracy, how often is the classifier correct?
print("Accuracy:",metrics.accuracy_score(Y_test, y_pred))
'''

'''
clf = neighbors.KNeighborsClassifier()

clf.fit(X_train, Y_train)

y_pred = clf.predict(X_test)

print("Accuracy:",metrics.accuracy_score(Y_test, y_pred))
'''

#print(clf)
#print(y_pred)


TP = FP = FN = TN = 0.0

for i in range (171):
    if y_pred[i] == 1 and Y_test[i] == 1:
        TP += 1
    elif y_pred[i] == 1 and Y_test[i] == 0:
        FP += 1
    elif y_pred[i] == 0 and Y_test[i] == 1:
        FN += 1
    elif y_pred[i] == 0 and Y_test[i] == 0:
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
