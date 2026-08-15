import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import seaborn as sns
from sklearn.model_selection import train_test_split, cross_val_score
from sklearn.ensemble import RandomForestClassifier
from sklearn.neighbors import KNeighborsClassifier
from sklearn.metrics import classification_report, confusion_matrix, accuracy_score
import joblib
df = pd.read_csv('sensor_dataset_new.csv')
df.head()
df.info()
plt.figure(figsize=(10, 6))
sns.heatmap(df.corr(numeric_only=True), annot=True, cmap='coolwarm', fmt='.2f')
plt.title('Feature Correlation Heatmap')
plt.show()
sns.pairplot(df, hue='Label', palette='bright', diag_kind='kde')
plt.suptitle('Sensor Data Distribution by Label', y=1.02)
plt.show()
plt.figure(figsize=(12, 5))
plt.subplot(1, 2, 1)
sns.boxplot(x='Label', y='Temp', data=df)
plt.title('Temperature Distribution per Label')
plt.subplot(1, 2, 2)
sns.boxplot(x='Label', y='HR', data=df)
plt.title('Heart Rate Distribution per Label')
plt.tight_layout()
plt.show()
X = df[['HR', 'ECG', 'Resp', 'Temp']]
y = df['Label']
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42, stratify=y
)
models = {
    'Random Forest': RandomForestClassifier(n_estimators=100, random_state=42),
    'KNN': KNeighborsClassifier(n_neighbors=5)
}
results = {}
best_model = None
best_accuracy = 0
for name, model in models.items():
    cv_scores = cross_val_score(model, X_train, y_train, cv=5)
    
    model.fit(X_train, y_train)
    y_pred = model.predict(X_test)
    acc = accuracy_score(y_test, y_pred)
    
    results[name] = {
        'Test Accuracy': acc,
        'CV Mean': np.mean(cv_scores),
        'Predictions': y_pred
    }
    
    if acc > best_accuracy:
        best_accuracy = acc
        best_model = model
performance_df = pd.DataFrame(results).T[['Test Accuracy', 'CV Mean']]
performance_df.plot(kind='bar', figsize=(10, 6), color=['skyblue', 'salmon'])
plt.title('Model Performance: Random Forest vs KNN')
plt.ylabel('Score')
plt.xticks(rotation=0)
plt.ylim(0, 1.1)
plt.grid(axis='y', linestyle='--', alpha=0.7)
plt.show()
plt.figure(figsize=(8, 6))
cm = confusion_matrix(y_test, results[best_model.__class__.__name__ if 'Random' not in str(best_model) else 'Random Forest']['Predictions'])
sns.heatmap(cm, annot=True, fmt='d', cmap='Blues', 
            xticklabels=np.unique(y), yticklabels=np.unique(y))
plt.title(f'Confusion Matrix: {best_model.__class__.__name__}')
plt.ylabel('Actual')
plt.xlabel('Predicted')
plt.show()
joblib.dump(best_model, 'best_sensor_model.pkl')
