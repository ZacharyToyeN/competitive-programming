from sklearn import model_selection as skmodel
from sklearn import tree
from sklearn.impute import SimpleImputer # Esimate NaN values
import pandas as pd
import random as rand
import time as time

rand.seed(time.time())
model = tree.DecisionTreeClassifier()
dataset = pd.read_csv('/workspaces/104638755/python_projects/ml/MDM4U1project.csv') # Creates dataframe

X_train = dataset.values[:,1:] # Colmns that taking values from
Y_train = dataset.values[:,0]

# trainset = pd.read_csv('/workspaces/104638755/python_projects/ml/MDM4U1test.csv') # Creates dataframe
# X_test = trainset.values[:,:] # Columns that taking values from
test = [[0 for i in range(5)] for i in range(101)]
for i in range(100):
    for j in range(5):
        if(j == 0): trainset[i][j] = rand.randint(0,24)
        else: trainset[i][j] = rand.randint(1, 10)
X_test = trainset

model.fit(X_train, Y_train)
predictions = model.predict(X_test)
prediction = pd.DataFrame(predictions, columns=['Social Media is good'])
X_test = pd.DataFrame(data=X_test, columns=["How many hours do you spend per day on social media on average?","Would you ever take a break from social media?" ,"People are influenced by social media to make impulse purchases and/or do dangerous things","Social media helps me communicate and connect with other people" ,"I feel negative emotions"])
prediction = pd.concat([prediction, X_test], axis=1)

prediction.to_csv('/workspaces/104638755/python_projects/ml/MDM4U1prediction.csv', index_label='Prediction')
tree.export_graphviz(model)
print("Done . . .")