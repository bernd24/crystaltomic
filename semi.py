import matplotlib.pyplot as plt
import math

#vacuum electric permittivity F / m
e0 = 8.8541878188*10**-12

#coulomb constant N * m^2 * C^-2
ke = 1/(4*math.pi*e0)

#charge of electron C
electron_charge = -1.602*10**-19

#charge of proton C
proton_charge = 1.602*10**-19

def coulomb_law(r):
    return (ke*math.fabs(electron_charge*proton_charge)) / r**2

def coulomb_law_energy(r):
    return ((-1*ke*math.fabs(electron_charge*proton_charge)) / math.fabs(r)) * 0.001439646438

plt.plot([coulomb_law_energy(x) for x in range(-10,0)] + [coulomb_law_energy(x) for x in range(1,10)]
        +[coulomb_law_energy(x) for x in range(-10,0)] + [coulomb_law_energy(x) for x in range(1,10)])
plt.show()