For week two I want to have the battle be shorter and I want develop the nations trait skills as well as the buffs and debuffs. (i . e Balance changes already lol). To sum up week one in case its not in some of my notes I've built the Gyun class (Humans), Tribe class (W.I.P), and the Game class (Menu and Game Loop), there are still a bit of logic buts like what I mentioned earlier about battles being shorter right now its a slog. And as mentioned earlier again I added nations instead of tribes I'm not sure yet how I'm going to implement tribes but currently the story is going to be more directed with the user instead of Cäcile (She might come in play later). So week two we're going for Combat Rebalance, Soul Resource & Skill Management (Mana), Passive Nation Traits in Combat, Tutorial Story Encounter. 

For Anssepu starting stats will be 110, 110, 8, 11, 35 Starting Skill : Heal <- But with +25% potency 
	Emzadi Starting Stats 80, 80, 10, 14, 25 Starting Skill : Poison Pot <- DOT damage maybe 2-5% of total enemy health
	JhalemasQu Starting Stats 100, 100, 13, 7, 30 Starting Skill : Mind Warp <- Skips enemy turn.
	Bothimia Starting Stats 100, 100, 12, 10, 50 Starting Skill : Cinder Veil <- 20% Evasion

Above are the starting stats that I had for the nation you pick. Its super unbalanced though so below are the changed stats.

Keep In Mind : **Rule of Thumb for Turn-Based Math:** A fighter's **Attack** should roughly be **2x to 3x higher** than a beginner enemy's **Defense**, while **Max Health** sits around **4x to 5x** an average hit.

Anssepu | 110 HP, 14 Atk, 10 Def, 45 Soul |
Emzadi | 85 HP, 16 Atk, 12 Def, 25 Soul |
JhalemasQu | 95 HP, 20 Atk, 6 Def, 30 Soul |
Bothimia | 100 HP, 19 Atk, 8 Def, 35 Soul |


Just spitting balling in my notes here the Tribe class I made will be mainly for enemy's and such just so its easier to classify them apart from the hero. But depending on what nation the user chooses, The tribe will essentially be like classes where you can choose a tribe for added buffs or debuffs (Like not being able to trade in a certain nation) (also like warframe) that's the idea for the W.I.P Tribe class maybe I can implement it this week or next week, its an ambitious idea.
Also before I move on with the ideas I want to implement above I want to add a different way for the user to get crystal from battles I think the best way to do this would be to make my AddCrystals into a static method with randomized number for crystal gain (i.e Beginner Enemies maybe 5-10 crystals, Intermediate Enemies 15-25, and Higher level enemies giving 30+ and bosses 100+)
And I'm being very ambitious with this project I don't think it'll be a major rework but I want to add XP to this as well as levels but first I'll see how this week goes with the tasks I set for myself.

12/1/2026
Reconsidered on changing AddCrystals static, it doesn't make sense to do so as the method itself wouldn't know where to point to to add said Crystals.


| Nation                      | Passive Trait                                                                                                           | Signature Soul Skill                                                                                                                                                             |
| --------------------------- | ----------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Anssepu**  <br>_(Forest)_ | **Verdant Communion:** Boosts any **nation healing skill** by **+25%** (standard favor/item heals stay normal).         | **Druid's Renewal (`10` Soul):** Restores `30` HP, boosted by Verdant Communion to **`37` HP**.                                                                                  |
| **Emzadi**  <br>_(Desert)_  | **Sandstone Apothecary:** Earns **+50% bonus Crystals** on victory (already active!).                                   | **Alchemical Flash (`10` Soul):** Deals `1.25x` rolled Attack damage and lowers enemy Defense by **`2` for `2` turns**.                                                          |
| **JhalemasQu**  <br>_(Sky)_ | **Resonant Echo:** Attack rolls scale `90%–130%` and regular attacks have a `30%` chance to stun/skip the enemy's turn. | **Sonic Lance (`10` Soul):** Soundwave strike that **completely bypasses enemy Defense** (true damage).                                                                          |
| **Bothimia**  <br>*(Fire)*  | **Cinder Veil:** Attacking gives you a `20%` chance to shroud yourself in smoke and evade the enemy's next strike.      | **Ashen Eruption (`15` Soul):** **AoE fire blast** hitting **all living enemies** in `enemyTribe` for `1.4x` rolled Attack, dealing **`7` true self-burn damage** to the caster. |
|                             |                                                                                                                         |                                                                                                                                                                                  |

12/2/2026
Today I worked on the passives for JhalemasQu and Bothimia I finished the passive for JhalemasQu and I have to do Bothimia next. I may have to tweak how Healing works in the game right now every class can heal but I want it specific for Anssepu since their druids instead which I'll probably may need to make a private variable for most likely in tribes or probably Gyun but is I want to make an inventory list especially for Emzadi since they get a bonus 2 health pots every other class including Anssepu gets 1 starter health potion Anssepu Nation skill will be healing (Druid's Renewal W.I.P name)