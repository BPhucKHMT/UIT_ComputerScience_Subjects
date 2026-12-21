#%matplotlib inline
import seaborn as sns
import matplotlib.pyplot as plt
from scipy.stats import binom, bernoulli, multinomial, poisson, norm, uniform
import numpy as np
import pandas as pd

# setup experiment
n = 5
theta = 0.4
k = x = np.arange(binom.ppf(0.01, n, theta), binom.ppf(0.99, n, theta))
y = binom.pmf(k, n, theta)

# plotting result
fig, ax = plt.subplots(1, 1)
ax.plot(x, y, 'bo', ms=8, label='binom pmf')
ax.vlines(x, ymin=0, ymax=y, colors='b', lw=5, alpha=0.5)