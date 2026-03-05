import pandas as pd
import matplotlib.pyplot as plt

data = pd.read_csv('../data/gradual_results.csv')

plt.figure(figsize=(12, 7))
plt.plot(data['Step'], data['EpsilonGreedy'], label='Epsilon-Greedy', linewidth=2, color='orange')
plt.plot(data['Step'], data['UCB1'], label='UCB1 (c=2.0)', linewidth=2, color='blue')
plt.plot(data['Step'], data['ThompsonSampling'], label='Thompson Sampling', linewidth=2, color='green')

# The drift zone
plt.axvspan(2000, 8000, color='gray', alpha=0.1, label='Gradual Shift Zone')

plt.title('Trace-Driven MAB: Gradual Server Degradation', fontsize=15, fontweight='bold')
plt.xlabel('Real-World Requests Processed', fontsize=12)
plt.ylabel('Total Successful Connections', fontsize=12)
plt.legend(loc='upper left')
plt.grid(True, linestyle=':', alpha=0.7)

plt.tight_layout()
plt.savefig('../data/gradual_graph.png', dpi=300)
print("Saved to data/gradual_graph.png!")
plt.show()