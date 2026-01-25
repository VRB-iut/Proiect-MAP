# 🎲 Simulare de zaruri și jocuri de noroc

Aplicație de linie de comandă care permite simularea aruncărilor de zaruri și rularea unor jocuri clasice de noroc.

---

## ✨ Funcționalități

### 🎯 Simulare cu 1 zar

```bash
--faces x --rolls y
```

* `x` = numărul de fețe ale zarului
  Valori acceptate: **4, 6, 8, 10, 12, 20**
* `y` = numărul de aruncări

Aplicația va simula `y` aruncări ale unui zar cu `x` fețe și va afișa rezultatele.

![aruncare](assets/aruncare_normala.png)


---

### 🎲 Jocul Craps

```bash
--game craps --rolls y
```

Simulează jocul **Craps** folosind două zaruri.

#### 📜 Regulile jocului Craps

* La prima aruncare (**Come-Out Roll**):

  * **7 sau 11** → 🟢 câștig instant
  * **2, 3 sau 12** → 🔴 pierdere instant (*craps*)
  * **4, 5, 6, 8, 9, 10** → devine **POINT**

* După stabilirea **POINT-ului**:

  * dacă suma zarurilor devine din nou **POINT** → 🟢 câștig
  * dacă suma zarurilor este **7** → 🔴 pierdere

* Jocul continuă până la una dintre aceste condiții.

![craps](assets/jocucraps.png)

---

### 📜 Vizualizare log

```bash
--log view

```

![logview](assets/logview.png)

---

## ▶️ Rulare aplicație (exemple)

```bash
./main --faces 6 --rolls 10
./main --game craps --rolls 50
./main --log view
```
