import math
import matplotlib.pyplot as plt

PARAMETRE = dict(alpha=1/3, s=0.22, n=0.01, delta=0.05)
PERIODER = 200
GRAENSE = 1e-10


def k_stjerne(par):
    """Positiv steady state fra A1: k* = (s/(n+delta))^(1/(1-alpha))."""
    return (par['s'] / (par['n'] + par['delta'])) ** (1 / (1 - par['alpha']))


def naeste_k(k, par):
    """Bevægelsesloven fra A1: k_{t+1} = (s k^alpha + (1-delta) k) / (1+n)."""
    return (par['s'] * k ** par['alpha'] + (1 - par['delta']) * k) / (1 + par['n'])


def simuler(k0, par, perioder=PERIODER):
    """Returnér banen k_0, ..., k_perioder."""
    bane = [k0]
    for _ in range(perioder):
        bane.append(naeste_k(bane[-1], par))
    return bane

def simuler(k0, par, parny, periode, perioder=PERIODER):
    """Returnér banen k_0, ..., k_perioder."""
    bane = [k0]
    for i in range(perioder):
        if i < periode:
            bane.append(naeste_k(bane[-1], par))
        else:
            bane.append(naeste_k(bane[-1], parny))
    return bane


def lambda_lin(par):
    """Lineariseret konvergensrate: lambda = 1 - G'(k*) = (1-alpha)(n+delta)/(1+n)."""
    return (1 - par['alpha']) * (par['n'] + par['delta']) / (1 + par['n'])


def loggab(bane, kstar):
    """e_t = ln k_t - ln k*."""
    return [math.log(k) - math.log(kstar) for k in bane]


def lukket_andel(e):
    """l_t = 1 - e_{t+1}/e_t. Beregnes kun, hvor |e_t| >= GRAENSE."""
    return [(t, 1 - e[t + 1] / e[t]) for t in range(len(e) - 1) if abs(e[t]) >= GRAENSE]


if False:
    par = PARAMETRE
    kstar = k_stjerne(par)
    ystar = kstar ** par['alpha']
    lam = lambda_lin(par)
    print(f'k* = {kstar:.4f}, y* = {ystar:.4f}, lambda = {lam:.6f}')

    baner = {}
    ells = {}
    for faktor in (0.25, 2.0):
        baner[faktor] = simuler(faktor * kstar, par)
        ells[faktor] = lukket_andel(loggab(baner[faktor], kstar))
        print(f'k0 = {faktor}k*: første l_t = {ells[faktor][0][1]:.6f}, '
              f'sidste l_t = {ells[faktor][-1][1]:.6f}')

    # Figur 1: k_t og y_t
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11, 4))
    for faktor, bane in baner.items():
        ax1.plot(bane, label=f'k0 = {faktor}k*')
        ax2.plot([k ** par['alpha'] for k in bane], label=f'k0 = {faktor}k*')
    ax1.axhline(kstar, color='k', ls='--', label='k*')
    ax2.axhline(ystar, color='k', ls='--', label='y*')
    ax1.set(title='Kapital pr. arbejder k_t', xlabel='t', ylabel='k_t')
    ax2.set(title='Output pr. arbejder y_t', xlabel='t', ylabel='y_t')
    ax1.legend()
    ax2.legend()
    fig.tight_layout()
    fig.savefig('a2_baner.png', dpi=150)

    # Figur 2: lukket andel l_t
    figl, axl = plt.subplots(figsize=(7, 4))
    for faktor, ell in ells.items():
        axl.plot([t for t, _ in ell], [l for _, l in ell], label=f'k0 = {faktor}k*')
    axl.axhline(lam, color='k', ls='--', label='λ')
    axl.set(title='Lukket andel l_t', xlabel='t', ylabel='l_t')
    axl.set_ylim(bottom=0)
    axl.legend()
    figl.tight_layout()
    figl.savefig('a2_lukket_andel.png', dpi=150)

    plt.show()

if __name__ == '__main__':
    parny = dict(alpha=1/3, s=0.30, n=0.01, delta=0.05)
    par = PARAMETRE
    kstar = k_stjerne(par)
    kstarny = k_stjerne(parny)
    ystar = kstar ** par['alpha']
    ystarny = kstarny **parny['alpha']
    lam = lambda_lin(par)
    print(f'k* = {kstar:.4f}, y* = {ystar:.4f}, lambda = {lam:.6f}')

    baner = simuler(kstar, par, parny, 20)

    print(baner)
    # Figur 1: k_t og y_t
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11, 4))
    ax1.plot(baner, label=f'k0 = k*')
    ax2.plot([k ** par['alpha'] for k in baner], label=f'k0 = k*')
    ax1.axhline(kstar, color='k', ls='--', label='k*')
    ax2.axhline(ystar, color='k', ls='--', label='y*')
    ax1.axhline(kstarny, color='k', ls='--', label='k*_ny')
    ax2.axhline(ystarny, color='k', ls='--', label='y*_ny')
    ax1.set(title='Kapital pr. arbejder k_t', xlabel='t', ylabel='k_t')
    ax2.set(title='Output pr. arbejder y_t', xlabel='t', ylabel='y_t')
    ax1.legend()
    ax2.legend()
    fig.tight_layout()
    fig.savefig('a3_baner.png', dpi=150)

    plt.show()


