from sklearn import model_selection as skmodel
from sklearn.ensemble import GradientBoostingClassifier
from sklearn.impute import SimpleImputer # Esimate NaN values
import pandas as pd

model = GradientBoostingClassifier()

dataset = pd.read_csv('/workspaces/104638755/python_projects/ml/titanticTrain.csv') # Creates dataframe
dataset.loc[dataset['Sex'] == 'male', 'Sex'] = 0 # set all places in 'sex' column that are 'male' to 0
dataset.loc[dataset['Sex'] != 0, 'Sex'] = 1 # everything else to 1 (female)
dataset.dropna(axis='rows',subset="Age",inplace=True)

X_train = dataset[["Pclass",'Sex','Age','SibSp','Parch','Fare']] # Colmns that taking values from
Y_train = dataset.values[:,1]
Y_train = [str(i) for i in Y_train] # Convert to string


trainset = pd.read_csv('/workspaces/104638755/python_projects/ml/titanticTest.csv') # Creates dataframe
trainset.loc[trainset['Sex'] == 'male', 'Sex'] = 0 # set all places in 'sex' column that are 'male' to 0
trainset.loc[trainset['Sex'] != 0, 'Sex'] = 1 # everything else to 1 (female)
X_test = trainset[["Pclass",'Sex','Age','SibSp','Parch','Fare']] # Colmns that taking values from

imp = SimpleImputer(strategy="most_frequent") # Fixing NaN
X_test = imp.fit_transform(X_test)
X_test = pd.DataFrame(data=X_test, columns=["Pclass",'Sex','Age','SibSp','Parch','Fare']) # Turn it back into a dataframe

model.fit(X_train, Y_train)
predictions = model.predict(X_test)
prediction = pd.DataFrame(predictions, columns=['Survived'])
prediction.index += 892
prediction.to_csv('/workspaces/104638755/python_projects/ml/prediction.csv', index_label='PassengerId')
print("Done . . .") 