q = quaternion(0.866, 0.27, 0.16, 0.39);
p = quaternion(0, 3, 4, 5);
q_ = quatconj(q);

p_ = q*p*q_