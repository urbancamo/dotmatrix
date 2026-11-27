The normative source is `docs/specs/sorcerers-cave-rules.md:575-585` (§Zombies),
implemented in `packages/engine/src/multi-zombies.ts` (339 lines, all rules in the MP
layer — the solo reducer is frozen) with hooks in `multi.ts` and `multi-fight.ts`.
Spec row: **SC-MP-37**; kit extension: **SC-EXT-33** (pending (?)).

| Rulebook clause | Status | Where |
|---|---|---|
| "he cannot win … can try to keep any other player from winning" | (OK) faithful (spoiler semantics; but see §4.11 on the *interim* score) | whole module |
| "forfeits one turn, then … resurrected" | (OK) faithful — (D) charged *at* the rise via `forfeitTurnsOwed = +1` | multi-zombies.ts:257 |
| "the body of the **last creature to die** … along with any other bodies **in the area**" | (D) simplified: ALL of the seat's corpses rise together at the wipe area (no per-corpse locations exist) | multi-zombies.ts:58-61 |
| "enters an area containing dead creatures, these … join the party" (absorption) | (X) NOT IMPLEMENTED — corpses are not modelled on tiles; a rival's dead stay in that rival's array | multi-zombies.ts:62-64 |
| "enters an area containing the Sorcerer, he and any companions join the party" | (X) NOT IMPLEMENTED (same missing corpse/NPC-location model) | multi-zombies.ts:62-64 |
| "moved by the player during his turn" | (OK) faithful | turn flow unchanged |
| "living strangers are indifferent to zombies" | (OK) faithful — encounters dissolve, working set parks back untested | multi-zombies.ts:191-211 |
| "cannot carry or use treasure" | (OK) faithful — pre-gate + post-strip + game-sweep strip (three layers) | multi-zombies.ts:99-102, 213-232, 313-337 |
| "will not attack strangers" | (OK) faithful (test AND attack barred) | multi-zombies.ts:104-105 |
| "not affected by Medusa, vipers, or ghouls" | (OK) faithful — (D) via run-then-undo repair (see §4.5) | multi-zombies.ts:149-189 |
| "will fall down traps unless accompanied by a living dwarf" | (OK) faithful — a zombie party by construction has no *living* Dwarf, so Traps always apply | multi-zombies.ts:25 |
| "will not cross water" | (OK) faithful — Deep Pool tiles unenterable; from a Pool doorway only the retrace is walkable | multi-zombies.ts:106-121 |
| "Sorcerer with them: ALL secret doors; otherwise NONE" | (OK) faithful — overrides the per-seat `knownDoors` gate in both directions | multi-zombies.ts:122-127, multi.ts:476-480 |
| "can form a union with other zombies" | (OK) faithful — mixed living/zombie proposals never open | multi.ts:409-419 |
| "attack or be attacked by living creatures in the normal way" | (OK) faithful — PvP fully open (attack affordance kept in UI) | multi-fight.ts, MultiplayerPlay.tsx:268 |
| "no magical power … only normal physical strength" | (!) **partially faithful** — background casters are zeroed; an engaged *front-line* caster still adds its MP (see §4.7) | multi-fight.ts:111-116, 439-450 |
| "a zombie which is 'killed' is reanimated after one full turn … provided the main party is still in the area" | (X) NOT IMPLEMENTED — (D) a zombie party killed in PvP is terminal for good (needs the missing corpse model) | multi-zombies.ts:65-66 |
| "If the Sorcerer is killed all zombies are annihilated and no more may be created" | (OK) faithful — fires off ANY seat's kill, union or not | multi-zombies.ts:273-301 |

Trade is not mentioned by the rulebook; (D) **DECISION**: trade with the risen never
opens, derived from "cannot carry or use treasure — nothing to trade" (multi.ts:376-381).
