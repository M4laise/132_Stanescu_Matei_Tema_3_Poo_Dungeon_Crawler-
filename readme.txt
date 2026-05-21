
Jocul este in consola, turn-based. Este un rogue-like, insemnand ca jucatorul o ia de la inceput de fiecare data cand pierde.
Programul primeste comenzi de la tastatura care au diverse efecte, in functie de camera in care se afla jucatorul si de obiectele pe care le detine.
La inceput, este initializata, in singletonul GameManager, o coada cu clase de tip Encounter (camerele disponibile jucatorului). 
Cat timp nu este deja intr-un encounter, jucatorul poate alege din 3 encounter-uri. Odata ce a ales unul, acesta e epuizat si inlocuit cu urmatorul din coada.
Un encounter poate fi de mai multe tipuri: Combat, Chest, Campfire si Boss.
Scopul jucatorului este sa ajunga la boss si sa il invinga.

Clasa Encounter este parintele claselor Combat, Chest, Campfire
Combat este clasa parinte pentru MonsterFight si Boss. Fiecare instanta a clasei combat contine o instanta a unui inamic.
Inamicii sunt creati cu ajutorul unui factory pe baza de template.
Pentru clasa MonsterFight, inamicul e setat in functie de dificultate (enum in clasa Combat).
Exista 5 inamici, fiecare cu propriile atacuri:
Pentru dificultatea Easy: Goblin
Pentru dificultatea Medium: Vampire, IceWizard
Pentru dificultatea Hard: Golem
Boss: Dragon

Se tine evidenta de encounter-ul actual intr-un pointer din singleton-ul GameManager.
Encounter-ul de tip Chest ii ofera jucatorului posibilitatea de a obtine un item, folosind comanda "open".
Cat timp encounter-ul actual este de tip Combat, jucatorul isi poate folosi item-ele, introducand de la tastatura numarul respectiv index-ului fiecarui item.
Un item poate fi folosit o data pe tura. Odata ce este introdusa comanda pentru item, se da cu zarul (metoda pe clasa Player). Fiecare item are un numar minim care trebuie dat la zar pentru a fi folosit.
Fiecare item are un consum de energie. Energia este o resursa din clasa Player. Daca jucatorul are mai putina energie decat este necesar, itemul nu poate fi folosit.
Energia este consumata odata ce se incearca folosirea itemului, adica inclusiv daca nu s-a dat un numar suficient de mare la zar.
Un item poate fi folosit o singura data pe tura.
Toate aceste verificari pentru iteme sunt realizate in clasa ItemProxy.
Pentru a trece la tura urmatoare, jucatorul trebuie sa scrie "next".

Jucatorul poate parasi orice camera folosind comanda leave, in afara de cele de tip Combat.

Itemele sunt de doua feluri: Weapon si Shield, clase derivate din clasa Item. 
Itemele de tip Weapon au un atribut special damage. Odata folosite, viata inamicului scade cu damage.
Itemele de tip Shield au un atribut special block. Odata folosite, jucatorul primeste block in functie de block-ul itemului.

Fiecare inamic are un vector de pointeri la abilitati.
Clasa Ability contine trei metode viruale pure, setupAbility, declareAbility si performAbility.
setupAbility alege la intamplare damage-ul abilitatii, dintr-un range specific.
declareAbility afiseaza intentia inamicului.
performAbility activeaza abilitatea, de exemplu apeleaza functia TakeDamage de pe clasa Player.
La inceputul unei ture, inamicul isi alege o abilitate la intamplare si este apelat setupAbility.
Ulterior, inamicul isi semnaleaza abilitatea (declareAbility, este mentionat cu cat damage va ataca jucatorul). 
La finalul turei, viata jucatorului scade cu damage-ul atacului inamicului (performAbility).
Daca jucatorul are block, damage-ul inamicului va fi redus cu cat block are jucatorul. Deci, daca jucatorul are mai mult block decat are atacul inamic damage, acesta nu isi va pierde din viata.
Block-ul este intotdeauna setat la 0 la inceputul fiecarei ture, iar energy la 3.
Dupa ce jucatorul invinge un monstru, exista o sansa sa fie automat trimis intr-un Encounter de tip Chest, in functie de dificultatea MonsterFight-ului pe care l-a castigat:
Easy: 10% sansa, Medium: 25% sansa, Hard: 100% sansa.

Encounter-ul de tip Campfire ii permite jucatorului sa aleaga intre a-si regenera o parte din viata lipsa, sau de a-si creste permanent numarul dat la zar cu +1.

In proiect exista:
Clasa template ItemFactory care produce iteme. T poate fi Shield sau Weapon.
Aceasta este utilizata in felul urmator: intai este initializat un ItemFactory<Shield/Weapon>. 
Ulterior, pot fi accestate itemFactory.woodenShield(), de exemplu, care returneaza un item de tip Shield cu valori predefinite.

Metoda template createEnemy din EnemyCreator. Aceasta, tot in stilul factory, accepta in T o clasa de inamic, e.g. Goblin sau Vampire, si creeaza un nou inamic in functie de T.

Si urmatoarele design patterns:
Singleton GameManager care gestioneaza logica generala a jocului.
Acesta contine un pointer la player. De asemenea, contine logica de intrat si iesit din encounter-uri.

proxy ItemProxy care primeste pointeri la jucator, encounterul actual si itemul care se incearca a fi utilizat. 
Ulterior, verifica daca itemul poate sau nu sa fie utilizat de jucator si afiseaza rezultatul.

Mai multe factory-uri, in special pentru iteme si inamici, dar si pentru encounter.

Este folosit split into definition and declaration pentru a se evita circular dependencies.
De asemenea, am creat namespace-ul utils din utils.h care sa se ocupe cu generarea numerelor random si curatarea consolei.