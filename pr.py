# Given probabilities
Pr_K_0 = 0.5
Pr_K_1 = 1 - Pr_K_0
Pr_P_1 = 0.2
Pr_P_0 = 1 - Pr_P_1

# Pr[C=1 | P=1] means K = 0
Pr_C_1_given_P_1 = Pr_K_0 
# Pr[C=1 | P=0] means K = 1
Pr_C_1_given_P_0 = Pr_K_1

# Total probability for Pr[C=1]
Pr_C_1 = Pr_P_0 * Pr_C_1_given_P_0 + Pr_P_1 * Pr_C_1_given_P_1

# Bayes formula for Pr[P=1|C=1]
Pr_P_1_given_C_1 = (Pr_P_1 * Pr_C_1_given_P_1) / Pr_C_1

print(Pr_P_1_given_C_1)
