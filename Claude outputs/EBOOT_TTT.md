# Registro del EBOOT de Dragon Ball Z: Tenkaichi Tag Team

ULUS10537. Todas las direcciones son virtuales del módulo principal (`EBOOT.OLD`, base `0x08804000`).
Salvo aviso, están verificadas sobre el desensamblado del EBOOT original.

Convención de confianza:

- **[CD]** confirmado en el juego (emulador) o por reconstrucción byte a byte
- **[C]** confirmado leyendo el código, sin duda razonable
- **[C-1]** deducido del código, coherente pero sin prueba directa
- **[?]** hipótesis

## 0. Quick index (read this, then open only the sections a task needs)

**How to use this file.** Do not read it whole: it is ~8580 lines. Read this index, then `grep -n` the
address or keyword you need and read that section only. Sections 1 to 18 are in Spanish (older sessions),
19 onward in English. Later sections correct earlier ones where noted (13.1 by 24.1, 13.2 by 24.2, 16.1 by
30.1, 26.x by 27 to 29, 31.5 by 32.1, 32.4 by 33.3, 33.3 by 34.1, 36.2-36.3 by 37, 41.2-41.4 by 42, 73.1 group k by 74.1,
**66.5/67.1 "BT3 shading is additive" by 96.1: it is SUBTRACTIVE in battle**).

| § | Topic | Key addresses |
|---|---|---|
| 1-2 | Numbering, roster, character select tables, limit sites, name tables | |
| 3, 15.5, 16, 30.1 | PACKFILE format, index decode (`^ (i - 1)` size key), loader, battle load queue | `0x0882FCF8`, `0x0882FFA4`, `0x08855D4C` |
| 4-6, 8 | Combat notes, memory/size limits, maps screen, tournament rules | |
| 5, 16.4-16.6 | Heap, the three size limits, volatile zone, GE 28-bit addressing | `0x08A785D0`, `0x089AF9E4` |
| 9 | Boot, module, threads, overlays, savedata, VFPU, graphics | overlay bank `0x08A814A0` |
| 10 | 3D engine, character structure, bone matrices, stage collision, decompressor | |
| 11, 13, 24.1-24.2 | Timing model, frame pacing, the two clocks (generic step vs fixed 30 Hz battle) | step `0x08A78E0C`, accessors `0x08837A00` |
| 14, 17, 18, 20 | Audio: SAS, ATRAC3, VAG/PPHD/PPVA, sound engine, request path, pan law, AT3 streams | `0x08A5E928`, `0x0883B9F0` |
| 14.3-14.4, 9.5 | Savedata and its encryption | |
| 14.5, 28.8, 29.7 | Cel-shading outline | |
| 14.6, 15.1-15.2, 23 | New-game flow, name screen, language, boot notices overlay `7_7`, message box | |
| 15.3, 27.1, 28.4 | Animation events block `entidad+0xCC0`, rumble hook | `0x089B1A58` |
| 19, 21, 22 | Texture containers (ATEX/RHG) as read by the game, pak alignment, content signatures | `0x0880480C`, `0x0882C050` |
| 24 | 60 fps: fighter animation speed, combatant table, movement functions, `parche60` layers | `0x08A7DBC8`, `0x08944E64` |
| 25-26 | Task tree (VFX), phase timer, UI counter, node pools, attack control slots, cameras, turn | `0x08901E10`, `0x089CFA54`, `0x08A7C620` |
| 27-29 | Round clock, cman, aura, render slot table, teleports, facing turn, floating bob | `0x089056BC`, `0x0896CF60`, `0x089477B4` |
| 30-31 | WLAN: network object, adhoc flow, script VM, mailboxes, stopwatch, WLAN battle step, sound bank registry | `0x08A78A28`, `0x08817100`, `0x08B4EAF0` |
| 32 | Streaming reader and volatile preload (correct), disc layer bug of the port, WLAN phases 12/14 lockstep and sync check, power struggle action | `0x08830470`, `0x08815610`, `0x08974B8C` |
| 33 | RNG and the WLAN sync check, the shake, task class descriptors, the power struggle anatomy, the beam timeline, one-tick flag block | `0x089C044C`, `0x089AD480`, `0x088A161C`, `0x0894A220` |
| 34 | Beam-clash event manager and its state machines, the HUD clash page and the button prompt, timers ruled out | `0x0893BD50`, `0x0890B208`, `0x089D1694`, `0x089DC2A0` |
| 35 | Coverage census results, the walker recursion at 30 fps, store sites and the step census (30 vs 60), buffer-pointer stores, story-mode overlay lead, BT3 binaries not comparable | `0x08901E10`, `0x08837F74`, `0x088443E4`, `0x08A81524` |
| 36 | 60 fps per mechanic: store probe verdicts, thread-stack temporaries, ki blast class and its position chain, grab candidates | `0x088F9C40`, `0x088F962C`, `0x088985B8`, `0x08899EF4`, `0x08946728`, `0x089583EC` |
| 37 | Ki blast carrier class (the real projectile), effect-part chain, charge node flight, fighter action table and dispatcher, input recognizer and per-button tick counters, grab/taunt windows | `0x088C9EF8`, `0x088A1AC0`, `0x08A7DC98`, `0x0894DA3C`, `0x089312DC`, `0x08930E04`, `0x08932010` |
| 38 | Session 27: render-target sampling (item 9), import-chain cost and the 16-vblank wait (item 10), air camera bob, float bob | `0x0883FB6C`, `0x08916904`, `0x08917084`, `0x089477B4` |
| 39 | Battle HUD: manager, children and lifecycle, bar classes, descriptor tables, element holders and the draw mask, slot rects, target filter, portraits, union counter, ability icons, battle_ui entries | `0x089E2EFC`, `0x089E5674`, `0x089D1B94`, `0x089E642C`, `0x089F52BC`, `0x089D5B20`, `0x088404D8` |
| 40 | Session 29 (input, item 16a): local player slot, context signals (walker, animation events, story overlay), pause, command prompt class and codes, clash activity and the four-button struggle, heap above `0x0A000000` | `0x0885862C`, `0x089B1A58`, `0x089D8528`, `0x089D82A0`, `0x0893BD50` |
| 41 | Session 30 (item 16b): button textures and rectangles, text glyph boxes, command lists drawn glyph by glyph, quad bleed, contexts of pause/Controls/story menus, open questions | `buttons.atex`, `149_buttons.rhg`, `navbar.rhg` |
| 42 | Sessions 31-33 (items 16b, 17): text engine and its glyph metric table, glyph char codes, text draw functions and their string args, command strings as drawn, story field/menu signal, charge indicators' textures, customize-character L/R; 42.6 table relocation sites, 42.7 prompt atlas pieces, 42.8 battle_ui entries for the charge list (AGS 280), 42.9 technique window class, technique records, ki fields, font vertices (session 33), sparking timer/flag, action ids, combo counter AGS (session 34) | `0x08A78B08`, `0x08832530`, `0x08834574`, `0x08AADCF8`, `0x08831FCC` |
| 43 | Session 35 (item 20): pad table and raw pads per player, human/CPU flag, battle setup struct, per-fighter cameras and the current camera, battle draw and the render packet system, frame composer, map display list in VRAM, libgu list context | `0x0881A1A0`, `0x08819FA0`, `0x08858830`, `0x089AC608`, `0x089ACA2C`, `0x0885AD48`, `0x08838054`, `0x08837B68` |
| 44 | Session 36 (item 20): per-model render blocks (visibility, detail) and draw list, camera matrix globals, packet buffer allocation and free, audio threads and the ATRAC stream thread stop byte, target ring class, import stubs used | `0x089AF33C`, `0x089AE9F4`, `0x089AF48C`, `0x089AC060`, `0x0882F6F4`, `0x0882F68C`, `0x0883ABC8`, `0x089F283C` |
| 45 | Session 37 (item 20): fighter shadows (one silhouette bit per fighter, pixel mask table, CLUT shift per shadow), libgu function map, camera loop with cman and fighter special cameras (priority `cam+0x9A8`), fighter visibility struct, per-player HUD class map with AGS entries | `0x0880BD3C`, `0x0880E480`, `0x0880EA94`, `0x08837454`, `0x089ACDA8`, `0x089ACCC4`, `0x08B4E5F0`, `0x089D4CD4` |
| 46 | Session 38 (item 20): HUD node tree (update/draw walks, pass mask, root draw), HUD container class and its children, container events, per-frame list table (128), libgu list pointer, AGS loader and draw path, screen projection, prompt and battle_text classes, battle_ui names | `0x089CFEA4`, `0x089CFFFC`, `0x089D070C`, `0x089D3930`, `0x089D4CD4`, `0x089D5164`, `0x08838054`, `0x088404D8`, `0x089D3800` |
| 47 | Session 39 (item 20): game allocation gate and free, battle arena system (fixed arenas carved from one block, unchecked bump allocator, base 0 on a null block), aura particle pools and lists, AGS/RHG unload, prompt class base and reads | `0x089BFD60`, `0x089BFDB0`, `0x088FE300`, `0x088FE410`, `0x08A7D4D0`, `0x08A7C790`, `0x088B446C`, `0x088B2F24`, `0x08840640` |
| 48 | Session 40 (item 20, multiplayer HUD layout): AGS loader internals and pak header, battle_ui piece load sites (ra per AGS code), slot-attach sites of senzu, partner command, timer, enemy arrow loads | `0x088404D8`, `0x088403F0`, `0x089E4B58`, `0x089E51B0`, `0x089EBD28`, `0x089F4C8C`, `0x089D9210` |
| 49 | Session 41 (item 20): AGS instance draw struct and slot rects (ints), generic digit object, senzu/partner command/timer classes and draws, enemy arrow class, clash page per-player entries and side pick, SFX volume/pan by camera, union energy (storage, reserve/spend/cancel, refill, regen), union counter gauge | `0x089D1B94`, `0x08840B04`, `0x089E4354`, `0x089EBAB8`, `0x089F4990`, `0x089D9B10`, `0x089E0974`, `0x0893CFD8`, `0x08927754`, `0x089F55E4` |
| 50 | Session 42 (item 20): union counter state rebinds +0x80 to the local player, battle pause Start check and pauser index, pause title holder states (AGS 162), enemy arrow class lifecycle, battle setup team sizes (stride 0x1D0), camera struct (eye, angles, matrices), DS4/DualSense Bluetooth basic report | `0x089F55E4`, `0x08904F30`, `0x08904DE8`, `0x08A16E60`, `0x089D9210`, `0x08858974`, `0x089AC4B8`, `0x089ABE54` |
| 51 | Session 43 (item 20e): scene manager and numbers, main-menu preload table, multiplayer pages and room list, menu widget base, pak loader, holders (set state, advance, draw), header and button bar classes, game-font text box, fades, menu SFX | `0x089C34AC`, `0x089C4214`, `0x08AB9B3C`, `0x089D1EE8`, `0x089D2828`, `0x08A2D7B4`, `0x08A104B4`, `0x089BFA48`, `0x0881B170` |
| 52 | Session 44 (item 20e): room list children and yes/no box owner (+0x1E0, double free), network object create/destroy, resource cache list, loader wait, script-driven scene requests (Batalla only from the main menu), pak load index paths, free battle paks | `0x08AA81D4`, `0x08AAC948`, `0x088119CC`, `0x08811A20`, `0x08840924`, `0x089D2738`, `0x0884BA44`, `0x0882FFA4`, `0x08830274` |
| 53 | Session 45 (item 20e): free battle = overlay 24_18 with all its pages (team, character select, stage) as internal states, config block `0x08B63D88`, fixed rows (A 0-1, B 2-3), start at the character select with `+0x2E8 = 0`, confirm path and battle build, 32_20 = Seleccion de batalla | `0x08A81E38`, `0x08A81B28`, `0x08A82F74`, `0x08A825B8`, `0x08A0B2C0`, `0x08A06490..0x08A065CC`, `0x08857A70`, `0x08857C80`, `0x08857B18` |
| 54 | Session 46 (item 20, two screens): character outline post-process (two GE passes over the screen alpha, built per display buffer), its list runs inside each view's pass in split screen | `0x0880A66C`, `0x08AF0900`, `0x08837454`, `0x08A66B04` |
| 55 | Session 47 (items 18/19 LAN): message texts by id, notice and yes/no boxes, room box rejection text, join result, phase manager tables per mode, intro phases and Start handlers (none in WLAN), pad flow in WLAN (raw buffer, synced setters), intros outside the lockstep, sync check frame | `0x0883EE74`, `0x08A825C0`, `0x08A2BF84`, `0x08AA6548`, `0x08AAE658`, `0x08905180`, `0x08A7DAC4`, `0x08905008`, `0x0881A140`, `0x0881A280`, `0x08AF31A0` |
| 56 | Session 49 (item 21 online): multiplayer scene pages and ctors, room list child states and create/join paths, list SFX, page 3 and page 5 option screens, game player name, fade layers | `0x089C4214`, `0x089C34A4`, `0x08AADFC8`, `0x08ABCF48`, `0x08A7F708` |
| 57 | Session 50: page 0 screen of scene 8 (children list / "Crear nueva sala" / room), room join request box, game network API, room info (HELLO data, "Servidor"), fade colours | `0x08ABD2DC`, `0x088115F8`, `0x08811708`, `0x088118AC`, `0x08A7E830` |
| 58 | Session 51: list connect states, room child sub-states and net-state table, start/leave/close calls, parent state 6 (battle data, page result), page 0 result handling, room info layout corrected, adhoc group flag, font width and style, port event delivery | `0x08811544`, `0x0881176C`, `0x08AA9124`, `0x08AB98FC`, `0x088118AC`, `0x08831F68`, `0x088321EC` |
| 59 | Sessions 52/53: scene requests at boot/title/main menu/Options, OSK callers, boot sequence object of 7_7 (notices then credits) and how to hold it, music API and per-screen tracks, button bar holders, looping instance update | `0x08A83148`, `0x08A832D4`, `0x08A82280`, `0x0883A430`, `0x0883A7F4`, `0x0883A6E8`, `0x0883A5A4`, `0x08A104B4`, `0x08A11EE0`, `0x089D19D0` |
| 60 | Session 54: online room handover page by room mode, multiplayer submenu row states, partner command box and the CPU flag, which per-frame hook runs where | `0x089EBAB8`, `0x0881A1A0`, `0x08A816E8` |
| 61 | Session 55: WLAN lockstep protocol in detail: handshake packets 1/2, input packets 3/4, slot states, input ring, lookup/store/clear, phase handlers 11/12/13/14, receive loop | `0x088174AC`, `0x08818194`, `0x08814D4C`, `0x08815BF8` |
| 62 | Session 56: battle result block and setter (not used in WLAN battles), post-battle scene request, fighters by combatant in network combat, lockstep scene and page numbers | `0x088566C4`, `0x08B49028`, `0x0885AF2C`, `0x08A7DBC8` |
| 63 | Session 57: fighter entry fields (life `+0x1A34` on the combatant entry, not the entity), KO in network ends the lockstep scene, offline result block, battle team table and local fighter, battle modes 11/12, multiplayer pages 3/5/6 (survival selector, menu, records), leaving a network session (`0x08811568` vs failure `0x08817390`) | `0x08A7DBC8`, `0x08B48E84`, `0x0885862C`, `0x08AB8420`, `0x08AB9020`, `0x08817390` |
| 64 | Session 58: battle bar name virtual (`BTL_NAME`) and character name text ids, main menu/Options name plate class, pak entry offsets, fighter silhouette near/far and shadow bit assignment, map sun vector (MAPD slot 1) in memory, fighter draw state (no normals, no GE lighting) | `0x089E6604`, `0x08A72100`, `0x08A304D0`, `0x088403F0`, `0x0880E480`, `0x089AD8D4` |
| 65 | Session 59: fighter model draw and its list writer, per-part stencil layer (outline id), pMdl relocated in memory and resident character pak, aura colour per type and its node fields, aura types measured, MAPD not raw in memory | `0x0880BD3C`, `0x0880CAF4`, `0x088B540C`, `0x088B50B4`, `0x0898D328` |
| 66 | Session 60: stage manager block and its getters, MAPD not resident at all (sun-matched scan), aura class vtable and aura draw (not on the libgu list), libgu context and sceGuDrawArray, character pak layout (497 flat entries), pMdl part/material table in the file, BT3 shading layer (decomp) and what the BT3 16x16 textures really are | `0x08A7E278`, `0x089AE428`, `0x08A7C778`, `0x088B5CD0`, `0x08B378D0`, `0x08A642D4` |
| 67 | Session 61: BT3 shading light texture decoded (GS swizzle, ramp row), BT3 model TEX0_2 per mesh, pak entry range getter and its (menu) callers, map lightning rule (PCK1 entry 13 + MAPD slot 10) read from the file, lightning sprites never isolated on the GPU, stage light override candidate (water lead) | `0x088404D8`, `0x089AF124`, `0x089B721C`, `0x089BA0F8`, `0x089B9E28` |
| 68 | Session 62: underwater leftovers of BT3 (gate, water level getter, empty draw and colour stubs), MAPD slot getters (stage `+0x30` = parsed MAPD, slot `n` at `+0x10+8n`), game camera matrix and GE matrices in battle (view = Y/Z flip, world carries the camera), MAPD water level sign, animation event bits used by the port (VFX4/VFX5, hits, shake), rush victim and throw animation ids, combatant CPU flag | `0x0880BB28`, `0x089B9940`, `0x0880BA80`, `0x089BA018`, `0x089BDFE4`, `0x08A7E25C` |
| 69 | Session 63: outline layers in the display alpha as seen by the port (22 to 26 per 1v1, none shared with scenery stencil writes), pass B signature, GE screen z of fighters vs view depth in battle (`z = -5 - 337555/vz`), ground shadow reads the silhouette target as 256x256 CLUT16 with a one-bit mask | `0x0880A66C`, `0x0880CAF4`, `0x11580000` |
| 70 | Session 64: fighter texture bound once per model before the parts loop (texture object fields), sceIoRead holds the guest scheduler baton, Goku Base material list, empty voice slot sizes | `0x0880CF80`, `0x0880CAF4` |
| 71 | Session 65: extra faces in the fighter draw (shown face, face model pointers, pMdF layout), bone matrix table per fighter, move list records (043) and the text lookup by id, free text id ranges, BT3 P file facts (entries, faces, CTEX per face, move list texts, lps), port-only fields in pMdl part records | `0x0880CAF4`, `0x089B40F4`, `0x089B35B4`, `0x0883EE74` |
| 72 | Session 66: 2_anims decompression path (tanm reader, zlib/gzip wrappers, inflate, raw anims >= 0x19E), VFX/eff containers TTT vs BT3 (endianness, textures, empty VFX), ATEX of effects, fighter position for motion | `0x089B0278`, `0x089C6BB8`, `0x08A62C44`, `0x08A629B4`, `0x08A57540` |
| 73 | Session 67: roster tables relocated/extended for new slots (cells, cell ids, grid, system ids, groups, SFX, names, voices), select-screen class sizes for 0xA7 numbers, Random/limit/validity sites, PACKFILE index buffer and model/voice index math, AGS layout, big render pair loader | `0x08A73F60`, `0x08A743E0`, `0x088404D8`, `0x088403F0`, `0x0882FBE8` |
| 74 | Session 68: asset group k is not the VANILLA (menu) order (full table), name text ids per group and the system txt1 path, char_select pak entries (255 + new), HUD AGS 044/046/048 shared by all characters, BT3 P move list texts (BOM scan, labels, `&NNN` lines), BT3 entries a TTT colour lacks | `0x08A69720`, `0x08A70E90`, `0x088403F0` |
| 75 | Session 69: colour count file `037_color_count.dat` (system pak, 161 x 60 B by BT3 id), bar names read the name table B, select labels (025 names / 029-031 form labels: state = menu number, clip + pivot in texture units, shared pool0 values, form labels are a loose one-texture `.rhg.png`), VFX model pak TTT vs BT3 (inner P pak, 002 pMdl u8 UV / s16 pos, 011 ATEX one CLUT8 texture) | `0x08A72100` |
| 76 | Session 70: map select for N maps in the port (sites, state mapping, `0x08A05160` double use, tail arrays ctor/dtor), battle map getter `0x08858764` (leaf, 50 tournament callers by ra, two BT3 switches), toolkit-patched overlays (36 maps), map_select assets layout (AGS shared by languages, names atlas 256x256 right aligned), clip-corner epsilon in AGS states | `0x08A03C0C`, `0x08A03C9C`, `0x08A07170`, `0x08858764`, `0x08A05160`, `0x089C6E64` |
| 77 | Session 71: costume break leftovers of BT3 (technique table `+0x92C`, class from action, stubbed finisher test, action 0x113 = BT3 0x104, throw block bytes `+0xBF6/+0xBF7` zeroed), change queue and form/variant (`+0x16FC`, gauge `+0x1A58`), change loader job variant `+0x2C` and model index | `0x0898EFB4`, `0x08972760`, `0x0891DF68`, `0x08933D80`, `0x08949998`, `0x088553F0`, `0x089C6CA0`, `0x089C6DB4` |
| 78 | Session 72: rush reload steps and the finisher rule inside a throw (freeze), time stop does not stop battle logic, gauge struct (life, max life `+0x1A38`), half-HP test, volume categories and profile bytes (`+0x52C2..+0x52C4`, free `+0x52C9..+0x52D7`), Options audio page object and functions in 21_15, Japanese PACKFILE layout | `0x08977B34`, `0x0898EE4C`, `0x0883A998`, `0x089CF110`, `0x08A8F1C4`, `0x08A8F7A0`, `0x08A8FFC4`, `0x08840DC4` |
| 79 | Session 73: AT3 stream categories (1 character voices, 2 announcer) vs SFX scale `0x0881AA74` (category 2 getter), category blocks (callbacks), profile bytes `+0x52C9..+0x52D7` are story progress (not free), audio page object/ctor/holders/vtable of 21_15, colour count readers, model index functions, colour selector class (AGS 37 rows), char_select layout | `0x0881AA74`, `0x0883A234`, `0x0883A430`, `0x08A90930`, `0x08A904DC`, `0x08A06BB8`, `0x08A08A78`, `0x089C6D60`, `0x089FC394`, `0x089FCA48`, `0x089FCC08` |
| 80 | Session 74: main menu wheel of 17_11 (7 items, list object 0xA4, rotation, confirm/request, SFX ids), slot binding in the AGS instance draw (flags, scale from the slot matrix), pak codes 1-based, sceGuScissor, widget tree priorities and draw order, header/navbar classes, menu font style and scaled text, scene manager rebuild, char_select renders inside the free battle paks | `0x08A81DC0`, `0x08A83508`, `0x08A83554`, `0x08A836F0`, `0x08A846D0`, `0x089BFDF4`, `0x089D1B94`, `0x08840C14`, `0x08A6495C`, `0x089D0310`, `0x089C33E0` |
| 81 | Session 75: AT3 stream API as called by the port (start/stop/is-playing args, sound manager value, PACKFILE index as sound id), character voice id range table, BT3 PS2 voice/text ids (AFS, PAL vs US, language sets) | `0x0883A430`, `0x0883A234`, `0x0883A5A4`, `0x0883A7F4`, `0x08831CAC`, `0x089CAD24`, `0x08A78EE8` |
| 82 | Session 76: battle modules inside the menu without a battle (init/term, map bind, per-frame order, battle work flags), objects (create, pointer, anims, speed, draw), face ctrl (getter, expression setter, blink update and flags), render lists and queue, sceGuEnable/Disable (depth test for 2D over 3D), menu font calls | `0x089AE428`, `0x089AC58C`, `0x0887B340`, `0x08804DA0`, `0x08852854`, `0x08852768`, `0x089AE0A4`, `0x089B14C8`, `0x0880BD3C`, `0x089B40F4`, `0x089B36A0`, `0x089B3440`, `0x08837F54`, `0x08A64240` |
| 83 | Session 77: character select page (big render/name/form holders, pair loader, instance draw), menu number to sysid, stage select shown map, libgu context and GE marker words, object animation state (once/loop, frame, speed), bone matrix table and bind positions, disc read stall, navbar class, music on channel 0 | `0x089F708C`, `0x088404D8`, `0x089F8D08`, `0x089D1B94`, `0x08A05098`, `0x08A041BC`, `0x08A043DC`, `0x08B478D0`, `0x089B14C8`, `0x08A104B4`, `0x08A10CFC`, `0x08A10DE8`, `0x08A11EE0`, `0x0883A6E8` |
| 84 | Session 78: select page update and cursor getter (render transition wait), selection record (cursor cell, colour), bone matrices filled only for drawn objects, per-axis scale of TTT skinning matrices, stage select image burst at page load, colour selector visibility, AGS plate rest frame, port GE marker 0xEA | `0x089F8624`, `0x089F728C`, `0x089F8800`, `0x08A8169C`, `0x089FCC08`, `0x08A05098`, `0x0880BD3C` |
| 85 | Session 79: GE texture space of the select renders and HUD portraits (POT padding, served replacements go before the texel fit), select/HUD render assets and how the port finds them, head bones (neck 0x2E, 0x30/0x31/0x33 on 0x2F) and world sizes, depth clear of the 3D select scene, port GE markers 0xEB/0xEC/0xED and 0xE3 bit 12 | `0x089F708C`, `0x089D1B94` |
| 86 | Session 80: object draw list (one object per draw call), bind pose in the first frames, object from a character colour outside battle (async read, create, free), free battle game room rows and records, char_select pak layout (255 entries), select grid page class and draw order, form selector loads, port GE marker 0xEE | `0x0880BD3C`, `0x089AD8A8`, `0x089C6CA0`, `0x08852854`, `0x08852768`, `0x089AE0A4`, `0x089AE1FC`, `0x089BFDB0`, `0x089F98CC`, `0x089F9F34`, `0x089FF4FC`, `0x089FF554` |
| 87 | Session 81: form selector draw (thumbnails and cursor are AGS 15 holders placed at the AGS 35 slots without binding: holder scale, not slot scale), boot credits player of 7_7 (start, update, last-page exit, skip point), char_select pak sections restart numbering | `0x089FF8C8`, `0x08A825D0`, `0x08A82670`, `0x08A82B1C`, `0x08A827F0`, `0x08A832D4` |
| 88 | Session 83: change loader job state machine (state 0 index + async read, 1 poll, returns 0 while working), transformation action loop (motion 0x190 loops until IsLoadedFor, then 0x191 and SetReady), callers of the change queue API | `0x088553F0`, `0x08852854`, `0x08852768`, `0x0897DC98`, `0x08933D80`, `0x08933E90`, `0x08933EC4`, `0x08933EF4` |
| 89 | Session 84: battle phase table and phases 0..7/99 confirmed, the pause Start check is not called while paused, pause page vtable and update, fighter manager clash word is not a clash flag, music loops by reading the entry as a ring (1-byte shift), GETSIZE at boot (confirmed in 90.1) | `0x08A7D880`, `0x08A7D884`, `0x08904F30`, `0x08A74D00`, `0x08A17D04`, `0x08A182A4`, `0x08A7DBC8` |
| 90 | Session 85: savedata GETSIZE at boot (3 slots, result drives the title cursor and the free-space dialog, size info layout), select grid cursor = selection record word +0 (cell id), cell id table, next player record starts at 99 (no frame), big render texture size of the select | `0x089F9F34`, `0x089FA23C`, `0x08A0679C`, `0x08A73EA0`, `0x08A73F60` |
| 91 | Session 86: voice subtitle callback (centred global vs HUD tab, duration rule), centred subtitle draw and depth, font style struct, partner command draw copies holder colour, main menu Multiplayer item asks sceWlanGetSwitchState, battle_ui root slot inventory (DEFEAT/HARD_BATTLE children) | `0x0885332C`, `0x08853290`, `0x0885320C`, `0x08A7B71C`, `0x088321EC`, `0x089EBAB8`, `0x08A81EC8` |
| 92 | Session 87: survival replacement flow (clash event states 0x0E..0x26, 0x1C/0x1D second replacement), change queue internals (pop, update gate, states, done), round timer class = survival defeated counter (BTL_DEFEAT/DEFEAT_1..3 in modes 3/12), phase manager block layout (+4 Start handler, +8 sub-state, +0xC fighter), fighter intro wait (loop motion + voice channel, 12 s timeout), AT3 player channel states and end condition, battle voice call and sound id = PACKFILE index | `0x0893A10C`, `0x0893BD50`, `0x08936E5C`, `0x08933CF4`, `0x08933C6C`, `0x089F4C8C`, `0x08905388`, `0x0890807C`, `0x08995B80`, `0x08853044`, `0x0883ABC8`, `0x0883A71C`, `0x088490D0` |
| 93 | Session 88: fighter special camera smoothing (lerp factor and countdown, writer of eye/angles), VFX per-type destroy dispatcher, type 0x0A screen quad (CPU projection), type 0x10 light class (colour at +0x90, full-screen flashes with z 0xFFFF), attack node destructor releasing the attacker (52b lead) | `0x08919674`, `0x089167E0`, `0x089AC748`, `0x0889AF68`, `0x088E31D0`, `0x088E8AE4`, `0x08894ACC` |
| 94 | Session 89: attack class table and spawner, attack node lifetime and end flags, blast hit receive and damage, attacker release; fighter colour paths (team glow, effect A), render flag builder and the camera-inside-box silhouette | `0x08A7C044`, `0x08894D14`, `0x088A1AC0`, `0x0892424C`, `0x08928060`, `0x08894ACC`, `0x0880CAF4`, `0x089B303C`, `0x0892C5E0`, `0x089AECE0`, `0x0880B930` |
| 95 | Session 90: battle map display list (VRAM `0x041E0100`), map part list builders, animated map parts (group 7) UV phase per draw, sceGuTexOffset callers, fighter group record with several bone slots | `0x0880740C`, `0x08806BB8`, `0x08A64784`, `0x0880D478` |
| 96 | Session 91 (BT3 decomp + his files, no TTT addresses): BT3 fighter shading is subtractive (context 2 ALPHA 0x62), light texture decoded (linear, index = 255 - u), shading CLUT per group = TEX0_2 at group header +0x24, BT3 object glow pass (per texture strength at CTEX entry +0x2D), model header fields 0x4C..0x68, seam section = the loose triangles, light direction sources | BT3: `ObjDraw_SetLight`, `ObjGlow_Draw`, `GfxPost_DrawGlow`, `BtlObjLight_*` |
| 97 | Session 92 (BT3 decomp + his map files): BT3 stage post effects (byte = frame alpha copied into the Z buffer's spare byte), `StgDepthTint` + `StgCurve_Build`, `StgGlare` level logic and glow chain, `StgPanBlur`, TTT `MAPD` = BT3 `StgDataA` pair table (light A/B, tints +0x40, glare +0x48, flags bit 0 clear in every TTT MAPD), `[0x08A7E278]+0xDF270` is not the map light A | BT3: `GfxPost_CopyAlphaToDepth`, `StgDepthTint_*`, `StgGlare_*`, `StgPanBlur_*`, `BtlStage_GetLightVecA/B` |
| 98 | Session 93 (port measurements, his maps): battle camera for post effects = `[[0x08A7E25C]+0x40]` (GE view is one flip hash for the whole battle), MAPD light A stored Y up, sky draws without depth write (kaioshin order and textures), BT3 `StgPanBlur_UpdateView` constants, TTT water surface = blended mesh that partly writes depth | `0x08A7E25C`, BT3: `StgPanBlur_UpdateView`, `StgGlare_Update` |
| 99 | Session 94: game AGS parser `0x0881E29C` (self-contained relocation, clip-point loop, emulated in the sandbox), AGS reference tags and `$AGS` id = state index, holder `0x089D1EE8` range (last -1 = first only), HUD child register `0x089D0310` calls load at `0x089D03EC`, battle_ui pak in guest memory (BE count/offsets, code entry N = offsets[N-1]), team forced sparking caller `0x089A5F90..0x089A5FFC` | `0x0881E29C`, `0x0881E73C`, `0x089D1EE8`, `0x089D0310`, `0x088404D8` |
| 100 | Session 95: technique cost getters (skills in energy, blasts in ki, pure), blast/skill param pointers, union digits AGS 144/145, battle draw packet order and a packet inserted before the fighters, HUD root draw setup and lock, outline pass reads the display alpha (HUD fills use it too), font shadow, TTT fighter camera copy (+0x460 eye, +0x470 angles) and measured camera conventions | `0x089A42B0`, `0x089A25D8`, `0x0885AD48`, `0x0880BD3C`, `0x089D070C`, `0x0898F130`, `0x089AC608` |
| 101 | Session 96: TTT fighter camera writer (`+0x450` sub-struct, `0x08919674`), special camera priority `cam+0x288` = `0x0898F22C(slot)` (marks `+0xECE`/`+0x1070`), camera projection matrices `+0x80`/`+0xC0` (CPU projection, rings, culling), battle GE projection, movement yaw `+0x474`, fighter body node (ring position), fighter cman flags, decoded PACKFILE index in RAM (reader `0x0883007C`) | `0x0898F130`, `0x0898F22C`, `0x089AC608`, `0x089ABE54`, `0x0880FFD0`, `0x08A642A8`, `0x089F3580`, `0x0893C044`, `0x0883007C` |
| 102 | Session 97: PACKFILE index decode in place (`0x0882FCF8`, key, absolute sector base `[0x08A78AC0]`, roster copy of the buffer), same-character reload sequence of action 0x113 (RequestChara, IsLoadedFor, SetReady, anim restart `0x08915ACC`, SetDone), bar portrait from the fighter pak | `0x0882FB7C`, `0x0882FCF8`, `0x08830044`, `0x08972760`, `0x08933D80`, `0x08933E90`, `0x08933EC4`, `0x08933EF4`, `0x08915ACC`, `0x08935F08`, `0x089360E4` |
| 103 | Session 98: per-fighter transformation and fusion tables in the character params (`+0x91C` block: targets, costs, kinds, fusion partners), availability checks used by the game and callable from the port, transformation/fusion setup and the input flag arrays that request them | `0x089834F4`, `0x08983954`, `0x08983E34`, `0x08984278`, `0x0898729C`, `0x08987410` |
| 104 | Session 99: battle camera intro phase (3 map cma in slot 0), cma getter from the bound map, slot player state mask, map select object cursor `+0x11C`, step wrap loop and its same-register `slti`, render element pose in the AGS | `0x089087A8`, `0x089AADC4`, `0x089BA450`, `0x089AA5D4`, `0x08A07534`, `0x08A0753C` |
| 105 | Session 100: game font object (own bitmap font, 128-glyph cache, no sceLibFont), cma held at frame 0 for a capture, map select texture inventory (big renders, thumbnail atlas, names atlas, music selector song names 340x160), char_select name/form label layout (AGS 025/029/031 -> RHG 026/030/032), original form rows per number | `0x0883E74C`, `0x08831D0C`, `0x08832530`, `0x0883EE74`, `0x089AA57C`, `0x089AAE1C` |
| 106 | Session 101: BT3 decomp facts for the port's post effects (stage post order, depth fog byte, View z range, follow camera distance, object glow source), TTT MAPD `+0x50` fog section | decomp only (`stg_c.c`, `gfxm_a.c`, `gfxm_b.c`, `gfxm_e_b.c`, `btl_obj.c`, `btl_char_cam.c`) |
| 107 | Session 102: BT3 part glow data per texture and slot, layer budget of converted BT3 models, BT3 projection and widescreen (no fisheye in BT3 or its PC port) | decomp only (`btl_obj.c`, `gfxm_e_b.c`, `btl_cam.c`, `port/src/plat_stub.c`, `port/src/gs/gs_draw.c`) |
| 108 | Session 103: BT3 stage file served as a TTT map pak (item 65): the TTT map engine draws BMA7 part lists with float vertices (VTYPE 0x19F), 7 groups / 9 nodes, 16x16 marker textures, BT3 octree/collision/REL/EX re-laid; BT3 stage entries and `StgModel_Draw` order (decomp) | decomp only (`battle_load.c`, `stgm_a.c`, `eft_b.c`, `eft_c.c`); port `disc/bt3_stage.h` |
| 109 | Session 104: battle draw order and render packets (insert after the fighters with an own packet), libgu context pointer, object draw `0x0880BD3C` caller ra `0x0885AD7C`, TTT draws map groups in order; BT3 decomp facts of the stage layers (scroll sheet, animated surfaces + reflection, texture animation timers, animated objects, ordering table, projection z) | `0x0885AD48`, `0x0880BD3C`, `0x088068FC`, `0x0880740C`, `0x08838054`, `0x08838120`, `0x08837F54`, `0x08A63FF4` |
| 110 | Session 105: buffer fijo de 4 MB del mapa de batalla y su desborde con mapas BT3 grandes, cargador ATEX y juego de texturas de efecto, efecto del muro limite (entradas 20-22), lector de definiciones de objetos del MAPD, listas de golpes por luchador `[entidad+0x16A0]`; datos del decomp para objetos animados (VU1 prog 8), particulas de escenario y salpicaduras | `0x0885602C`, `0x08856050`, `0x089BFD60`, `0x0880480C`, `0x08902B64`, `0x08894294`, `0x0887BB6C`, `0x089B9EDC`, `0x0885B9E8`, `0x089B2620` |
| 111 | Session 106: lista global de golpes `[0x08A7BBE0]` (= `BtlBlastList`/`EftHitRec` de BT3 + 0x10), alta/cierre de registros, banderas de tarea del nodo, correccion de 110.4 (lista B = cajas del cuerpo), cola de sonidos `BtlCharSnd_Request` y su numeracion de banco 0, acciones de TTT = acciones de BT3 + 1, limites del escenario | `0x08A7BBE0`, `0x0887D22C`, `0x0887D368`, `0x0887D59C`, `0x0885C968`, `0x089B2468`, `0x0893CECC`, `0x0893D804`, `0x0894DA3C` |
| 112 | Session 107: piezas de destruccion del escenario como cuerpos rigidos (StgRigid, subpasos por tick, 60 fps), objetos rotos en tiempo de ejecucion, salpicadura de piezas `0x0888C56C`, nivel de agua del escenario, posiciones de huesos en el mundo, combatientes 0/1 | `0x089A521C`, `0x089B8C20`, `0x0888C56C`, `0x089B9940`, `0x089B77BC` |
| 113 | Session 108: cola de sonidos de combate al reproducir (entrada en `s4`, posicion y dueno), reproductor `0x0881B13C`, entradas de la tabla PACKFILE de los mapas originales (`0x495 + 2 i`), camara del juego frente a la vista GE en F5, tormenta de BT3 (decomp) | `0x0893D4C8`, `0x0893D684`, `0x0893D6F4`, `0x0881B13C`, `0x08A7E25C` |
| 114 | Session 109: fases de la carga de ki (accion 60, ki `+0x1A40`/`+0x1A44`, naranja `+0x1A54`, sparking `+0xDDB`), reproduccion inmediata `0x089155B0` frente a la diferida `0x08915ACC`, descompresion de movimientos en cada reproduccion `0x089B0278`, bloque de animacion de la entidad `+0xB60`, VFX del aura de carga (nodo `[[0x08A7D278]+8 i]`, escala del dueno `+0x544`, formas del emisor 0x05 leidas en vivo), particulas del aura (pool `[[0x08A7C790]]+0x14`, subida `[0x08A7C794]+0x190`), lectura del mando por luchador | `0x0881A1A0`, `0x089155B0`, `0x08915ACC`, `0x089B0278`, `0x088B446C`, `0x088B540C`, `0x088B5CD0`, `0x088C95BC`, `0x088C8ECC`, `0x08931BE4`, `0x0893D828`, `0x08942B5C` |
| 115 | Session 110: color visible del aura por tipo (nodo `+0x410`), colores medidos por personaje, rayos del sparking con el id de contorno del luchador, dibujo 2D en medio de la escena de batalla, hueso 0x03/0x2F en batalla, matriz de vista distinta para los efectos de sparking de Broly | `0x088B50B4`, `0x088B540C` |
| 116 | Session 111: cargador del aura de carga por casilla (pool y dueno, conjunto S, parseo del pak 01_charge_aura), creacion, actualizacion, destruccion y desvanecimiento del nodo del aura, borrado directo que congela particulas, lotes de dibujo de un cuadro de batalla, presentacion de la batalla a 30 Hz | `0x088C5C7C`, `0x088C5C50`, `0x089021F4`, `0x088C9474`, `0x088C958C`, `0x088C9534`, `0x088C95BC`, `0x088C9178`, `0x088C9690`, `0x089026CC`, `0x0887BBB8`, `0x0889BB64`, `0x08897458`, `0x088973B0` |
| 117 | Session 112: bandera 0x200000 de destruccion del planeta en la definicion del golpe, cambio de escenario en plena batalla heredado de BT3 (directo y con transicion, 10 estados), efecto de transicion sin dibujo y su paquete nunca cargado, ATEX minimo, datos de vertices para smooth motion | `0x088540C4`, `0x088541CC`, `0x08853D28`, `0x08853AB8`, `0x08853AE4`, `0x08888B50`, `0x08B41A24`, `0x08B48A4C`, `0x089BA924`, `0x089B8438` |
| 118 | Session 113: explosion de la transicion por dentro (bloque de recursos, bloque de trabajo y pool de particulas iguales a BT3 EftBurst, dibujos vacios por tipo, indice de textura), fundidos de pantalla (ranuras de 0x60, color actual), orden de las llamadas al GE en un cuadro de batalla | `0x08B40834`, `0x08A7BEE0`, `0x08887A30`, `0x08887A38`, `0x08887A40`, `0x08888AA0`, `0x08889140`, `0x08B40CE0`, `0x089BFA48`, `0x089BF7E0` |
| 119 | Sessions 120-121 (port debugging of the 3D select): heap allocation/free gates and newlib entry points, chunk layout, deferred-free queue of ended objects (bone-matrix blocks freed 2 frames later), object end/teardown and matrix-block pool, audio stream thread locals | `0x089BFD60`, `0x089BFDB0`, `0x0880EEB0`, `0x0880F108`, `0x0880E1B0`, `0x089AE1FC` |
| 120 | Session 122: object bone-matrix block size vs its table layout (overrun for bone id >= 118, the 3D-select corruption), matrix allocator pool/malloc split, newlib malloc state (top, trim threshold, top pad), `_free_r` top merge and `malloc_trim`, entry reader allocation | `0x0880E0C8`, `0x0880EFF0`, `0x0880F0A0`, `0x08A809A0`, `0x08A55560` |
| 121 | Session 123: loader job retries a short `sceIoRead` forever (open/read/close loop, `sceUmdGetDriveStat` per try), game heap blocks run past `0x0A000000` with a bigger heap (13.1 MB Character Reference exit read at `0x09760AC0`) | `0x08830E88`, `0x08831174`, `0x08831188` |
| 122 | Session 124: GE register writes that the per-prim constants read (generation rule), sparking flag cleared only after the attack, fighter action ids seen in sparking (techniques, melee strings, moves) (s125: skills 0x10C..0x111 vs the 3 attacks) |
| 123 | Session 128: WLAN free battle setup (stage settings block S+0x214: stage, time selector, senzu per team; setter `0x08857A70` args, team setter `0x08857B18` +0x1BC), time table 999 s, stage select rows as cursor states (7 stage, 8 time, 9 music, 10/11 senzu) and their handlers, row navigation by page callback, time/senzu panels classes, WLAN team step timer, message box progress texts | `0x08857A70`, `0x08857B18`, `0x08A0758C`, `0x08A07284`, `0x08A0A0A0`, `0x08A064B0`, `0x08A0EDAC`, `0x08A0B368`, `0x08AB9EE4` |
| 124 | Session 129: navbar setters (immediate 0x08A10CFC restarts widget state 0 and replays the bar intro, crossfade 0x08A10DE8 state 3, no-op on equal entries), navbar/header state handlers and root holders, stage-select time/senzu panels set_active (vtable +0x88) and their AGS states, who calls it (56_38 yes, 48_30 never), page callback [cursor+0x12C], scene request from Options (scene 11) ignored, fade slot alpha not a visibility test | `0x08A10CFC`, `0x08A10DE8`, `0x08A107B8`, `0x08A2E0BC`, `0x08A2DA7C`, `0x08A0F564`, `0x08A0BE54`, `0x08A0EFA0`, `0x08A0F340` |
| 125 | Session 130: free battle 24_18 cursors per row (pad entry +0x80, own pad +0x84 and the SFX gate, states 1/3/4/5/7), cursor state dispatcher and per-state handlers, overview (state 5) ownership test and CPU level edit, page callback branches (state 1 back, state 5 ok = pad hand-over to the row's cursor, value 4 = stage select), character page label holder +0x44C (state == slot), BTL_HARD_BATTLE attach | `0x08A0A0A0`, `0x08A744C8`, `0x08A09BF4`, `0x08A090E0`, `0x08A82F74`, `0x08A06490`, `0x08A065E0`, `0x089F728C`, `0x089ECCF0` |
| 126 | Session 131: battle HUD facts for the port-drawn BT3 bars: timer without digit object in infinite time, training mode 7, HUD walk draw classes seen in a 1v1, enemy arrow / union counter hidden by draw class, GE register numbers of blend/test state | `0x089F4990`, `0x089D9738`, `0x089F6060`, `0x089CFFFC` |
| 127 | Session 132: combo hits/damage getters per fighter (`+0xB64` hits), combo and damage counter classes (value `[[o+0x74]+0x30]`, state `+0x48`, side `+0x90`), action texts current index `+0xA0`, battle_text states (Ready/Fight), HUD portrait served texture, GE register use for port-drawn fans | `0x08998D8C`, `0x0899851C`, `0x08998928`, `0x0899881C`, `0x08998A80`, `0x08998680`, `0x089EA2F0`, `0x089EAE54`, `0x089D72A8`, `0x08949AD4` |
| 128 | Session 133: action text picker and getters, power-up prompt, stat modifier getter (ability icons), technique window name draw, phase manager block/timer, phase table, battle_text index (Ready/K.O./Perfect/Time/win/lose/draw), container vtable, senzu draw | BT3 HUD messages, end notices, icons, senzu |
| 129 | Session 134: instance draw `0x089D1B94` internals (slot outputs, colour passes, draw flag), child slot rects follow the parent, senzu drawn by the port, results screen class (title holder `+0x94`, AGS 221/223/230), pause class (AGS 160/169/173), text measure overshoot, view target id, BT3 GS facts (next-bar darkening, AddAlpha) | `0x089D1B94`, `0x08840B04`, `0x08A1DCD4`, `0x08A1F62C`, `0x08A74FF0`, `0x08A13054`, `0x08A12D70`, `0x08A74900`, `0x08831F68` |
| 130 | Session 139: power-up prompt draw holders (flash `+0x70` kind 1, title = state 25 among holders `+0x74..+0x94`), show flag `+0xAC`, AGS instance draw output is deferred (not in the GE list at call time), partner command text states, stat modifier getter sources (no timers) | `0x089D8B2C`, `0x089D7B78`, `0x089D839C`, `0x089D83D0`, `0x089EC42C`, `0x089128B4` |
| 131 | Session 141: battle bar holders and the root slot (`+0x1C` y offset only on root-attached holders), allocation failure path (`0x089D1FC0` in the holder setup, fatal loop `0x08A54C80`), libgu packet buffers, opponent portrait load timing (closed s142, 132.2) | `0x089D1EE8`, `0x089BFDF4`, `0x08A54C80` |
| 132 | Session 142: AGS pair loader internals (slot table, no sharing, load method, parse then RHG), holder count math and its array alloc, CPU bar load loop over the descriptor table (`0x089E7370` first/last), rand callers by area (blink = 2 draws), stack frames for the impossible-request decode | `0x088403F0`, `0x08840F88`, `0x089D1EE8`, `0x089BFE3C`, `0x089E84DC`, `0x089E7370`, `0x089C044C`, `0x089B3440` |
| 133 | Session 145: game room AGS layout (strips with fade alphas, group colour table), AGS resource fields and the silent empty state list when the AGS data is missing, pak loader record fields | `0x088403F0`, `0x088412F4`, `0x08840F88`, `0x0881E29C`, `0x08840924`, `0x089D1EE8`, `0x089D2828` |
| 134 | Session 146: battle setup members (team/member records, player row table), battle start model load loop, member pointer in v0 at the model index call; GE stencil REPLACE vs blending (port GL note) |
| 135 | Session 147: colour selector refresh/draw/input internals, selection record via the input manager, face controller rand sites, per-frame hook in net sessions (select mode 8) | `0x089FC394`, `0x089FCC08`, `0x08A06BB8`, `0x089B3440`, `0x089C044C`, `0x0881A140`, `0x0881A1A0` |
| 136 | Session 148: skin matrix pairs per bone and model scale rows, animation default speed and play, transformation type table/refusals/action handlers, event cameras 036-039, transformation effect kinds (moon sprite, artificial moon), stage sprite loader and gate, transform emitter sets | `0x0880DAB4`, `0x0880C9BC`, `0x089B02E4`, `0x089B14C8`, `0x08983954`, `0x089834F4`, `0x08A7DC98`, `0x089AAC30`, `0x0892A9CC`, `0x088F7140`, `0x08886EEC`, `0x089B721C`, `0x088F5600` |
| 137 | Session 149: pak index convention, stage sprite load at init (gate false) and its draw, transform emitter set parse and manager, fighter camera cuts and technique cut, demo camera play modes, collision BVH descent, battle resource record shared with the 3D views | `0x0887BB8C`, `0x08886EEC`, `0x088871A4`, `0x088F6F94`, `0x088F70EC`, `0x088F7080`, `0x0891A464`, `0x0896F3D8`, `0x089AA8A0`, `0x089AB094`, `0x089A6F28`, `0x089B72D4`, `0x08B41A08` |
| 138 | Session 150: scene numbers of the main menus, battle mode word values per mode (story uses 0), combatant entry active flag, CPU flag of the battle setup, guest heap above 0x0A000000, map getter outside the select | `0x08A7EA50`, `0x08B48A28`, `0x08A7DBC8`, `0x08B48A20`, `0x08858764` |
| 139 | Session 151: battle subtitle tab draws the character name (message object fields, draw call), HUD container class and vtable, port pak/entry numbering vs the menu editor, `TTTPNG` texture marker in built paks | `0x0885332C`, `0x089D365C`, `0x089D3930`, `0x089D4244`, `0x089EE94C`, `0x089EDA4C`, `0x08A7B850` |
| 140 | Session 155: character ID inventory over EBOOT + 11 overlays (table readers, access functions and their callers, `< 161` and `< 0xA7` limit sites, data that stores IDs, intro interaction table readers), scan method |
| 141 | Session 156: ids 161.. are story-mode objects in the model function, the access functions disassembled (group, grid, sfx, model, menu -> sysid), the two `0x08A56D7C` sites are libc multibyte decoding, entity pak-entry setup (`017_common_param` = `+0x91C`), intro table loads, colour count reads, scene 5, 16-bit PACKFILE indexes | `0x089C6CA0`, `0x08A7F294`, `0x08852B58`, `0x08A06B78`, `0x08A088DC`, `0x089C6D10`, `0x089B42A0`, `0x08A06DA4` |
| 142 | Session 158: life/ki table by character id (16-byte records, 161 entries), fighter-table slots (empty slots carry place 0), battle phase, the original bars' opponent name (corrects 64.1), intro/victory voice = line + 6 | `0x0890FA1C`, `0x08926FA4`, `0x08927404`, `0x08A7D880`, `0x089E6604` |
| 143 | Session 159: battle arenas (bump allocator without limit check, record table, sizes), task pool creator, object create/destroy, class 6 owner init and model chain, technique pak entry getter, VFX model texture size rule | `0x088FE410`, `0x088FDFC8`, `0x089021F4`, `0x089AE0A4`, `0x089AE1FC`, `0x088A0584`, `0x0889F8F8`, `0x0887BB6C`, `0x089B425C` |
| 144 | Session 160: screen fade slot draw (2x alpha blend), sound queue entry at keyOn (corrects 113.1), fighter bank of 35/36, teleport action (no VFX), bone matrix table: two matrices per bone (second = parent), physics bone ids above the bone count, table 119 ids, matrices built before `0x0880CAF4` | `0x089BF5B8`, `0x089BFCCC`, `0x0893D4C0`, `0x0881AB5C`, `0x0893DA04`, `0x08954980`, `0x0880DAB4`, `0x0880CAF4` |
| 145 | Session 161: vanish/teleport lines module (ShotFx, same as BT3 decomp `EftShotFx`): manager descriptor, work, request slots, kinds, spawners and tables, draw path (immediate libgu), texture common entry 0x266, what the select 3D view needs to run it; common battle pack resident in menus; entity table 0x08B61178 | `0x08A7CE68`, `0x08B40854`, `0x088D4CE0`, `0x088D62A8`, `0x088D52C0`, `0x088D5D04`, `0x088D6E8C`, `0x0887BB40` |
| 146 | Session 162: free battle select as measured: overlay 48_30 (one player) vs 24_18 (local), cursor state tables and handlers (corrects 125.1), record +8 form / +0x10 customize, rows per mode, select sounds, colour count, page hide | select menus (item 81) |
| 147 | Session 163: select page vtables and their draw entry (+0x68), empty function 0x089F8FA0, page callback 0x08A8D6CC back rule (game room flag [cursor+0xEC+0x14]), Start quick select (pad bit 0x1000), BT3 duel menu archive (BPE, FOD movies) | select menus (item 81) |
| 148 | Session 164: object world transform (+0x950 pos, +0x960 angles, matrix +0x9C0 by 0x089B2740, scale +0xA40), object keeps its record (obj+0x10), bone matrices hold the world offset, ground marker bone, first draw of a new model switches GL target | scene of several models, placement, 3D panel copy |
| 149 | Session 165: stage select handlers (map/music/time/senzu, sounds, Random), 48_30 = training and its fixed rules, 24_18 setup reads time/senzu, stage page draw/help entry, button bar class + list setter + button/label indices, title class and setter, draw order of the map page, map select thumbnails/names | map select (item 81) |
| 150 | Session 166: button bar label widgets (22 only) and item draw (button 5/6 swap), stage page help tables and buffer, 24_18 page callback, PMDL part alpha byte `+0x02` and object fade `obj+0xF8`, BT3 FOD map-phase timings | `0x08A1161C`, `0x08A11A84`, `0x08A05E5C`, `0x08A82F74`, `0x0880D6B0` |
| 151 | Session 167: battle start places (BT3 `BtlStage_GetStartPlace`), ground probe (`BtlStage_ProbeGround`), stage term clears the stage pointer, stage swap with live objects (menu scene), Random big render entry | `0x089B9B1C`, `0x089B9A2C`, `0x089B733C`, `0x08A7E678` |
| 152 | Session 168: CPU level per row (`+0x50`, -1..4, mapper `0x089CE9D4`), game room level edit (`0x08A09BF4`), overlays that build the stage object / read the level (24_18, 48_30, 56_38 only), Survival / Battle 100 select is not 24_18, raw pad edge bits, scene 6 = Free Battle 1P/local | `0x089CE9D4`, `0x08A09BF4`, `0x08A07220`, `0x08B4E990` |
| 153 | Session 170: grid page help entry (bar list per page), WLAN select screen (56_38) layout and pads, pad conversion keeps all 32 button bits | `0x089FA64C`, `0x08A11398`, `0x08ABCCF8`, `0x08AB4C1C`, `0x08AB65BC`, `0x08819FA0` |
| 154 | Session 171: menu pak loader sizes its buffer by index before the load, menu sound bank registration, 24_18/56_38 pages by role and W getters, net select page callback states (state 4 ready byte), underwater gate camera pointer that survives battles, port command bits | `0x089D2828`, `0x08831CAC`, `0x08A82F10`, `0x0881B0C4`, `0x0881A520`, `0x0881A4A0`, `0x08AB65BC`, `0x08AB55A4`, `0x0880BB28`, `0x08819FA0` |
| 155 | Session 172: net select 56_38 cursor states 1/3/4/5/7 callbacks, ready byte, row phase machine `W+0x2F8`, phase timer `W+0x31C`, title header and clock objects, room customize flag, generic cursor dispatcher states, room handler, custom-data exchange | `0x08AB4E60`, `0x08AB52D0`, `0x08AB55A4`, `0x08AB5780`, `0x08AB5BAC`, `0x08AB6B5C`, `0x08AB673C`, `0x08AB3B3C`, `0x08AB6860`, `0x08AB67AC`, `0x08A0A0A0`, `0x08A09BF4`, `0x088118AC` |
| 156 | Session 173: 56_38 back/exit dialog (box 206) and exit code `W+0x310`, COM rows in net, grid page bar list, Survival/Battle 100 select (overlay 32_20): W vtables, layout, rows, cursor states, room values, page callback | `0x08AB4F68`, `0x08A826A0`, `0x08AB6FD4`, `0x08AB3B00`, `0x08AB3960`, `0x08B42988`, `0x08AA7B40`, `0x08AA7140`, `0x08A90D10`, `0x08A8F1EC`, `0x08AA4774` |
| 157 | Session 174: title voice sequence (overlay 13_D, ids 74..77 then +4), AT3 stream state machine (slot 0 and slots >= 1 tables, states 0..8, natural end rule), voice consumer (whole 152-byte frames), reader adds the whole entry size, why an entry with bytes after its last frame never ends, original title sizes | `0x08A82350`, `0x0883C034`, `0x0883B8CC`, `0x088313B4`, `0x08A68DB8` |
| 158 | Session 175: Free Battle from the main menu without the team screen (request 3 + team rows), J1 as COM by the W row, title to main menu by pad pulses, battle phases for automation (benchmark) | `0x089C34AC`, `0x08B63D88`, `0x08A7D880` |
| 159 | Session 178: battle frame as the port's GE layer sees it (targets, outline passes, 2D counts), why the GE translation is the bottleneck | outline mask `0x11580000` (port VRAM) |
| 160 | Session 179: fighter model draw `0x0880CAF4` for the native renderer: end, arguments and entity fields it reads, flags, colour words, GE opcodes it writes, the bone table is built before the draw | `0x0880CAF4`, `0x0880DCA0`, `0x0880E1B0`, `0x089AE064`, `0x089AE24C`, `0x089B40F4`, `0x089B2E7C`, `0x089B303C` |
| 161 | Sessions 180-181: fighter body sublist: `BASE`+`CALL` to the body, `RET`, patched `BASE`+`JUMP` over it, body start in `[ent+0x16C0]`, reused by the shadow silhouette; part and submesh records, body word layout; 161.1 (s181) model layout and bone slots verified against every PRIM | `0x0880CAF4`, `0x0880D168`, `0x0880DC34`, `0x0880E480`, `0x0880E5E4`, `0x0880C288` |

---

## 1. Numeración: tres espacios distintos

Es la fuente de casi todas las confusiones, así que va primero.

| espacio | rango | qué es |
|---|---|---|
| **número de menú** | `0x00`–`0xA6` | identidad del personaje en el roster y las transformaciones del menú |
| **id de sistema / id de BT3** | 0–160 | posición en `grid_tab`; la usan los assets y el byte de transformación en combate |
| **grupo de assets `k`** | 0–160 | fila de las tablas de modelo, voz, nombre y SFX |

La cadena completa **[CD]**:

```
número de menú --grid_tab--> id de sistema --asset_group_tab--> grupo k --> assets
```

**El id de sistema es literalmente el id de personaje de BT3 [CD].** Comprobado por dos vías
independientes: `asset_group_tab` tiene 161 entradas con exactamente 70 asignadas, y la lista de
personajes de BT3 presentes en TTT es exactamente ese mismo conjunto de 70 ids, uno a uno. Los 91
ids restantes son los huecos que ocupan los personajes nuevos.

El byte de transformación en combate, dentro de los parámetros del personaje (no en el EBOOT), es
ese mismo id **[CD]**. Ejemplo verificado: Frieza 1ª forma lleva `0x5C` = 92 = `092_Frieza_2_Form`,
y el id de sistema 92 tiene `k = 49`, el grupo de Frieza 2ª forma en TTT.

---

## 2. Roster y pantalla de selección

### 2.1 Tablas

| tabla | dirección | tamaño original | contenido |
|---|---|---|---|
| `roster_tab` | `0x08A73F60` | 48 bloques de 24 bytes | `[0]` = número base, luego hasta 4 transformaciones, `0xFF` termina |
| `id_tab` | `0x08A73EA0` | 48 palabras | `id_tab[idx_roster]` = id de celda |
| `grid_tab` | `0x08A743E0` | 161 bytes | `grid_tab[id_sistema]` = número de menú, `0xFF` libre |
| `sysid_tab` | `0x08A70588` | 80 palabras | número de menú → id de sistema; empieza `3, 4, 5, 6` |
| `asset_group_tab` | `0x08A69720` | 161 bytes | id de sistema → grupo `k`, `0xFF` sin grupo |

Referencias `%hi/%lo` a repuntar al reubicar **[CD]**:

- `roster_tab`: `0x08A06608`, `0x08A0699C`, `0x08A084F4`, `0x08A08830`, `0x08A08890`
- `id_tab`: `0x08A0679C`, `0x08A06998`, `0x08A084B8`, `0x08A084F0`, `0x08A0888C`
- `grid_tab`: `0x08A06B7C`, `0x08A088E4`

### 2.2 Constantes clave

- Números reservados `0x46`–`0x4B` **[CD]**. `0x46` es Random; los otros cinco son marcadores
  (bloqueado, contraseña, no seleccionable...). Los personajes nuevos empiezan en `0x4C`.
- El id de celda es un identificador, no un índice: se compara y se guarda, nunca indexa **[C]**.
  Se convierte a posición con `sub_08A084B8` (búsqueda lineal).
- **`id_tab[0]` decide dónde cae el cursor al entrar** **[CD]**. El "último elegido" guardado
  arranca en 0 y se resuelve por búsqueda en `0x08A0A180`. El parcheador asigna el 0 a la primera
  casilla de la plantilla.
- **El bucle de dibujo de la rejilla pequeña va de 0 a 0x4F (80 iteraciones)** **[CD]**. Subir ese
  límite rompe el combate. Es un tope de dibujo, no de roster.

### 2.3 Sitios de límite

Nueve comparaciones con 48 (`ROSTER_LIMIT`) **[CD]**:
`0x08A069D4`, `0x08A08524`, `0x08A08878`, `0x08A088C0`, `0x08A084D4`, `0x08A09618`, `0x08A09624`,
`0x08A096F0`, `0x08A0973C`.

Envolvente de navegación vertical (subir desde la primera fila) **[CD]**:
`0x08A0959C`, `0x08A095A4`, `0x08A09714`, `0x08A09718`, `0x08A09760`, `0x08A09764`. Valor original 44.

**Barra lateral** **[CD]**: en `0x089F930C`/`0x089F9314` está el avance por fila como flotante,
`1/6` (`0x3E2AAAAB`) porque el original tiene 12 filas y 6 visibles. El valor correcto es
`1 / (ceil(casillas/4) − 6)`. Es el único sitio con esa constante en toda la pantalla, y **no
aparece en los overlays**.

### 2.4 Clases de la pantalla

Cinco clases dimensionadas por el número de personajes **[CD]**: pantalla (`0x51C`), rejilla
(`0x1C0`), caja de equipo (`0x1D4`), submenú de forma (`0x1A0`) y sala de juego (`0x558`).

Referencias de pak de la clase **pantalla de selección**, 6 campos **[C]**:

| campo | entrada base 1 | qué es |
|---|---|---|
| `0x74` | 27 | |
| `0x78` | 23 | |
| `0x7C` | 33 | |
| `0x80` | 25 / 26 | nombre de personaje |
| `0x84` | 29 / 30 | rótulo de forma, pantalla de selección |
| `0x88` | dinámico | render grande |

Referencias de pak de la clase **sala de juego**, 9 campos **[C]**. Las relevantes: `0x88` → 25/26
(nombre), **`0x90` → 31/32 (rótulo de forma en la sala de juego)**, `0x94` → render grande dinámico.
Enlace en `0x08A01A64`; el elemento resultante va al arreglo `0x438` del objeto.

**Los rótulos de forma son dos descriptores distintos, no una copia** **[CD]**: la entrada 28 base 0
es el de la pantalla de selección (lienzo 274×16, texto a la izquierda) y la 30 el de la sala de
juego (lienzo 200×14, texto a la derecha). Mismos 13 rótulos y mismo reparto; si se desincronizan,
un menú muestra una transformación y el otro, otra. **No requieren parche en el EBOOT**: `0x90` es
una referencia estática que el parcheador ya conserva, y su arreglo `0x438` ya es uno de los tres
que se amplían.

Los cinco descriptores por personaje del sub-pak son las entradas **14, 16, 24, 28 y 30** (base 0)
y deben tener el mismo número de estados **[CD]**.

### 2.5 Overlays

Cinco `.elf` llevan copias de estas clases y su propia constante de Random **[CD]**:
`24_18.elf`, `32_20.elf`, `48_30.elf`, `56_38.elf`, `65_41.elf`. Hay que parchearlos junto al
EBOOT o los modos que los cargan revientan al llegar a los números nuevos.

### 2.6 Nombres

`name_tab_a` (`0x08A70E90`) y `name_tab_b` (`0x08A72100`), 70 palabras cada una, **indexadas por
grupo `k`**, con el índice de cadena del pak de system **[CD]**. Son idénticas en el original y las
leen pantallas distintas (`sub_089D365C` la A, `0x089E68A4` la B).

Las comparten los personajes con sus transformaciones: 70 grupos reparten 47 cadenas distintas, 13
de ellas usadas por varios grupos. Goku extremo: `k = 0,1,2,3` con la cadena `0x455`. El rótulo de
la forma va aparte (§2.4).

---

## 3. PACKFILE

### 3.1 Formato

`PACKFILE.BIN` es un solo archivo: índice + datos. Cabecera `PacK` (`0x4B636150`), conteo en `+4`,
16 bytes de cabecera y 16 por entrada. Campos ofuscados **[CD]**:

| campo | decodificación |
|---|---|
| `+0` | `^ 0x4B636150` = sector relativo al inicio de datos |
| `+4` | `^ índice` = tamaño en bytes |
| `+8` | `^ 0xAAAAAAAA` = tamaño alterno; `0x4B636150 ^ 0xAAAAAAAA` significa "ninguno" |
| `+C` | `^ índice` = el propio índice (autocomprobación) |

Sector de 2048 bytes. El original: 14 097 entradas, datos en el sector 112 (`0x70`), que es el
valor justo. **La convención vanilla de un sector reservado de más no se aplica**: el EBOOT debe
llevar exactamente el sector que use el archivo **[CD]**.

### 3.2 Cargador

Sitios a parchear **[CD]**: sectores en `0x0882FBE8`, `0x0882FBF8` y `0x0882FC94`; conteo en
`0x0882FBFC`. El búfer del índice se reubica en la extensión, alineado a sector.

### 3.3 Compuertas de assets

Dos parejas de sitios que convierten grupo `k` en entrada del PACKFILE, redirigidas a rutinas en la
extensión **[CD]**:

- modelos: `0x089C6CE0`, `0x089C6D7C`; base original `0x593` = 1427
- voces: `0x08852C24`, `0x08852C94`; base original `0x1159` = 4441, fin `0x33CD` = 13261

Fórmulas del reparto actual **[CD]**:

- traje: `model_base + (k − 70) × 5 + traje`
- SFX: `model_base + (k − 70) × 5 + 4`
- voz: `voice_base + (k − 70) × 126 + línea`

### 3.4 Trazado en uso

91 personajes nuevos, grupos `k = 70…160` **[CD]**:

| bloque | base 0 | base 1 |
|---|---|---|
| modelos y SFX | 14 097 – 14 551 | 14 098 – 14 552 |
| voces | 14 552 – 26 017 | 14 553 – 26 018 |

Total 26 018 entradas, índice de 204 sectores (`--data-sector 0xCC`), archivo de `0x588A0000` bytes.
Cada grupo nuevo es clon exacto del vanilla `i mod 70`.

### 3.5 Tablas por grupo

| tabla | dirección | original | fila |
|---|---|---|---|
| `voice_line_tab` | `D_08A7941C` | 70 × 126 bytes | línea de voz por grupo |
| `voice_base_tab` | `D_08A7B690` | 70 × 2 bytes | base de voz por grupo |
| `sfx_tab` | `0x08A7F38E` | 161 × 2 bytes | entrada de SFX por **id de sistema** |

Ampliadas a 161 filas. Los grupos nuevos clonan el vanilla `i mod 70`.

---

## 4. Combate

Tres comparaciones ajustadas **[CD]**:

| dirección | original | nuevo | qué es |
|---|---|---|---|
| `0x089C60F8` | `sltiu 0xF` | `sltiu 0x6` | ids especiales |
| `0x089C619C` | `sltiu 0xF` | `sltiu 0x6` | ids especiales |
| `0x0886FEF4` | `slti 0x4D` | `slti 0x50` | tope de números |

Todo el camino **id de sistema → assets** está acotado a **161**, nunca a 70, y no pasa por el
roster del menú **[CD]**: `sub_08852B58` (`asset_group_tab[sysid]`), `sub_089C6CA0` (modelo),
`sub_089C6D10` (SFX), `sub_08A088DC` (`grid_tab[sysid]` → número de menú).

---

## 5. Memoria y límites de tamaño

### 5.1 El montón

`sub_089BFD60` no es un asignador propio: acaba en `malloc` de newlib, sobre un montón creado una
vez con `sceKernelAllocPartitionMemory` **[C]**. Tamaño en `0x08A785D0`, **20 350 KB** de origen.

**Si la reserva falla devuelve cero y el código no lo comprueba** **[CD]**. De ahí el patrón: un
búfer grande de más hace que las partículas y el segundo personaje del equipo no consigan memoria;
los VFX desaparecen y el combate por equipos revienta, sin ningún mensaje.

`MEMSIZE = 1` en el `PARAM.SFO` amplía la partición, **pero el juego sigue pidiendo sus 20 350 KB
si no se parchea el montón** **[CD]**. Las dos cosas van juntas. Probado con 32 000 y 40 000 KB.

### 5.2 Los tres límites

| límite | original | sitios |
|---|---|---|
| **mapa** | `0x117000` (1.09 MB) | `0x0885602C`/`0x08856030` (capacidad, campo `0x34`), `0x08856038`/`0x0885603C` (reserva, campo `0x04`) |
| **personaje** | `0x147C00` (1.28 MB) | `0x089AF9E4`, `0x089AF9E8`, `0x089AFA2C`, `0x089AFA4C`, `0x089AFA50` con sus `addiu` |
| **SFX** | `0x49400` (300 KB) | `0x08855EC4` (descriptores), `0x08856054`/`0x0885606C` (búfer), `0x0881A4A8`/`B4`/`C0`/`CC` (bancos) |

**Personaje**: son **5 huecos** creados en un bucle `slti $t0, 0x5`. Cuatro para los luchadores
(arreglo en `0x1E0`, paso `0x18`) y el quinto apuntado desde `0x290` como hueco libre para la
transformación **[C]**. No crece: rota entre los cinco. Probado a 1.5 MB y a 3 MB **[CD]**.

**SFX**: el mismo valor vive en tres sitios **[CD]**. La capacidad declarada de los cuatro
descriptores, que además va al campo `0x3c` como capacidad del búfer de carga; el búfer de `0x0c`;
y el banco de sonido, que `sub_0881A4A0` devuelve **fijo** para las banderas de luchador
`0x40/0x80/0x100/0x200`, ignorando el tamaño que se le pasa. La bandera `0x20`, el SFX del mapa,
devuelve `0x19000`. Hay que cambiar los tres o el juego se rompe de una forma u otra.

### 5.3 El techo de la zona volátil

Los paks se descargan primero a la memoria volátil de la PSP, 4 MB en `0x08400000`–`0x08800000`
(`sceKernelVolatileMemLock`), y de ahí se copian a su destino **[C]**. El destino de cada uno
dentro de esa zona se calcula en `0x0883F928` como *destino del anterior + capacidad declarada del
anterior redondeada a 64*: **depende de la capacidad, no del tamaño real**.

Consecuencia **[CD]**: subir la capacidad de los descriptores de luchador corre toda la cola. En el
original la zona va casi llena, unos 3.7 MB de 4, así que el margen es de unos 290 KB en total,
unos 70 KB por luchador. Pasado eso, la descarga se sale de `0x08800000` y pisa el módulo; el
crash aparece en `0x08820BB4`, a 134 KB del inicio del EBOOT, que es el código machacado.

Techo práctico del SFX por luchador: **≈ `0x5B000` (364 KB)**. Probado y estable en `0x52000`
(328 KB) **[CD]**. Para llegar a 400 KB haría falta sacar el SFX de la zona volátil, lo que es un
parche de código, no de constantes.

**Duda abierta [?]**: el mapa también pasa por esa cola y 6.8 MB no caben en 4 MB de volátil. Como
funciona, su clase debe declarar otra cosa para esa fase. Sin investigar.

### 5.4 Valores probados

| | valor | resultado |
|---|---|---|
| mapa | `0x6CC000` (6.8 MB) | funciona, cubre el mapa más pesado de BT3 (`0x6CB480`) |
| personaje | `0x300000` (3 MB) | funciona |
| SFX | `0x52000` (328 KB) | funciona |
| memoria | 32 000 y 40 000 KB | funcionan con `MEMSIZE = 1` |

Los tres a la vez, con memoria 40 000 KB: funciona **[CD]**.

---

## 6. Otros datos

- La heurística de la PSP para reservar el montón exige que el módulo quepa; el módulo parcheado
  ronda 3.55 MB frente a 3.75 MB del original **[C]**.
- El emparejamiento AGS/RHG es **posicional, no por nombre** **[CD]**. Los descriptores están en
  índices fijos del sub-pak: miniatura mediana 14, pequeña 16, nombre 24, forma 28 y 30.
- Los assets del pak se rellenan a 16 bytes; PCK1 alinea a 32 **[CD]**.
- El agotamiento del montón de la PSP aparecía entre 57 y 66 personajes nuevos hasta añadir
  `MEMSIZE = 1` al `PARAM.SFO` **[CD]**.

---

## 8. Pantalla de mapas

Once casillas en el original: diez mapas (índices 0–9) y Random en el 10. Todo lo que sigue está
**[CD]** salvo aviso; el parche es `patch_stage.py` y se activa con `stages`, `stages_unlock_all` y
`map_base` en la configuración de `build_eboot.py`.

### 8.1 Numeración y sub-pak

El índice de mapa es un solo espacio: menú, desbloqueo, historia y assets usan el mismo número. El
sub-pak del menú es `6-Mapas.pak`, con parejas AGS/RHG en índices par/impar; los estados por mapa se
enlazan **por posición** con `ags_bind_element`:

| pareja | contenido | estado del mapa *i* | Random |
|---|---|---|---|
| 0/1 | render grande, 480×272 | `5 + i` | 15 |
| 2/3 | miniaturas 64×44, cursor y pestañas | `6 + i`; `_off` fijo en 17 | 16 |
| 6/7 | nombres: base `name00` de 302×32 más un estado por mapa | `1 + i` | 11 |

Los mapas nuevos van **detrás de todo** en cada AGS (miniaturas desde el 18, nombres desde el 12,
render desde el 16) y las rutinas `stage_states`, `stage_big` y `stage_set0..3` traducen índice
lógico → estado: 0–9 fijos, Random al final, nuevos a continuación. Así el editor de menús siempre
añade al final y nunca renumera.

Dentro de un estado de disposición, los seis huecos visibles (`40_stage_thumb_s_%02d`,
`40_stage_select_cursor_%02d`) sí se buscan **por nombre** con `sprintf`.

### 8.2 Clase de la pantalla

Objeto de `0x13C`, construido por `0x08A03C0C` desde los overlays `24_18`, `48_30` y `56_38`
(`ori $a0, 0x13C` + `jal`). Lleva **tres arreglos por casilla** (mapas + Random): miniaturas en
`0x8C` (12 ranuras en vanilla), renders grandes en `0xC0` (11) y nombres en `0xEC` (11); el resto
son 38 elementos sueltos en `0x84..0x118` y campos de estado desde `0x11C`. El parche mueve los
tres arreglos a la **cola** del objeto (`0x13C + 4·casillas·k`), deja intactos todos los demás
desplazamientos, y hace que constructor y destructor recorran también la cola. Tamaño final
`0x13C + 12·casillas`, parcheado en los tres overlays.

El bucle que crea los objetos por casilla (`0x08A05044`) pisa `$s2` y lo recupera de `$s6`, que en
vanilla vale `i + 1` y sirve a la vez de estado de nombre y de siguiente índice; `stage_next`
deshace ese doble uso invirtiendo el mapeo. **Lección**: un registro con dos significados rompe en
silencio al cambiar uno de ellos.

### 8.3 Constantes por número de mapas N (Random en N, N+1 casillas)

| dónde | original | nuevo |
|---|---|---|
| `0x08A04808`, `0x08A04A08`, `0x08A053DC`, `0x08A07300`, `0x08A0752C`: índice de Random | 10 | N |
| `0x08A04A10`: rango del sorteo | 9 | N−1 |
| `0x08A048C0`, `0x08A04170`, `0x08A05164`, `0x08A053F4`, `0x08A05930`, `0x08A0753C`: casillas | 11 | N+1 |
| `0x08A0717C` filtro de pantalla; `0x08848188`, `0x088481BC` historia; `0x089CEE9C`, `0x089CEEC8` inicializador; `0x08A07108`, `0x08A07118` precarga | 10 | N |
| `0x089CEEC0` bucle de desbloqueo inicial | 5 | N si `unlock_all` |
| overlays: `24_18` `0x08A81B88`/`0x08A81BAC`, `48_30` `0x08A81934`/`0x08A81954`, `56_38` `0x08AB9FA0`/`0x08AB9FA8`/`0x08AB9FB8`: "mapa == 10 → sortear" al armar el combate | 10 / 9 | N / N−1 |

`0x08A07300` está en `sub_08A07284`, el receptor de X: si la casilla es Random escribe **−3** en el
campo del modo, que manda la pantalla al estado 2 (ruleta, `sub_08A04910`, 30 cuadros). Fue el
último cerrojo en aparecer; se cazó con un punto de ruptura de escritura sobre ese campo.

### 8.4 Desbloqueo

Mapa de bits en `0x21A4` de la estructura apuntada por `D_08A7F708`; `sub_08848180` enciende un
bit, `sub_088481B4` lo consulta, `sub_08A07170(bandera, índice)` decide si la pantalla ofrece la
casilla (índice < N y bit encendido; Random se acepta aparte). Partida nueva enciende los bits 0–4
en `0x089CEEA0`. Una palabra da para 32 mapas sin tocar el guardado.

### 8.5 Navegación

`sub_08A05270` recibe en `0x08A05330` el valor que deja el receptor de entrada: −1/−2 = un paso
(bucle propio con envolvente), **−3 = Random**, ≥ 0 = índice absoluto. El receptor es
`sub_08A07284`, en el módulo principal, y es una función larga: la X está en `0x08A07300`, y el
paso izquierda/derecha en `0x08A0752C`–`0x08A07588`, con `ori $s2, 0xa` (Random) y `slti 0xb`
(casillas) como envolvente. Ese tramo quedó fuera de los barridos por constantes hasta que un
punto de ruptura de escritura sobre el campo lo señaló. **Lección**: barrer por rango de
direcciones se salta al vecino de al lado; un punto de ruptura de escritura sobre el dato no.

Los campos `0x128` y `0x134` (umbrales de desplazamiento de la barra) y `0x11C` (objetivo) los
mantiene el receptor y **no deben tocarse**: escribir `0x134` obliga a redibujar la barra en cada
paso. `sub_08A047F0` recoloca las seis casillas visibles dejando la actual en la segunda posición;
solo se usa en saltos. Deducir la dirección desde fuera (comparando con la casilla anterior o
leyendo el mando) no funciona: con la envolvente vieja, un paso a cada lado da el mismo 0 desde
la casilla 11.

### 8.6 PACKFILE

Compuertas `sub_089C6E64` (mapa, `0x495 + 2i`) y `sub_089C6E78` (SFX de mapa, `0x496 + 2i`),
base 0; la precarga de `0x08A070E8` calculaba lo mismo en línea y ahora pasa por ellas. Mapas
nuevos: dos entradas por mapa desde `map_base` (26019 en el trazado actual), mapa y después SFX.

### 8.7 Reglas de torneo por slot

Con Random movido al 11, el índice 10 queda libre y el combate lo trata como **mapa de torneo**:
retroceso reducido y derrota al pisar fuera del ring **[CD]**. El índice de combate vive en
`B_08B48A20`: `+0x1C` al elegir, copiado a `+0x2C` al arrancar, leído por `sub_08858764`. De sus 63
llamadores, **50** siguen el modismo `slti 0xb` / `slti 0xa` ("< 11 y no < 10" = torneo); los otros
13 usan el índice para assets y no se tocan. El parche redirige los 50 a `stage_tour`, que responde
**10 si el byte de `st_tour_tab[índice]` está a uno y 0 si no**. Nunca devuelve el índice crudo: el
modismo tiene una tercera rama para índices ≥ 11 que vanilla jamás ejecuta y que se comporta de
forma imprevisible (el mapa 29 del megatest salía torneo por ella). Verificado con máscara 0x400,
0 y 1: el Test cambia de torneo a normal, y el mapa 1 se vuelve torneo **[CD]**.

Además hay **dos `switch` por mapa heredados de BT3** en `0x0887BF94` (29 casos, índices 5–33) y
`0x089149A4` (32 casos, índices 4–35); los mapas nuevos caían en casos de mapas de BT3 inexistentes.
Van por `stage_kind` con la tabla `st_kind_tab`: 0xFF = el propio índice si es original, caso por
defecto si es nuevo; `stage_kind` en la configuración permite dar a un mapa nuevo el caso de uno
original.

Límite conocido: el mapa de bits de desbloqueo es de 32 bits; del índice 32 en adelante el
desplazamiento da la vuelta y consulta los bits 0–3, así que funcionan con `unlock_all` pero no
pueden ganarse jugando sin ampliar el guardado **[C]**.

---

## 7. Lo que falta

- **Ending [?]**. El opening ya funciona (gancho en `0x089C3498`, `patch_scene.py`): PMF con
  ATRAC3plus 44.1 kHz estéreo leído desde la entrada 26018 del PACKFILE, video por reloj absoluto,
  audio en hilo propio con `sceAudioOutputPannedBlocking` (en PPSSPP la salida no bloqueante rechaza
  mientras haya algo encolado), salto con X o Start, liberación completa. El ending sería el mismo
  reproductor en otro gancho.
- **Torneo por slot** (§8.7).
- **Sacar el SFX de la zona volátil**, si hacen falta más de 364 KB por luchador.
- **Confirmar por qué el mapa grande esquiva el techo del volátil** (§5.3).
- **Repetir un mismo número como transformación de dos casillas**: el parcheador ya lo permite y
  avisa, pero el juego original nunca lo hace y no está probado a fondo **[?]**.

---

## 9. Arranque, overlays y sistema (del port por recompilación)

Todo lo de esta sección salió de ejecutar el juego recompilado y de desensamblar las funciones donde
se paraba. Es material nuevo respecto al resto del registro.

### 9.1 Módulo

`gp = 0x08AF7BF0`, nombre de módulo `DBTVS` **[CD]**. Dos segmentos cargables: código y datos hasta
`0x08A8149D`, bss hasta `0x08B6684C`. Los stubs de importación son `jr $ra; nop` sin enlazar: 228
funciones en 25 librerías, de las que **160 se llaman de verdad** en vanilla **[CD]**.

Sin uso en vanilla: `sceMpeg` (23 stubs), `sceAtrac3plus`, `sceNet*`, `sceUtilityOsk` **[CD]**. (`sceNet*` sí se
usa al entrar al multijugador WLAN; ver sección 30.)

### 9.2 Los tres hilos

| hilo | entrada | prioridad | papel |
|---|---|---|---|
| principal | `0x08804160` | 61 | lógica del juego |
| cargador | `0x08831928` | 67 | buzones y carga de assets |
| audio | `0x0883ABC8` | 16 | mezcla, la prioridad más alta |

**[CD]**. La entrada del hilo principal **no la alcanza ningún grafo de llamadas**: se forma con un
par `lui`/`addiu` y se pasa como argumento a `sceKernelCreateThread`. Cualquier análisis que no siga
esos pares se la pierde.

### 9.3 Overlays: los once, no cinco

La §2.5 menciona cinco `.elf`. Son **once** **[CD]**. Tabla de descriptores en `0x08A7EA60`, 8 bytes
por ranura: `{u16 índice de PACKFILE, u16 relleno, u32 puntero de carga}`.

Índices: **6, 10, 12, 16, 13932, 23, 31, 47, 55, 64, 20**. El nombre de archivo es
`<índice+1>_<ese número en hexadecimal>.elf`.

| archivo | índice | bytes | funciones |
|---|---|---|---|
| `7_7` | 6 | 9 344 | 78 |
| `11_B` | 10 | 480 | 7 |
| `13_D` | 12 | 57 824 | 285 |
| `17_11` | 16 | 13 792 | 67 |
| `21_15` | 20 | 66 832 | 341 |
| `24_18` | 23 | 10 784 | 61 |
| `32_20` | 31 | 158 276 | 444 |
| `48_30` | 47 | 68 540 | 319 |
| `56_38` | 55 | 246 104 | 672 |
| `65_41` | 64 | 55 996 | 251 |
| `13933_366D` | 13932 | 450 096 | 2 585 |

**Los once cargan en la misma dirección fija `0x08A814A0`** y no se reubican **[CD]**. El banco es
`0x08A814A0`–`0x08AEFB70`, 452 304 bytes, y el overlay grande lo llena exactamente: termina justo
donde empieza el segmento de datos del módulo principal.

- `load_overlay` en **`0x089C34E8`**: recibe el índice del PACKFILE en `a0`, arma
  `disc0:/sce_lbn0x%x_size0x%X`, espera al UMD, llama a `load_elf_file` y ejecuta los constructores
  **[CD]**
- `load_elf_file` en **`0x08A57200`**: exige `e_type 0xFFA8` y un solo phdr, copia `p_filesz` a
  `p_vaddr`, rellena con ceros hasta `p_memsz`, invalida la icache, **no reubica nada** **[CD]**
- Cabecera del overlay en `0x08A814A0`: `+4` u16 número de constructores, `+6` u16 destructores,
  `+8` puntero a la tabla de constructores, `+0xC` a la de destructores **[CD]**. Solo `13_D`,
  `21_15` y `56_38` traen constructores.
- El módulo principal hace **469 `jal` directos a 141 direcciones dentro del banco** **[CD]**: el
  enlace es por banco en los dos sentidos.
- `7_7` (índice 6) gobierna las pantallas de arranque; su máquina de estados está en `0x08A82160`
  **[C]**
- Orden de carga observado en una partida real: 6 → 12 → 16 → 47 **[CD]**

### 9.4 Cómo se localiza el PACKFILE

Código en `0x0882FBB0`–`0x0882FCB0` **[CD]**:

1. `sceIoGetstat("disc0:/PSP_GAME/USRDIR/PACKFILE.BIN", &stat)` en bucle hasta que devuelva `>= 0`
2. Lee **`stat + 64`**, que es `st_private[0]`: el **sector físico del archivo dentro de la ISO**
3. Guarda el sector en `0x08A88ABC` y sector+112 en `0x08A88AC0` (el "sector de datos 0x70" de §3)
4. Abre **`umd1:`**, se posiciona en ese sector y lee **112 sectores** al búfer `0x08AF3240`
5. Compara el retorno con 112 y reintenta si no cuadra

O sea: el juego **no lee el PACKFILE como archivo**. Pregunta dónde está físicamente y lo lee por
sectores crudos. En la ISO del usuario el sector es 2015.

**`umd0:` y `umd1:` trabajan en sectores de 2048 bytes**, no en bytes, tanto en `lseek` como en
`read` **[CD]**. Y `sceIoLseek` es la variante de 64 bits: desplazamiento en `a2:a3`, modo en `t0`,
resultado en `v0:v1`. La de 32 bits es `sceIoLseek32`.

### 9.5 Gestor de guardado

Objeto en el montón (observado en `0x08ED8088`) **[C]**:

| desplazamiento | contenido |
|---|---|
| `+0x30` | modo |
| `+0x600` | bandera de terminado |
| `+0x69C` | estado: 0 inactivo, 1 en curso, 4 hecho |
| `+0x6B8` | resultado |

| dirección | papel |
|---|---|
| `0x0883956C` | envoltorio de inicialización |
| `0x08839204` | arranca la operación, llama a `sceUtilitySavedataInitStart` |
| `0x0883963C` | sondea `GetStatus` |
| `0x08839268` | lee el estado, devuelve si sigue en curso |
| `0x08839618` | otra entrada al sondeo |

Lo conduce el overlay `7_7` desde `0x08A82260`–`0x08A82290` **[C]**. En el arranque pide el modo
**22 (GETSIZE)**; al crear partida, el **1 (AUTOSAVE)**; al cargar, el **0 (AUTOLOAD)**.

### 9.6 Memory Stick y callbacks

El juego **no consulta el tamaño** del Memory Stick. Emite un único
`sceIoDevctl("fatms0:", 0x02415821, &id_callback, 4, 0, 0)` (registrar callback de inserción) y
**espera a que el callback se dispare** **[CD]**. Las banderas de byte en `0x08A793FC` (tarjeta) y
`0x08A793FD` (energía) las escriben los manejadores en `0x088516CC`–`0x08851724` **[C]**.

Crea cinco callbacks; el último (`0x088516F0`) es el del Memory Stick **[CD]**. En el PSP los
callbacks solo se entregan en puntos de espera: funciones terminadas en `CB` o
`sceKernelCheckCallback`.

Otros devctl vistos: `umd1:` órdenes `0x01F300A5` y `0x01F300A7`; `sceIoIoctl` orden `0x04100001`
sobre el descriptor del UMD abierto **[CD]**.

El juego también busca `ms0:/PSP/SAVEDATA/ULUS10537INST/DATAINST.BIN`, la instalación opcional de
datos en la tarjeta para acelerar cargas. Si falta, tira del UMD **[CD]**.

### 9.7 Tablas de salto que el idioma habitual no encuentra

Tres `switch` de `printf`/`sprintf` usan `lui + addiu + addu + lw + jr` en vez del idioma corriente
de gcc **[CD]**:

| `jr` en | base de la tabla | casos |
|---|---|---|
| `0x08A64A78` | `0x08A78534` | 29 |
| `0x08A6378C` | `0x08A7850C` | 39 |
| `0x08A64018` | `0x08A78520` | 34 |

### 9.8 VFPU: estructura de la codificación

Confirmado leyendo el desensamblador de PPSSPP en direcciones concretas **[CD]**:

- En `op 0x34` y `op 0x3C` el selector es el **campo `rs` completo (bits 25–21)**, no tres bits.
  Cuando `rs == 0` hay un segundo selector en los bits 20–16.
- En `op 0x12` el selector es `rs`: 3 = `mfv`/`mfvc`, 7 = `mtv`/`mtvc`,
  8 = `bvf`/`bvt`/`bvfl`/`bvtl`.
- Índice del registro vectorial = `matriz*4 + columna + fila*32`, con transposición según el tamaño
  del vector.

El juego usa **18 950 instrucciones VFPU** de **61 tipos distintos**. Los prefijos
`vpfxs`/`vpfxt`/`vpfxd` (barajado, valor absoluto, constantes, negación, saturación, máscara de
escritura) son imprescindibles: sin ellos la aritmética da resultados incorrectos aunque las
operaciones estén bien.

Muestras confirmadas, útiles como anclas de regresión:

```
0880F300 bvtl      0880E268 vadd.t    0880A36C vsub.q    088056CC vmul.s
0880A300 vdot.t    08805C80 vscl.t    0880A308 vcmp.s    0882791C vmin.p
08827920 vmax.p    088056C8 vcst.s    0880AECC vf2iz.q   0880A310 vcmovt.s
0880F2F0 vpfxs     0880F4CC vpfxt     0880A314 vpfxd     08881230 viim.s
0880E25C vfim.s    08805CAC vmmul.q   0880A2D4 vtfm3.t   0880AEC0 vtfm4.q
0880A358 vcrsp.t   08805C48 vmidt.q   0880F298 vdiv.s    08810824 vhdp.q
0880A2D0 vzero.t   0882E9E4 vi2uc.q   0880A30C vrsq.s    0880A37C vsqrt.s
088056D0 vsin.s    0880F2C8 vcos.s    08805C78 vidt.q    0880AEC4 vrcp.s
08805C94 vrot.q    0880F468 vmov.s    0880A2E0 vneg.t    0880F2FC vsgn.s
0880F3B0 vone.s    0880F4C8 vi2f.s    0880F304 vasin.s   0880F3AC bvt
0880F3C4 bvfl      0880F73C vlog2.s   0880F744 vexp2.s
```

### 9.9 Gráficos: cómo arma las listas

El juego encola la lista de display **vacía** (dirección de parada igual a la de inicio) y la va
rellenando durante el cuadro, avanzando la parada con `sceGeListUpdateStallAddr`, que por eso
aparece dos veces por cuadro **[CD]**. Una lista por cuadro.

Al arrancar escribe una lista de inicialización con **212 comandos distintos, uno cada uno**: pone
todos los registros de la GE a su valor por defecto **[CD]**.

Formatos de vértice usados en menús y pantallas, todos con el bit *directo* (bit 23) **[CD]**:

| VTYPE | contenido |
|---|---|
| `0x80011E` | directo, posición `s16`, UV `s16`, color ABGR8888: sprites con textura |
| `0x80011C` | directo, posición `s16`, color ABGR8888: rectángulos planos |
| `0x800102` | directo, solo posición `s16`: cajas y sombras de menú, con `MATAMBIENT`/`MATDIFFUSE`/`MATSPECULAR` |

Reparto de primitivas en una partida por menús: sprites 388 392, tiras de triángulos 8 985, puntos
4 483. Las texturas de fuente son de 4 bits con paleta de 16 entradas y alfa creciente
(`00000000 10FFFFFF 20FFFFFF 30FFFFFF`): fuente suavizada, dibujada dos veces, gris desplazada un
píxel y blanca encima **[CD]**.

La dirección de la paleta se forma con **`(CBP & 0xFFFFFF) | ((CBPH & 0x0F0000) << 8)`** **[CD]**.

### 9.10 El motor 3D, sin resolver

El combate entra en `f_089B29EC`, llamada desde `0x0890EEB0` **[C]**. Empieza leyendo un puntero,
ramifica si es nulo y sigue con un bloque denso de VFPU (`lv.q`, `vcmp`, `vmin`/`vmax`, prefijos):
tiene forma de recorrido del árbol de huesos o de transformación de vértices **[C-1]**.

En el port se queda dando vueltas: 8 657 216 llamadas en pocos segundos. Hipótesis **[?]**: algún
error de semántica en una instrucción VFPU corrompe un puntero o un contador y el bucle no termina.
Llamadas vecinas desde el mismo sitio: `0x08934AEC`, `0x089155B0`, `0x089B0964`, `0x088588A4`,
`0x08858880`.

---

## 10. Hallazgos de la sesion del port 3D

Seccion anadida durante el port por recompilacion estatica. Etiquetas como en el resto del
documento: **[CD]** confirmado con datos, **[C]** confirmado leyendo codigo, **[?]** abierto.

### 10.1 El motor 3D, resuelto

La incognita de la seccion 9.10 queda cerrada. `f_089B29EC` **es el recorrido del arbol de huesos**
con pila de matrices en la scratchpad de la PSP (`0x00010000`, 64 bytes por nivel). **[CD]**

Flujo de comandos de huesos, apuntado desde `objeto+0x40`. Cada entrada: **[CD]**

| Off | Campo |
|---|---|
| `+0x00` | `u32` tamano para avanzar a la siguiente entrada |
| `+0x04` | `u16` numero de niveles a desapilar |
| `+0x06` | `u16` terminador, distinto de cero termina el recorrido |
| `+0x0A` | `u16` indice de hueso |

El bucle no termina si el flujo esta a cero: `tamano` vale 0 y el puntero nunca avanza. Fue la causa
del cuelgue original del combate, provocado a su vez por una fuga de pila muy anterior. **[CD]**

### 10.2 Estructura del personaje

Lista global de entidades en **`0x08B61178`**; en combate se usan las ranuras 0 y 2. **[CD]**

| Off | Campo |
|---|---|
| `+0x040` | puntero al flujo de comandos de huesos |
| `+0x950` | posicion `(x, y, z, w)`, la que escribe la fisica |
| `+0x9C0` | matriz base 4x4, traslacion en `+48` |
| `+0xA50` | bandera de matrices sin cambios |
| `+0xDAC` | array de punteros a objetos de hueso |

Objeto de hueso: `+0x10` matriz de salida, `+0x50` segunda matriz, `+0x90` traslacion local,
`+0xA0` cuaternion local. **[CD]**

### 10.3 Emision de matrices de hueso al GE

`f_0880E1B0` construye la tabla; `f_0880CAF4` la emite. Hay **dos bloques de emision identicos**,
`0x0880D4C8` y `0x0880DAB4`; en combate se ejecuta **solo el segundo**. **[CD]**

Cada entrada de la tabla mide **128 bytes**, dos matrices 4x4 de 64. El emisor lee los tres primeros
flotantes de cada fila de 16 bytes (`+0,4,8 / +16,20,24 / +32,36,40 / +48,52,56`). **[CD]**

Usa un truco que conviene documentar: precarga `lui rt, 0x2B00` y luego `lwr rt, 1(base)`. Con
desplazamiento congruente con 1 modulo 4, `lwr` carga los 24 bits altos del flotante conservando el
byte alto del registro, que ya contiene el codigo de orden `BONEMTXDATA` (0x2B). Es decir, construye
la orden del GE y el float24 en una sola instruccion. **[CD]**

### 10.4 Colision del escenario

Puntero global a la estructura de escenario en **`0x08A7E678`**. **[CD]**

| Off | Campo |
|---|---|
| `+0x4C` | numero de celdas (64 en `3_Islas`, rejilla 8x8) |
| `+0x50` | array de celdas, 64 bytes cada una |
| `+0x30`, `+0x5C` | tablas auxiliares |

La celda lleva esfera envolvente de radio `150*sqrt(2) = 212.13203` y semiejes `(150, 0, 150)`, lo
que confirma sobre el motor la rejilla SP2 documentada en `GU_Mapas_BMA_TTT.md`. **[CD]**

Cadena de la consulta de altura: `f_0885E7E0` → `f_0885E474` (transforma la caja, 25 instrucciones
VFPU) → `f_089B756C` (indice de celda) → `f_089B7764` → `f_0885EA50` / `f_0885EA88` → descenso del
BVH `f_089A6F28` con test de AABB `f_089A6C04` → filtro por triangulo `f_0885E664` → test
rayo-triangulo `f_0885E520`, que es FPU pura sin VFPU. **[CD]**

La consulta inicializa la altura a `FLT_MAX` (constante 1 de `vcst`) y la baja con cada impacto. Con
la tabla de constantes mal, nunca resolvia y los personajes flotaban a unas 1010 unidades. **[CD]**

### 10.5 Descompresor

`f_08A57540` es un **deflate escrito a mano** (lector de bits con `rotrv`/`ins`, tablas de Huffman,
copia desalineada con `lwl`/`lwr`). Abre con `addiu sp, sp, -1344`. **[CD]**

Usa `bltzal` en `0x08A57724` y `0x08A57754` como **llamadas internas** a rutinas dentro de la propia
funcion, en `0x08A577E8` y `0x08A57804`, que vuelven con su propio `jr $ra`. Es la **unica** funcion
de las 13 884 del juego que hace esto. **[CD]**

### 10.6 Uso del GE en 3D

- `ORIGIN` (0x14) fija la base de direcciones relativas a la direccion de esa misma orden. Los
  punteros de vertices del mapa dependen de ello. **[CD]**
- `TWRAP` (0xC7): bit a 1 es **fijar**, a 0 **repetir**. **[CD]**
- El juego declara niveles de mipmap en `TEXMODE` que **no ha subido**. En la practica sube uno solo.
  **[CD]**
- Hay una pasada de post-proceso a pantalla completa que **lee el framebuffer trasero
  (`0x04088000`) como textura CLUT32 de 512x512**. **[CD]**
- Aparece tambien una textura en `0x04158000`, dentro de la VRAM justo detras del z-buffer. Sin
  identificar. **[?]**
- Capa de sombreado del terreno: textura de `0x08D987C0`, 32x256, formato 4, swizzleada, con mezcla
  alfa estandar y test de alfa "mayor que 0", extendida sobre toda la escena. Usa **generacion de
  coordenadas por matriz de textura** (`TMAP` modo 1), no las UV de los vertices. **[CD]**

### 10.7 Formatos de vertice vistos en combate

| VTYPE | Contenido |
|---|---|
| `0x01C301` | personajes: 8 pesos u8, uv u8, pos s16, paso 16 |
| `0x014301` | 6 pesos, paso 14 |
| `0x00C301` | 4 pesos, paso 12 |
| `0x004301` | 2 pesos, paso 10 |
| `0x00011A` | cielo y terreno: uv s16, color 4444, pos s16, paso 12 |
| `0x00019F` | efectos: uv float, color 8888, pos float, paso 24 |
| `0x000180` | solo posicion float |

### 10.8 Censo de VFPU

19 493 instrucciones VFPU en unas 60 codificaciones distintas. Las mas usadas y sus sitios de
ejemplo estan en `handoff-port.md`, seccion 4.2. Destacan `vrndi` con 359 apariciones y la constante
`vcst 5` (`2/pi`) con 398, que es el idioma estandar para `vsin`/`vcos`, ya que la PSP trabaja en
vueltas y no en radianes. **[CD]**

Los `0xFFFFFFFF` que aparecen como opcode `0x3F` (79 en el overlay 13_D) son relleno de alineacion y
nunca se ejecutan. **[CD]**

---

## 11. Timing model of the game (added in the porting session of 2026-09-12)

Static census over the whole image, counting `jal` sites to each import stub:

| Import | Call sites |
|---|---|
| `sceDisplayWaitVblankStart` | 41 |
| `sceDisplayWaitVblankStartCB` | 5 |
| `sceDisplayWaitVblankStartMultiCB` | 2 |
| `sceKernelDelayThreadCB` | 18 |
| `sceKernelDelayThread` | 2 |
| `sceKernelGetSystemTimeLow` | 5 |
| `sceKernelGetSystemTimeWide` | 4 |
| `sceKernelPowerTick` | 1 |
| `scePowerSetClockFrequency630` | 12 |

**The game does not measure time. It advances one logic step per drawn frame.** [CD]
Measured at runtime: exactly **1.00 `sceDisplayWaitVblank` per presented frame**, constant in menus
and in combat. Consequence: game speed equals frame rate. On the real PSP that meant 60 fps in menus
(light scenes) and 30 fps in combat (the console could not do better), and those are the *intended*
speeds. A port that renders faster makes the game run faster, literally.

This is why `TTTRecomp` paces the vblank instead of the present, and why the vblank period is
adaptive: 60 Hz for light scenes, 30 Hz for heavy ones, thresholded on primitives per frame
(menus ~80, combat ~2800, a 35x gap). See `handoff-port.md`, section 7.

**Open lead, not yet investigated [?]:** if the game advances two animation frames per logic step
(because the console gave it 30 steps per second) then changing that increment to one and pacing the
vblank at a fixed 60 Hz would give native 60 fps combat at the correct speed, with the animations
running at the rate they were authored for. The user states the animation data is authored at 60 fps.
The constant should be findable with `GANCHOS`/`SONDAS` around the per-character update at
`0x0890ED64` and the bone walk at `0x089B29EC`.

## 12. Other EBOOT facts confirmed during the porting session

- 2019 `jalr` sites (indirect calls) and 28630 `jal` sites in the image. At runtime combat issues
  roughly 1500 indirect calls per frame, menus 150 to 400. [CD]
- 228 import stubs, all located in `0x08A663EC`-`0x08A66B04`, i.e. outside the overlay bank range
  `0x08A814A0`-`0x08AEFB70`. This matters for address resolution: a stub address can never collide
  with an overlay-local address. [CD]
- The most called imports by call-site count are `sceKernelMemset` (547) and `sceKernelMemcpy` (253),
  far ahead of anything else. [CD]
- The game presents through the uncached VRAM mirror: addresses handed to `sceDisplaySetFrameBuf`
  may arrive as `0x44000000`-based, not `0x04000000`-based. Any code that classifies an address as
  VRAM must mask with `0x0FFFFFFF` first. This cost one round in the porting session. [CD]

## 13. Timing and frame pacing: the complete picture (porting session of 2026-09-14)

This section supersedes the "open lead" at the end of section 11. It was investigated exhaustively
over roughly twenty test rounds and the conclusion is now settled. Read it before attempting any
frame-rate work so the same ground is not covered again.

### 13.1 The display-rate system (FOUND, PATCHED, WORKS) [CD]

The engine has a single global "vblanks per drawn frame" value, reached through two three-instruction
accessors:

| Address | Code | Meaning |
|---|---|---|
| `0x08A78E0C` | data word | the global step value. 1 in menus, 2 in battle |
| `0x08837A00` | `lui a1,0x08A8 / jr ra / sw a0,-29172(a1)` | `poner_paso(a0)` |
| `0x08837A0C` | `lui a0,0x08A8 / jr ra / lw v0,-29172(a0)` | `leer_paso()` |

**Correction (tenth session):** this table originally gave `0x088379D8` / `0x088379E4`, which are wrong
by 0x28; the addresses above are verified by disassembly (section 24.1).

Both accessors are inlined by the C++ compiler in the generated code, so they have zero direct `jal`
callers in the EBOOT; searching for callers statically finds nothing. They are reached through tail
calls and inlining. [CD]

Consumers of `leer_paso()`, all confirmed by disassembly:

- `0x08837AB8` adds the step to the display frame counter at `0x08A78E14`.
- Over 200 sites follow the pattern `jal leer_paso / mtc1 v0,f12 / cvt.s.w f12,f12 / swc1 f12,16(sN)`,
  i.e. every animation controller object caches the step in its own field at offset 16, as a float.
- The vblank wait argument: the function at `0x0883E430` takes the vblank count as its second
  parameter and calls `sceDisplayWaitVblankStartMultiCB(a1, 0x2000)` at `0x0883E44C`. It is called
  through a function pointer, never by direct `jal`.

Writers of the step, found with a page-protection write watchpoint (see 13.5):

| Address | Code | Role |
|---|---|---|
| `0x08A81524` (overlay `13933_366D.elf`) | `ori a0,zero,2` | battle overlay entering 30 Hz mode |
| `0x089C48B0` (EBOOT) | `ori a0,zero,2` | generic "enter half rate" helper, saves and restores the previous step |
| `0x089B3268` (EBOOT) | `lui a1,0x4000` | animation-controller constructor, default playback speed 2.0f |

**The patch that works** is in `herramientas/parche60.py`. Three single-instruction edits:

| File | Address | Change | Effect |
|---|---|---|---|
| `EBOOT.OLD` | `0x089B3268` | `lui a1,0x4000` to `lui a1,0x3F80` | default animation speed 2.0 to 1.0 |
| `13933_366D.elf` | `0x08A81524` | `ori a0,zero,2` to `ori a0,zero,1` | battle vblank step 2 to 1 |
| `EBOOT.OLD` | `0x089C48B0` | `ori a0,zero,2` to `ori a0,zero,1` | half-rate helper 2 to 1 |

After the patch and a full regeneration, combat runs at **59.8 fps with the game requesting one
vblank by itself**, with no environment variable. Verified: the log line
`vblank: sceDisplayWaitVblankStartMultiCB espera 2` disappears entirely. The pause menu inside combat
runs at correct speed, which proves the step reaches the UI animation path correctly. [CD]

`parche60.py` verifies the original word before writing, keeps `.orig` backups, is idempotent, and has
a `--deshacer` flag.

### 13.2 The simulation rate (INVESTIGATED, NO SUCH VALUE EXISTS) [CD]

**Superseded by section 24.2 (tenth session):** the census below compared two runs that both had the
60 patch applied. The battle engine does have a clock: a fixed 30 Hz tick written into its constants.

With the display rate at 60 the battle runs at double speed: animation, movement, everything
uniformly. The obvious assumption is that a second constant governs battle simulation. **It does not
exist.**

The proof is a per-function call census. `emisor.py` now emits `psp_fn_cuenta(0x...)` at the top of
every generated function, gated on `TTT_CENSOFN=1` so it costs one predictable branch when off. Two
runs were compared, one at 60 Hz and one forced to 30 Hz with `TTT_FPS=30`, both in combat:

| Function | calls/frame at 60 | calls/frame at 30 |
|---|---|---|
| `0x08822EE8` | 179.5 | 190.6 |
| `0x0881D618` | 157.0 | 170.8 |
| `0x088273D4` | 95.9 | 106.4 |
| `0x08826814` | 89.2 | 90.9 |
| `0x0881FD44` | 76.5 | 78.3 |

Every function does the same work per drawn frame at both rates. The engine has **no notion of elapsed
time in the battle loop**. It advances exactly one fixed logic step per frame, and the only time
parameter in the whole engine is the display step of 13.1. [CD]

This also explains why section 11's premise was wrong. The engine does not "advance two animation
frames per logic step" as a separate constant; it advances two *display* units, which is the same
value the vblank wait uses, and that value is already patched.

### 13.3 Consequence for real high frame rates

Native 60 fps or higher with correct speed requires the battle simulation to advance a fractional step
per frame, an operation the engine does not have. The remaining options, in order of estimated cost:

1. **Rewrite the battle step to fractional.** The step is consumed as an integer converted with
   `cvt.s.w` in over 200 sites. The per-object speed field at offset 16 is already a float, so the
   engine supports fractional speeds structurally; what blocks it is the integer source. A mechanical
   patch would make `leer_paso` return the bits of a float `60.0/Hz` and neutralise the `cvt.s.w` at
   every call site. The list of sites is generable by pattern. Risk: physics and collision may consume
   the step as an integer count elsewhere.
2. **Interpolation in the runtime.** Logic at 30, intermediate frames generated by interpolating bone
   matrices and the camera between two consecutive states. Feasible because the port controls the whole
   GE, but it is a project of its own and the user has explicitly rejected interpolated frames as the
   goal; they want real rendered frames.
3. **Leave battle at 30.** Rejected by the user.

The user's decision: pursue option 1 eventually, "even if hundreds of places have to be touched".
Deferred; see the handoff for ordering.

### 13.4 What the game does with `sceDisplayGetVcount`

The game calls it exactly once per frame. The runtime originally returned the count of drawn frames,
which made the value useless to the game. It now returns a true wall-clock 60 Hz counter
(`TTT_VBLANK=1`, default). **This changed nothing in game behaviour**, which is consistent with 13.2:
the game reads the counter but does not derive its step from it. The correct implementation is kept
because it is faithful to hardware. [CD]

### 13.5 The write watchpoint (tool worth keeping)

`TTT_ESCRITURA=addr` in `arranque.cpp` protects the 4 KB page containing that address with
`VirtualProtect`, installs a vectored exception handler, single-steps the faulting instruction, and
maps the host RIP back to a guest function address using the recompiler's own `BANCOS` tables. It
prints one line per distinct writing site with the value written. `TTT_FIJAR=value` additionally
replaces the value in the same step, before any later instruction can read it.

This is what found all three patch points. It is far more effective than searching memory for values.
**Caveat:** because the C++ compiler inlines small guest functions, the reported guest function is the
*caller* into which the store was inlined, not necessarily the guest function containing the store.

### 13.6 Memory-search tooling (kept, of limited value here)

- `TTT_RELOJ` plus F3: finds words advancing by a constant step per frame, integer or float, and arms
  the write watchpoint on the first float candidate stepping by +2.0.
- F4: two-phase differential search, "worth 2 in combat and 1 in menus".
- F2: two-phase search, "changes while moving, constant while still".

All three work correctly. They produced dozens of candidates and none of them was the simulation step,
because there is no simulation step. Do not repeat these searches for frame-rate work.

---

## 14. Audio, savedata and UI flow (porting session of 2026-09-16)

All of this was found during the port and is confirmed by running code unless marked otherwise.

### 14.1 Audio

The game mixes its own audio. It never uses `sceAudioOutput` channels in combat; everything goes
through the `sceSasCore` voice mixer and one `sceAudioOutput2` channel.

| Fact | Value | Confidence |
|---|---|---|
| SAS core address | `0x08B65A00` | confirmed |
| SAS grain | 2048 samples | confirmed |
| SAS voices | 32 | confirmed |
| SAS output mode | 0 (stereo) | confirmed |
| SAS sample rate | 44100 Hz | confirmed |
| `sceAudioOutput2Reserve` sample count | 2048 | confirmed |
| Output2 volume argument | `0x00008000` always | confirmed |
| Voice envelope | `__sceSasSetSimpleADSR` only, never `SetADSR`/`SetADSRmode`/`SetSL` | confirmed |
| Envelope values | `env1 = 0x800F`, `env2 = 0x9FE0`, identical for every voice | confirmed |
| `__sceSasSetKeyOff` | called by the channel engine when it frees or replaces a channel (corrected in section 18) | confirmed |
| `__sceSasSetVoice` loop flag | always 1, passed in `$t0` from `0x08A61B24` (section 18) | confirmed |

Consequence of the last three: a voice ends only when its VAG data ends. Sustain rate index 127
means "hold forever", and there is no key-off, so end-of-sample is the only terminator. Treating
VAG block flag 1 as a loop point makes every sound effect loop forever.

VAG block flags as this game uses them: **7 ends**, **6 marks the loop start**, **3 loops back**,
**1 is an ordinary block** (it is the standard "last block" marker but must not be treated as a loop
or end marker). End of data also ends the voice.

### 14.2 ATRAC3

| Fact | Value | Confidence |
|---|---|---|
| Codec id passed to `sceAtracGetAtracID` | `0x1001` | confirmed |
| Actual codec | ATRAC3, not ATRAC3plus | confirmed |
| Music decoder | stereo, 304 bytes per frame, 1024 samples | confirmed |
| Voice decoders | mono to stereo, 152 bytes per frame | confirmed |
| Decoder lifetime | voices create and release a decoder per line | confirmed |
| Output buffers | the ATRAC output buffer **is** the `sceAudioOutput2` buffer | confirmed |

The music decoder writes straight into the output2 block in two halves
(`0x0A015740` and `0x0A016740` for one buffer, `0x0A017740` and `0x0A018740` for the other), and the
SAS mix is added on top. There is a third destination around `0x08B5F100` for voices.

`sceAtracLowLevelDecode` is CPU work on real hardware, not a wait. Blocking the guest thread inside
it starves the audio thread and produces constant stuttering.

The full stream format, the call sites, and the reason a voice stream is really 22050 Hz content are
in section 20.

### 14.3 Savedata

`SceUtilitySavedataParam` offsets, measured from a live dump, not assumed:

| Offset | Field |
|---|---|
| +28 | `base.result` |
| +48 | mode |
| +60 | `gameName[13]` |
| +76 | `saveName[20]` |
| +96 | `saveNameList` |
| +100 | `fileName[13]` |
| +116 | `dataBuf` |
| +120 | `dataBufSize` |
| +124 | `dataSize` |
| +128 | `sfoParam.title[128]` |
| +256 | `sfoParam.savedataTitle[128]` |
| +384 | `sfoParam.detail[1024]` |
| +1408 | `sfoParam.parentalLevel` |
| +1412 | `icon0FileData` |
| +1476 | `newData` |
| +1488 | `msFree` |
| +1492 | `msData` |
| +1496 | `utilityData` |
| +1500 | `key[16]` |
| +1516 | `secureVersion` |
| +1532 | `sizeAddr` |

The old runtime used `+0x4BC` (1212) for `sizeAddr`, which lands inside `detail`. That was a bug.

Modes observed: 22 GETSIZE, 0 AUTOLOAD, 4 LISTLOAD, 5 LISTSAVE. The save directory is
`gameName + saveName`, i.e. `ULUS10537DAT0`. The plaintext save is **45856 bytes**; the encrypted
one on a PSP is 45872 (16 more, the crypto header).

At frame ~1100 the game does an AUTOLOAD of game id **`NPUH90087`**, a different title. It is a
leftover bonus-data check. Returning "no data" is correct.

### 14.4 Savedata encryption

| Fact | Value | Confidence |
|---|---|---|
| `SAVEDATA_PARAMS[0]` in the original PARAM.SFO | `0x41` | confirmed |
| Encryption mode | 5 | confirmed |
| Game key, 16 bytes | `1E 2A D3 B1 E1 AA 83 EA D5 2C 5E 3D A7 F1 E8 0E` | confirmed |
| Key location in the EBOOT | `0x08A68C98` | confirmed |
| A second, similar key | `0x08A68C88`: `83 1E EA 2A D3 B1 E1 AA 0E D5 2C 5E 3D A7 F1 E8` | confirmed, unused for DAT0 |

`SAVEDATA_PARAMS[0]` maps to the mode as 0 none, `0x01` mode 1, `0x21` mode 3, `0x41` mode 5.

Proof that the decryption is correct: the plaintext contains `"MK"` in UTF-16LE at offset `0x40`
and the play time 301784 seconds at offset `0x78`, which is the `083:49:44` shown in the SFO.

The game also supplies the key at runtime in `param.key`, so the runtime does not need the hardcoded
value. The EBOOT location is recorded here because it is how the key was first found.

### 14.5 The cel-shading outline

`0x0880A66C` builds the whole post-processing display list by hand into `0x08AF0900` (0x1300 bytes).
It requests the EDRAM base, builds a 64-entry ramp palette in VRAM at `edram+0x780`, a 256-entry
flat-grey palette that tints the outline, and several sets of fifteen 32-pixel-wide sprites that
cover the 480x272 screen.

| Address | What | Original value |
|---|---|---|
| `0x0880A7D4` | `ori a0,zero,0xC618` | outline tint, light grey in 5650 |
| `0x0880A7DC` | `ori a0,zero,0x8410` | outline tint, alternate mode |
| `0x0880A848` / `0x0880A84C` | `0x3F3504F3` = 0.70710677 | half-diagonal blur offset |
| `0x0880A858` / `0x0880A85C` | `0x43885A82` = 272.70709 | the same offset at the bottom edge |
| `0x0880A970` | `0xBF800000` = -1.0 | one-pixel blur offset |
| `0x0880A97C` | `0x42FE0000` = 127.0 | 128 minus 1 |
| `0x0880AA2C` / `0x0880AA30` | `0x43878000` = 271.0 | 272 minus 1 |

Every blur tap displaces its sprite by a fraction of a **native** pixel relative to its own texture.
At internal scale N the runtime multiplies that displacement by N and the one-pixel line becomes an
N-pixel soft halo. That is the ghosting seen at high resolution in this port and in emulators.

The `+1` offsets come from integer adds (`addiu t2, a2, 1`), so a constant patch cannot scale them.
The fix belongs in the renderer, not in the EBOOT.

### 14.6 The on-screen keyboard and the new-game flow

The keyboard is **not** called from the EBOOT. It is called from two overlays:

| Overlay | Call site | Purpose |
|---|---|---|
| `13_D.elf` | `jal` at `0x08A8BE44`, return address `0x08A8BE4C` | new game name entry |
| `21_15.elf` | file offset `0xBDDC` | name change from the option menu, not yet studied |

`13_D.elf` load address: vaddr `145233056` (`0x08A814A0`), file offset 84, filesz 57544, memsz 82632.

The overlay has its own screen manager:

| Address | What |
|---|---|
| `0x08A8A074` | `cambiar_pantalla(obj, n)`: calls the old screen's leave, stores the new one, calls its enter |
| `0x08A8F420` | screen table, filled at runtime, indexed by n |
| `0x08A8F458` | pointer to the current screen |
| `0x08A8F0D8` | seven-entry sub-state jump table of the save screen |
| `0x08A8BCE4` | the keyboard state machine |
| `0x08A8A2E4` | name validator: returns 1 if the name is empty or all spaces (0x20 or 0x3000), 0 if valid |
| `0x089C34AC` | sets the global scene index, different from `cambiar_pantalla` |

Keyboard state machine, entered with the state in `a0` and the next state written to `0xbc(obj)`:

| State | Behaviour |
|---|---|
| 1 | fills the OSK parameter block and calls `sceUtilityOskInitStart`, next state 2 |
| 2 | polls `OskGetStatus`; on 3 calls `OskShutdownStart`, next state 3 |
| 3 | polls `OskGetStatus`; on 0, next state 4 |
| 4 | reads the OSK result from `0x24(obj)` and branches |

The OSK result drives everything:

- result 2: back to state 1, reopen the keyboard.
- result 1: `scene = 5` via `0x089C34AC`, state 0. **This is the cancel path.**
- result 0: validate the name. Valid, `cambiar_pantalla(3)` at `0x08A8BF48`. Invalid,
  `cambiar_pantalla(4)`.

The runtime used to answer 0 always, which is why Escape used to behave as "accept".

Measured screen graph of new game:

```
New game -> screen 2 (box "Enter Player Name...")
         -> OSK
         -> screen 3  ("Is this Player Name ok?")
         -> screen 10 ("Save the save data to storage media?")
         -> screen 5
         -> screen 6  ("checking")
         -> screen 7  -> savedata mode 5 -> main menu
```

Message box ids seen through the box function `0x08A2F7CC`:

| Id | Box | Launched from |
|---|---|---|
| 1044 | "Enter Player Name. Player Name can be changed anytime from the Option Menu." | `0x08A8A254` |
| 879 | "checking" | `0x08A8C000`, also `0x08A821E4` at boot |
| 1049 | boot notice | `0x08A81604` |

Patch points, all in `13_D.elf`:

| Address | Original word | Patch | Effect |
|---|---|---|---|
| `0x08A8BF48` | `34050003` `ori a1,zero,3` | `3405000A` or `34050005` | skip the name confirmation, or that plus the storage question |
| `0x08A8A298` | `10400003` `beqz v0` | `00000000` | do not wait for the info box before switching to screen 2 |
| `0x08A8C0B0` | `28840033` `slti a0,a0,0x33` | `28840000` | remove the 51-frame minimum of the "checking" box |

`herramientas/parchenombre.py` applies these.

### 14.7 Still open on the UI flow

With `--destino 5 --sin-aviso --sin-espera` applied, the measured trace is

```
caja 1044 -> pantalla 2 -> OSK -> pantalla 5 -> pantalla 6 -> caja 879 -> pantalla 7 -> save
```

and the user still sees "Save the save data to storage media?" and "checking". So:

- **Screen 10 is not the storage question**, or not the only thing that shows it. Skipping it did not
  remove the box.
- The storage question is most likely owned by screen 5 or screen 6 and drawn by a box function that
  is not `0x08A2F7CC`.
- Box 1044 is still created even with `--sin-aviso`; the patch only removes the wait, not the
  creation.

This is the first thing to finish in the next session.


## 15. Name screen, language, animation events and PACKFILE layout (porting session of 2026-09-18)

### 15.1 New game flow (overlay `13_D.elf`, load vaddr `0x08A814A0`, file offset 84)

The screen manager of the name flow is a small state machine with 13 screen objects created in
`0x08A89B34`. The table lives at `0x08A8F420` and each slot holds a pointer to an object with a
vtable; `cambiar_pantalla` is `0x08A8A074` (`a0` = manager, `a1` = screen index) and calls
`leave` (vtable `+0x18`) on the current screen and `enter` (vtable `+0x10`) on the new one.
Screen update is vtable `+0x20`.

| Screen | enter | update | What it is |
|---|---|---|---|
| 1 | `0x08A8A1C0` | `0x08A8A274` | Box 1044 "Enter Player Name..." (initial screen) |
| 2 | `0x08A8A2B8` | `0x08A8BD04` | On-screen keyboard state machine |
| 3 | `0x08A8A444` | `0x08A8A51C` | Yes/No "Is this name ok?" **and the code that copies the name** |
| 5 | `0x08A8AA98` | `0x08A8AB6C` | Yes/No box 882, "Save the save data to storage media?" |
| 6 | `0x08A8AFC0` | `0x08A8BF8C` | Box 879 "checking" plus the Memory Stick check |
| 7 | `0x08A8B1BC` | `0x08A8C408` | The actual save (savedata mode 5), then scene 6 = main menu |

Confirmed facts:

- The initial screen is read at `0x08A89D7C` (`lw a0, 4(s1)`); patching it to `lw a0, 8(s1)` makes
  the flow start on the keyboard and box 1044 is never created.
- After the keyboard accepts, `0x08A8BF30` copies the UTF-16 name to the overlay global
  `0x08A8F45C` and `0x08A8BF48` sets the next screen (original value 3).
- **Screen 3 is what commits the name**: on Yes it copies up to 10 UTF-16 chars from `0x08A8F45C`
  to `[0x08A7F708] + 0x40`, the game data block. Offset `0x40` is where the player name lives in
  `DATA.BIN`. Skipping screen 3 produces a save with an empty name.
- Yes/No boxes are drawn by `0x08A3B28C`, not by the message box function `0x08A2F7CC`. Both take
  the message id at `struct+4`; the Yes/No one has the two option ids at `+8` and `+0xC`.

Working patch set (`herramientas/parchenombre.py`): screen 3 keeps running but loses its box
(`0x08A8A474` -> `b`, `0x08A8A478` -> `nop`, `0x08A8A530` -> `b 0x08A8A55C`) and jumps to the
destination screen (`0x08A8A5AC`), plus the initial-screen patch. With destination 7 the flow is
name -> save -> main menu, with the name correctly stored.

### 15.2 System language

`0x0884F2C8` calls `sceUtilityGetSystemParamInt(8)` (`PSP_SYSTEMPARAM_ID_INT_LANGUAGE`), forces the
result to 1 on error and clamps to 1..3. The mapping the game uses internally is set at
`0x0884F348`: system 1 (English) -> 1, system 2 (French) -> 3, system 3 (Spanish) -> 2. Consumers
at `0x08838C08`, `0x0883E584`, `0x0884F330`, `0x08851234` and `0x089AA044` read it during boot, so
the language only changes on restart, exactly like on the console.

### 15.3 Animation events and the rumble hook

- Event records are 16 bytes and start at offset `0x94` of the decompressed `.anm`: `flag_set`
  (64-bit), `frame` (u16), `hitbox_index` (u16), `bones` (u32). The event count is the byte at
  offset 1 and the end frame is the u16 at offset 2.
- The event dispatcher is `0x089B1A58(fighter)`. It is called once per frame from the animation
  update and collects the events whose frame falls between the previous frame (`+0xB60+0x13C`,
  float) and the current frame (`+0xB60+0x138`, float).
- Known flag bits (from the Blender addon): 0 hitbox, 1 "hit (combo)", 3 attack sound, 33 "rush
  damage", 45 pad vibration, 46 camera shake.
- Animation ids: `0x089B115C(fighter, layer, id, flag)` stores the id at `+0xB68` for layer 0 and at
  `+0xC00` for layer 1. The id indexes a table of 414 animations at `fighter+0xC0` (`0x089B0278`,
  limit `0x19E`), and **id = pak entry (1-based) minus 51**, which is exactly the numbering used by
  the extract tool.
- The character pak can be located in RAM from `psp_l32(fighter+0xC0)` (pointer of animation 0,
  i.e. pak entry 50 zero-based) by scanning backwards for the big-endian header `0x000001F1` and
  checking `base + be32(base+4+4*50) == pointer`. Entry 23 zero-based is `023_blast_param.dat`,
  whose attack type byte is at `0x13E + attack` (0..2); types 2 and 3 are "Energy - Chargeable".
- Fighter objects per slot are the four pointers at `0x08B61178`.

### 15.4 Main loop order (measured with runtime timestamps)

`0x088044B0` runs: game logic and drawing, then `0x08837B68` (which does `sceGeDrawSync`,
`sceDisplayWaitVblankStartMulti` and `sceDisplaySetFrameBuf`), then `0x0881A140`
(`sceCtrlReadBufferPositive`, once per frame), then back to logic. So the pad is read right after
the frame is submitted and the game then sleeps until vblank, which is why input sampled at that
point is one wait old. The pad read function is called by `0x08804728`-`0x08804740` in the main
loop.

### 15.5 PACKFILE and pak container format

- The loader constants are in the EBOOT: `0x0882FBF8` holds the data start sector
  (`ori s7, zero, 0x70` = 112 for the vanilla 14097-entry PACKFILE) and `0x0882FBFC` the entry count
  (`ori s8, zero, 0x3711` = 14097). Reading those two words is the reliable way to know the layout
  of any PACKFILE that a given EBOOT can open.
- Index entry decoding (16 bytes, 1-based index `i`): `+0` sector `^ 0x4B636150`, `+4` size **`^ (i - 1)`**
  (corrected in the sixteenth session, section 30.1; it said `^ i`),
  `+8` alternate size `^ 0xAAAAAAAA` (the value `0x4B636150 ^ 0xAAAAAAAA` means "none"), `+0xC` tail
  word.
- Container paks (the `.pak` entries, 1023 of them in the vanilla PACKFILE): big-endian entry count
  at offset 0, then N+1 big-endian offsets (a few paks use N offsets and put extra bytes after the
  last one), the body starts at the next multiple of 64 and every entry starts at a multiple of 64
  (a handful use 16 or 128). Entry length is `offset[i+1] - offset[i]`, padding included, and the
  game derives asset sizes from that subtraction, so the padding must be preserved when rebuilding.
- The magic used by the modding tool to identify a pak type is really the entry count, which is why
  it collides between types. Path plus count disambiguates.
- Character SFX: the 2-entry `sfx.pak` holds `1_sfx.vagp` (raw VAG bank) and `2_index.pphd`. The
  PPVA index starts at `0x20` with 16 bytes per sound: offset, sample rate, size and padding, with
  `0xFFFFFFFF` or `0xFFFFFFD0` marking empty slots.

---

## 16. Cargador de entradas, cola de batalla y direccionamiento de la GE (sesión del port, 18/09/2026)

Todo verificado sobre el desensamblado del EBOOT y confirmado con trazas del runtime salvo aviso.

### 16.1 Decodificación del índice en memoria **[CD]**

En `0x0882FCF8`, tras leer los 112 sectores a `0x08AF3240`, el juego decodifica cada entrada en sitio:
`+0` = `(raw ^ 0x4B636150) + sector_datos` (sector **absoluto** del disco), `+4` = **`raw ^ (i - 1)`**
(corregido en la decimosexta sesión, sección 30.1: el contador del bucle empieza en 0 con la entrada 1)
(tamaño), `+8` = `raw ^ 0xAAAAAAAA` (tamaño alterno; `0xE1C9CBFA` significa "ninguno"), `+C` = cola.
Después crea dos buzones (`0x08A669DC`) y el hilo cargador `0x08831928` con prioridad `0x43`.
`0x08831CAC(i)` devuelve `indice[i].tamaño` (`lw v0, 0x14(base + i*16)`).

### 16.2 Carga de una entrada **[C]**, confirmado por traza **[CD]**

- `0x0882FFA4(cargador, petición, i)`: `petición+0` estado (1), `+8` tamaño, `+C` búfer; si el búfer
  es nulo reserva `(tamaño + 2047) & ~2047` con `0x089BFD60` (malloc). Crea un trabajo con vtable
  `0x08A68A40` (`+0x14` = `0x08830FFC`, proceso; `+0xC` = `0x088312F8`) y lo encola con
  `sceKernelSendMbx` (`0x08A66944`).
- `0x08830FFC` (hilo cargador): abre `disc0:/sce_lbn0x%x_size0x%X` (cadena en `0x08A68AB8`, armada
  en `0x08830194` con sector y tamaño de la entrada) y hace **un único `sceIoRead` del tamaño
  completo** (`0x08A66824`). Si el alterno no es "ninguno", la entrada va **comprimida en disco**:
  lee `alterno` bytes a un búfer temporal y descomprime con `0x08A629B4` hasta `tamaño`, con
  comprobación previa `0x08A62C10`; si el tamaño supera 1 MB llama a `0x08A57500`. Constantes del
  descompresor en `0x08A62D34` (`0x08421085`, no es una dirección).
- Consecuencia para el port: interceptar `sce_lbn` en `sceIoOpen` basta para servir cualquier
  entrada desde un archivo suelto; no hace falta enganchar ninguna función del juego.

### 16.3 Cola de carga de batalla **[C]**, destinos confirmados por traza **[CD]**

- `0x08855D4C` construye la cola con `0x08854E60(descriptor, entrada, bandera, capacidad)` y
  `0x0883F474(descriptor, 0)`: elemento 0 = UI de batalla, entrada **13267** (`0x33D3`), capacidad =
  su tamaño real del índice; luego los cuatro descriptores de SFX de luchador con `0x49400` (banderas
  `0x40/0x80/0x100/0x200`) y el SFX del mapa con `0x19000` (bandera `0x20`); capacidad del mapa
  `0x117000` en el campo `0x34` y un `malloc` del mismo valor.
- Cola en `0x08B2F4C4`: 8 elementos de 16 bytes `{descriptor, arg, base, capacidad}`, borrada en
  `0x0883F390`, que además llama a `sceKernelVolatileMemLock(0, &base, &tam)` y guarda `tam` en
  `0x08A78F60` y `base + tam - 1` en `0x08A78F5C`. Índice del elemento actual en `0x08A78F50`,
  estado de la máquina en `0x08A78F54`, avance dentro del elemento en `0x08B2F4C0`.
- `0x0883F4E0`, máquina de estados: cada entrada se lee por trozos de 64 KB a través de la petición
  en `0x08A78F70` cuyo búfer es el **anillo `0x08B2F580`** (lector `0x08830470`), y
  `sceKernelMemcpy` (`0x08A6687C`) copia cada trozo a `base_del_elemento + avance` (traza real:
  `memcpy 0x0E000000 <- anillo, 65536` desde `ra 0x0883F7DC`). Al terminar un elemento,
  `0x0883F8DC` fija `base[k+1] = base[k] + alinear64(capacidad[k])`.
- `0x0883F150/1C0/230/2A0` recorren la cola llamando a las funciones virtuales `+0x20/+0x28/+0x30/
  +0x38` de cada descriptor con `(base, capacidad)`: ahí cada clase copia sus datos al destino final.
  **La UI de batalla se usa en sitio desde la zona volátil**, no se copia.
- `0x0881A4A0` devuelve tamaños de banco de SFX fijos por bandera (`lui 0x5; addiu -0x6C00` para
  luchadores, `lui 0x2; addiu -0x7000` para el mapa) ignorando el tamaño que recibe.

### 16.4 Sitios de los límites, confirmados uno a uno **[CD]**

Pares `lui/addiu` (el bajo puede ser negativo: `hi = alto + 1` si el bajo tiene el bit 15):

| límite | pares (lui, addiu) |
|---|---|
| luchador `0x147C00` | `(089AF9E4, 089AF9F4)`, `(089AF9E8, 089AF9F8)`, `(089AFA2C, 089AFA3C)`, `(089AFA4C, 089AFA60)`, `(089AFA50, 089AFA68)`; el de `089AFA2C` alimenta un `memset` (`0x08A6685C`) del hueco |
| mapa `0x117000` | `(0885602C, 08856030)`, `(08856038, 0885603C)` |
| SFX `0x49400` | `(08855EC4, 08855EC8)`, `(08856054, 0885606C)`, bancos `(0881A4A8, 0881A51C)`, `(0881A4B4, 0881A514)`, `(0881A4C0, 0881A50C)`, `(0881A4CC, 0881A504)` |
| SFX de mapa `0x19000` | `(0881A4D8, 0881A4FC)` |

`herramientas/parchelimites.py` del port los escribe todos. El montón (`0x08A785D0`, en KB) lo
escribe el runtime al cargar el EBOOT (`TTT_MONTON_KB`).

### 16.5 Direccionamiento de la GE: 28 bits **[CD]**

El juego entrega direcciones a la GE con 24 bits en el registro principal y 4 bits en el alto
(`CBPH` bits 16-19 → bits 24-27 de la dirección de paleta; `VADDR`/`IADDR` con `BASE` y saltos de
lista enmascarados a `0x0FFFFFFF`). **Cualquier búfer que el juego pase a la GE debe estar por debajo
de `0x10000000`.** Con la zona volátil del port en `0x14000000` el HUD de batalla (texturas paletadas,
usadas en sitio desde la volátil) leía sus paletas de `0x04xxxxxx` y salía descuadrado; en
`0x0E000000` vuelve a ser correcto. No existe ninguna dirección fija de la zona volátil
(`0x08400000-0x087FFFFF`) en el módulo principal ni en los overlays: la zona se puede mover mientras
se respete la regla.

### 16.6 Montón **[CD]**

`0x08A50400`: lee `0x08A785D0` (KB), lo multiplica por 1024 (`sll 10`) y llama a
`sceKernelAllocPartitionMemory(2, "…", 3, bytes, 4096)`; guarda el bloque en `0x08B62E4C`, el inicio
en `0x08B62E40/0x08B62E44` y el final en `0x08B62E48`. Cambiar la palabra antes de `module_start`
cambia el montón sin tocar código. Con 20 350 KB y huecos de luchador de 4 MB (5 × 4 = 20 MB) el mapa
no consigue memoria y el juego se cuelga antes del combate, como predice la §5.1.

### 16.7 Pendiente e hipótesis

- **[C-1]** La zona volátil solo necesita cubrir la suma de capacidades declaradas alineadas a 64
  (unos 28,5 MB con los valores nuevos), porque salvo la UI todo se copia fuera de ella.
- **[?]** El mapa de 6,8 MB no pasaba por la cola de 4 MB en la PSP; su clase debe declarar otra ruta.
  Con 32 MB de volátil deja de importar, pero sigue sin entenderse.
- **[?]** Sustituir los cinco huecos fijos del luchador (`0x089AF9E4`) por reservas según el tamaño
  real de la entrada, mediante gancho nativo, eliminaría la noción de "capacidad" y permitiría
  personajes de decenas de MB dentro del presupuesto de 116 MB visibles para la GE.

## 17. Audio SAS, contenedores de texto y bancos de SFX (sesion del port, 19/09/2026)

Convencion de confianza igual que el resto del documento: [CD] confirmado corriendo o byte a byte,
[C] confirmado leyendo codigo, [C-1] deducido coherente sin prueba directa, [?] hipotesis.

### 17.1 Capa de audio del juego

- [C] **Corregido en la seccion 18.** Cada funcion SAS tiene un unico punto de llamada, cada uno
  dentro de un envoltorio pequeno: `SetVoice` en `0x08A5E344`, `KeyOn` en `0x08A5E178` (retorno
  `0x08A5E180`), `KeyOff` en `0x08A5E1B4` (retorno `0x08A5E1BC`), `GetEndFlag` en `0x08A5E42C`.
  Lo que antes se leia como "`SetVoice` y `KeyOn` desde `0x08A5E180`" era el retorno del `KeyOn`.
- [C] **Corregido en la seccion 18.** El quinto argumento de `sceSasSetVoice` llega bien en `$t0` y
  vale siempre 1. El `0x00000C80` observado era `$t0` en el momento del `KeyOn`, no del `SetVoice`.
- [CD] El juego no llama `keyOff` para las voces del sonido de carga de ki: en una traza completa de
  una carga sostenida hay 58 `keyOff` y ninguno corresponde a esas voces. Tampoco reasigna la voz con
  un `setVoice` nuevo mientras suena, ni la pausa. Lanza una voz nueva por cuadro hasta 21 voces.
- [?] El juego podria elegir voz libre consultando `sceSasGetEndFlag`. Si una voz en bucle nunca
  reporta fin, el juego sigue tomando voces nuevas, que es exactamente lo observado.

### 17.2 Formato ADPCM de los bancos VAG

- [CD] Bloques de 16 bytes: `d[0]` = predictor en el nibble alto y shift en el bajo, `d[1]` = bandera,
  y 28 muestras en nibbles. Tabla de filtros `{0,0},{60,0},{115,-52},{98,-55},{122,-60}`.
- [CD] Banderas: 7 fin y silencio, 1 fin, 6 inicio de bucle, 3 fin de bucle, 0 normal. El primer
  bloque de cada sonido en los bancos del ISO es todo ceros.
- [CD] En el banco de personaje de Goku (97 entradas, 48 con audio) ningun sonido lleva marcas de
  bucle. `Battle_UI/sfx_battle` si tiene: `22_ki_charging_loop` marca bucle sobre el archivo completo
  (muestras 28 a 13664).

### 17.3 Tabla PPVA dentro del PPHD

- [CD] `2_index.pphd` empieza con `PPHD`. Los desplazamientos de sus sub-bloques van desde `0x10` en
  little endian y terminan en `FFFFFFFF`. Los sub-bloques observados son `PPPG`, `PPTN` y `PPVA`.
- [CD] El sub-bloque `PPVA` declara el tamano de su tabla en `+4`, de modo que la cantidad de entradas
  es `(8 + tamano - 0x20) / 16`, con entradas de 16 bytes desde `0x20`: desplazamiento, frecuencia,
  longitud y relleno. **Ese conteo declarado a veces excede lo que cabe en el bloque**, asi que hay
  que acotarlo con el espacio real o la lectura se sale del archivo.
- [CD] Longitud `0xFFFFFFD0` marca entrada vacia. En el banco de Goku, 49 de 97 lo estan y todas
  comparten el desplazamiento del final del blob.
- [CD] Todas las entradas de un mismo banco de personaje comparten frecuencia (11025 Hz en Goku).
  Los bancos de mapa usan otras: `00_sfx_wasteland` trae sonidos a 16000 Hz.

### 17.4 Contenedores de texto TXT1

- [CD] Cabecera de 0x48 bytes. En `+0` la marca `64 00`, en `+2` el id base (10000 en los textos de
  Story Mode), en `+4` el ultimo id, y la cantidad de cadenas repetida mas adelante en la cabecera.
- [CD] Tabla de desplazamientos little endian desde `0x48` hasta el primer desplazamiento. No hay
  desplazamiento final: la ultima cadena llega al final del archivo.
- [CD] Cadenas UTF-16 LE terminadas en cero. Los ids son posiciones, asi que un hueco corre todos los
  ids posteriores.
- [CD] Algunos `.txt1` sueltos del PACKFILE estan truncados a mitad de la ultima cadena y con tamano
  impar. Por ejemplo `sm_txt_ch01_es.txt1` mide 114643 bytes y su cadena 1209 termina en "aseg",
  mientras que la copia del mismo texto dentro de `03_dialogues.txt1` esta completa.
- [CD] Los 31 `.txt1` japoneses de Story Mode no empiezan con `64 00` y no son de este formato.

### 17.5 Contenedores anidados en el PACKFILE

- [CD] Hay contenedores dentro de contenedores en varios niveles. Ejemplos confirmados:
  `In_Map_Dialogues/*.pak` contiene `03_dialogues.txt1` y `07_navbar.pak`; los paks de personaje
  contienen `05_effect_common.pak`, que a su vez contiene `07_skill_cameras.pak` y los paks de VFX;
  `sfx.pak` contiene `1_sfx.vagp` y `2_index.pphd`.
- [CD] Los paks del ISO llevan de 1 a 31 bytes de cola despues del ultimo desplazamiento. Al abrir un
  contenedor anidado se pierde su propia cola, lo que produce diferencias de 33 a 71 bytes al
  comparar contra el ISO. Es inofensivo: el juego dimensiona las entradas restando desplazamientos.

### 17.6 Costos medidos del sistema de archivos

- [CD] Abrir un archivo en frio en la maquina del usuario cuesta unos 3.8 ms (Defender), y unos
  0.04 ms en caliente. Es el costo dominante de todo el sistema de assets.
- [CD] Componer un contenedor es barato: un pak de personaje de 497 partes tarda entre 7 y 384 ms en
  frio y entre 0 y 7 ms en caliente; el pak de interfaz de combate de 276 partes, 3 ms. El cuello de
  botella nunca fue la composicion sino la cantidad de archivos.
- [CD] `Main/system_es.pak` (695 partes, una de ellas un txt1 con miles de cadenas) tardaba 64519 ms
  en frio y bajo a 13105 ms con cache del txt1 ya compuesto.

## 18. Motor de sonido del juego: canales, bucles, huecos PPVA y ruta de peticion (sesion del port, 19/09/2026)

Convencion igual que en la seccion 17. Todo lo de esta seccion salio de desensamblar el EBOOT y de
trazas con `TTT_SFX_LOG=1`. Las direcciones de retorno siempre son `jal + 8`.

### 18.1 Envoltorios SAS

| Envoltorio | Llama a | Detalle |
|---|---|---|
| `0x08A5E150` | `sceSasSetKeyOn` (jal `0x08A5E178`) | marco 16, `ra` en `+0`; devuelve el resultado del `KeyOn` |
| `0x08A5E18C` | `sceSasSetKeyOff` (jal `0x08A5E1B4`) | |
| `0x08A5E304` | `sceSasSetVoice` (jal `0x08A5E344`) | args `(voz, vag, tam, loop)`; reordena y pasa `loop` en `$t0` |
| `0x08A5E400` | `sceSasGetEndFlag` (jal `0x08A5E42C`) | marco 16; devuelve 0 si no hay nucleo |
| `0x08A5E43C` | `sceSasGetAllEnvelopeHeights` | |
| `0x08A5E1C8` | `sceSasSetPause` | usado por `0x08852E0C` (pausa todo lo que suena) |
| `0x08A5E100`..`0x08A5E144`, `0x08A5E250`..`0x08A5E298` | `SetPitch`, `SetSimpleADSR`, `SetVolume` | las dos rutas de `SetVolume` |

- [C] Nucleo SAS en `0x08B65A00` (`lui 0x08B6` + `23040`).
- [C] `sceSasRevType`, `RevParam`, `RevEVOL` y `RevVON` se importan pero **ningun codigo los llama**
  (busqueda de `jal` en el EBOOT y los 11 overlays). El juego no usa reverberacion.
- [C] `sceSasCoreWithMix` se llama desde `0x08A5E03C`.

### 18.2 Motor de canales

- [C] Tabla de canales en `0x08B45678`, 104 bytes por canal, cantidad en `0x08B45664`.
  `+0` voz SAS, `+1` estado (1, 3, 5, 7), `+16..+95` copia de 80 bytes de la peticion, `+84` id del
  sonido, `+28` bandera que impide reproducir.
- [C] Estados escritos: 1 en `0x08A609C8`, 3 en `0x08A610B8`/`0x08A6113C` (sonando), 5 en
  `0x08A60C28`/`0x08A612A8`/`0x08A61414` (deteniendose), 7 en `0x08A612E4`.
- [C] Listas libres de canales en `0x08B4566C`, `0x08B45670`, `0x08B45674`; `0x08A61A5C` saca un
  canal de la lista.
- [C] `0x08A60DB0` (por cuadro): lee `GetEndFlag`, lo enmascara con `~[0x08B46378]` y libera los
  canales cuya voz termino llamando `0x08A619CC`, que hace `keyOff`.
- [C] `0x08A60F04` asigna canal y llama `0x08A61AF4`, que hace `SetVoice(voz, vag, tam, 1)` desde
  `0x08A61B24` (delay slot `addiu a3, zero, 1`), `SetPitch`, `SetSimpleADSR`, `SetVolume` y `KeyOn`
  en `0x08A61CAC`. Si `KeyOn` falla devuelve -1.
- [C] `0x08A61438` busca canales que ya suenan con el mismo id (estado 3 o 7 y `+84` igual) y
  `0x08A612E8`/`0x08A61190` los detienen antes de reproducir de nuevo. Depende de la palabra `+8` de
  la entrada de la tabla de sonidos (campo `+68` de la peticion).
- [C] `0x08A5F2B4` es la consulta publica "la voz termino": `(GetEndFlag >> voz) & 1`.

### 18.3 Ruta de una peticion de sonido desde el combate

`juego -> 0x0881B13C (API) -> 0x0881AB5C -> 0x08A5E928 -> 0x08A5F300 o 0x08A5F424 -> 0x08A60F04 ->
0x08A61AF4 -> envoltorios SAS`

| Funcion | Marco | `ra` guardado en | Retorno esperado del nivel inferior |
|---|---|---|---|
| `0x08A5E150` (KeyOn) | 16 | `+0` | `0x08A61CB4` |
| `0x08A61AF4` | 48 | `+32`, guarda `s0..s3` en `+16..+28` | `0x08A6107C` |
| `0x08A60F04` | 16 | `+12`, `s0` `+0`, `s1` `+4`, `s2` `+8` | `0x08A5F3A0` o `0x08A5F4F0` |
| `0x08A5F300` | 144 | `+136` | `0x08A5EAC4` |
| `0x08A5F424` | 144 | `+140` | `0x08A5EAC4` |
| `0x08A5E928` | 64 | `+52`, `s2` `+24`, `s3` `+28` | `0x0881AC74` (API) o `0x08A60600` (secuenciador) |
| `0x0881AB5C` | 48 | `+36` | `0x0881B164` |
| `0x0881B13C` | 16 | `+0` | codigo de combate, o `0x0881B188` si pasa por `0x0881B170` |

- [C] `0x08A5E928` recorre la lista de capas de un sonido (cuenta en `+0` de la lista) y por cada una
  llama `0x08A5FA2C`, `0x08A5F578` (arma la peticion) y `0x08A5F300`.
- [C] `0x0881AB5C` guarda el handle en `0x08B4B2C0 + voz * 20`; `0x0881AB28` convierte la mascara de
  canales en indice. `0x0881AF54` es "sigue sonando" por handle (solo lo usa el overlay
  `13933_366D.elf`).
- [C] Secuenciador de scripts de sonido: `0x08A5FD58` (tick por llamada al mezclador, tiempo
  `[0x08B45440] * 1000000 / 44100`), `0x08A5FFF4` (interprete, `s0` = secuencia, `+12` base, `+28` pc),
  opcode de reproduccion en `0x08A60440`.
- [CD] El codigo de combate que pide casi todos los SFX es `0x0893D6F4`; el bucle de carga de ki entra
  por `0x0893D684`.

### 18.4 Como decide el juego si un sonido es de bucle **[C]**, confirmado por el arreglo **[CD]**

- `0x0893D6F4` llama `0x0881B2D8`, que llama `0x0881A964`. Esa funcion **escanea los bloques ADPCM del
  sonido en memoria buscando uno con bandera 3**. Si lo encuentra, el sonido es de bucle: el combate lo
  reproduce una vez, guarda el handle y lo apaga al soltar. Si no, lo relanza cada cuadro.
- Consecuencia para el port: un sonido servido como WAV necesita que su blob lleve bandera 6 y bandera
  3 en los bloques correspondientes, aunque el mezclador no los lea. Sin eso la carga de ki se relanza
  cada cuadro y llena las 32 voces.

### 18.5 Huecos vacios de la tabla PPVA **[CD]**

- Las animaciones de un personaje porteado de BT3 piden indices del banco de personaje que en TTT
  estan vacios (longitud `0xFFFFFFD0`, en Goku 45, 46, 48, 49, 50). El juego pasa esa longitud tal
  cual a `sceSasSetVoice`; en hardware y en PPSSPP eso no suena. Un HLE que la trate como tamano
  grande reproduce lo que haya en esa direccion (el siguiente sonido del blob).
- En emulador un personaje porteado suena bien solo si su banco trae el `2_index.pphd` de BT3, donde
  esos indices tienen datos.

### 18.6 Volumen pedido por el combate **[CD]**

- El tercer y cuarto argumento de la peticion llevan un volumen 0..127 que ya varia por sonido y
  distancia: `27_ki_hit` 98, `17_ki_blast_hit` 95-98, `03_charge` del mapa 86-115, `31_getup` 83-127,
  `30_fly_faster` siempre 127. Hay una atenuacion moderada aguas arriba del SAS. Falta medir el
  `SetVolume` real (izquierda/derecha) que llega al SAS, que es donde estaria el paneo estereo.

### 18.7 Ley de paneo y volumen real que llega al SAS **[CD]** (sesion del port, 20/09/2026)

Medido con la traza `TTT_SFX_LOG=1` del port y confirmado por desensamblado. Cierra la pregunta
abierta de 18.6: el juego **si** manda paneo estereo, y el port lo recibe correctamente.

- `0x08A61F90` es la ley de paneo. Argumentos: `a0` volumen base (palabra `+52` del canal, 3200 en
  todo lo medido), `a1` factor 0..127 (byte `+96`), `a2` y `a3` dos bytes de paneo (`+56` y `+97`),
  `t0` y `t1` punteros de salida para izquierda y derecha.
- Calculo: `p = clamp(a2 + a3 - 64, 0, 127)`. Con `p == 64` ambos lados valen el volumen base. Con
  `p < 64` el izquierdo queda entero y el derecho pasa a `vol * p / 64`. Con `p > 64` el derecho queda
  entero y el izquierdo pasa a `vol * (127 - p) / 64`. Despues ambos se multiplican por `a1 / 127`.
  No hay ley de potencia constante: un lado siempre queda a volumen completo.
- La misma funcion se llama por segunda vez para el envio de efecto con los campos `+60`, `+64`,
  `+98` y `+99`. Como el juego nunca activa la reverberacion (18.1), ese envio no se oye.
- `0x08A61AF4` (preparacion de voz) llama a la ley y a `sceSasSetVolume` en `0x08A61C5C`, una vez por
  keyOn. El paneo **no** se actualiza mientras el sonido suena, salvo por la ruta siguiente.
- `0x08A61CFC`, llamada desde el tick del motor de sonido en `0x08A60CFC`, recorre los canales con
  estado activo y, si cambio el byte `+96` respecto a su copia en `+8`, recalcula y vuelve a llamar
  `sceSasSetVolume` en `0x08A61DA0`. En la practica esto se usa como desvanecido: el `28_dash_1` baja
  de factor 127 a 0 en unos 50 cuadros. El tono se actualiza por el mismo camino comparando `+12`
  con `+100`.
- Valores reales medidos (escala 0..0x1000 por lado, el maximo del juego es 3200 = 0xC80):
  `72_throw` con paneo 25 da `vl 3200 vr 1250`; `28_dash_1` con paneo 76 da `vl 2550 vr 3200`; un caso
  extremo con paneo 126 da `vl 50 vr 3200`. Los sonidos de menu e interfaz llegan siempre con paneo 64
  y `vl == vr`.
- El mezclado final pasa por `__sceSasCoreWithMix` desde `0x08A5DFEC`, y el volumen maestro que le
  llega es siempre `0x1000, 0x1000` (unidad) desde los dos hilos de audio, `0x0883C770` y
  `0x0883E204`. No hay atenuacion global ahi.

Conclusion para el port: el paneo de la PSP es suave (la mayoria de los golpes quedan entre -1 y -3 dB
en un lado) y ese es el comportamiento fiel. Cualquier sensacion de mayor profundidad hay que
anadirla en el mezclador del port, no buscarla en el EBOOT.

## 19. Container formats and GE behaviour learned while exposing textures as PNG (porting session of 2026-09-20)

Written in English to match sections 11 to 15. Same confidence convention as the rest of the file:
**[CD]** confirmed running or byte-exact, **[C]** confirmed by reading code, **[C-1]** deduced and
coherent but unproven, **[?]** hypothesis.

### 19.1 Pak parts are aligned to 64 bytes, not 16 [CD]

Every part of every `.pak` in the PACKFILE starts at a multiple of 64. The body already started at the
next 64-byte boundary after the offset table, which was known; what was not known is that the step
between parts is also 64. Evidence: in the ISO, `Main/system_es.pak` offsets read `0x0006BA40`,
`0x0006E800`, `0x000711C0`; `Menus/menu_main.pak` and `Characters/1_Goku/1_Base/color_1.pak` show the
same pattern, every value a multiple of 64.

This matters for any tool that rebuilds a pak. Plain files and texture containers carry their own
trailing padding inside their declared size, so they land correctly even with a 16-byte rule; the
containers a tool regenerates from scratch (`.txt1`) do not, and a single part 32 bytes short shifts
every later part in that pak. That was the source of the unexplained `0x20` offset-table deltas
reported in the previous session.

### 19.2 ATEX entry: the pixel format field [C-1]

ATEX entries are 0x60 bytes. Known fields, confirmed: `+0` data offset /4, `+4` palette offset /4,
`+8` data length, `+12` palette length, `+0x28` log2 height, `+0x29` log2 width, and the palette is
RGBA8.

New: **`+0x2B` appears to be the pixel format**, with the same numbering the GE uses in `TPSM`
(`R[0xB8] >> 16`): `9` for 8-bit indexed, `8` for 4-bit indexed. Every 8 bpp entry examined reads
`00 09` at `+0x2A/+0x2B`; the 4 bpp entries of `049_dust.atex` read `02 08`. Supporting arithmetic for
`049_dust.atex`: `total 704`, one texture of 32x32, data length 512 = 32*32/2, palette 64 bytes = 16
entries. `+0x2A` is then something adjacent, possibly a swizzle or mip-count nibble; not identified.

Containers in `Main/system_es` known to be 4 bpp: `007_buttons.atex` (31 textures), `049_dust.atex`,
`055_smoke_dense.atex`, `614_haze_white.atex`, `686_shockwave_white_haze.atex`.

### 19.3 ATEX palette alpha has no single scale [CD]

The previous session concluded that ATEX palettes store alpha in a 0..128 range with 0x80 meaning
opaque. That is true for some containers and false for others, in the same game:
`Maps/00_map_wasteland/21_barrier.atex` uses `0xFF` as the opaque value, while
`Characters/17_Videl/color_1/1_p/011_textures.atex` uses `0x80`. Both render correctly on hardware
because the blend mode is programmed per draw and the game uses the PSP's doubled-source-alpha factor
where the palette is in the 0..128 scale.

Consequence for any tool: never convert palette alpha in either direction. A palette with `0x80` as
opaque will look 50 % transparent in an image viewer and is still correct.

### 19.4 RHG colour variants share one pixel blob, and the CLUT address selects them [CD]

It was already known that two TEX entries may point at the same DAT with different PAL entries. What is
new is that this is a common, load-bearing pattern rather than an edge case, and that the game selects
the variant purely by loading a different CLUT: the texture base address is identical for all variants.
`Menus/menu_title/28_selector_bg.rhg` has four variants of one 128x32 image (blue, yellow, a third, and
a greyed-out disabled state) and `Menus/Training/menu_training_es/97_header_labels.rhg` has two.

The distance `palette_offset - data_offset` inside the container equals `CLUT address - texture address`
in guest memory for the variant the game intends, which is the cheapest way to identify it from outside.

### 19.5 The GE can only declare power-of-two texture sizes [CD]

`TSIZE` (`R[0xB8]`) holds log2 values, so the GE cannot declare 272x176. Non-power-of-two textures are
bound with the next power of two in each axis and the real width in `TBW`, and the game keeps its UVs
inside the real region. Measured on 209 distinct bindings: 54 declare a size different from the
container's, all of them non-power-of-two; examples are `184_render_goku.rhg` 272x176 bound as 512x256
with stride 272, `05_bg_layers.rhg` 512x272 bound as 512x512, and `11_mode_selector_es.rhg` 256x72
bound as 256x128.

Two things were confirmed negative in the same measurement, and they are worth recording because they
were the leading hypotheses: **`TBW` always equals the real width** (no texture is stored in a wider
buffer), and **the swizzle bit the GE programs always matches the dimension rule** (swizzled when the
byte stride is a multiple of 16 and the height a multiple of 8, linear otherwise), across all 209
bindings with zero mismatches.

### 19.6 A vertex format without a colour component takes the material ambient colour [CD]

This is GE behaviour, not game behaviour, but it was found here and it was the port's oldest visible
rendering defect. When the vertex format declares no colour, the colour that enters the texture
function is the **material ambient colour** (`R[0x55]`) with the **material ambient alpha**
(`R[0x58] & 0xFF`), not opaque white.

Where it shows: the loading-screen minigame draws its background, foliage, petals and HUD as
`through`-mode 2D triangles and sprites with `tfunc 0x000100` (modulate, alpha on), blend factors
source-alpha / one-minus-source-alpha, alpha test `0xFF0006`, and its vertex format carries no colour.
Substituting white multiplied every channel by 1.0 and forced alpha to 255, so the whole screen came
out blown to white regardless of the textures. Measured with a per-pixel colour-chain dump: the spy
reported a single draw producing a dark blue at 75 % opacity while the framebuffer at that coordinate
read (200,255,255).

### 19.7 Text containers: the header count fields are per language block [C-1]

`txt1` headers have a base id at `+2` and a last id at `+4`. Those values count the strings of **one
language block**, not the whole file. `Menus/menu_main/27_mode_info.txt1` holds 24 strings arranged as
three blocks of 8 (English, French, Spanish) and its ISO header says 8;
`Menus/Training/menu_training_es/99_battle_guide.txt1` holds 564 as three blocks of 188 and says 188.

A rebuilt container that writes the totals instead does not visibly break anything (all three languages
still display), so the game most likely uses the field only as a per-block stride or bound. The exact
use should be traced in the EBOOT before any tool changes its rewriting rule.

## 20. The ATRAC3 streams: call sites, stream format and the voice rate (porting session of 2026-09-20)

Same confidence convention as sections 11 to 19. Everything here was measured on `EBOOT.OLD` with
`desensamblar.py`, on two real entries from the ISO (`Music/ost_main.unk`, a battle voice line), and
against a running build.

### 20.1 The `.unk` audio entries are raw ATRAC3 frames, no header at all [CD]

There is no `RIFF`, `WAVE`, `fmt ` or `data` string anywhere in `EBOOT.OLD` or in any of the eleven
overlays, so nothing in the game parses a container header for audio. A music or voice entry of the
PACKFILE is a plain sequence of ATRAC3 frames:

| Kind | Frame | Layout of the entry | Example |
|---|---|---|---|
| Music (`Music/*.unk`) | 304 bytes, stereo | `frames x 304` plus one trailing `0x00` | `ost_main.unk` = 4291 x 304 + 1 = 1 304 465 |
| Voice (`*_m_.unk`) | 152 bytes, mono | `frames x 152` plus one trailing `0x00` | a battle line = 39 x 152 + 1 = 5929 |

The trailing byte is not universal: ten of the twenty-one music entries have a different remainder,
so a tool must treat whatever is left after the last whole frame as padding and ignore it. Every
frame starts with the same six bits, `byte0 >> 2 == 0x28`, which is a reliable detector: four or more
consecutive 152-byte blocks that all satisfy it identify an ATRAC3 stream with no false positives in
14 097 entries.

304 is two 152-byte channel units, so **every frame start, mono or stereo, falls on a multiple of
152**. That is what lets one marker grid serve both kinds.

### 20.2 Call sites and the frame size decision [CD]

The `sceAtrac3plus` import has five stubs, from `0x08A666DC` in steps of 8, with its NID table at
`0x08A66F18`:
`sceAtracLowLevelDecode` `0x08A666DC`, `sceAtracReinit` `0x08A666E4`,
`sceAtracLowLevelInitDecoder` `0x08A666EC`, `sceAtracReleaseAtracID` `0x08A666F4`,
`sceAtracGetAtracID` `0x08A666FC`.

There are four copies of the same player code, at `0x0883Bxxx`, `0x0883Cxxx`, `0x0883Dxxx` and
`0x0883Exxx`, one decoder id each. In each of them, at `0x0883B000` for the first:

```
lw    a0, 0x24(s0)      ; kind flag of the sound object
bne   a0, zr, +0x2C     ; not zero -> voice branch
ori   a0, zr, 304       ; music: 0x130 bytes per frame
sw    s2, 0xA0(s0)      ; channels in  = s2 (2)
sw    s2, 0xA4(s0)      ; channels out = s2 (2)
sw    a0, 0xA8(s0)      ; bytes per frame
jal   sceAtracLowLevelInitDecoder
...voice branch: ori a0, zr, 152 ; sw s5(1), 0xA0 ; sw s2(2), 0xA4 ; sw a0, 0xA8
```

So **the frame size is an immediate in the code, never read from the file**, and the init parameter
block is `{channels_in, channels_out, bytes_per_frame}` at `+0xA0` of the sound object, exactly as
PPSSPP documents it.

The decode path copies the frame out of a ring (`+0x60` bytes left, `+0x64` end, `+0x68` cursor) into
a **stack buffer at `sp+0x4810`** and decodes two frames per pass for music (`0x0883B774` and
`0x0883B7A0`, the second at `sp+0x4810 + bytes`). Because the copy is a plain byte copy, a marker
placed at the start of a frame arrives intact at the decoder, exactly like the SFX marker.

### 20.3 A voice stream is 22050 Hz content, and the game upsamples it by reading the output as mono [CD]

At `0x0883B9F0` the voice path, after one decode into a scratch buffer, runs this loop:

```
lh    a0, 0(t3)         ; t3 = decode output, advances 2 bytes per iteration
...   mul.s with 0x44(s1) and 0x48(s1)   ; left and right volume
sh    a0, 0(a1)         ; a1 advances 4 bytes per iteration
sh    a2, 2(a1)
slti  a0, t2, 2048      ; 2048 iterations
```

It reads **2048 consecutive int16 from the output of one frame** and writes 2048 stereo frames. A
voice decoder is initialized with `channels_out = 2`, so the hardware writes 1024 samples duplicated
into two channels, `L0 R0 L1 R1 ...` with `L == R`. Reading that as a linear mono stream is exactly a
2x nearest-neighbour upsample, so one ATRAC3 frame of a voice lasts 2048 samples at the 44100 Hz
output. **The content of a voice stream is therefore 22050 Hz**, which is why a decode that declares
44100 sounds sped up, and why the second profile of the user's own `at3_decode.py` (mono, 152,
22050) was the correct one.

The useful consequence for the port: the contract is **4096 bytes of PCM per frame in both cases**.
Music is 1024 stereo samples at 44100; a voice is 2048 mono samples at 44100. A voice replaced by a
44100 Hz WAV therefore gets 2048 distinct samples per frame, that is full rate with no EBOOT patch.

### 20.4 Empty voice slots [CD]

Every character has 126 voice entries by construction, and every Story Mode chapter has its own
fixed list, so a line a character does not have still occupies an entry. Those entries exist in the
PACKFILE with 1 to 15 bytes, usually starting with `0xA2`, which is less than one frame and decodes
to nothing. There are 4074 of them in the 14 097 entries. They are placeholders, not data.

### 20.5 What is still unknown about the audio entries [?]

- Where the game reads the total length of a stream. The ring fields are written at `0x08839340` and
  `0x088395D8`, outside the player code; the working assumption, consistent with everything observed,
  is that it comes from the PACKFILE entry size, because replacing an entry with a longer one plays
  for longer with no other change.
- Whether music loop points exist anywhere, or whether looping is just "read the entry again".
- Why ten of the twenty-one music entries have a remainder other than one byte after the last whole
  frame. They convert and play correctly, so the remainder is padding, but the rule is not known.


## 21. Asset container findings (porting session of 2026-09-20/21)

Format facts established while removing sidecars; the runtime and tool details are in the handoff.

- **PPHD pairing.** A sound bank blob (`NNN_sfx.vagp`, no magic) is described by the PPVA table of the
  `.pphd` whose leading number is `NNN + 1` in the same pak (`001_sfx.vagp` / `002_index.pphd`,
  `1_sfx.vagp` / `2_index.pphd`). PPVA entries are 16 bytes from block `+0x20`: `u32 offset, u32 rate,
  u32 length` (length `>= 0x80000000` or 0 means an empty slot). The blob ends at the last sound
  aligned to 64.
- **`system` pak, section `4_effects`.** The 18 entries at indices 47, 254, 256, 301, 339, 341, 395,
  397, 399, 401, 403, 405, 407, 409, 411, 413, 523 and 567 are not sound banks (no `.pphd` follows them;
  each is followed by `N+1.dat`). Their real format is still unknown; they are exposed as `NNN.dat`.
- **Sub-pak templates.** Part names start with the index or index-1, constant per template, in 43 of
  44 templates; in `ttt_char` each section restarts at 000. Sections interleave in index order in
  `system` and `battle_ui`.
- **ATEX depth.** Entry of 0x60 bytes: `u32 idx/4, u32 pal/4, u32 idx_size, u32 pal_size`,
  `+0x28` log2 height, `+0x29` log2 width. 4 bpp when `w*h/2 <= idx_size < w*h` (equivalently a
  palette of 16 colours or fewer). 4 bpp swizzle uses 16-byte x 8-row blocks over a pitch of `w/2`,
  low nibble first; linear when the pitch is not a multiple of 16 or the height of 8.
- **ATEX palette alpha has no single scale** (`0xFF` or `0x80` for opaque, per container). For export,
  a container whose maximum alpha is at most `0x80` is on the PSP scale.
- **Signatures:** AGS `41 47 53 00`, RHG `52 48 47 00`, PPHD `50 50 48 44`; a VAG blob starts with
  zero bytes (first PSX-ADPCM block).
- **ATRAC3 entries with padding.** Some voice entries are `frames * 152` of valid frames followed by a
  zero run starting on a frame boundary, or by a truncated frame (255- and 511-byte entries). Their sizes
  are 7 mod 8 instead of the usual `frames * 152 + 1`. Only the leading run of valid frames is audio.

## 22. Texture containers as the game reads them, and PACKFILE oddities (porting session of 2026-09-21)

Written in English like sections 11 to 21. Found by disassembling the loaders and binders in the EBOOT,
then checked against the structure of all 6226 ATEX/RHG containers of the game (896 ATEX, 5330 RHG,
collected with `muestras.py --tex`).

### 22.1 RHG loader `0x0882C050` [C], layout confirmed on 5329 of 5330 containers [CD]

Called from the resource dispatcher at `0x08854F78`, which walks an array of words and dispatches by
magic: `RHG\0` (`0x00474852`) to `0x0882C050`, `AGS\0` to `0x0881EB10`, `CMAn` to `0x089AA138`.
The loader relocates in place (base in `t0`):

- `0882BC00(x, a)` is `align(x, a)`.
- TEX table at `0x30` (`align(0x30, 16)`), count at `+0x14`; pointer written to header `+0x10`.
- DAT table at `align(0x30 + ntex*40, 16)`, count at `+0x1C`; pointer written to `+0x18`.
- PAL table at `align(DAT + ndat*36, 16)`, count at `+0x24`; pointer written to `+0x20`.
- Only if header `+8 == 8` (never, in this game): for each TEX, `TEX+36 = DAT[TEX+4].+4` and a
  classification into header `+0x28`. In every file `+8` is 0 and `+0x28` is 2.
- Pixel blobs: cursor starts after the PAL table; **for each DAT, the cursor is aligned to 128**, then
  `DAT+16 = base + cursor` (0 if `DAT+20`, the length, is 0) and the cursor advances by the length.
- Palette blobs: same, **each aligned to 128**, `PAL+4 = base + cursor`, length at `PAL+8`.

So every pixel blob and every palette starts on a multiple of 128 from the start of the file. The old
tool rule ("16-colour palettes occupy 128 bytes except the last", computed from the end of the file)
was an approximation of this and was wrong for one file (see 22.4).

Field values over all 16 298 TEX, 16 263 DAT and 16 270 PAL entries:

| entry | field | value |
|---|---|---|
| header | `+4` | always 1 |
| header | `+0x10`, `+0x18`, `+0x20` | stale pointers from the authoring tool, overwritten by the loader |
| header | `+0x28` | always 2 |
| TEX (40 bytes) | `+0` | always 1 |
| TEX | `+4`, `+8` | DAT index, PAL index |
| TEX | `+20`, `+24` | **display width and height** (the image the game shows) |
| TEX | `+12`, `+16`, `+28`, `+32`, `+36` | always 0 in the files (`+36` written at load) |
| DAT (36 bytes) | `+0` | always 2 |
| DAT | `+4` | `0x12` = 4 bpp (CLUT4), `0x11` = 8 bpp (CLUT8) |
| DAT | `+8`, `+12` | storage width and height |
| DAT | `+16` | stale pointer, overwritten |
| DAT | `+20` | pixel length = `w * h * bpp / 8` (all entries) |
| DAT | `+24` | byte stride = `w * bpp / 8` (all entries) |
| PAL (32 bytes) | `+0` | `0x14` (one entry is all zero, see 22.4) |
| PAL | `+4` | stale pointer, overwritten |
| PAL | `+8`, `+12` | length (64 or 1024) and colour count (16 or 256) |
| PAL | `+16` | always 2 |

**Storage size rule [CD], 100 % of entries:** DAT width = TEX width aligned so that the byte stride is a
multiple of 16 (32 pixels at 4 bpp, 16 pixels at 8 bpp); DAT height = TEX height aligned to 8. Examples:
264x172 display stored as 272x176 (8 bpp); 34x16 stored as 64x16 (4 bpp). 2035 of 16 263 textures have a display size smaller than the storage size.

Every DAT has exactly one display size across the TEX entries that reference it, every DAT and PAL is
referenced, and `ndat <= ntex` (variants share a DAT).

The RHG draw path `0x0882C428` converts TEX/DAT/PAL into 56-byte render records: it copies DAT `+8`,
`+12`, TEX `+12`, `+16`, `+28`, `+32`, DAT `+16`, `+20`, and maps DAT `+4` (1..18) and PAL `+0`
(1..20) through two jump tables into GE format codes. Not traced further; the values in the files are
the constants above.

### 22.2 ATEX loader `0x0880480C` and binder `0x08804B68` [C], layout confirmed on 896 containers [CD]

Loader (callers at `0x08805388`, `0x08805B24`, `0x0880DEDC`, `0x0880DF10`, `0x08831E9C`,
`0x08888BA0`, `0x08902B94`, `0x08902C40`, `0x08902CEC`, `0x08902D98`): if the count word is
`>= 0xFFFF` the file is byte-swapped first (big-endian variant, not used by TTT files). Then
header `+0x10` = table pointer (`base + [4]*4`), and per 0x60-byte entry: `+0x54 = base + [0]*4` (pixels),
`+0x58 = base + [4]*4` (palette), `+0x5C = base + [0x30]*4`.

Binder `0x08804B68(atex, index)` (and the cached twin `0x088049A8`):

- word at `+0x28`: byte 0 = log2 height, byte 1 = log2 width, byte 3 = format. **Byte 2 is not read.**
- format 8: `sceGuClutMode(3, 0, 15, 0)`, `sceGuClutLoad(2, pal)`, texture mode 4 (CLUT4).
  format 9: `ClutMode(3, 0, 255, 0)`, `ClutLoad(32, pal)`, mode 5 (CLUT8). Other values: mode 3 (8888).
- `sceGuTexMode(mode, 0, 0, swizzle = 1)`, `sceGuTexImage(0, w, h, w, +0x54)`.
- `+0x34`: two u16 (filter); `0xFFFF` means "use the global default" (`0x08A785xx`).
- `+0x38`: two u16 (wrap), same convention.

The model renderers at `0x088071D8` and `0x08807A6C` build GE commands directly from the same entry:
`+0x28` (TSIZE `0xB8`, TBW `0xA8` with the width, format), `+0x54`, `+0x58`; byte 2 not used either.
They end the texture block with UV scale 1.0 and offset 0 (`0x48`/`0x49`/`0x4A`/`0x4B`).

A search for every reader of an ATEX entry (index * 0x60 from the table pointer) in the EBOOT and all
overlays found only these three. Field values over all 1115 entries:

| field | value | read by the game |
|---|---|---|
| header `+4` | always 8 (table at `0x20`) | loader |
| header `+8`, `+0xC` | equal to entry 0's `+0x10`, `+0x14` in 824 of 896 | no |
| `+0`, `+4` | pixel and palette offset / 4 | loader |
| `+8`, `+0xC` | pixel length `w*h*bpp/8`, palette length (64 or 1024) | no |
| `+0x10` | 1, 4, 8, 16, 32, 64, 128 or 256 (authoring leftover) | no |
| `+0x14` | 4 for 8 bpp, 1 for 4 bpp | no |
| `+0x18` | 0, 1 or 2 | no |
| `+0x28`, `+0x29`, `+0x2B` | log2 h, log2 w, format | binder, model renderers |
| `+0x2A` | 0 or 2 | no |
| `+0x2C` | `00010000`, `00000100` or 0 | no |
| `+0x30` | 0, or an offset / 4 that **points past the end of the file** in every case | loader only (pointer never used) |
| `+0x34`, `+0x38`, `+0x3C` | always `0xFFFFFFFF` | binder (`+0x34`, `+0x38`) |
| rest | 0 | no |

Layout: table at `0x20`, then for each texture its pixels immediately followed by its palette, no
padding (651 files end exactly there; 15 carry 32 bytes of trailing padding).

**Consequence:** both container types can be generated from the images alone. The game needs only
dimensions, depth and offsets; everything else is constant or unread. The port does this since the
seventh session (no `_tex.txt`).

### 22.3 Palette alpha scale by container family [CD]

Across all 896 ATEX, the maximum palette alpha is at most `0x80` exactly for:

- `*_textures.atex` (character, extra character, Story Mode character and object models),
- everything under `Main/system_*/4_effects/`,

and `0xFF` for everything else (`3_interface`, map and Story Mode minimap barriers, `In_Map_Dialogues`
backgrounds). Five minimap barriers peak at 127 and are natural-scale images that happen to be faint.
Models and effects are drawn with the doubled source alpha, so their palettes are on the PSP 0..128
scale. RHG containers are all natural scale (0..255).

The port exports those ATEX families with alpha doubled (`min(255, 2a)`) and halves it on load
(`(a + 1) >> 1`), which reproduces the original values exactly for 0..128. This supersedes the
"never convert alpha" advice of 19.3: the scale is not per file but per family, and the family is known.

### 22.4 One broken RHG in the original game [CD]

`Story_Mode/HUDs/52_sm_hud_freezer_full/04_hud_right.rhg` (9343 bytes): one 128x64 8 bpp texture whose
PAL entry is all zeros (length 0, colour count 0). The loader places the pixels at 256; the old tool
computed 127 from the end of the file. It has no palette, so the port leaves it as a closed file.

### 22.5 The GE size a model declares is not the container's size [CD]

A character texture replaced by a 1024x1024 image appeared cropped to its top-left corner: the model
keeps declaring its original texture size to the GE (TSIZE) regardless of the ATEX header, so the size
in the container is not what the GE sees for that draw. UVs are normalized, so any image size maps
correctly as long as the whole image is stretched over whatever size the GE declares.

### 22.6 Entries with the wrong extension, identified by signature [CD]

- Two-entry paks named by the count fallback of `REGLAS_PAK.txt` as `1_sfx.vagp` + `2_index.pphd` are
  really **AGS + RHG** (`Story_Mode/Bg`, `Images`, `Renders`, `Story_Frames`, `Title_Backgrounds`); 179
  such `.vagp`.
- In the menus the reverse: `XX_sfx.pak/01_img.ags` is a **VAG blob** and `02_img.rhg` a **PPHD**. These
  banks have 12 sounds and use the `sfx_batt_100` template.
- `12_navbar.pak` inside `37_customize_tutorial.pak` is an RHG; `Story_Mode/Chapters/Extra/sm_txt_*/
  04_title_es.rhg` is an ATEX; `05_title_fr.rhg` starts with `.BBQ1.00` (unknown format);
  `03_title_en.rhg` is txt1-like (`64 00 10 27`) but does not parse with the txt1 reader.
- Top-level `Story_Mode/Chapters/*/In_Map_Dialogues/sm_txt_chNN_{de,it}.pak`: 7 to 127 byte fragments
  that start with `7F 45 4C 46` (`\x7fELF`). Filler for unused languages, not code.
- `Story_Mode/Chapters/*/Battle_Dialogues/sm_txt_chNN_{de,it,ja}.txt1`: 1 to 127 byte fillers (`a1`,
  `a15016...`, `64...`). Four real-sized ones do not parse: `sm_txt_ch24_en` (90 309 bytes,
  `64001027c52a...`), `sm_txt_ch25_es` (93 271 bytes, `64001027e92a...`), and the `03_title_*` above.
  Their table layout is still unknown [?].

### 22.7 Closed containers explained [CD]

- 141 top-level paks remain closed after `--abrir`: VFX effect paks (big-endian, excluded with `!` in
  `REGLAS_PAK.txt`), 0-byte entries, and fillers under 16 bytes for unused languages (`battle_ui_de`,
  `battle_ui_it`...), plus the ELF fragments of 22.6.
- 95 top-level txt1 remain closed: 87 fillers under 16 bytes, 8 unreadable (22.6).
- 890 `.atex` and 329 `.rhg` in the tree are 0-byte entries; 245 RHG have zero textures (`_tex_empty`).

## 23. The boot sequence overlay, the message box widget and load behaviour (porting session of 2026-09-21, ninth)

### 23.1 Overlay `7_7.elf` is the PSP boot notice sequence [C], patched and confirmed in game [CD]

PACKFILE entry 6, loaded right after `Main/system_es.pak` is assembled. Load vaddr `0x08A814A0`, file
offset `0x54`, code+data `0x2370` bytes, BSS `0x2C4` at `0x08A83810`. It only runs the notices that
precede the credits; when it finishes, the game continues with the credits (`Main/intro_credits.pngp`)
and later loads overlay `13_D` (title).

Owner object (constructor `0x08A81760`, 0x14 bytes, created by `0x08A81828`): `+4`, `+8`, `+0xC` are
three sub-state objects, `+0x10` the active one. `0x08A816E8(owner, n)` switches to sub-state `n`
(1..3); a sub-state asks for a switch through `0x08A81B1C(self, n)`. The owner update `0x08A81980` calls
the active sub-state's update and returns its value; **1 means the sequence is finished**.

Sub-state vtables (entries are `{int16 this_adjust, fn}` pairs, 8 bytes): `+8` destructor, `+0x10` and
`+0x18` enter/leave hooks, `+0x20` update, `+0x28` draw. Base vtable `0x08A83600`.

| Sub-state | Constructor | Vtable | Update | What it does |
|---|---|---|---|---|
| 1 | `0x08A814EC` (8 bytes) | `0x08A83630` | `0x08A81B38` | Builds an obfuscated 16-byte key on the stack, `sceIoOpen` on a path from string table index 7 (`0x08830194`), `sceIoIoctl(fd, 0x04100001, key, 16)`, closes, switches to 2. One frame. Kept |
| 2 | `0x08A81504` (0x44 bytes) | `0x08A83660` | `0x08A81E30` | The two notices. Waits until its box reports closed, then switches to 3 |
| 3 | `0x08A81630` (0x818 bytes) | `0x08A83690` | `0x08A82160` | "Comprobando Memory Stick" plus the savedata check, error dialogs |

Sub-state 2 constructor: allocates a message box (0x990 bytes, `0x08A2EBFC`), registers it
(`0x089D0310(list, box, 0x80, 0)`), then fills up to two message slots at `+0x10` (stride 0x1C: text id,
`+8` = 2, `+0xD`/`+0xE` = 1): **text 1049 (0x419)** "La frecuencia de procesador ... 222 MHz ... se
recomienda 333 MHz" only if `scePowerCheckWlanCoexistenceClock` (stub `0x08A663FC`) returns 0, and
always **text 878 (0x36E)** "Juego compatible con la función de autoguardado...". It then sets the
messages (`0x08A2F7CC(box, slots, count)`) and opens the box (`0x089D15F0`). Both need X to advance.

Sub-state 3 update is a switch on `+0x7D0` (table `0x08A836F8`, states 1..7):

- 1: box text **879 (0x36F)** "Comprobando Memory Stick. No apagues el sistema PSP", opens it, prepares
  the savedata manager at `+8` (`0x08838E2C`) and starts it (`0x08839204`, savedata mode 22 in the HLE
  log). Error: state 4.
- 2: accumulates frames in `+0x810` (`0x08837A0C`), polls the manager (`0x0883963C`, `0x08839268`).
  When it is done **and at least 51 frames (`slti a0,a0,0x33` at `0x08A82294`) have passed**, closes the
  box (`0x089D161C`) and goes to 3.
- 3: waits for the box to report closed, then reads the manager result (`0x08839278`, `0x08839280`):
  0 or a non-error value finishes the sequence (returns 1); `0x80110321`..`0x80110323` open other boxes
  (text 0x370/0x371 with yes/no 0x3C4/0x3C5 through `0x08A3B28C`, or text 0x38B) and states 5..7; other
  errors state 4 (`0x08A820C0` starts a `sceUtilityMsgDialog` with the error).

### 23.2 The message box widget [C], the "closed" state confirmed by the patch [CD]

| Address | Role |
|---|---|
| `0x08A2EBFC` | Message box constructor (object 0x990 bytes); calls the base widget constructor |
| `0x089D1538` | Base widget constructor: vtable `0x08A70E08` at `+0x40`, **`+0x48`, `+0x4C`, `+0x50` = -1** |
| `0x089D0310` | Register a widget in a draw list (`a0` = list at `lw -0x898(0x08A8)`, `a2` priority) |
| `0x089CFD08` | Unregister |
| `0x08A2F7CC` | Set messages (`a1` slot array, `a2` count); hooked by the port for `TTT_PANTALLAS` ("caja de mensaje") |
| `0x089D15F0` | Open (vtable `+0x78`) |
| `0x089D161C` | Close (vtable `+0x80`) |
| `0x08A2F8E8` | "Closed": returns `box[+0x48] == -1` |
| `0x08A3B28C` | Yes/no box (hooked: "caja si/no") |

**A box that is never opened stays at `+0x48 = -1`, so every wait on "closed" completes on its first
check.** That is what `herramientas/parcheinicio.py` relies on: it skips the open calls and the game's
own waits resolve by themselves, without touching the state machines.

### 23.3 The patch (`herramientas/parcheinicio.py`, backup `7_7.elf.inicio`, `--deshacer`) [CD]

| Address | Original | New | Effect |
|---|---|---|---|
| `0x08A815EC` | `12600007` `beqz s3` | `10000007` `b` | CPU frequency and autosave boxes never opened |
| `0x08A821DC` | `0E28BDF3` `jal 0x08A2F7CC` | `00000000` | no text for "Comprobando Memory Stick" |
| `0x08A821E4` | `0E27457C` `jal 0x089D15F0` | `00000000` | that box never opened |
| `0x08A82294` | `28840033` | `28840000` | no 51-frame minimum |
| `0x08A822A4` | `50800004` `beql a0,zero` | `50000004` `beql zero,zero` | never close a box that was not opened |

The savedata check itself still runs (its result may feed the autosave logic). Error dialogs are left
intact. Confirmed in game: the boot goes from black straight to the credits, nothing else changed.
Before the patch the notices cost about 11 s (two X presses) plus the 51-frame minimum.

### 23.4 How the game loads data, measured from the port [CD]

- Every PACKFILE read is synchronous (`sceIoRead` on the virtual PACKFILE). Menu transitions read 5
  entries (an overlay `.elf`, the menu pak, `.bbq` data): 1.5 MB, then about 32 frames of fade.
- Entering battle (free battle, 2 fighters, 1 map): 55 reads, 6.4 MB, spread over about 81 frames and
  2.2 s, in this order: map pak, fighter `color_N.pak` x2, `Battle_UI/battle_ui_<lang>.pak`,
  `Battle_UI/sfx_battle.pak`, fighter `sfx.pak` x2, `Maps/SFX/<map>.pak`. Most of the 2.2 s is the game's
  own frame-paced work (loading screen and fades), not reading.
- **Transformations load on demand during combat**: 2 reads, `Characters/<char>/<form>/color_N.pak`
  and its `sfx.pak`. On the PSP this is a UMD read in the middle of a fight. The port serves it from a
  cache in about 1 to 4 ms; the only remaining cost is the first GL upload of the new model's textures
  (visible as a micro-stutter on base to SSJ, where the base form has a 1024x1024 texture).
- Entering character select reads `Menus/Training/menu_training_<lang>.pak` (9 MB, 99 parts).
- Menu containers are read whole in one call; big ones (battle) in 64 KB pieces through the loading
  ring `0x08B2F580`.

---

## 24. Real 60 fps in combat: the two clocks, fighter animation, combatants and movement (porting session of 2026-09-21, tenth)

Everything here was found with static reading in the sandbox (capstone plus the generated C++) and
confirmed in game with the write watchpoint (`TTT_ESCRITURA`, `TTT_VIGTODO`) unless marked otherwise.
Tag convention as in the rest of the document.

### 24.1 The step accessors (corrects 13.1) [C]

| Address | Code | Meaning |
|---|---|---|
| `0x08837A00` | `lui a1,0x08A8 / jr ra / sw a0,-0x71F4(a1)` | `poner_paso(a0)`: writes the step `0x08A78E0C` |
| `0x08837A0C` | `lui a0,0x08A8 / jr ra / lw v0,-0x71F4(a0)` | `leer_paso()` |
| `0x08837A18` | `lui a0,0x08A8 / jr ra / lw v0,-0x71EC(a0)` | reads the display frame counter `0x08A78E14` |

The addresses `0x088379D8` / `0x088379E4` given in 13.1 are wrong by 0x28 (there is other code there).
Proof: the half-rate helper at `0x089C48AC` does `jal 0x08837A00` with `ori a0,zero,2` in its delay slot,
and the battle overlay at `0x08A81520` does the same.

### 24.2 The game has two clocks (corrects 13.2) [C], behaviour confirmed [CD]

- **Generic engine: variable step.** 1190 `jal leer_paso` sites: EBOOT 391, `13933_366D` 140, `13_D` 33,
  `17_11` 12, `21_15` 66, `24_18` 1, `32_20` 208, `48_30` 58, `56_38` 247, `65_41` 29, `7_7` 2. About 1042
  do `mtc1 v0 / cvt.s.w` and multiply a per-frame change by the step (example `0x089C1B0C`:
  `value -= step * 5.3333`), 79 multiply it as an integer (`mult`), 12 add it, the rest store it. Nine
  more EBOOT sites read `0x08A78E0C` directly. `poner_paso` is called from EBOOT (3), `13933_366D` (2),
  `56_38` (2), `7_7` (2).
- **Every one of the 391 EBOOT consumers is in `0x089C0000..0x08A4FFFF`; none is in
  `0x08800000..0x089BFFFF`.** That lower range is the battle engine, and it never reads the step.
- **Battle engine: fixed 30 Hz tick.** It converts between seconds and ticks with literal constants:
  `lui 0x41F0` (30.0) 109 times and `lui 0x3D08 / ori 0x8889` (1/30) 31 times in the EBOOT, almost all in
  `0x0880..0x089D`; `60.0` appears 12 times in the EBOOT and 21 in `13933_366D`. Example: `0x08915D30`
  (24.3).
- Consequence, confirmed in game: with the battle asking one vblank per frame (the `base` layer), menus
  and the generic UI (the pause menu) run at the right speed and everything in the battle engine runs
  twice as fast.
- 13.2's per-function census compared two runs that both had the 60 patch applied, so equal call counts
  per frame proved nothing about a simulation step.

### 24.3 Fighter animation speed [C], fix confirmed [CD]

- The fighter entity (slot table `0x08B61178`, 10.2) has an animation block at `+0xB60`: `+0x134` state,
  `+0x138` current frame (float), `+0x13C` previous frame, `+0x140` **speed in frames per tick**,
  `+0x14C` another speed-like field.
- Update `0x089B1554`: `current = previous + speed` each tick (states 1 and 2), clamps to the length at
  `(+0xB60)->+4`.
- Setters, three contiguous functions, each resolving the entity from `combatant+0x2C`:
  `0x08915CE8` writes `+0x14C`; `0x08915D0C` writes `+0x140` with `f12` (11 callers: 2.0, 3.0 or computed
  values); `0x08915D30` writes `+0x140 = length / (seconds * 30.0)`, or `length` itself when seconds is
  below `1/30` (21 callers).
- The default on animation start comes from `0x089B02E4` through `0x089ADE5C` (a float in a table
  reached from `0x08A7E278`); not patched and not needed so far.
- The overlay `13933_366D` writes `+0x140` at `0x08AACC60` (adds a value, limited) and copies it at
  `0x08AAD17C`; not patched.
- The generic animation controller (not the fighter's): init `0x089B3210`, speed `+0x2C` default 2.0 at
  `0x089B3268`, update `0x089B395C` (`+0x44 += +0x2C`); the `base` layer sets the default to 1.0.
- The authored animation data is 60 fps (the user's statement, consistent with the speed 2.0 per 30 Hz
  tick). With the speed halved every authored frame is displayed.

### 24.4 Fighter entity position and the combatant table [CD]

- Entity `+0x950` (position) is not integrated: `0x08934AEC(combatant)` writes
  `combatant+0x40 + combatant+0x60` (VFPU `vadd.q`, word `0x60018082`) about 13 times per frame, copies
  the previous values to `+0x970`/`+0x980` and `combatant+0x50` to `+0x960`. `0x08934E94` sets it once at
  combat start.
- **Combatant table**: `0x08A7DBC8` holds a pointer to `{u32 count, u32 base}`; combatant `i` is at
  `base + i * 0x1A90`; 4 combatants (two per team). Update loop `0x0890F470` -> `0x0890ED64(combatant)`
  for each. `+0x00` index, `+0x04` index / 2, `+0x08` index & 1, `+0x2C` entity slot in `0x08B61178`.
  In a 1v1 the player is combatant 0 and the opponent combatant 2. Measured table address in two runs:
  `0x0A90FC40` (base `0x0A910040`) and `0x08ECA080` (base `0x0A911440`), i.e. heap memory above
  `0x0A000000`.

### 24.5 Combatant movement fields [C], confirmed by the fixes [CD]

The movement functions start with `addiu a0,a0,0x40`; offsets below are from the combatant itself (their
own code shows the offset minus 0x40).

| Offset | Field |
|---|---|
| `+0x40` | position (x, y, z, w = 1) |
| `+0x50` | vec4 copied to entity `+0x960` (meaning unknown) |
| `+0x54` | facing yaw (radians), turned by `0x08944A48` |
| `+0x60` | vec4 added to the position for the entity (offset) |
| `+0xC0` | movement direction vector, built by `0x08944EE0` from the angles |
| `+0xD0`, `+0xD4` | movement direction angles, aimed at the target by `0x08944BA8` (which also writes `+0x114`, `+0x118`) |
| `+0xD8` | horizontal speed (units per 30 Hz tick) |
| `+0xDC` | vertical velocity (units per 30 Hz tick) |

### 24.6 Movement functions [C], deltas measured [CD]

| Function | What it does | Measured per 30 Hz tick | 60 fps fix |
|---|---|---|---|
| `0x08944E64` (20 callers: walk, dash, flight states) | `+0xD8` moves toward target `f12` by `abs(f13)`; position += `+0xC0 * +0xD8`; `w = 1` | walk 2.62, dash 7.06 | `mov` layer: accel and displacement halved in place |
| `0x08946110` | homing dash (L + X + X): speed argument `f13` (kept at `sp+128`), clamped to the projected distance to the target (returns 1 on arrival), yaw turned by `0x08944A48` with max `pi/2` per tick and factor `angle * 200 / speed`; direction by `0x08944BA8`, `0x08944EE0` | 10.9 to 22.6 | wrapper: half of the position change (full on arrival) and half of the yaw change |
| `0x0894660C` | gravity: `vy += 0.463` (`0x3EED097C`), capped at 27.78 (`0x41DE38E4`), `y += vy` | +0.463 per tick | wrapper: half of the `vy` change, `y = y0 + vy / 2` |
| `0x08946658` | vertical flight: `vy` toward target `f12` by `abs(f13)`, `y += vy` (`0x089466B4` calls it with target 0 and step 0.926) | fast flight 13.89, normal ramps to 7.5 and 10 | wrapper: `f13` halved on entry, `y = y0 + vy / 2` |
| `0x089468AC` | collision push out of the opponent | equals the overlap | none needed |
| `0x08945CE4` | teleport (single jumps of 53 and 42 units seen) | instant | its timing is a counter (pending) |
| `0x089349E8` | root motion from the animation (small repeated deltas) | small | correct since the `anim` layer |
| `0x08926220`, `0x08944EE0`, `0x08946D54`, `0x08947714`, `0x08948364`, `0x0896CF60` | other writers of `+0x40`/`+0x44` seen with zero or small deltas | | not investigated |

### 24.7 The `parche60.py` layers (applied in the project) [CD]

- `base`: EBOOT `0x089B3268` `lui a1,0x4000` -> `0x3F80` (generic animation default 1.0); overlay
  `13933_366D` `0x08A81524` `ori a0,zero,2` -> `1` (battle asks 1 vblank); EBOOT `0x089C48B0` `2` -> `1`
  (half-rate helper).
- `anim`: `0x08915CE8..0x08915D2C` rewritten: the `+0x14C` setter compacted to 8 instructions (the
  `addiu a1,a1,0x1178` folded into the `lw`), the `+0x140` setter moved to `0x08915D08` with
  `mul.s f12,f12,0.5` before the store, its 11 `jal` redirected (`0x089431D0`, `0x0894F654`,
  `0x0894FCB0`, `0x0894FCE0`, `0x08950024`, `0x089500BC`, `0x0895056C`, `0x08950604`, `0x089575C8`,
  `0x089586C0`, `0x0896FB6C`); `0x08915D74` `30.0` -> `60.0`; `0x08915D48` `1/30` -> `1/60`.
- `mov`: `0x08944E64` rewritten with the same 31 instructions: `0.5` in `f16`, `abs(accel) * 0.5`, the
  stored speed unchanged, displacement `speed * 0.5`, the `+0x40` folded into every offset, `w = 0.5 + 0.5`.

### 24.8 Runtime wrappers (`psp_envoltura`) [CD]

`generar.py` has a set `ENVUELTAS` of EBOOT addresses; for each, the generated body is renamed
`static void f_X_orig(Ctx&)` and `f_X` becomes a one-line call to `psp_envoltura(0xX, c, f_X_orig)`
(`runtime.cpp`). The wrapper reads the state it needs, runs the original and keeps half of the change.
It is active only when the global step `0x08A78E0C` is 1 (the `base` layer in combat) and `TTT_60` is not
0. Entries of the tenth session: `0x08946110`, `0x0894660C`, `0x08946658` (24.6); the eleventh session
added `0x08901E10`, `0x08901ECC`, `0x089CFA54`, `0x089D1788`, `0x089DADDC` (section 25). Wrapped bodies are
not in the function table, so the write watchpoint attributes their writes to a neighbouring function.
A wrapper may also replace the function entirely (the task-tree walkers of 25.1 are reimplemented in
C++ and call the guest methods with `psp_llamar`).

### 24.9 Overlay bytes in guest memory are not the patched file [CD]

The recompiled code of an overlay comes from `juego/overlays/*.elf` (what `mapa.py` and `generar.py`
read), but the bytes the game copies into the overlay bank come from the PACKFILE entry, which the port
serves from `assets/`. A patch to an overlay therefore changes the code that runs and never the bytes in
guest memory. Consequences: a patch to **data** inside an overlay (a constant loaded with `lw`/`lwc1`) has
no effect; never test an overlay patch by reading guest memory.

### 24.10 Still at 30 Hz in combat (open) [C-1] (superseded by section 25)

- VFX: all at double speed. Candidates [?] for the particle update/draw: `0x08899EF4` (switch on 19 at
  `0x0889A5F8`), `0x0889AF68` (`0x0889AFEC`), `0x0889C054` (`0x0889C0F0`); the last two are called in pairs
  from `0x08896D60/0x08896DE0`, `0x0889D0B4/0x0889D13C`, `0x0889E2A0/0x0889E32C`. 19 = number of particle
  types in the VFX format. Particle delay and duration in the VFX files are frame counts.
- The Ready/Fight intro sequence (text advances per tick, voices play in real time).
- The teleport timing during a combo.
- The round timer (not measured).

## 25. Combat at 60: the task tree (VFX), the phase timer, the UI state counter and the action counters (porting session of 2026-09-21, eleventh)

Everything below was found by static analysis in the sandbox (capstone plus the generated C++) and
checked with in-game reports of the eleventh session (`informe1` to `informe3` of that session).

### 25.1 The battle tick and the task tree [C], census [CD]

- The battle logic tick is `0x0885AC80` (one call per 60 Hz tick with the `base` layer). In order it calls
  `0x089107E8`, `0x08910A2C` (combat), `0x0887B9AC` (task tree update), `0x0885BFA0`, `0x0887BA50` (task
  tree post-update), `0x08911FF8`, `0x0887CAB8` twice, `0x08854414`, `0x088542F4`, `0x089BAA70`,
  `0x089ACD40`/`0x089AC608` (four times), `0x089ACDA8`, `0x08912128`, `0x089AF124`, `0x089AF33C`,
  `0x089AF48C`, `0x0887B234`. The battle draw is `0x0885AD48`.
- `0x0887B9AC` calls `0x0887D4F4`, `0x0887F058`, `0x0887B7EC`, the update walker `0x08901E10(root)` and
  `0x0887E6FC`. `0x0887BA50` calls `0x0887EB48`, the post walker `0x08901ECC`, `0x0887B9F0`, `0x0887DCA0`.
- **Node layout:** byte `+0x00` flags (bit 0 dead, bit 1 set after the first update when the class has a
  draw method, the draw walker requires it), `+0x04` first element of a list header, `+0x24` the node's
  child list header, `+0x28` class descriptor, `+0x30` next sibling, `+0x38` data pointer.
- **Class descriptor:** `+0x00` update, `+0x04` init, `+0x08` destroy, `+0x0C` post-update, `+0x10` unknown,
  `+0x14` draw. The walker stores the current object in `0x08A7D7D4` before calling update.
- **Update walker `0x08901E10`:** for each node of the list: call update if non-null; set flag bit 1 if
  the class has a draw method; read the next sibling; if dead, `0x08901D5C(node)` unlinks and frees it;
  otherwise recurse into `+0x24`. **Post walker `0x08901ECC`:** same order, calls `+0x0C`, skips dead
  nodes, recurses. **Draw walker `0x08902134`:** calls `+0x14` for nodes with flag bit 1, called from the
  battle draw.
- Object creation `0x0890267C` (class descriptor in `a1`, pool pointer `0x08A7D7D8`), kill `0x089026CC`
  (called from all over the effect code).
- **Census (`TTT_TAREAS=1`) [CD]:** 76 classes appeared in a combat; every update is in
  `0x08870000..0x08900000` (battle engine, never reads the step). 47 classes have no draw method, 1 or 2
  instances each, alive the whole combat (managers). The 29 classes with a draw method are the visible effects; six of them live the whole combat, the rest come and go. Update / post / draw / descriptor, in order of appearance:

  | update | post | draw | descriptor |
  |---|---|---|---|
  | `0x08893D50` | `0x08893F10` | `0x08893F34` | `0x08A7BFF0` (alive all combat, 2 instances) |
  | `0x088B1910` | `0x088B1948` | `0x088B1F4C` | `0x08A7C748` (all combat) |
  | `0x088D673C` | `0x088D6810` | `0x088D6E8C` | `0x08A7CE68` (all combat) |
  | `0x088F15F0` | none | `0x088F1ABC` | `0x08A7D2BC` (all combat, 2) |
  | `0x088FA424` | none | `0x088FA42C` | `0x08A7D420` (all combat) |
  | `0x088F1F30` | none | `0x088F2364` | `0x08A7D320` (all combat) |
  | `0x088B5674` | `0x088B5CAC` | `0x088B64A8` | `0x08A7C778` (from tick 95, 1 or 2) |
  | `0x088EBF8C` | none | `0x088ECAB0` | `0x08A7D1B0` |
  | `0x088C3D24` | `0x088C3FC0` | `0x088C461C` | `0x08A7C9F8` |
  | `0x088C9178` | `0x088C9408` | `0x088C946C` | `0x08A7CBD8` |
  | `0x088D9DB8` | `0x088DA094` | `0x088DA0B8` | `0x08A7CE98` (the most frequent, up to about 6 at once) |
  | `0x088E7A58` | `0x088E4DEC` | `0x088E571C` | `0x08A7D0B8` |
  | `0x088E94EC` | `0x088E8AC0` | `0x088E8AE4` | `0x08A7D158` |
  | `0x088A7870` | none | `0x088A7934` | `0x08A7C63C` |
  | `0x088A1AC0` | `0x088A1664` | `0x088A19F0` | `0x08A7C5A8` |
  | `0x088BAF80` | none | `0x088BB5B4` | `0x08A7C7F4` |
  | `0x088F2C04` | none | `0x088F2DA8` | `0x08A7D35C` |
  | `0x088F9C40` | `0x088F7DAC` | `0x088F9298` | `0x08A7D400` |
  | `0x088D1808` | none | `0x088D2C64` | `0x08A7CD8C` |
  | `0x088DB204` | `0x088DB370` | `0x088DB424` | `0x08A7CED0` |
  | `0x088EE130` | none | `0x088EE420` | `0x08A7D1E0` |
  | `0x088EFA60` | none | `0x088EFD3C` | `0x08A7D210` |
  | `0x088CAADC` | `0x088CADB8` | `0x088CAE04` | `0x08A7CC38` |
  | `0x088C9EF8` | `0x088CA1B4` | `0x088CA3E0` | `0x08A7CC08` |
  | `0x088A4D64` | `0x088A4B84` | `0x088A4C0C` | `0x08A7C5D8` |
  | `0x088F4868` | `0x088F4DA8` | `0x088F4F40` | `0x08A7D390` |
  | `0x088EEEB8` | none | `0x088EF1AC` | `0x08A7D1F8` |
  | `0x088F6AFC` | `0x088F6F04` | `0x088F6F50` | `0x08A7D3C8` |
  | `0x088D0330` | `0x088D05CC` (empty) | `0x088D05F0` | `0x08A7CCC8` (particle type 0) |

  The 47 classes without draw (update addresses): `0887CEC0 088870E4 0889445C 08895264 088A562C
  08895B68 08895EF0 088A1A98 088A4D40 088AC360 08896ECC 088C5854 088C5B84 088C958C 088CA540 088CAF24
  088FDF60 088C5530 088E4310 088EA864 088B6ADC 088BA0D0 088C4A1C 088F0888 088C7DE4 088BD990 088F3100
  088D2E78 088F0210 088F70EC 088DB6AC 088BD6D4 088BC89C 088C8BF4 088BA508 088F2A04 088F9524 088DA3A4
  088D082C 088E439C 088DFBCC 088DBE80 088E8DD8 088D1258 088C608C 088F00B4 08888928`.
  Which class is which effect (aura, ki charge, blast, hit spark...) is **not known yet**.

### 25.2 The VFX particle system, type 0 as the worked example [C]

- The three switch-on-19 functions of 24.10 are **per-type dispatchers**, not the update: the creation
  dispatcher (`0x08897xxx..0x08899xxx`) creates the object of each type and sets its delay and duration;
  `0x0889AF68` destroys per type; `0x0889C054` is another per-type method. 11 distinct type modules
  serve the 19 type values. The per-frame work is the class update called by the task tree (25.1).
- Type 0 creation: `0x088D083C` creates the object (descriptor `0x08A7CCC8`); particle record `byte[0x05]`
  (delay) goes through `cvt.s.w` to setter `0x088D0CA8` (data `+0xEA0`), `byte[0x06]` (extra duration) to
  `0x088D0CF0` (`+0xEA4`). Both are tick counts (not seconds).
- Type 0 descriptor: update `0x088D0330`, init `0x088CECEC` (memset `0xF10` of data, converts several
  shape times with `x 30.0`), destroy `0x088CEFF8`, post `0x088D05CC` (empty), `+0x10` `0x088D05D4`, draw
  `0x088D05F0`.
- Type 0 update per tick: `+0xEA0` delay `-= 1.0`; `+0xEA4` duration `-= 1.0`; `+0xE9C` emission countdown
  `-= 1.0` (emits with `0x088CE7D0` when it reaches 0); `+0xEA8 += 1.0` compared to `+0xEAC` (= value x 30);
  `+0xE94` age `+= 1.0` compared to `+0xE98` life (= seconds x 30). 16 particles of `0xD0` bytes at
  `+0x1A8`, updated by `0x088CF4DC`.
- The emitter config builder `0x088CE9F4` mixes units: fields multiplied by 30 (seconds to ticks: `+0x58`,
  `+0x5C`, `+0x84`, `+0x88`, `+0xA0`, `+0xF0`, `+0xF4`), fields multiplied by pi (angles), and fields copied
  raw that are **per-tick rates**, e.g. `+0x7C`: the particle adds it to `+0x6C` every tick and wraps at
  the integer count `+0x64` (texture animation speed).
- Counts in the effect code: `30.0` loaded 46 times in `0x088BA000..0x08900000` and 9 times in
  `0x08895000..0x088BA000`; `1/30` 7 times; float field counters `+/- 1.0` 38 + 12; integer field
  counters `+/- 1` 74 + 71 (the integer count includes stack variables).
- **Consequence:** real 60 fps VFX needs work per class: the `x 30` conversions to `x 60` (then every
  `+/- 1.0` counter is automatically right), per-tick rates halved (like `+0x7C`), tick counts doubled
  (like the delay and duration bytes), and velocities/integrations halved where they are per tick.

### 25.3 The battle phase timer [C], fix confirmed [CD]

- `0x089CFA54(timer, f12 = seconds, f13 = from, f14 = to)`: `+0x08` = seconds x 30, `+0x0C` = (to - from) /
  ticks, `+0x10` = from. `0x089CFAA0(timer)` steps it: `+0x08 -= 1.0`, value += rate, returns done. It lives
  in the generic range but is written in 30 Hz ticks.
- Callers: 15 in the battle phase manager (`0x08905F60..0x0890A008`: durations seen 0.8, 2.0, 10.0, 1.2,
  3.5, 1.1 s) and 4 outside (`0x089BBCE8`, `0x089BE6F8`, `0x089BFB70`, `0x089BFC4C`; a 1.00 s start comes
  from `ra 0x089BFB78` at the battle load, not corrected).
- The phase manager (`0x089053xx`) runs one phase function per tick from a table indexed by
  `[0x08A7D880]` (`0x63` ends). The intro phase (`0x08909840..0x08909A60`, return `0x08909980`) has a
  sub-state at `+4`: state 0 shows "Ready" through the HUD (`0x0885AC68` returns the HUD `0x08A7B850`,
  vtable `+0xA0`) and starts the 2.0 s timer; when it ends it calls HUD `+0x160` (the "Fight" text) and
  moves on.
- Fix (wrapper on `0x089CFA54`): when the caller is in `0x08900000..0x0890FFFF`, the seconds are doubled.
  Confirmed: the "Fight" text appears 2 s after "Ready" as in the original.

### 25.4 The generic UI state counter and the Ready/Fight sounds [C], fix confirmed [CD]

- UI base class tick `0x089D16BC(obj)`: calls the handler of the current state (index `+0x48` into the
  table at `+0x44`), then `+0x54 += 1` (**frames in the current state, one per call, not scaled by the
  step**). `+0x5C` set means reset `+0x54`; a pending state `+0x50` different from `+0x48` becomes current
  and resets `+0x54`. Helpers: `0x089D177C` (`+0x54 == 0`, 180 callers, "first frame of the state"),
  `0x089D1788` (`+0x54 >= a1`, 4 callers). A direct `+0x54 == 10` compare at `0x089DC424` is not handled.
- In menus this counter always ran at 60 per second (the menus ran at 60 on the PSP); in combat it ran at
  30. So only combat needs the correction.
- The Ready/Fight text object: class vtable `0x08A71690` (entries `{int16 this-adjust, pad, fn}` from
  `+0x08`), constructor `0x089DAC90`, built by the HUD manager `0x089D4E00` and kept at manager `+0x80`.
  Update `0x089DAE44` calls `0x089DADDC(row, frame = +0x54, slot)` twice; `0x089DADDC` looks up the table
  `0x08A71730` (16-byte rows of two `{int32 sound, int32 frame}`, `0xFFFF` = none) and starts the sound
  when the frame matches. `set_row` is vtable `+0x90` = `0x089DB550` (`+0x70` = row, then `0x089D15F0`);
  vtable `+0x88` `0x089DB44C` starts a row and caches the step as a float in its animation `+0x10`.
- Rows: 0 `{0x563 at 0, 0x564 at 60}`, 1 `{0x567}`, 2 `{0x568}`, 3 `{0x565}`, 5 `{0x565}`, 6 `{0x568}`,
  8 `{0x565}` (all at frame 0). Measured [CD]: `0x563` plays when the text appears ("Ready?"), `0x564`
  exactly when "Fight" should be heard. `LISTA_PACKFILE.txt` names entry 1380 (`0x564`) `aud_ready`, so
  the sound id is not directly the PACKFILE index (off by one) [C-1].
- Sound start: `0x0883A430(a0 = manager [0x08A78EE8], a1 = 2, a2 = 5, a3 = id, t0, t1)`.
- Fix (wrappers): `0x089DADDC` in combat acts only on even frames and uses half the frame; `0x089D1788` in
  combat doubles `a1`. Result [CD]: `0x564` now 2012 ms after `0x563`, voice and text in sync.
- "In combat" in the runtime = the task tree update walker ran within the last 2 frames of the display
  frame counter `0x08A78E14` (`batalla_activa()`).

### 25.5 The fighter action state counters [C] (not fixed)

- Combatant `+0x408` = sub-state of the current action, `+0x40C` = ticks in that sub-state, incremented by
  1 per tick by each action function itself and compared to constant tick counts.
- Teleport in combo (circle): action function `0x08954980` (`s7 = a0 + 0x408`, `s6 = a0 + 0x40C`). The
  vanish sub-state counts to 8 (`slti 8`, 8 ticks = 0.27 s at 30 Hz, now 0.13 s), at count 2 it sets an
  animation (`0x08915C54` with `+2`), then the next sub-state calls the jump `0x08945CE4`.
- 57 instructions `addiu rX, rY, 0x408` / `0x40C` in `0x08800000..0x089BFFFF`: about 29 action functions
  (dash, teleport, guard and others).
- A half-rate counter is not acceptable (equality tests such as `== 2` would fire twice; an attack spawn
  would repeat). The plan is to double the compared constants at every compare site of these counters, as
  a new `parche60.py` layer generated by pattern search, with a report of every site to review before it
  is applied.

### 25.6 Other findings and open points

- `0x0899F488..0x0899F7BC` and `0x089A17C4`: character stat values divided by 30 (`div ... 0x1e`) and then
  used by `0x0899E494`; probably per-tick rates of per-second stats (ki or health regeneration) [?]. If so
  they run at double speed at 60; not measured.
- The round timer was not located; whether the default combat has a time limit must be asked to him.
- The 30 Hz gate of the runtime (the update and post walkers run battle classes on even ticks only) makes
  every VFX and manager of the tree correct in speed but updated at 30 Hz; attached effects did not show
  jitter in his test. He said the VFX "se sienten bien, solo a veces da la sensación de que están
  acelerados pero no del todo".

## 26. Combat at 60, twelfth session: node pools, VFX creation, the attack control slots, cameras, turning, timer candidates (porting session of 2026-09-22)

Everything here was found by static analysis in the sandbox (capstone plus the generated C++) and by the
`TTT_NODOS` traces of the twelfth session. Confidence tags as in the header.

### 26.1 Task tree nodes, pools and creation [C]

- `0x089021F4 (a0 parent/owner, a1 node count, a2 data bytes per node)` creates a **class pool**: `a1`
  nodes of `0x40` bytes plus `a1` data slots of `(a2+3)&~3` bytes, returns the pool struct (`0x18` bytes:
  `+0x10` node base, `+0x14` data base, `+0x0C` free list). The data slot size is **not stored**; the
  runtime records it by wrapping this function (`pool_tam`). Every battle class has its own pool, created
  at battle load. Node fields set here: `+0x02` index (half), `+0x20` pool, `+0x34` next free, `+0x38`
  data pointer (fixed for the node's whole life).
- `0x0890267C (a0 parent, a1 class descriptor, a2 init argument)` takes a node from the class pool,
  links it under the parent and calls the descriptor `+0x04` init. 75 call sites (61 functions), almost
  all short "spawn" helpers of the effect code. `0x089025C8` (called from it) resets node flags to `0xFC`
  and node floats `+0x10..+0x1C` to `0,0,0,1`.
- `0x08901D5C (a0 node)` frees a node (class `+0x08` destroy, then back to its pool). Called by the update
  walker for dead nodes and directly from `0x0887B470` (5), `0x0887C05C`, `0x08895DD4`, `0x088C5B8C`,
  `0x08901CA8` (subtree free) and `0x08901F44`.
- `0x089026CC` sets the dead flag (bit 0 of node `+0x00`).
- The draw walker is `0x08902134` (flag bit 1 required, then masks `node+0x04` against `0x08901C68()` and
  `0x00E00000`); `0x08901F44 (a0 root, a1 mask 0/0x800/0x1000/0x2000/0x4000/0x8000)` is a second walker
  that calls descriptor `+0x10` by render pass. The only other reader of flag bit 1 is `0x08876E48`.
- Class descriptor layout confirmed: `+0x00` update, `+0x04` init, `+0x08` destroy, `+0x0C` post,
  `+0x10` pass callback, `+0x14` draw. Of the 76 battle classes, 29 have a draw method (list in 25.1);
  of the 47 without draw, most updates are empty (`jr ra`, 8 bytes) or tiny forwarders to
  `0x08897458`; the real ones are `0x08895B68`, `0x088B6ADC`, `0x088C608C`, `0x088DB6AC`, `0x088A562C`
  (26.3), `0x08888928` (spawner).
- Scale of the per-class conversion (measured): the update/post paths of the 29 drawn classes reach
  **525 functions**; in them there are about 100 float `+=`/`-=` accumulators, **79 multiplicative
  per-tick updates** (`x *= k`, damping and growth), 85 integer counters, plus VFPU integration. Particle
  update `0x088CF4DC` alone has `+0xA4 = +0xA4 * (a + b*t)` damping and `+0xC0 += 1.0` against the
  emitter `+0xA0`. This is why a mechanical conversion is not safe and why the 30 Hz gate exists.

### 26.2 Fighter to effect API [C]

Most-called effect entry points from fighter code (`0x08910000..0x08990000`): `0x088B7158` (18 calls),
`0x088DB75C` (14), `0x088D4CE0` (11), `0x088DB7CC` (8), `0x088C4BA0` (6), `0x088C96E4`, `0x088E9DA4`,
`0x088E9F7C`, `0x088EA154`, `0x088EA45C`, `0x0888A35C`, `0x088C77F8` (4 each). The ki blast / beam
family: `0x0892A814` (fighter) calls `0x08894E50 -> 0x08894D14`, which reads the attack record (`+0x14`
seconds `x 30.0` truncated into the slot `+0x28`, default 60 when the type byte `+4` is 0), sets
`[0x08A7C010]+4 + slot*0x140 +0x530`, calls `0x088A53A0` (creates the **control slot node**, class
`0x088A7870`, descriptor `0x08A7C63C`) and then `0x0890267C` for the **charge node** (class `0x088A1AC0`,
descriptor from the table at `0x08A7C044 + 12*type`).

### 26.3 The attack control slots (charge and launch) [C], behaviour at 30 Hz gate [CD]

- Manager pointer at `0x08A7C620` (created by `0x088A551C`, freed by `0x088A55DC`): `+4` table, `+8`
  count; each slot is 16 bytes: `+0x00` **state** (bits read by the effects), `+0x04` **requests**.
- Readers: `0x088A5374 (a0 slot)` returns `+0x00`; about 140 call sites, all in effect code
  (`0x08894E94..0x088BC604`), including the charge node update `0x088A1AC0` (`bit 2` starts the charge
  visuals, `bit 4` ends the charge and moves to launch) and the node flag word `+0x00` of its data
  (`0x40`, `0x100`, `0x800`, `0x10`).
- Request writers: `0x088A5448` (sets request bit `2`, clears state bit `8`; called from `0x0887E02C` x2,
  battle code at 60, and from effect code `0x088A87AC`, `0x088AC384`), `0x088A5488` (request bit `4`
  unless state bit `8`; from `0x08896514`, `0x088ADDE4`, `0x088AE230`), `0x088A54C0` (request bit `8`;
  from `0x088C7A58`), `0x088A54F8` (request bit `0x10`; from `0x0892A814`, the fighter).
- The slot node class `0x088A7870` (update: clears data bit `0x10`, then `0x088A5730` -> `0x088A5838`
  or `0x088A748C`) turns requests into state; its init `0x088A5670` clears the slot `+0x04`.
- The manager class `0x088A562C` (a battle class with no draw) **clears the `+0x00` state of every slot
  on each update**: states are one-update pulses.
- Measured with `TTT_NODOS=1` under the global 30 Hz gate (twelfth session, informes 12, 14, 16): all
  state changes appear on odd ticks (written on even, update, ticks); requests `+0x04` are never seen
  non-zero at the start of the update walker (written and consumed inside one tick). **The birth parity of
  the slot/charge pair decides the outcome**: born on an even tick -> state `0x40` then `0x4` (launch),
  charge visuals missing, launch works; born on an odd tick -> state `0x2` (charge) and never `0x4`,
  charge shown, no launch, the charge node `0x088A1AC0` stays alive (hundreds of ticks) until another
  effect clears it. Normal lifetimes: charge node about 205 to 210 ticks, slot node 210 or 241.
  Launch node class `0x088EE130` (descriptor `0x08A7D1E0`, created from `0x088E9BEC`) appears only in
  the good cases.
- Other classes seen in every kamehameha: `0x088BAF80` (from `0x088BA204`), `0x088D9DB8` bursts of 6 to
  8 (from `0x088DA3E4`), `0x088E94EC` (from `0x088E8E18`), `0x088F2C04`, `0x088F9C40`, `0x088D1808`,
  `0x088DB204`; `0x088B5674` (aura, from `0x088B6D3C`) lives the whole combat.

### 26.4 Camera advances in combat [C], fix confirmed [CD]

Two camera-script frame advances run every display frame (outside the task tree) and added `2.0` per tick:
`0x0887F0D4` (`lui a0, 0x4000` in `0x0887F058`, the combat camera, frame at `+0x7D0` of the camera
object, setter `0x089AA57C`, getter `0x089AA4C4`) and `0x089AA684` (same constant in `0x089AA5D4`, the
generic camera player, called from `0x089ACDA8`). Both changed to `1.0` (`0x3C043F80`) by the
`parche60.py` layer `camara`. Map intro and character intro cameras now match their 60 fps animations
(he confirmed). Attack cameras were already fine.

### 26.5 Facing turn [C], fix confirmed [CD]

`0x08944A48 (a0 = combatant - 0x40, f12 max step, f13 rate)` turns the facing `+0x54` toward the
movement direction (wraps with `pi`, `2 pi`). At 60 the turn was twice as fast; a wrapper keeps half of
the angular change (`angulo()` wrap). The homing dash wrapper no longer halves `+0x54` itself.

### 26.6 Teleport counters [C], fix untested

In the teleport action of `0x08954980` (sub-state `+0x408` 0 = vanish, 1 = jump) the counter `+0x40C`
(`s6 = a0 + 0x40C`) is compared: `== 1` through `$fp` (fp holds 1 for the whole function, also used as a
boolean, so it is not touched), `== 2` at `0x08954B98` (`ori a1,zero,2`), `< 4` at `0x08954BA0` and
`0x08954C4C`, `< 8` at `0x08954C54` and `0x08954C80`. The `parche60.py` layer `acciones` doubles the last
five. The other action functions (EBOOT_TTT 25.5 list) use `+0x408` as base and read the counter as
`4(base)`, sometimes through registers copied from `a0`; the automatic scan of the twelfth session missed
those forms, so a proper dataflow scan is still to be written.

### 26.7 Round timer: candidates ruled out [CD]

- `0x0A90F914` (+1 per frame): a fighter-side counter written by `0x089107E8` (fighter tick), reset by
  `0x0890F470`. Not the timer.
- `0x0A917FF4` (-1 per frame, value about 218): with `TTT_ESCRITURA` plus `TTT_FIJAR=500` the HUD clock
  kept running; the report was empty (no write and no `fijar` line, so the watch may not have caught a
  write at all). Almost certainly not the timer.
- `0x08A78E14`/`0x08A78B04` are frame counters; `0x0A92094C`-like floats `+1.0` per frame are animation
  frames. A quick search found no integer division by 30 or 60 in the battle overlay; the float `-1/30`
  search of that session was flawed (it missed `lui`+`ori` constants) and proves nothing. The timer is probably an integer seconds value plus a frame sub-counter, or lives in the HUD
  code of the battle overlay (`13933_366D`). Next: find it from the HUD digit drawing (the HUD number
  sprites) instead of memory scans.
- The watch tool's host-to-guest attribution (nearest table entry below the host RIP) is not reliable:
  one report named `0x08860FBC`, which cannot write that address. The twelfth session added `fn` and `ra`
  from the thread context to each watch line.

## 27. Combat at 60, thirteenth session: animation events, the round clock, the rush camera (cman), the aura bit, the action counter users (porting session of 2026-09-22)

Found by static analysis in the sandbox (capstone plus the generated C++) and checked in game with the
thirteenth-session reports. Confidence tags as in the header.

### 27.1 The animation event block [C], behaviour at 60 [CD]

- `0x089B1A58 (a0 = entity)` runs once per tick per animated entity (callers `0x08930974` fighter,
  `0x0890CBE4`, `0x089AF2A4`) and rebuilds the event block at **`entity + 0xCC0`** from the animation
  track at `entity + 0xB60` (`+0x00` pointer to the animation data, `+0x138` current frame, `+0x13C`
  previous frame; events at `anim + 0x94 + 16 i`: 64-bit flags, `+8` frame (u16), `+10` index, `+12`
  param; count at `anim + 1`).
- Window: `lo = int(prev + 1/60)`, `hi = int(cur + 1/60)`; **if `lo == hi` then `lo = hi - 1`**. An event
  at frame `F` fires when `lo < F <= hi` (`lo <= F` when `lo <= 0`). A held frame re-fires its events on
  every tick. At 30 the fighter animation advanced 2 authored frames per tick (the data is 60 fps), so the
  equal case only happened on paused animations; **at 60 (1 frame per tick after the `anim` layer, less
  in slowed animations) every event fires on two consecutive ticks** whenever the advance is under 1.
- Block layout (offsets from `entity + 0xCC0`):

  | offset | content |
  |---|---|
  | `+0x00..+0x08`, `+0x10..+0x18` | two vectors of the positional event (from the animation, the second scaled by `+0x24`) |
  | `+0x0C` | param of the positional event |
  | `+0x1C` (s8) | count of positional events **of the whole animation**, not of this tick |
  | `+0x1D` (s8) | index of the positional event (-1 none) |
  | `+0x1E` (s8) | number of events fired this tick (max 8) |
  | `+0x1F` | bool of the positional event |
  | `+0x20` | index from `0x089B16C0` of the group masked by `0x08A6FEA0/A4` (stale when the group does not fire) |
  | `+0x24` | float scale |
  | `+0x28 + 8 i` | 64-bit flags of event `i` (lo word first) |
  | `+0x68 + 4 i` | param of event `i` (OR of params of events with equal flags) |
  | `+0x88/+0x8C` | accumulated flags, rewritten by every `0x089B15F0` call |
  | `+0x90` | written by `0x089B1650` |

- Queries: `0x089B15F0 (a0 entity, a2/a3 mask lo/hi)` ORs the flags of this tick's events into
  `+0x88/+0x8C` and returns `(acc & mask) != 0`; `0x089B1650` ORs the params of events matching a mask
  into `+0x90`; `0x089B16C0` turns a bit mask into an index. Zero globals `0x08A6FE80/84`.
- Readers of `0x089B15F0`: effect code in the tree (`0x08894670..0x08895000`, slot node
  `0x088A5C5C..0x088A7240`, `0x088AFD20..0x088AFE6C`, `0x088F57B8..0x088F6658`) and fighter code
  (`0x08929FC8..0x0892D700`, `0x08930410`). The fighter also reads `+0x1C` directly (`0x0891CA98` and
  neighbours in `0x0891..0x0892`).
- The attack control slot node `0x088A7870` (26.3) sets **every** slot state bit (`0x2`, `0x4`, `0x10`,
  `0x20`, `0x40`, `0x80`, `0x100`, `0x200`, `0x400`) with `state |= bit` after a `0x089B15F0` query on the
  attacker; its big body is `0x088A5838`. The twelfth-session parity pattern (charge or launch, never
  both) was the 30 Hz gate missing half of these one-tick events [CD].
- Retention in the runtime (thirteenth session) [CD]: the tree sees on its tick the union of the events of
  the skipped tick and the current one, and the block is restored after each walker. Copying the
  positional fields broke rush cameras [CD]; only the event list and accumulators may be merged.

### 27.2 The round clock [C], fix confirmed [CD]

- `0x089056BC (a0 = clock)`: `+0x00` frames (u32, +1 per call), `+0x04` hours, `+0x06` minutes, `+0x08`
  seconds, `+0x0A` milliseconds (s16 each). Per call `ms += {34, 32, 34}[frames % 3]` (100 ms per 3 calls =
  1/30 s), carries to s, min, h; caps at 9:59:59.999 (`v0 = 1`).
- Two clocks in the phase manager object `[0x08A7D880]`: `+0x108` (via `0x08905590`) and `+0x118` (via
  `0x089055A0`), both ticked by `0x0890580C` (called from `0x08908EBC`), which then checks the time limit:
  `0x08858720` returns 1 when the limit index `[0x08B48A20 + 0x10]` is 0 (no limit); otherwise
  `0x088586FC` returns the limit in seconds from the halfword table `0x08A7B840`, compared with
  `min * 60 + s`; remaining time in `+0x0C` (s16). `0x0890569C` resets a clock.
- At 60 one call of two (per clock address) gives real time (runtime wrapper, confirmed with a stopwatch).

### 27.3 The rush camera (cman) [C], behaviour [CD]

- Camera slots: array at `[0x08A7E248]`, stride `0x130` (`n * 0x130`); fields `+0x7A0` camera animation,
  `+0x7D0` frame, `+0x7D8..+0x7E4` cleared on start, `+0x7E8` flags, `+0x80C` byte (disabled), matrix at
  `+0x720`.
- `0x089AA460 (a0 animation, a1 slot)` starts an animation in a slot. Callers: `0x0887ED74` (attack
  camera request) and the helpers `0x089AABCC..0x089AADC4` (phase manager intro cameras, fighter
  `0x08919F08..0x08919F58`).
- `0x0887EC84 (a0 request)` is the attack camera request; called from `0x088A3D7C` (beam class, below) and
  `0x08888A38`.
- `0x089AA5D4 (a0 slot)` is the per-tick player (called from `0x089ACDA8` at 60): advances the frame by
  `1.0` (layer `camara`, was `2.0`) only when flag `0x4` of `+0x7E8` is set and the battle state bits at
  `[0x08B48A20 + 0x5C60/64]` match `0x08A6FAB8..`; `0x089AA7BC (a0 slot)` returns 1 while bit `0x1` of `+0x7E8` is set
  (playing) and, when bit `0x2` is set (finished), stops the slot with `0x089AA2E8` and returns 0. Queried
  by the always-alive class `0x088F1F30` (`0x088F215C`, `0x088F25B4`) and the fighter (`0x0892FFA8`).
- The beam/rush class `0x088A4D64` (update; post `0x088A4B84`, draw `0x088A4C0C`) sets bit `0x800` of its
  data `+0x580` when the attacker's byte `+0xE92` or `+0x1034` is non-zero (`0x088A4E58..0x088A4E80`),
  then `0x088A3D40` requests the camera once (sets bit `0x20`). `+0x1034` is set to 1 by the fighter at
  `0x08970E10` for one tick; `+0xE92` has no direct writer found (written through a computed base or by
  `0x089D357C`, which uses the table `0x08A70E90`).
- Under the 30 Hz gate the request was missed on half of the rush attacks [CD]; retaining both bytes from
  the skipped tick for the walkers fixed it 8 of 8 [CD].

### 27.4 The aura visibility bit [C], defect open [CD]

- The aura class `0x088B5674` (descriptor `0x08A7C778`: update `0x088B5674`, init `0x088B5498`, destroy
  `0x088B5628`, post `0x088B5CAC`, draw `0x088B64A8`) reaches 23 functions `0x088B2058..0x088B5CAC`; no
  `x 30` constants in its update, draw or init (the timing lives in the callees and the data).
- The draw only runs when bit `0x2` of `entity + 0xA60` of its fighter (list `0x08B61178`) is set
  (`0x088B65AC`). The update kills the node when bit `0x2` of its own data flags is set (`0x088B5C40`).
- The fighter function `0x08930378` (called by `0x08930908` from `0x0890CC6C`, every tick) clears bit
  `0x2` of `+0xA60` when event flag `0x100` fires (mask `0x08A6CEB0`) and then sets it when event flag
  `0x04000000` fires (mask `0x08A6CEA0`). `0x08930AA8..0x08930AC8` also clear it when the animation
  pointer or its frame count is zero. Other writers of `+0xA60`: `0x088FFA40`, `0x08911FA4`, `0x0893538C`
  (set bit 2) and many clears.
- The flight aura flickers with and without the gate [CD]. [C-1]: the "off" and "on" events sit on
  consecutive authored frames; at 30 both fired in the same tick and cancelled; at 60 they fire on
  different ticks and the aura is hidden for one tick per loop.

### 27.5 Users of the action counter `+0x40C` [C]

A dataflow scan (bases `+0x408`/`+0x40C` from any register, loads of `4(base408)` and `0(base40C)`,
compares against immediates and constant registers) found only five functions; the other action
functions use only the sub-state `+0x408`. There are no direct `lw rX, 0x40C(rY)` loads.

| function | compares (original) | layer |
|---|---|---|
| `0x08954980` teleport | `== 2` (`0x08954B98`), `< 4` (`0x08954BA0`, `0x08954C4C`), `< 8` (`0x08954C54`, `0x08954C80`) | `acciones`, confirmed |
| `0x08955310` teleport (twin) | `== 2` (`0x08955528`), `< 4` (`0x08955530`, `0x089555DC`), `< 8` (`0x089555E4`, `0x08955610`) | `acciones`, confirmed |
| `0x0896764C` | `< 2` (`0x0896772C`), `< 6` (`0x08967780`) | `acciones2`, reverted |
| `0x0897244C` | `< 6` (`0x0897252C`) | `acciones2`, reverted |
| `0x08973994` | `< 7` (`0x08973DE4`, `0x08973FD0`, `0x08973FFC`), `< 3` (`0x08973FC8`) | `acciones2`, reverted |

The last three call the teleport jump `0x08945CE4` (and `0x08973994` a family `0x0896F368..0x0896F758`);
doubling them broke the cman sync of rush attacks [CD], so they are rush sub-actions timed against the
camera [C-1]. `0x08945CE4` sets the position from a target given by `0x089414CC` and an offset table
`0x0898DB5C` (one-shot jump) and clears the velocities.

## 28. Combat at 60, fourteenth session: the aura class, the render slot table, positional event spans, the teleport snap, the 30/60 dual build (porting session of 2026-09-22)

Found by static analysis in the sandbox (capstone plus the generated C++) and checked in game with the
fourteenth-session tests. Confidence tags as in the header.

### 28.1 The aura class `0x088B5674` [C], conversion confirmed [CD]

- Descriptor `0x08A7C778`: update `0x088B5674`, init `0x088B5498`, destroy `0x088B5628`, post
  `0x088B5CAC` (empty), draw `0x088B64A8`. The update calls `0x088B540C` (colour), `0x088B446C`
  (intensity and first particle system), `0x088B2EAC` (second particle system), `0x088B4EF0` (render
  slots, 28.3) and `0x089026CC` (kill when data bit 2 is set). One node per fighter, alive all combat.
- **Intensity state machine** (`0x088B446C`, `a0` = node data): `+0x2C` state (1 ramps `+0x4C` by +0.15
  up to 1.0 and sets `+0x44 = 1.2`; 2 counts `+0x40 += 1.0` up to the global `[0x08A7C794]+0x19C`, then
  state 3 and flags `+8 = +0xC = 1`; otherwise `+0x4C -= 0.1`, `+0x44 -= 0.2` down to 0 and 1.0);
  `+0x3C = +0x4C * [..]+0x1A4`; two levels with acceleration (`+0x50/+0x54` with flag `+8`, `+0x58/+0x5C`
  with flag `+0xC`: velocity `+= 1/g`, level `+= velocity`, capped at 1; or level `-= 1/g` to 0); `+0x38`
  `+= 1/[..]+0x194` or `-= 1/[..]+0x198` with flag `+0x28` (3 sets data bit 2 at 0, the kill). All per
  tick in 30 Hz units.
- Before the loop, while `+0x24 < 10`, `0x088B3F54(a0, owner, +0x24, 0)` then `+0x24++` (one-time
  initial emission per bone slot).
- **First particle system**: list `[0x08A7C790]+0x14`, particle `fp`: byte `+7` owner, `+9` bone slot,
  `+5` type (32-byte config at `[0x08A7C798] + 32 type`). Per tick: position anchor from the bone
  (`+0x1D0 + 16 bone` minus `+0x90 + 16 bone`, times `+0x34`) into a stack vector; velocity `+0x80`
  plus terms from `+0x90` and `+0xA0` weighted by life fractions, normalised/clamped (VFPU `vrsq`,
  `vcmp`), stored at `0x088B4A38`; speed `+0x30 = (+0x30 + k) * (0.2 t + 0.8)` (`0x088B4A64`,
  `0x088B4A74`); offset `+0xB0 += velocity * speed` (`0x088B4AD8`); `+0x1C += +0x24`, `+0x20 += +0x28`
  (clamped at 0); position `+0x50 = anchor + offset` (set, `0x088B4AF0`); colour `+0x60..+0x6C += +0x70..+0x7C`
  with a saturate destination prefix (`vpfxd 0x55`, `0x088B4C38`); life `+0x10 -= 1.0` (`0x088B4C44`)
  compared with `+0xC`. Stage changes by the life fraction call `0x088B34B0` and `0x088B32E4` and set new
  rates `+0x24 = -+0x1C / life`, `+0x28 = -+0x20 / life`; near the end `+0x7C = -(+0x6C - g) / (life+1)`.
  Each particle spawns its successors once (flag 4) through `0x088B3F54`, whose count is
  `1 + trunc(distance / spacing)` between the stored and current bone position; dead particles go to a
  free list and the pool count `+0x34` (max 45) drops.
- **Second particle system** (`0x088B2B54` via `0x088B2EAC`, which spawns 12 at first): list
  `[0x08A7C790]+0x20`; per tick while age `+8` < life `+0xC`: position `+0x30` = stored anchor (`+0x330 +
  16 slot` of the node, copied each tick) plus an attraction term (set, `0x088B2CCC`), offset `+0x50 +=
  dir +0x60 * speed +0x1C` (`0x088B2D00`), speed `+0x1C = (+0x1C + g t) * g2 t` (`0x088B2D20`,
  `0x088B2D30`), position `+= +0x50` (set, `0x088B2D40`), spin `+0x10 += +0x14` with wraps at +/-pi
  (`0x088B2D6C`; `0x088B2D7C`, `0x088B2DA8` are the wraps), alpha `+0x7C += +0x8C` clamped at 0
  (`0x088B2E24`, fade rate set once as `-alpha / g` when `life - age <= [..]+0x1BC`), age `+8 += 1.0`
  (`0x088B2E4C`); respawn with `0x088B296C` (init `0x088B25A8`) when age reaches life.
- `0x088B540C` sets `+0x60 = combatant-side float +0x1034 * 0.0517`, capped at 0.7 (a set), and calls
  `0x088B50B4`, which selects the aura colours from the fighter state returned by `0x0898D328`
  (states 8, 9, 10 special; tables at `[0x08A7C794] + 0x510/0x520/0x560/0x5A0/0xC60/0xC70/0xCB0/0xCF0`).
- Converted to real 60 with 26 `MEDIOS` stores (handoff 12.3); fluid in game [CD]. At 60 the aura lags
  behind the character [CD, his report]; cause not measured (handoff 14.2).

### 28.2 The real-60 VFX conversion mechanism [CD for the aura]

Per-tick accumulators keep their 30 Hz units and advance half of their change per 60 Hz tick
(`psp_medio`: `old + (new - old) / 2` at the store, only for listed store addresses and only while a
converted class runs). Float counters, rates, velocities and fades then last the original time; `x 30`
init conversions and data stay untouched. Derived sets, caps, resets, wraps, spawn/init code and stack
temporaries must not be listed. Details, rules and the runtime side in the handoff 12.2.

### 28.3 The per-frame render slot table [C], effect confirmed [CD]

- `0x08902848 (a0, a1, a2)`, `0x089028F0 (a0)` and `0x0890276C (a0, a1, a2)` append 16-byte entries to a
  table in the object at `[0x08A7D7D8]` (counter `+0x1A80`, running ids `+0x1A84`, `+0x1A88`) and return
  64-bit slot handles; the aura stores them at `+0x4D0..+0x4DC` of its data. `0x088B4EF0` reserves them
  every update, and once per table fill reserves `[0x08A7C790]+0x260 + ...` entries (flag `+0x260`).
- The table is emptied by a class still behind the 30 Hz gate; reserving on odd ticks as well shifted
  the slots of other effects: the map-coloured dust (small and big) flickered at 60 with the aura
  converted [CD]. Reserving on even ticks only while the gate exists fixed it [CD].
- Which class empties it was not identified. Every class to convert must be checked for calls into
  `0x089027xx..0x089029xx`.

### 28.4 Positional event spans in the animation event block [C]

Complements 27.1. On every call `0x089B1A58` resets `+0x1D = -1`, `+0x0C = 0`, `+0x1C = 0`, then walks
the events: every event matching mask `0x08A6FE80` (positional) increments `+0x1C`; when a positional
event's span `[start frame +8, next]` contains the window and `+0x1D < 0`, it copies the two vectors
(`+0x00..+0x08`, the second scaled by `+0x24` into `+0x10..+0x18`), the param `+0x0C`, the flag test
`+0x1F` and sets `+0x1D = index`. If none matched and `+0x1C > 0`, `+0x1D = -1 - (number of positional
events with frame <= current)`. So `+0x1C`, `+0x1D`, `+0x1F`, `+0x0C` and the vectors are **state of the
animation position**, valid on every tick; only `+0x1E`, `+0x28..` and the accumulators are per tick.
The fighter tests `+0x1D == -(+0x1C) - 1` ("every span passed", `0x0894FD50`); `0x0885BB30` acts while
`+0x1D >= 0` (with `entidad+0x16A0`).

### 28.5 The teleport facing snap [C]

The teleport actions `0x08954980` and `0x08955310` call `0x08943BF8 (f12 = pi, a1 = 2)`,
`0x08943F04 (f12 = pi, a1 = 1)` and **`0x08944A48 (f12 = pi, f13 = 1.0)` at `0x08954D3C`** (twin at
`0x08955844`/`0x0895620C`), then `0x08944EE0`: a one-shot turn of up to 180 degrees. `0x08944A48` adds
`0x40` to `a0`, turns the facing `+0x54` (combatant `+0x94` relative) toward the movement yaw with max
step `f12` and rate `f13`, wrapping with `pi` and `2 pi`. The runtime wrapper that keeps half of every
turn (26.5) makes this snap 90 degrees, the defect he reports. 57 call sites exist.

### 28.6 The 30/60 dual build [CD for the build, game test pending]

- `EBOOT.OLD` vs `EBOOT.OLD.60`: 66 differing words; `13933_366D.elf` vs `.60`: 1 word (`0x08A81524`
  area, vblanks per frame). All from `parche60.py` (layers `base`, `anim`, `mov`, `acciones`,
  `camara`).
- Functions that differ (19): EBOOT `0x0887F058`, `0x08915CE8`, `0x08915D08`, `0x08915D30`,
  `0x089431B4`, `0x08944E64`, `0x0894F4CC`, `0x0894FBF0`, `0x0894FE80`, `0x089503C8`, `0x08954980`,
  `0x08955310`, `0x0895742C`, `0x0895853C`, `0x0896FA70`, `0x089AA5D4`, `0x089B3210`, `0x089C488C`;
  overlay `0x08A81518`. The original `0x08915D0C` (fighter animation speed setter, moved by the `anim`
  layer) exists only in the original image.
- `generar.py` emits both bodies and a dispatcher on `psp_fps60()` (`TTT_COMBATE_FPS`, default 30). At 30
  the battle step is 2 again, so every runtime wrapper (`combate60()`) is off: the original game.

### 28.7 `TTT_LOD` had two readers [CD]

`gpu.cpp` (`lod_tipo`: 3 to 5 restore the mesh of far characters drawn as points; 1 and 2 mean 4) and
`gpu_gl.h` (`glr_verlod`: a debug view that paints the LOD level instead of the texture). Exposing
`TTT_LOD=4` as a default showed only flat colours; the debug view reads `TTT_VERLOD` now.

### 28.8 The outline correction and internal scale [C]

`gpu.cpp` `sprite()` (around line 1782): when `ke > 1` and `TTT_BORDE < ke`, sprites displaced by the
outline pass by less than `1.5 ke` pixels are moved back to `TTT_BORDE / ke` of the displacement, i.e.
the outline is `TTT_BORDE` internal pixels thick. The perceived thickness therefore depends on the
ratio of internal to window resolution: tuned at x8 on a 1920 x 1200 window, it ghosts at x2 to x4 and
is uncorrected at x1 and whenever `TTT_BORDE >= ke`. A thickness in window pixels
(`k = TTT_BORDE * 480 / destination width`, for every `ke`) removes the dependency (not done yet).

## 29. Combat at 60, fifteenth session: combo teleport, facing turn, render slot table, aura visibility, floating bob, network imports (porting session of 2026-09-22/23)

Confidence tags as in the header. Found with the write watchpoint, bisect runs and static reading.

### 29.1 The combo teleport action `0x0896CF60` [CD]

- The teleport done by pressing circle during a combo. Not a jump: a fixed-duration move.
- Countdown in `combatant+0x408` (`s2 = a0 + 0x408` at `0x0896CF78`): set to 7 at `0x0896D060` (delay
  slot of a branch to `0x0896D160 sw a0,(s2)`), `0x0896D148`, `0x0896D15C`; `0x0896D2B8` loads 7 into
  `a0` for the first-tick test `bnel a1(count), a0` at `0x0896D30C` (first tick computes the target and
  direction in `0x0896D310..0x0896D470`, sin/cos by VFPU).
- Every tick: `count -= 1` (`0x0896D474..7C`); if the new count `>= 2` (`slti a0,a0,2` at `0x0896D480`):
  speed `f12 = 0x08949044(a0, 0x089A15D0(a0, 0x12), pi, 6.0)`; else `f12 = 0` and when count == 1
  (`bne a0, s5=1` at `0x0896D4C0`) `sb s4, 0x160C(s0)`. Then `0x089452C8(a0, f12, 10000.0, 2, 5, 7)`
  and, when `+0x400 & 2` is clear and `+0xDDA | +0xF7C`, `position += 0x0893F304(...)` at `0x0896D528`.
- `0x089452C8(a0, f12 speed, f13 accel, a1, a2, a3)`: `0x08943BF8(pi, a1)`, `0x08943F04(pi, a2)`,
  facing turn `0x08944A48(0.628, 0.3)`, `0x08944EE0(a3)` (direction from angles), `0x08944E64(f12, f13)`
  (speed toward f12 by f13, position += direction * speed; the `mov` layer halves the advance).
- At 30: 5 moving ticks at speed v, then 2 stopped ticks. At 60 without correction: same 7 ticks at v/2,
  half the arc (lands at the opponent's side). Layer `acciones5`: 7 -> 14 at the four sites and
  `slti 2 -> 4` at `0x0896D480`; at 60, 10 moving ticks at v/2 and 4 stopped: identical [CD].
- Residual: the `+0x160C` flag is set at 60-tick 13 instead of 12.
- `0x08949044(a0, f12, f13, f14)` returns a speed: if `+0xDDA | +0xF7C`, compares `f12 * 0x0893F598(f14)`
  with `f13 * f0` and clamps [C]. Not a turn step.

### 29.2 Other teleport and jump functions [C]

- `0x08954980` / `0x08955310` (teleport actions with the pi snap at `0x08954D3C`/`0x08955844`), jump
  `0x08945CE4` (callers `0x08954CA0`, `0x089556DC`, `0x089677A0`, `0x089679B4`, `0x08973E10`,
  `0x08982A9C`) and `0x08945DD0` (caller `0x0897254C` in `0x0897244C`): **none is used by the combo
  teleport** (traces never fired).
- `0x08945CE4`: position += `0x089414CC` (point of the opponent chosen by state `+0x984`) minus
  `0x0898DB5C` (own offset), clears velocities.
- `0x08945DD0`: angle = opponent facing `+0x54` (or the `+0x3E0` block when `+0x3F0 & 0x40`) + pi/2,
  wrapped by 2 pi; offset = (sin, cos) * (radius of both via `0x0898DB08`) / 2; mirrored by `+4`.
- Counters of `0x0897244C` (6 at `0x0897252C`) and `0x08973994` (7, 3, 7, 7) are in layers `acciones3`
  and `acciones4`, **not applied** (not the combo teleport; `0x08973994` is likely a rush sub-action).

### 29.3 The render slot table, corrected [C]

- The table object is `[0x08A7D7D8]` (reserve functions `0x08902848`, `0x089028F0`, `0x0890276C`;
  counter `+0x1A80`, running ids `+0x1A84` from 0x80, `+0x1A88`).
- **`0x0887BAA4(a0)`**, the render step of every battle tick (called from `0x0885AD8C` with `a0 = 1`):
  `0x08887A28`; if `0x089B721C()` then **`0x08902A94` consumes** the table: for each entry
  `0x08902A40(obj, idA, idB)` stores `obj` into the array at `0x08AF0100 + 4 * (id & 0x1FF)` through
  `0x08808720` (when `obj+0x54`) and `0x0880873C` (when `obj+0x58`); then **`0x08902B40` resets** it;
  then `0x0887FCAC`, `0x08838054`, the draw walker `0x08902134`, `0x08838120`.
- So the table is emptied every tick, not by a gated manager (28.3 was wrong on that point). The dust
  flicker of the fourteenth session came from the aura reserving on odd ticks ids `0x80..` that the gated
  classes had reserved on the even tick, remapping `0x08AF0100[id]`.
- The aura's shared slot group (`[0x08A7C790]+0x288..`) is reserved once, flag `[0x08A7C790]+0x260`
  (set at `0x088B504C`); nothing but initialisation clears it. Read by the aura draw path `0x088B5CD0`.
- Runtime: `TTT_RANURAS` (default on) skips the reset on the even tick's render while the gate exists,
  so the odd tick consumes the same table and the aura may reserve every tick.

### 29.4 Flight aura visibility and the classes it needs [CD]

- Bit 2 of `fighter entity+0xA60` gates the aura draw (`0x088B65AC`). During flight it does not change
  (watch: set by `0x089155B0` at combat start, one 7-frame clear by `0x0890AC50` from `0x0891222C`, set
  again from `0x0890AF04`), same at 30 and 60. The flicker was not this bit.
- Setters/clearers of that bit: `0x088FFA18(slot, on)` (20 callers in effect classes
  `0x0889F900..0x088CCF0C`), `0x08911F9C` (set), `0x08935384` (set), `0x08930AA0`/`0x08930AC8` (clear),
  `0x08930378` (clear on event `0x02000000`, set on `0x04000000`, masks at `0x08A6CE98`/`0x08A6CEA0`),
  which only runs from `0x08930908` when byte `+0x1770` of its object is set (never in flight).
- The flicker disappears when the drawn classes `0x088C3D24` (descriptor `0x08A7C9F8`, post
  `0x088C3FC0`, draw `0x088C461C`) and `0x088C9EF8` (descriptor `0x08A7CC08`, post `0x088CA1B4`, draw
  `0x088CA3E0`), both born when flight starts, run every tick. Not converted (no `MEDIOS`).
- Census of the task tree in a training battle with flight (`TTT_TAREAS=1`): 52 classes alive from tick 1
  (managers without draw except `0x08893D50`, `0x088B1910`, `0x088D673C`, `0x088F15F0`, `0x088FA424`,
  `0x088F1F30`), the aura `0x088B5674` from tick 179, then effects born on demand.

### 29.5 The facing turn `0x08944A48`, exact at 60 [C, runtime confirmed]

`a0 += 0x40`; `diff = wrap(+0x94 - +0x14)` (combatant `+0xD4` target, `+0x54` facing); step =
`|diff| * f13`, at least `0x3D00ADFD` (0.0314), at most `f12`; moves by the step or snaps when `|diff|`
is smaller. The 30 Hz equivalent of two 60 Hz calls: proportional regime rate `1 - sqrt(1 - f13)`;
fixed-step regimes half the step. A call with `f12 >= pi` and `f13 = 1` is a one-shot snap (teleport
actions), never scaled. 57 call sites; the common continuous ones pass (0.628, 0.3) or (0.628, 0.5).

### 29.6 The floating bob `0x089477B4` [CD]

`0x089477B4(combatant)`: `+0x60..+0x6C = 0`; while floating (`+0xDF8 | +0xF9A` and `+0xE06 | +0xFA8`),
phase `+0xE8 += pi/30` (`lui 0x3DD6` at `0x0894783C`) wrapped by 2 pi; otherwise the phase returns to
0 or pi/2 by pi/30 per tick (`0x08947910`, `0x08947944`); `+0x64 = 2.0 * sin(phase)` at `0x08947994`
(the offset `0x08934AEC` adds to the drawn position). With `+0xCF4 > 0` (hit shake) `+0x60`/`+0x68` get
`±0.5 * (counter & 1)` times the facing sin/cos: alternates per tick. Layer `flotar` halves the three
phase steps (exponent only, `0x3C063DD6 -> 0x3C063D56`). The runtime wrapper zeroes `+0x64` when
`TTT_FLOTAR=0`.

### 29.7 The outline in window pixels [CD]

`gpu.cpp` `sprite()`: for textured sprites whose position minus UV is a small constant (the outline and
blur taps, under 1.5 native pixels), the UV is set to `floor(position) - d * k` with
`k = min(1, (TTT_BORDE / 2) * 480 / destination width)` horizontally and `272 / destination height`
vertically (`psp_ventana_destino`, the rectangle of the current fit mode). Thickness is then the same
number of window pixels at any internal scale.

### 29.8 Network imports (for master plan item 8) [C]

Imported by the program (`tablas.cpp`): `sceNetInit/Term`; `sceNetAdhocInit/Term`,
`sceNetAdhocPdpCreate/Send/Recv/Delete`; `sceNetAdhocMatchingInit/Term/Create/Delete/Start/Stop/
SelectTarget/CancelTargetWithOpt/SetHelloOpt/SendData/AbortSendData`; `sceNetAdhocctlInit/Term/
AddHandler/DelHandler/Connect/Join/Scan/GetScanInfo/GetState/GetPeerList/GetPeerInfo/Disconnect`;
`sceWlanGetEtherAddr`, `sceWlanGetSwitchState`. No PTP, no GameMode. No HLE exists yet for any of them.
Callers and the versus-WLAN overlay were not analysed. **Superseded by section 30 (sixteenth session): the
network layer, the WLAN menu flow and an HLE over UDP.**


## 30. The WLAN multiplayer, the PACKFILE index key, the script VM and kernel mailboxes (porting session of 2026-09-23, sixteenth)

Everything here was found while starting master plan item 8. Addresses are of the main module unless an
overlay is named. The tools used: `desensamblar`-style capstone dumps, the call graph of `programa.json`,
the write watchpoint and the new `TTT_IO_LOG` / `TTT_DISCO_ISO` / red traces (handoff 0.4).

### 30.1 The PACKFILE index size key is the 0-based index **[CD]**

- The decode loop at `0x0882FCF8` walks the table from its base with `s6 = base`, entry `k` (1-based) at
  `base + k*16`, and a counter `a1` that **starts at 0 for entry 1**: `size = raw ^ (k - 1)`,
  `tail(+0xC) = raw ^ (k - 1)`, `alt = raw ^ 0xAAAAAAAA`, `sector = (raw ^ header_word0) + data_sector`
  (`header_word0` is the `PacK` magic `0x4B636150`).
- Verified on three entries against the sizes the game requests from the ISO (`sce_lbn..._size0x...`):
  `3_system_es` 1741057 (old decode) -> 1741056 = `0x1A9100`; `18_menu_main` 1543811 -> 1543808 =
  `0x178E80`; `14_menu_title` mask 3. The old `^ i` decode was wrong by the mask `i ^ (i - 1)`
  (1, 3, 7, 15, ... bytes).
- Consequences found: `extraer_assets.py` had written every loose file with the wrong length (568 files
  on his assets: 31 short, 537 long); the runtime encoded `^ i`, which cancelled for untouched files and
  gave every assembled or edited entry 1 to 3 extra bytes. `Menus/Data/56_38.elf` (the WLAN overlay,
  index 56, mask 15) had lost its last byte, which broke the WLAN menu script (30.4). Fixed in both tools.

### 30.2 The network layer in the EBOOT **[C]**, flow confirmed by trace **[CD]**

- Every `sceNet*` / `sceWlan*` call lives in a thin C++ wrapper layer `0x08812990..0x088135D8` (one small
  class per call: constructor calls Init, destructor calls Term and frees). Wrappers: `sceNetInit`
  `0x088129B0`, `AdhocInit` `0x08812A24`, `AdhocctlInit` `0x08812AC8`, `AddHandler` `0x08812CD8`,
  `GetState` `0x08812B38`, `Connect` `0x08812B70`, `Disconnect` `0x08812BA8`, `Scan` `0x08812BE0`,
  `GetScanInfo` `0x08812C18`, `Join` `0x08812C50`, `GetPeerInfo` `0x08812C8C`, `DelHandler` `0x08812D20`,
  `MatchingInit` `0x08812D9C`, `MatchingTerm` `0x08812DD4`, `MatchingCreate` `0x08812E4C`, `MatchingDelete`
  `0x08812EA8`, `MatchingStart` `0x08812F04`, `MatchingStop` `0x08812F48`, `SelectTarget` `0x08812F8C`,
  `SetHelloOpt` `0x08813014`, `SendData` `0x08813058`, `AbortSendData` `0x08813090`, `PdpCreate`
  `0x08813178` (wrapper `0x08813154`), `PdpDelete` `0x088131CC`, `PdpSend` `0x08813228` (wrapper
  `0x08813208`), `PdpRecv` `0x08813290` (wrapper `0x08813258`), `WlanGetEtherAddr` `0x08813594`.
- The game's network module (state machines, lobby, matching, PDP users) is `0x08813B24..0x08819E2C` in
  the EBOOT (about 45 functions). PDP send users: `0x08814D4C`, `0x08815BF8`, `0x08817AAC`, `0x088182B0`,
  `0x08818340`; the only PDP recv user is `0x08817878`. `0x08817C58` polls the WLAN switch, the last error
  and the state every frame.
- The network object pointer is at **`0x08A78A28`** (getter `0x08811A58`). Fields: **`+0x2950` phase**
  (set only through `0x08817100(obj, phase)`; `0x088170F8` returns `obj+0x2950`), **`+0x29A0` event bits**
  (set by the adhocctl handler), **`+0x29A4` last error**. The mailbox polled by `0x0881231C` is at the
  object pointed by its `a0`.
- The adhocctl handler registered by the game is **`0x08811F5C`** -> `0x0881138C` -> `0x08816F7C(obj,
  event, error)`: jump table at `0x08A68260` for events 0..8; event 1 (connected) sets bit 1 of `+0x29A0`,
  event 2 (disconnected) bit 2, event 3 (scan done) bit 4, event 0 stores the error.
- Matching callbacks: client (mode 2) **`0x08811F9C`**, host (mode 1) **`0x088120B8`**; 9th argument of
  `sceNetAdhocMatchingCreate` at `0($sp)`. `MatchingCreate` args from `0x08812E04`: mode, max peers (16 in
  client mode, 5 in host mode), port 1, rx 0x400, hello 1 s, keepalive 2 s, init count 3, rexmt 0.5 s.
  `MatchingStart`: optlen in `t1`, opt in `t2` (the host's room data is 0x1D4 = 468 bytes).
- Client callback event table at `0x08A67350` (event 1..13): 1 HELLO copies 0x1D4 bytes, 3 LEAVE, 4 DENY
  (4 bytes), **6 ACCEPT copies 0x20 bytes** (the accept data is required), 7..10 go to a common handler,
  11 DATA copies 0x1D4 bytes, 2/5/12/13 ignored. Each event is copied with its 6-byte MAC and posted to the
  mailbox that `0x0881231C` drains with `sceKernelPollMbx`.
- Overlay **`56_38`** holds the WLAN menus (`0x08AB31DC`, `0x08AB38D8`, `0x08AB6B5C` call the utility
  wrappers; `0x08AADEB8` is the "Conectando" screen that calls `0x08811544` -> `0x08817CB8` (phase 1)
  when the phase is <= 0; `0x08AB809C` / `0x08AB8608` set the scene through `0x089C34AC`). Overlay
  `17_11` only checks the WLAN switch (`0x08A81EC8`).

### 30.3 The WLAN session flow, as traced with two instances **[CD]**

1. Enter the menu: `sceNetInit`, `AdhocInit`, `AdhocctlInit`, `AddHandler(0x08811F5C)`; the phase goes
   0 -> 1; `GetState`, `WlanGetEtherAddr`, **`Connect("DBG00222")`** (fixed lobby group), event 1.
2. `MatchingInit`, `MatchingCreate(mode 2 client, 16 peers)`, `MatchingStart`: phase 4, room list.
   Rooms come from HELLO events (468 bytes of room data each).
3. Create a room: `MatchingStop/Delete`, `MatchingCreate(mode 1 host, 5 peers)`, `MatchingStart` with the
   468-byte room data: phase 7.
4. Join (client): `GetPeerInfo(host)` polled until valid, `SelectTarget(host, 0x74 bytes)`: phase 5. The
   host gets REQUEST (116 bytes), accepts with `SelectTarget(child, 0x20 bytes)`, gets ESTABLISHED. The
   client needs **ACCEPT (with the 0x20 bytes) then ESTABLISHED**: phase 6, the player appears in the room
   on both sides.
5. Host: `SetHelloOpt` + `SendData(child, 468)` (updated room data), DATA_ACK; on "confirm members":
   `SetHelloOpt`, `AbortSendData`, `SendData`, phase 8, then **`MatchingStop/Delete/Term`,
   `Disconnect`, and `Connect("OQANGET")`** (a private game group, 7 characters): phase 10, then
   `PdpCreate(port 0x20, 0x100)`: phase 12.
6. Client: gets two DATA (468) and BYE, phase 8, `MatchingStop/Delete/Term`, `Disconnect`, **`Scan`**,
   `GetScanInfo` (needs the private group in the list), **`Join`** that group: phase 11, `PdpCreate(0x20)`.
7. PDP handshake in the private group: both poll `PdpRecv` non-blocking every frame; the client sends
   1-byte packets to the host MAC port 0x20; the host answers one 1-byte packet. Phases host 12 -> 14 ->
   16 -> 18, client 11 -> 13 -> 15 -> 18; the host calls `GetPeerInfo(child)`.
8. **Last test (end of the sixteenth session):** both reach phase 18, then phase **17** within about the
   same frame, `PdpDelete`, `Disconnect`, "Te has desconectado. Volverás al menú principal" (handoff 0.5).
   Cause found statically right after (30.6): the peer timeout check reads `sceKernelGetSystemTimeWide`,
   which had no HLE (always 0).

### 30.4 The script VM used by the menus **[C]**, confirmed by watchpoint **[CD]**

- Interpreter `0x08843C04`: instruction word at `stream+0x64`, opcode = low 10 bits (< 0x33), type =
  bits 10..14 (`+0x6C`), **argument count = high 16 bits**; the arguments are copied to `+0x7C` onward by
  `0x088443B0` (read u32 from `stream+8` base plus `+0xC` position, then advance). Opcode table at
  `0x08A68F50`. A bogus instruction with 23 or more arguments overwrites the object's own function
  pointer (`+0x8C`) and vtable (`+0xD4`): that is how the WLAN black screen looked (1980 calls to address 0).
- Opcodes seen: `0x2C` jump-if-false (pops, adds args[0] to pc), `0x2A` jump, `0x2E` native call by
  index, `0x00` push/typed operand, `0x19` compare (pushes the result), `0x28`, `0x30`. The script stack
  pop writes to `0x08B3F580` (`0x0884447C`).
- Script objects: the manager at **`0x08B62DA0`** (global pointer `0x08A7F778`, static constructor
  `0x089D0988` -> `0x089D0820`, base `0x0884E6EC`), 6 script slots of `0xF8` bytes from `+0x1C8` (array
  constructor `0x08A5A8E0` with `0x0884DAEC`, vtable `0x08A69270`, method `+0x28` = `0x0884E344`), updated
  every frame by `0x0884EAE4` (from the main loop `0x088044B0`) -> `0x0884DA44` -> `0x08844AF0` ->
  `0x08841BA8` -> `0x08843C04`.
- Natives: table at **`0x08A78FA0`**, filled at run time by `0x0884CADC`; dispatcher `0x08844C24` (output
  buffer `0x08B3FA80`). Native 1 = `0x0884B8D8` (sends an event id to the manager, `0x0884EC6C`), native
  0x30 = `0x0884BA44` (reads the scene index through `0x089C34B4`). The scene object is at `[0x08A7EA50]`:
  `+0x18` scene index (read `0x089C34B4`, written `0x089C34AC`), `+0x14` other index (`0x089C34A0`).

### 30.5 Kernel mailbox semantics the game relies on **[CD]**

- `sceKernelPollMbx` must return **`0x800201B2` (SCE_KERNEL_ERROR_MBOX_NOMSG)** when empty and never wait;
  `0x0881231C` loops until it gets that code. The runtime used to treat Poll as Receive (wait, then
  `0x800201A8`), which froze the main thread forever. Fixed in `hilos.cpp` (`psp_mbx_sondear`).

### 30.6 Phases, the error path and the peer timeout check **[C]**

- Phase writers (`0x08817100(obj, phase)` callers): 11 `0x088140BC`, `0x08817D78` (also 12); 12
  `0x0881522C`; 13 `0x08814D4C`; 14 `0x08815BF8`; 15 `0x08814718`, `0x08814AD4`; 16 `0x08815610`,
  `0x08815954`; **18 = error**, set by **`0x08817390`** (clears the error with `0x08816F74(obj, 0)` then
  phase 18), called from every network state machine on failure (`0x08813B24`, `0x08813D44`,
  `0x088140BC`, `0x08814718`, `0x08814C20`, `0x08814D4C`, `0x08814FD8`, `0x0881522C`, `0x0881548C`,
  `0x08815610`, `0x08815AB0`, `0x08815BF8`, `0x08816860`, `0x08817878`, `0x08817AAC`, `0x088182B0`,
  `0x08818340`, `0x088188B0`); also `0x0881715C` (from `0x088171C0`). **17 = disconnect**, set by
  `0x08817CD4` (called through `0x08811568` from overlay `56_38` screens and `0x08A2BC94`), which then
  deletes the PDP socket and disconnects.
- **Peer timeout check `0x08817E1C`** (called in the host's phase-16 function `0x08815610`): for every
  player slot (`0x08819D00(list, n)`, state byte `+0x46`, 0 empty, 3 lost), `GetPeerInfo(slot+0x40)` into
  a 0x98-byte buffer; if it fails, or if `sceKernelGetSystemTimeWide() - info.last_recv(+0x90)` exceeds
  the 64-bit threshold at `0x08A68258` = **`0x01C9C380` us (30 s)**, the slot is marked lost (`+0x46 = 3`)
  and the caller goes to phase 18. So `last_recv` must share the time base of
  `sceKernelGetSystemTimeWide`. Before the sixteenth-session fix the HLE of `GetSystemTimeWide` was
  missing (returned 0), and every real `last_recv` looked 30+ s old. **Fix confirmed in the seventeenth
  session [CD]**: both instances stay in phase 16 and reach character select and combat.

## 31. WLAN battle, network stopwatch, sound bank registry and the volatile preload (porting session of 2026-09-23, seventeenth)

### 31.1 `sceKernelGetSystemTimeWide` users and the network stopwatch **[C]**, fix confirmed **[CD]**

- Only network code imports it (stub `0x08A669E4`): `0x088134A0`, `0x088134CC` (a stopwatch) and
  `0x08817EF0`, `0x08817FF8` (the two peer timeout checks, 30.6). No regression risk elsewhere.
- Stopwatch: `0x08813494(sw)` stores the start time, `0x088134C0(sw)` the current time,
  `0x088134EC(sw, lo, hi)` returns `elapsed > threshold`. Callers of the compare: `0x0881437C`,
  `0x088148D8`, `0x08814D90`, `0x08815554`, `0x08815C48`, `0x088162CC` (and overlay `0x08AB744C`);
  every threshold read (`0x08A67880`, `0x08A67938`, `0x08A67AA0`, `0x08A67E20`, `0x08A68038`) is
  **30 s**. With `GetSystemTimeWide = 0` these never fired; now they only fire on a real 30 s stall.

### 31.2 Traffic after phase 16 **[C]**, confirmed up to combat **[CD]**

- Phase 16 is the session running (the highest phase written); 18 error, 17 disconnect (30.6).
- Game messages go through `0x08811490` (called from overlay `56_38`, the WLAN menus) -> `0x08817AAC`:
  PDP type byte 5 plus up to 0xFF bytes of data, to the MAC at `0x08A68250` = `FF:FF:FF:FF:FF:FF`
  (broadcast). Measured size: 47 bytes (`0x2F`).
- Every frame the main loop `0x088044B0` polls `0x08811448` -> `0x08817878`: non-blocking `PdpRecv`
  through the wrapper `0x08813258` (buffer `obj+0x108`, length 0x100, timeout 0, nonblock 1); packets
  from a MAC that is not in the player list (`0x08819D60` returns -1) are discarded; any error other
  than would-block (`0x80410709`) goes to phase 18. `PdpSend` wrapper: `0x08813208`.
- Loss tolerance is low: a lossy transport ends in "Te has desconectado" mid-combat (seventeenth
  session, the Windows UDP reset problem of the port).

### 31.3 The WLAN battle sets the step itself **[CD]**

- Normal battle entry `0x089C488C` (EBOOT): saves the step, sets the half-rate flag `0x08A78A98 = 1`,
  sets the step with `poner_paso(2)` at `0x089C48B0` (patched to 1 by layer `base`), calls `0x0885A9EC`.
  Exit `0x089C4910` clears the flag and restores the step.
- **WLAN battle entry is a copy in overlay `56_38`**: `0x08AB7E88` (step 2 at **`0x08AB7EC8`**), exit
  `0x08AB8260`. Unpatched, the WLAN combat ran the 60 code at step 2: half speed, and the round clock
  looked right only because step 2 disables the runtime wrappers. Layer **`red`** of `parche60.py`
  (1 word, 2 -> 1) fixes it; `generar.py` emits `b55_08AB7E88` twice (`56_38 ... 1 dobles 30/60`).
- The setter reached by `jal` is **`0x08837A00`** (`sw` to `0x08A78E0C` at `0x08837A08`); callers:
  `0x0883E66C`, `0x089C48AC`, `0x089C4938`, `13933_366D` `0x08A81520`/`0x08A815C4`, `56_38`
  `0x08AB7EC4`/`0x08AB828C`, `7_7` `0x08A826C8`/`0x08A82758`. Other direct store: `0x088377AC`.
- Readers of the half-rate flag `0x08A78A98` (purpose unknown [?]): `0x08823BF8`, `0x088246AC`,
  `0x0882472C`, `0x08827518`, `0x08827A5C`, `0x0882866C`, `0x08828FFC`, `0x0882B7B4`, `0x0882EBA4`.
  Normal and WLAN battles both set it, so it is not what differs between them.

### 31.4 The sound bank registry **[C]**, confirmed by probe **[CD]** (see also 18)

- Engine object pointer at `0x08A78A48` (`lui 0x8A8; lw -0x75B8`). Bank = lowest set bit of a mask
  (`0x0881A3D4`). Row table **`0x08B4EAF0`, 28 bytes per bank**: `+0x00` engine bank id (-1 = none),
  `+0x0C` PPHD pointer, `+0x10` VAG pointer, `+0x14` own copy (allocated), `+0x18` mute byte.
- Pak header of a bank is **big-endian** (read with `wsbw`): part count, part offsets, end offset.
  Measured for `sfx_battle`: 2 parts, `0x40` (vag), `0x91F40` (pphd), end `0x94DC0` (609728 bytes).
- Register: `0x0881B0C4(mask, pak, copy)` -> **`0x0881A520(engine, mask, pak, copy)`**. With `copy = 1`
  it allocates (`0x089BFD60`, size by mask from `0x0881A4A0`: `0x20` 512 KB, `0x40..0x200` 1 MB) and
  copies both parts; with **`copy = 0` the bank is used in place**. Then `0x08A5E820(out, pphd, vag)`
  adds it to the engine table of 128 at `0x08B4501C` (errors `0x80450001` not initialized,
  `0x8045000A` null pointer, `0x8045000F` table full) and stores the id in `+0x00`.
- Unregister: `0x0881B118` -> `0x0881A408` (engine `0x08A5E8D0`); free with copy: `0x0881B0F0` ->
  `0x0881A73C`.
- Play: `0x0881B170(mask, sound)` -> `0x0881B13C` -> **`0x0881AB5C(engine, mask, sound, ...)`**: returns
  -1 if `+0x00 < 0`; volume `0x0881AA74` (scaled by a config float from `0x0883A9F0`), pan
  `0x0881AAF4`; mute byte `+0x18` forces volume 0; then **`0x08A5E928(bank id, bank index, sound, 0x40,
  0, params, id = bank << 8 | sound)`** returns a channel mask; the voice record goes to
  `0x08B4ECB0 + 20 * channel`.
- Inside `0x08A5E928` (under the lw mutex `0x08B45220`): `0x08A5FACC(pphd, sound, &list)` checks the
  `PPHD` magic and the `PPPG` block at `pphd + [+0x10]` (`0x08A5FC68`), the entry is `pg + 0x20 + 4 *
  sound`, `-1` = no sound; for each layer `0x08A5FA2C` (the `PPTN`/`PPVA` blocks, `0x08A5FBD8`,
  `0x08A5FB48`), a layer is used when the request key is within `[+0x10, +0x14]`; `0x08A5F300` builds
  the request (`0x08A5F578`), finds a free channel (`0x08A60DB0`, records of 0x68 bytes at `0x08B45678`,
  count `0x08B45664`) and keys it on.
- Mute: `0x0881B27C(mask, value)` -> `0x0881ADFC` (writes `+0x18`, updates live voices). Callers:
  `0x0881B2A8` (clears mask `0x3F0`, from `0x0885A868`), `0x08909134` (**mutes bank 0x10** under a
  battle condition, restored by `0x0885A868`), `0x08A17B84`.
- Battle banks as registered (probe, training): bank 1 (system, copy 1), bank 2 (menus, copy 1),
  **bank 0x10 = entry 13267 (0-based) `Battle_UI/sfx_battle.pak`, copy 0, at `0x0E1EE080`** (loaded at
  `0x089C4B08` with `0x08830274(0x08B5F0C0, 0x33D3)`, registered at `0x08855E98`), banks `0x40`, `0x100`,
  `0x20` (fighters and map, copy 0, at `0x0E282E40`, `0x0E382E40`, `0x0E482E40`).

### 31.5 The volatile-memory preload **[C]**, the damage measured **[CD]** (cause found in 32.1: a bug of the port, not of the game)

- `0x0883F4E0` is a per-frame state machine (state `[0x08A78F54]`, item index `[0x08A78F50]`, item table
  `0x08B2F4C4` with 16 bytes per item: object, ?, destination, ?; progress `[0x08B2F4C0]`). Start: the
  object's method `+0x10` returns the PACKFILE **entry index** (16 bits) and `0x08830470` starts reading
  it into a **64 KB ring** (control at `[0x08A78F70]`: `+0x08` buffer `0x08B2F580`, `+0x0C` bytes
  available, `+0x10` size `0x10000`, `+0x14` read offset, lw mutex at `+0x1C`). Copy state: under
  `sceKernelVolatileMemLock`, `sceKernelMemcpy(dest + progress, ring + offset, min(available, to end))`.
- `0x0883FD10` clears the whole volatile block with `sceKernelMemset` (the size `VolatileMemLock`
  returns; 32 MB at `0x0E000000` in the port).
- **Measured in the port**: the preload left `Battle_UI/sfx_battle.pak` with **6488 bytes at zero between
  `+0x10811` and `+0x94DB3`**, including the whole PPHD at `+0x91F40`; the same with the entry served
  from the ISO (`TTT_DISCO_ISO`) and from `assets/`. Sound lookup `0x08A5FACC` then failed for every
  sound of the bank (no `PPHD` magic) and every request returned no channel: all common battle SFX
  (hits, landings, flight, ki charge) were silent. Characters and map banks were fine.
- The watchpoint on `0x0E27FFC0` saw only zero writes: the memset (`0x0883FD10`) and a copy from the ring
  (`0x0883F4E0`, `ra 0x0883F7DC`). So the ring already held zeros there. **Cause not found** [?]: most
  likely the ring is consumed before the reader thread has written that part (a completion signalled
  before the data lands in the port's async read), which would fit scattered zeros rather than a
  missing tail. Other preloaded entries may be damaged the same way without being noticed.
- The runtime restores the bank (seventeenth session): if the PPHD magic is missing when the bank is
  registered or a sound is requested, it copies entry 13267 from the virtual disc over the pak and logs
  `sonido: banco de batalla restaurado ...`. Confirmed: battle SFX audible again [CD].

## 32. Streaming reader, the port's disc bug, WLAN lockstep and the power struggle (porting session of 2026-09-23/24, eighteenth)

### 32.1 The `sfx_battle` zeros were a bug of the port's virtual disc **[CD]**, fixed

- Measured per stage in the port: the loader thread's `sceIoRead` already returned the zeros; the ring
  and the consumer copied them faithfully (0 unwritten, 0 misaligned bytes). The whole-entry read of the
  same entry was correct; only reads that did not start at the entry's first sector failed.
- Cause: in `disco.h`, empty PACKFILE entries (0 sectors) share their LBN with the next entry. Entry 13266
  (`battle_ui_it`, an empty filler) shares the LBN of 13267 (`sfx_battle`). `disco_leer` found the span
  with `lower_bound` and stepped back **one** span; with an unstable sort the empty span could sort after
  13267, so any read past the first sector skipped 13267 and returned zeros (the port's marks `TTTWAV`
  and the patched PPHD were exactly the non-zero bytes lost). It also explains the failure with ISO data.
- Fix: stable sort by (LBN, sectors) and step back over empty spans. After it every preload item is exact.
  **The game's preload and ring logic are correct**; 31.5's "[?] ring consumed early" is withdrawn.

### 32.2 The streaming reader and the volatile preload **[C]**, confirmed by probes **[CD]**

- `0x08830470(loader, request, entry)` creates a job (vtable `0x08A68A58`: `+0x0C` `0x0883133C`, `+0x14`
  process `0x088313B4`) and sends it to one of two loader mailboxes (`loader+0` or `+4`, chosen by
  `request+0x45`). Loader object `0x08B5F0C0`. Other callers: `0x0883B104`, `0x0883BE28`, `0x0883CB98`,
  `0x0883D8BC` (AT3 players), `0x0883F6A8` (preload).
- Job: `+4` entry, `+8` fd, `+0xC` state, `+0x10` bounce buffer (default `0x08B4F0C0`, 64 KB), `+0x14` file
  position, `+0x18` entry size (from the index, `0x08AF3254 + 16*i`). Open `0x08830B40`: `sce_lbn` path,
  `sceIoLseek` to the position. Process: free = size - available; read `min(free, remaining, 0x10000)`
  with `sceIoRead` into the bounce buffer (call site `ra 0x08831584`), then under the request's LwMutex
  (`+0x1C`) copy into the ring at the write offset (`ra 0x08831680`), `available += n`. At the end,
  `sceIoClose`; `request+0x3C` set restarts from `request+0x40` (loop).
- Request (`[0x08A78F70]`): `+0x00` state (3 done), `+0x08` ring `0x08B2F580`, `+0x0C` available, `+0x10`
  size `0x10000`, `+0x14` read offset, `+0x18` write offset, `+0x1C` LwMutex, `+0x3C/+0x40` loop, `+0x44`
  cancel, `+0x45` mailbox selector.
- Consumer `0x0883F4E0` (state `[0x08A78F54]`, item `[0x08A78F50]`, progress `[0x08B2F4C0]`): state 1 resets
  the item index and sets up the request, state 2 sets up the next item, both call the item object's
  method `+0x10` for the entry index and start the job; state 3 copies `min(available)` from the ring to
  `(base + progress) & 0x1FFFFFFF` under `sceKernelVolatileMemLock` (`sceKernelMemcpy`, `ra 0x0883F7DC`),
  item done when the ring is empty and the request is done. Callers: `0x0883FC8C`, `0x0884013C`,
  `0x0885633C` (right after the volatile memset `0x0883FD10` at `0x08856328`), overlay `13933_366D`
  `0x08A94664`.
- A training battle preloads: 13263 `battle_ui_es` (2 023 552 bytes at `0x0E000000`), 13267 `sfx_battle`
  (609 728 at `0x0E1EE080`), the two fighter SFX paks (`0x0E282E40`, `0x0E382E40`) and the map SFX
  (`0x0E482E40`).
- `sceKernelLockLwMutex(CB)` / `UnlockLwMutex` have no HLE in the port; harmless with the cooperative
  scheduler (no yield inside the sections).

### 32.3 WLAN session phases, the in-battle lockstep and the sync check **[C]**, confirmed by trace **[CD]**

- Phase setter `0x08817100(obj, phase)` (`obj+0x2950`), error `0x08817390` -> 18, disconnect -> 17
  (`0x08817D04`), back to 0 (`0x08815150`). Measured sequences: host 0, 1, 4, 7, 8, 10, 12, 14, 16;
  client 0, 1, 4, 5, 6, 8, 9, 11, 13, 15. Writers seen: 1 `0x08817CC0`, 4 `0x08813C18`, 7 `0x08818DD0`,
  5 `0x08818FA8`, 6 `0x08816428`, 8 `0x08819560`/`0x0881614C`, 9 `0x088169BC`, 10 `0x088169D8`, 11
  `0x088144A4`/`0x08817DB8`, 12 `0x0881536C`/`0x08817DC8`, 13 `0x08814E7C`, 14 `0x08815E48`, 15 `0x08814B0C`,
  16 `0x0881598C`.
- **Phase 12 (host, `0x08815BF8`)**: confirms every peer (slot state `+0x46`: 1 waiting, 2 ready, 3 lost),
  sends each ready peer a 1-byte PDP packet; stopwatch `0x088134C0` (start/now) and `0x088134EC` (expired
  against the 64-bit threshold at `0x08A67E20` = 30 s); fails if the stopwatch expires with a waiting slot,
  the peer check `0x08817E1C` fails, a send fails, or no slot is ready. Then phase 14.
- **Phase 14 (host `0x08815610`) / 13 (client `0x08814718`) is the in-battle lockstep**, not a resync:
  `obj+0x10` is the frame number; `0x0881548C` gathers the four players' inputs for that frame; while one
  is missing a 30 s stopwatch runs (expired -> slot lost -> 18); when complete, **the sync check**
  `0x088155C0` (host) / `0x08814674` (client) compares the value at `+4` of every player's entry and
  goes to 18 if any differs (`ra 0x08815854` host, `0x088149D4` client, both in the same frame).
  Missing inputs for 1 to 5 frames are normal and recover.
- Phase 16 (host) / 15 (client) is between rounds or scenes; every round or scene change goes
  16 -> 12 -> 14 (host), 15 -> 11 -> 13 (client). Scene (sub-index `+0x14` of `[0x08A7EA50]`): 0 menus,
  1 before combat, 2 combat.
- `sceNetAdhocMatchingCreate` returns the context id (1), not an error.
- **[CD]** Disconnection at the power struggle is this sync check failing: at 60 fps the two instances
  stop computing the same state when the beams clash (3 of 4 runs with a clash; none in 2 minutes of
  normal combat). **[C-1]** The struggle at 60 is not deterministic across instances (tick parity or
  the runtime's 30 Hz VFX gate), the same defect that makes it run fast.

### 32.4 The power struggle action **[CD]** location, **[C]** reading, fix pending

- Action function `0x08974B8C..0x08975530` (617 instructions, no direct `jal`: reached through the action
  table). Combatant `+0x408` is its tick counter: `0x089751F0` loads it, `+1` per tick, stores it, and
  `slti 0x97` at `0x089751FC` ends the phase at **151 ticks (5.03 s at 30, 2.5 s at 60)**. Watch report:
  `+0x408` = 1, 2 by `0x0896F680` (frame 6058), 0 by `0x08915470`, then 1..86+ once per 60 Hz frame from
  `0x08974B8C` (frames 6077 onward, WLAN, 60 fps).
- Other thresholds in the same function: `slti` with `0x105`, `0x10C`, `0x127`, `0x12E`, `0x149`, `0x150`
  at `0x08974D74..0x08974DB4` and again at `0x08975380..0x089753C0` (variable not identified yet; likely
  the struggle's own phases or a second counter). After the end test it compares `+0xDD4` with
  `+0x1528` and writes `+0xEA0`/`+0x11E4` (winner or result, [?]).
- Classes born at the clash (task census): `0x088C83CC` and `0x088C886C` (small, likely contact sparks).

## 33. The RNG and the WLAN sync check, the shake, class descriptors and the power struggle (porting session of 2026-09-24, nineteenth)

### 33.1 The random number generator **[C]**, counter confirmed by trace **[CD]**

- Mersenne Twister. State array at **`0x08B40E00`** (0x9C0 bytes = 624 words), index at **`0x08A7E8B0`**,
  and a **call counter at `0x08A7E8B4`**.
- `0x089C0130(seed)` seeds it; `0x089C03DC` reseeds from the clock and **zeroes the counter**;
  `0x089C02B4()` returns the next word (regenerates the block when the index reaches 0x270);
  **`0x089C044C(n)` is the bounded draw**: `counter++`, then `next() % n` (returns 0 for `n == 0`).
  `0x089C0498()` just reads the counter.
- 89 `jal` sites to `0x089C044C` in the EBOOT. During combat only one of them runs: the shake (33.2).

### 33.2 The lockstep sync check compares the RNG counter **[CD]**

- Phase 14 (host) / 13 (client) ends each frame with the check `0x088155C0` / `0x08814674`, which compares
  the word at `+4` of every player's entry. **That word is the value of `0x08A7E8B4`**: the sequence sent
  in the per-frame packet is `0x08811B90` -> `0x089C0498`. Any difference sends both peers to phase 18.
- **The divergence at a beam clash was the shake `0x089AD480`** (5 draws per call, callers `0x089AD558`,
  `0x089AD578`, `0x089AD598`, `0x089AD5B8`, `0x089AD5D8`). It is called from the camera
  (`0x089AAFB8`/`0x089AB1C4` inside `0x089AAE1C`, driven by the camera loop `0x089ACDDC`, `0x089ACF88`,
  `0x089AD128`) and from the fighter (`0x0891990C` inside `0x08919674`, reached from the main loop by
  `0x0885ACB4` -> `0x08911FF8` -> `0x0890D60C`). **Both run per display frame, not per session tick**, so
  two instances that draw a different number of frames diverge by whole invocations (measured: one instance
  did the shake twice in the last tick, the other once, and the check fired in that same frame).
- Port fix (`runtime.cpp`): the shake runs on a **private copy of the MT** (state, index and counter swapped
  in and out around the call), so the shared counter no longer depends on rendering. Confirmed over 5
  clashes and a full session with the strict check: no mismatch, no disconnection. `TTT_VIBRA_PROPIA=0`
  restores the old behaviour, `TTT_SINCRO=0` makes the check log and continue.

### 33.3 The power struggle action, corrected reading of 32.4 **[CD]**

- `0x08974B8C(combatant, mode)`. `a1` is the call mode: 0 at entry, 1 on a state change, 2 per tick, 3 at
  exit. The field read at **`+0x9B0` is the fighter animation id**, not a phase counter: traced values walk
  `0x105`, `0x106`, `0x107`, `0x108` and stay at `0x108`.
- The `slti` values `0x105`, `0x10C`, `0x127`, `0x12E`, `0x149`, `0x150` are **three parallel bands of
  seven animations** (`0x105..0x10B`, `0x127..0x12D`, `0x149..0x14F`), each dispatched through the jump
  tables at `0x08A6ED10`, `0x08A6ED30`, `0x08A6ED50` (and `0x08A6ED70`, `0x08A6ED90`, `0x08A6EDB0` for the
  exit mode). The three tables hold the same seven handlers: `0x08974DF8`, `0x08974E68`, `0x089750E4`,
  `0x089751BC`, `0x08975284`, `0x08975284`, `0x0897526C`. They are the three struggle variants, not phases.
- **Only the fourth handler (`0x089751BC`) counts `+0x408`** (+1, `slti 0x97` at `0x089751FC` = 151 ticks).
  In practice the struggle ends before that limit, so doubling the threshold changes nothing.
- The second handler compares `+0x408` against the **animation length** returned by `0x089A2E8C` (the
  animation's `+0x1CC` field times 30) and writes the progress `+0xB58 = counter * 2 / length`.

### 33.4 Task class descriptors, and what ends the struggle **[C]**

- A class descriptor is the word array the tree node points at (`nodo+0x28`): **`+0x00` update, `+0x04`
  init, `+0x08` destructor, `+0x0C` post, `+0x14` draw**. Example (beam): `0x08A7C5A8` = `0x088A1AC0`,
  `0x088A1348`, `0x088A161C`, `0x088A1664`.
- **The struggle ends when the beam node dies.** The destructor `0x088A161C` calls `0x08894ACC`, which
  finds the fighter's combatant row and sets **`+0xEA0`** (mirroring the old value into `+0x11E4`, both
  guarded by the one-tick tables of 33.6). `0x08894B84` is the same routine for a second flag.
- Fourteen attack classes call `0x08894ACC` from their destructor: `0x08896CD8`, `0x0889D03C`,
  `0x0889DD44`, `0x0889EFF4`, `0x088A0394`, `0x088A065C`, `0x088A161C`, `0x088A4AC8`, `0x088A8708`,
  `0x088ABFC4`, `0x088ADDE4`, `0x088AE230`, `0x088AE5B4`, `0x088AEDC0`. Their descriptors are the block
  `0x08A7C118..0x08A7C6D8`.
- Classes born at a clash (census, identical at 30 and 60 fps): `0x088A7870` and `0x088A1AC0` (the two
  beams), `0x088BAF80`, `0x088D9DB8` (hit sparks), `0x088F2C04`, `0x088E94EC`, `0x088D1808`, `0x088F9C40`,
  `0x088D0330`, `0x088E7A58`, `0x088E2448`, and at the contact `0x088C886C` and `0x088C83CC`.
  **Because the census is the same in both modes, the missing button prompt at 60 is not a task-tree node**;
  it must be drawn by the HUD or by one of these classes.
- Measured lifetimes of the beam `0x088A1AC0`: ~8.1 s at 30 fps; 289 ticks (~4.8 s) with 145 gated updates
  at 60. The gate is working (half the updates), so something outside it drives the beam's own life.
- Data differences at death (`nodo+0x38`), 30 vs 60: `0x088A1AC0` `+0x2A4`/`+0x2C4`/`+0x2E4` = 224.0 vs
  128.0; `0x088C83CC` `+0x24` = 191 vs 96 (looks like its own gated update count), `+0x80`, `+0x90`,
  `+0x160`, `+0x290`, `+0x2A0` slightly lower at 60. **[?]** these are the beam's internal counters.

### 33.5 The action tick accumulator and the attack timeline **[C]**

- The fighter keeps a small accumulator array at **`+0xB80`** (index, 0..2, raised by `0x0896F368` up to 2,
  reset by `0x0896F3A8`/`0x0896F3C0`) with the values at **`+0xB88 + 4 * index`**. `0x0896F388(fighter, n)`
  adds `n` to the current one; 14 actions call it once per tick, the struggle among them (`0x08975340`).
- The beam's post function `0x088A1664` calls **`0x0894A220`**, which walks a timeline in the fighter's
  `+0xB98` (5 blocks of 0x88 bytes, 3 groups of 0x2C, rows of 4 bytes: `s16` tick, `u8` kind, `u8` param)
  and fires each row whose tick the accumulator has passed, through `0x0893E088` (kind 0) or `0x0893E194`.
  It also reads `+0xB88` of the **opponent** for the comparison.
- Halving that accumulator at 60 (port test, `TTT_ACUM`) did **not** change the struggle, so the beam's
  lifetime does not come from this timeline. Left off by default.

### 33.6 The one-tick flag block of the combatant **[C]**

- `+0xDD8..+0x111C` are two parallel tables of `0x1A2` bytes: a flag at `+0xDD8 + k` is mirrored into
  `+0xF7A + k` when the frame counter `+0xDD4` differs from the per-flag stamp stored in the `0x14xx`/`0x15xx`
  range. The pair `+0xE92`/`+0x1034` (cman, EBOOT_TTT 27.3) is one of these; the struggle uses `+0xEA0`
  with `+0x11E4` and `+0x1528`, and several more in `0x0896F5D0` and `0x089702xx`.
- The port's 60 fps retention now copies the **whole block** from the skipped tick for the gated classes
  (`TTT_BANDERAS=0` returns to the two old bytes). It did not change the struggle, but it is a superset of
  the confirmed cman fix.

## 34. The beam-clash event: its manager, its state machines and the HUD prompt (porting session of 2026-09-24, twentieth)

This section closes the power struggle. It corrects the reading of 33.3: the struggle action `0x08974B8C`
and the beam node are only actors; the event is driven by a manager of its own.

### 34.1 The clash event manager `0x0893BD50` **[CD]**

- Called once per session tick from the battle loop at `0x08910E40`. It keeps its state word in
  **`[0x08A7DBC8] + 0x40`** (the combatant table object, not a combatant) and dispatches it through the
  jump table **`0x08A7D280`** (0x2B entries). Entries 0x27..0x2A go to `0x0893B210`, 14..38 to `0x0893A10C`,
  11..13 to `0x0893BEC4`, 1..7 to `0x0893BEB0`, 0 to `0x0893BE6C`.
- Before dispatching it polls `0x0893770C`, `0x08937CE8`, `0x08937FD8`, `0x08938300` and sets the state to
  1, 0xB, 0xE or 0x27 when one of them fires; those are the entry points of the clash, the rush and two
  more events. At the end it advances a second per-slot state at `+0x40` of each of two 0x20-byte blocks
  through `0x08938E10`.
- Measured sequence of a beam clash (port, 60 fps, states from this word): 0 -> 2 (start), 2 -> 4 (contact),
  4 -> 5 (the long camera sequence, 212 ticks), 5 -> 6, 6 -> 7, 7 -> 0. The whole event is **counted in
  session ticks**, which is why at 60 fps it lasted half the real time.
- The step `0x0893A10C` (states 14..38, tables `0x08A6D1A8`) ends the event in its state 18 (`0x0893ABF4`):
  it raises **`+0x109C`** (the mirror of `+0xEFA`) in every combatant.
- `0x0890B208` runs every tick, sees `+0xEFA | +0x109C` on any combatant, resets every fighter through
  `0x0890A704` (which writes `+0x984 = 0x108`) and clears the effects by calling `0x0887B624` ->
  `0x08901F44`, which invokes the **`+0x10` "terminate" method** of every node. That is why all the clash
  nodes die in the same tick. For the beam class `0x088A1AC0` that method is `0x088A19A0` (descriptor
  `0x08A7C5B8`), which sets bit 0x80 in its data and calls `0x089026CC`.

### 34.2 The HUD page of the clash and the button prompt **[CD]**

- HUD object: `[0x08A7B850]` (`0x0885AC68`), vtable `0x08A710F8`. The clash event calls its entries
  `+0x140` (`0x089D49B8`) and `+0x150` (`0x089D4A28`), which forward to the methods `+0x98` and `+0xA8` of
  the child page at **`hud+0x98`** (created in `0x089D4CD4`, class init `0x089DB5A0`, vtable `0x08A717C0`).
- That page is a UI widget of the generic framework at `0x089D1694`: `+0x48` current state, `+0x4C`/`+0x50`
  requested state, `+0x54` ticks in the state, `+0x5C` state-changed flag; `0x089D16BC` runs the state
  function each tick and increments `+0x54`; `0x089D177C` = "first tick in this state"; `0x089D1788(obj, n)`
  = "ticks in state >= n".
- Its states during a clash: 0 `0x089DBC1C` (tick 2323), 1 `0x089DC0C8`, 2 `0x089DC2A0` (**the prompt**),
  3 `0x089DC53C` (closing). Each calls `0x089E09CC(obj, k)` to start animation k of the page.
- In the prompt state, when `+0x54 >= 10` the per-player buttons (`+0xC8`, `+0xCC`, byte `+0x30`) and the
  sub-elements `+0x90`/`+0x94` are hidden every tick, and **exactly when `+0x54 == 10`** the animated
  button element `+0x9C` is started and made visible (`+0x14`/`+0x15 = 1`). `0x089E0974(table, combatant,
  list, mode)` picks the button graphic per player.
- **The port's bug and its fix**: the runtime already doubled the threshold of `0x089D1788` in battle
  (the UI counts at 60 now), so `>= 10` became `>= 20`; but the `== 10` comparison inside the state does not
  go through that function, so the prompt was never switched on. Fix: in the wrapper of `0x089DC2A0`, on the
  tick where `+0x54 == 20`, present it as 10 while the state runs and do not double the threshold for that
  call. Confirmed in game.
- The clash HUD textures are `Battle_UI/battle_ui_<lang>/6_beam_clash/240_clash_hud_1.rhg` and
  `242_clash_hud_2.rhg`; they are **never read on demand**, they come inside the 2 MB `battle_ui_<lang>.pak`
  loaded at the start of the battle.

### 34.3 Timers that are not the clash's **[CD]**

Ruled out by measurement, so they are not searched again: the seconds timer family
(`0x089CFA54` arms `obj+4 = 0`, `+8 = seconds * 30`, `+0xC` step, `+0x10`/`+0x14` interpolated value;
`0x089CFAA0` ticks it, returning 1 on the last tick) and its table of 4 attack events at `0x08B40AE0`
(0x60 per entry, timer at `+0x40`, gated by the byte `+0x58`, ticked from `0x089BE15C`): during a clash the
only entry in use is armed with 0.2 s and re-fires, unrelated to the event. The beam node's own age
(`datos+0x18` against `datos+0x1C`, set in `0x088A14F8` from a byte of the attack record) is **0** for the
clash beams, so it never applies.

---
## 35. Coverage, the step census and the BT3 comparison (porting session of 2026-09-25, twenty-fourth)

### 35.1 Coverage of two free battles **[CD]**

Captured with `TTT_COVERAGE` (every recompiled function run, imports, indirect calls, unresolved paths), two runs
of menus plus free battle, 19 246 rows:

| Image | Functions run |
|---|---|
| `principal` | 4576 / 8605 (53.2 %; the total excludes the import stubs) |
| `7_7` | 42 / 78 |
| `13_D` | 51 / 285 |
| `17_11` | 35 / 67 |
| `48_30` | 105 / 319 |
| `11_B`, `21_15`, `24_18`, `32_20`, `56_38`, `65_41`, `13933_366D` | 0 |

- 0 unresolved calls, 0 unresolved jumps, 0 `jal` sites whose target the analyzer missed. Overlay code calls main
  functions through `psp_call` with a constant target (18 652 sites, 680 targets): expected, not a gap.
- 92 imports served; `sceKernelMemcpy` 3.96 M calls (123 sites) and `sceKernelMemset` 3.46 M (361 sites) lead.
- 1459 indirect targets; the most called is `0x08822EE8` (6.1 M calls from 221 sites), then `0x08820C94`,
  `0x08820C60`, `0x0882E3D4`, `0x0881FD44` (about 2 M each) and `0x089D1648` (107 sites).
- **`13933_366D` ran no function in two free battles** although 13.1 and 24.7 call it the battle overlay and the
  `base` layer patches its `0x08A81524` (`ori a0,zero,2` -> `1`). **[?]** It may be the story-mode battle overlay:
  then the `base` layer would make story mode run at double speed (plan item 45). Confirm with a coverage capture
  in story mode (and rule out a wrong active-bank attribution in the census).

### 35.2 The task-tree walker at 30 fps **[CD]**

`0x08901E10` calls itself for every subtree: at 30 fps (unwrapped) one battle tick produced about 64 calls. A
tick is therefore detected by a change of the frame counter `0x08A78E14`, not by walker calls. At 60 the port
replaces it by a native walk (one call per tick).

### 35.3 Store sites and the step census **[CD]**

- Main-image stores that are not `$sp`-relative: 63 894 static sites (96 470 stores emitted counting the
  duplicated 30/60 functions). One census at 30 fps saw 15 380 sites written during battle, at 60 fps 14 960.
- Comparing change per second (not per store) between 30 and 60 in `0x08804040..0x089C0000`: 668 accumulating
  sites run twice as fast at 60, 352 at the right speed, 187 unclear. At 60 some battle systems write only every
  other tick (the 30 Hz VFX gate), e.g. `0x088BA0DC` (4168 of 8338 ticks).
- Many sites that "continue their own value" are not accumulators: values recomputed whole every tick (bones in
  `0x0A919xxx` written by `0x089ABEE0`, `0x0880FDF0`, `0x0898F130`; HUD layout; particles) and buffer write
  pointers. Halving those deforms bones, HUD and VFX and crashed a transformation.
- **Buffer-pointer stores [C]:** `0x08837F74` in `0x08837F54` (step +12, about 21 stores per tick, addresses
  `0x08B2D84C..0x08B2DE4C`, next to the frame loop `0x08837B68`) and `0x088443E4` in `0x088443B0` (step +4, about
  47 per tick at `0x08B62F74`). Halving them gave a black screen with the game still running.
- Outside the battle engine the "accelerated" set holds the RNG (`0x089C02B4` writes the MT index
  `0x08A7E8B0`), HUD byte animation (`0x089CFEA4`/`0x089CFFFC` bytes at `0x0B420F34..0x0B420F68`), the frame
  counters (`0x08837B68` writes `0x08A78E14`, `0x08A78E20`, `0x08A78E24`) and libraries (`0x08A634CC..0x08A64C18`).

### 35.4 BT3 binaries compared with TTT **[CD]**

BT3 USA `SLUS_216.78` (ELF MIPS-III) against `EBOOT.OLD`: 5-instruction n-gram similarity below 0.1 for almost all
of 4543 functions (5 confident pairs, library-like); float-constant and immediate fingerprints give 96 unverified
candidate pairs out of 1191 functions. The logic is shared but the compilers differ (EE vs Allegrex, VU0 vs VFPU):
functions cannot be matched automatically; cross-reference by mechanic, constants and behaviour.

## 36. 60 fps per mechanic: store probe, ki blast chain, grab candidates (porting session of 2026-09-25, twenty-fifth)

### 36.1 Store sites judged by the probe [CD]

- Of 429 census-proposed rules, a perturbation probe (write half the step once, compare the next store) found 32
  real accumulators, 84 recomputed values (80 floats: bones, HUD layout, particles), 209 cursors (same address
  written many times per tick), 1 pointer. `0x08837F74` (`sw a1, 4(a2)` in `0x08837F54`) appends a node to a linked
  list: it stores a pointer, step 12 = node size **[C]**. `0x088443E4` (in `0x088443B8`) copies 4 bytes from
  `base + off` and does `off += 4`: a read cursor **[C]**.
- The 32 accumulators enabled together break transformations (audio piles up, control lost) **[CD]**; the fighter
  counter written by `0x089108E0` (fighter tick `0x089107E8`, `+1` per frame) is the likely cause **[C-1]**.
- The action tick accumulator `0x0896F3A4` (`0x0896F388`, 33.5) is not used by ki blasts: a rule on it corrected 0
  stores during ki blasts, specials and combos **[CD]**.
- Guest thread stacks (reserved by `sceKernelCreateThread`, e.g. `0x0B420xxx`) receive many stores through
  registers copied from `$sp`: temporaries, not state **[CD]**.

### 36.2 Ki blast (triangle) [C], its source [CD]

- Visual class: update `0x088F9C40`, post `0x088F7DAC`, draw `0x088F9298`, descriptor `0x08A7D400` (one of the 26
  gated drawn classes). Data block `s7 = [node+0x38]`: `+0x10` current position, `+0xA0` trail head, `+0xD0` flags
  (bit 3), `+0xDC` max, `+0xE0` wanted and `+0xE4` current trail point count, `+0xEC` life (the update ends when `<= 0`),
  floats `+0x104`, `+0x108`, `+0x120`, `+0x124` rescaled every update (meaning unread). The update measures `|+0xA0 - +0x10|` with VFPU, derives the number of
  trail points (`sqrt * 0.0166 + 4`), adds points with `0x088F760C`, shifts the trail with `0x088F7A04` (list at
  `[s7]`, node `+0x10` position, next `+0x40`), `0x088F7878`/`0x088F7AB8` other trail modes.
- Measured at 30 vs 60 (same 30 blasts): update active in 410 vs 153 ticks, trail step per chained store x2.03, draw
  396 vs 276 frames: each blast lives about 37% as long and moves twice as far per update **[CD]**.
- Writers at 60 (node watchpoint): `+0x10` by `0x088F962C` (setter) from `0x088985B8` (ra `0x0889888C`); `+0xEC = 0`
  by `0x088F97D8` from `0x088985B8` (ra `0x08898808`); a block copy from `0x08AEF194` (outside the main image, fn
  `0x088F7B78`) **[CD]**. `0x088985B8` (other helpers it calls: `0x08810EB0`, `0x088F95B8`, `0x08A50B60`,
  `0x088F9534`, `0x088F98F0`, `0x088F9820`, `0x088F9868`, `0x088F9788`, `0x08897C38`, `0x088F9694`, `0x088F9740`,
  `0x088F9588`) is called only from `0x08899EF4` at `0x0889AA60` (`0x0889AA28..0x0889AA68`: arguments from
  `sp+152/156/160/200`) **[C]**.
- `0x08899EF4` is a large shared effect-part routine called from `0x0889AEA8`, `0x088AF730`, `0x088BCEA8`,
  `0x088C4DA4`, `0x088C6B7C`, `0x088C8658`, `0x088C8E88`, `0x088C9A20`, `0x088CA750`, `0x088DB024`, `0x088F55BC`
  **[C]**; active in 1195 ticks at 30 and 1101 at 60, i.e. it runs gated **[CD]**. The position it passes on is
  therefore advanced at 60 Hz by its caller's data source **[C-1]**. The beam `0x088A1AC0` (26.3, 8.1 s vs 4.8 s)
  shows the same pattern **[C-1]**.
- Fighter side during blasts: `0x08949110` writes the fighter float `+0x9A8` (1 per tick, reads `0x08B61178` slot
  data and calls `0x08941270` with 0x11) **[C]**.

### 36.3 Grab X+X and the thrown opponent's flight [CD measured, C-1 meaning]

Marked census of X+X and L+L only (30 fps 3225 marked ticks, 60 fps 7099). Fighter code runs every tick at 60, so
the same duration should show about twice the active ticks:
- Shorter at 60: `0x08946728` (744 vs 679, stores x0.65; next to the flight/gravity code `0x0894660C`/`0x08946658`),
  `0x08964880` (193 vs 61), effect classes `0x088B05F4`, `0x088B1494`, `0x088B169C` (about 0.55).
- Active at 30, never at 60: `0x089583EC` (755 ticks), `0x089443C8` and `0x08953DC8` (341), `0x089587C8` (200),
  `0x0894F434` (88), `0x08947714` (35): part of the grab sequence does not happen at 60.
- He sees: after the grab the opponent flies away, and at 60 the flight lasts much less.

## 37. Ki blast and grab/taunt at 60 fps, solved (porting session of 2026-09-26, twenty-sixth)

### 37.1 The effect-part chain [C]

- `0x088985B8` computes a part position as `origin + offset * scale` through `0x08810EB0` (VFPU `vscl.q` +
  `vadd.q`: `out = v(a1) * f12 + v(a2)`); the scale is a per-owner constant (e.g. `+0x554`, set once at init from
  the fighter size `+0x1034 * 0.0517`, minimum 0.5). Not a time, not an accumulator.
- `0x08899EF4` (shared, 11 callers) takes the owner's vector block in `a2`: vectors at `a2+0x20+i*64` or
  `a2+0x1A0+i*32`. `0x0889AE78` is a thin wrapper used by many effect families (incl. the charge node).
- Owner class `0x088F6AFC` (descriptor `0x08A7D3C8`, init `0x088F67E8`, singleton created by `0x088F7140` from
  fighter code `0x0892A9A0`) copies **fighter bone translations** every update: `[entity+0xDAC+4k]+0x40` (bone
  object output matrix row 3). The trail `0x088F9C40` it feeds is attached to the hand, not the projectile.
- The ki/beam **charge node** `0x088A1AC0` moves its own point `+0x60 += +0x80` (`0x088A2004`, `0x088A2094`), with
  `+0x80 = dir(+0x30) * speed(+0x4)`; speed from the attack record `+0x34` (`0x088A1398`) or `+0x34C * rec+0x30`
  (`0x088A2140`); homing steer `0x088805DC`. It is gated at 30 Hz and never needed a fix (not the triangle blast).

### 37.2 The ki blast carrier `0x088C9EF8` [CD]

- Descriptor `0x08A7CC08`, post `0x088CA1B4`, draw `0x088CA3E0`; data `fp = [node+0x38]`, descriptor copy at
  `fp+0x40`. Update: optional homing (`fp+0x5A0` bit 4, `0x088805DC` -> `+0x30`), `+0x10 += +0x30 * [fp+0x40+0x20]`
  (VFPU store `0x088CA034`), life `+0x5A4 -= 1` per update (`0x088CA05C`; `<= 0` sets flag `0x10`), fade `+0x5B8
  += 1.0` until `+0x5BC` (`0x088CA0E4`), child parts through `0x088C9924`. Classes `0x088F2C04` and the trail
  `0x088F9C40` follow its position.
- It carries the triangle ki blast, the held triangle and the flight effect. It was in `[free_classes]` (session
  15: freeing it removed the flight-effect flicker), so at 60 it ran every tick unconverted: measured 13.89 units
  per vblank at 30 vs 27.78 at 60 (exactly x2) for both blast kinds.
- Fix: `[conv60]` + `[halves]` `0x088CA034 0x088CA0E4` + `[wrappers]` case keeping the life countdown only on even
  ticks. Confirmed by the user: blasts right speed, no flight flicker.

### 37.3 Fighter actions [C, sequences CD]

- Action handler table `0x08A7DC98` (index 0 = null), dispatcher `0x0894DA3C(combatant)`: current action
  `+0x984`, requested `+0x988` (-1 = none), queue `+0x990..`; handler called with `a1` 2 (update), 3 (exit).
  Examples: 12 idle `0x089643C8`, 16 `0x089697A0`, 32 `0x089667F8`, 60 `0x08960C7C`, 72 taunt `0x0895FA8C`, 94
  `0x08953DC8`, 194 `0x0897AE34` (grab), 197; 203/206-215 `0x089587C8`.
- Measured sequences: grab X+X = 12 -> 32 -> 194 -> 197; taunt L+L = 12 -> 60 -> 12 -> 72. Requests: 72 by
  `0x08984858` (condition 0x7F) from the transition checker `0x08988404`; 194 by `0x0898C074` in `0x0898A6E4`
  (condition 0x65).
- The thrown opponent (after 194) flies at a constant 3.24 units per vblank at height -8.7 for about 160 vblanks;
  without the grab a normal smash knockback lands after about 25 vblanks and slides braking. The "short flight at
  60" of 36.3 was the grab not happening.

### 37.4 Input: condition checker, recognizer, tick counters [C, windows CD]

- Condition checker `0x08932010(combatant, cond, want)`: switch table `0x08A6CF18` (`cond - 1`, 0x80 cases); bit
  words at the combatant: `+0x770` held, `+0x778` pressed this tick, `+0x780`/`+0x788` command bits.
  Cond 0x40: not `+0x770 & 4` and `+0x778 & 8`. Cond 0x65 (grab): not `+0x770 & 0x200` and `+0x788 & 0x20000`.
  Cond 0x7E/0x7F (taunt): `+0x788 & 0x400000` and `(int8)+0x8EA < 7`. Cond 6: `(int8)+0x874 < 6`.
- Per combatant tick: `0x08931BE4` -> `0x089315B4` (reads pad from `0x08B4E990 + idx*0x58`, idx = `+0x18`; see 43.1) -> recognizer
  `0x089312DC(comb, held, prev)` builds the command word: bit `0x20000` when `(int8)[comb+0x6B1] < 7` (double tap),
  bit `0x20` when `[comb+0x673] < 7`, bit `0x40` when `[comb+0x673] == 6`.
- Counters `0x08930E04(block, cur, pressed, released)` over 32 buttons, blocks at `comb+0x630` and `comb+0x6D0`:
  `+0x00` ticks held, `+0x20` ticks not held, `+0x40` ticks since press, `+0x60` ticks since release, `+0x80`
  copy of the previous since-press values; `0x08930DD8` resets to 0 or adds 1 up to 100 (cap `0x64`).
- At 60 every window is half as long in real time: X presses 9 ticks apart failed, 8 ticks worked; the taunt's
  second L came at 9 ticks. Fix: layer `input` (7 -> 14 at `0x089313B0`, `0x08931464`, `0x08932A14`, `0x08932A48`;
  `== 6` -> `== 12` at `0x08931494`; `< 6` -> `< 12` at `0x08932340`). Confirmed by the user. The meaning of
  condition 6 (`+0x874`) is not confirmed. `0x08931090` (a command matcher, `slti 2`) not examined.

---

## 38. Session 27 facts: render targets, import cost, camera bobs (porting session of 2026-09-26, twenty-seventh)

- **[CD] Item 9 (first-action stall):** effects that read the screen (fast-flight distortion, max ki charge,
  transformation) sample a render target. The port's triangle path compared the unmapped VRAM range after
  `high_map`, so at scale > 1 it also rebuilt the target as a cached texture (3072x3072 at x6: decode 38 ms + CPU
  mipmaps 24 ms + upload 12 ms, twice per match). Port fix `rt_texture`; other unmapped-range checks after
  `high_map` remain in `gpu.cpp` (sprite path, flushes).
- **[CD] Item 10 (loading minigame):** loads issue tens of thousands of `sceKernelCpuSuspendIntr`/`ResumeIntr`
  and `sceKernelMemset` per frame (47 784 / 26 617 / 42 499 in one frame). Port fix `hle_fast`.
- **[C] `0x0883FB6C`:** waits 16 vblanks around `sceKernelVolatileMemUnlock` (`sceDisplayWaitVblankStart`, then
  `WaitVblankStartCB` until a flag); callers `0x08837B68`, `0x089CF8AC`, `0x089D2738`. The game's own wait (a
  290 ms frame when leaving battle).
- **[C] Air camera bob `0x08916904`:** returns `1.5 * sin(phase)` in f0 when the fighter is in the air (flags
  `+0xDF8`, `+0xF9A`; phase `+0x4E0` advanced by pi/30 per tick); callers `0x08916BF0`, `0x08918A78`,
  `0x089190E8`, `0x08919650` add it to a camera vector Y. `0x08917084` (phase `+0x4D0`, flags `+0xEC4/+0x1066`,
  called from `0x089174FC`) is a second oscillation, not the float.
- **[C] Float bob `0x089477B4`:** zeroes `cb+0x60..0x6C`, writes `cb+0x64 = 2 sin(phase)` (phase `cb+0xE8`), and
  `+0x60/+0x68` while the hit-shake counter `+0xCF4 > 0`; called from `0x0894CB58`.

## 39. The battle HUD (porting session of 2026-09-26, twenty-eighth; item 15)

All [C] unless marked; the port's BT3 bars (`hud_bt3`) are built on these facts and confirmed running [CD].

**Loader.** `0x088404D8(ctx 0x08B48200, pak, ags_entry, rhg_entry)` loads an AGS/RHG pair and returns a handle;
`0x08840640(ctx, handle)` unloads. Entries are **code indices = pak base-0 index + 1**; AGS and RHG are paired
freely by the caller. The battle_ui pak handle is `[[0x08A7F280]+0x10]`. `0x089BFDF4(size)` allocates.

**Manager `0x089E2EFC` (init).** Loads the HUD root `0x0A/0x0B` at `0x089E2F68` (ra `0x089E2F70`) into `mgr+0x68`.
Children: `+0x74` bar class 1P, `+0x78` class 2P, `+0x7C`/`+0x80` class CPU (0x130 bytes each); `+0x84/+0x88`
class `0x089F283C` bound to the opponents; `+0x8C` ability icons (ctor `0x089D5B20`, 0x84 bytes); `+0x9C/+0xA0`
classes `0x089E465C`/`0x089E4CB4`; `+0xA4` union counter (ctor `0x089F52BC`, 0x84 bytes, bound to P1).
Fighters: active table `[0x08A7DBC8]` (`+0` count, `[+4]` entries, stride 0x1A90; entry `+0` id, `+4` team,
`+0xC` active, `+0x2C` index, `+0x1A5D` controlled flag). P1 = local player `0x0885862C()`; partner = same team,
other index; opponent 1 = P1's current target `0x0894075C(P1 entry)`; opponent 2 = opponent 1's teammate. A
missing fighter binds 0, so the match type (1v1, 2v1, 1v2, 2v2) is simply which slots are empty. Binder
`0x089E5978(obj, fighter)`: `obj+0x6C = fighter`, virtual `+0xC8` (base `0x089E59D4`, caches fighter values at
`+0x10C..`).

**Lifecycle.** Children are registered with `0x089D0310(mgr, child, 0x80, 0)`; the manager drives them explicitly:
setup `0x089E38D4` (child virtual `+0x88` with `mgr+0x70`), start `0x089E1F78` (`0x089D15F0` -> virtual `+0x78`),
stop `0x089E22C0` (`0x089D161C` -> `+0x80`), teardown `0x089E1A3C` (`0x089CFD08(mgr, child)` then virtual `+8`
with a1 = 3). Per fighter: `0x089E2BB4(mgr, index)` reloads that fighter's bar (virtual `+0xB8`) and
`0x089E2D58(mgr, index)` unloads it (`+0xC0`): used on transformation.

**Bar classes** (vtables of `(0, fn)` pairs; ctor stores the vtable at `+0`): 1P `0x089E723C` -> `0x08A71D80`,
2P `0x089E7BB8` -> `0x08A71E90`, CPU `0x089E8438` -> `0x08A71FA0`.
- Load: 1P `0x089E743C` (table `0x08A72288`; runs even unbound; holder colours `+0x40..+0x4C` = 0.2, 0.2, 0.2,
  1.0; then `+0xB8`), 2P `0x089E7C5C` (table `0x08A723DC`, needs `+0x6C`), CPU `0x089E84DC` (table `0x08A72530`,
  needs `+0x6C`; element 11 RHG offset by `0x0884F328` = the 1P/2P/COM tag; holder mask 1; no `+0xB8`).
- `+0xB8` 1P `0x089E7524`: rebinds `+0x6C` to the local player (or the partner when the local one is out and
  `+0x1A5D` set), loads the portrait from the fighter's own pak (`[0x08B61178 + 4*index]` -> `+0x10` -> `[..]`
  pak) entries `0x2F/0x30` into `+0xDC`, holder `+0x9C` (element 11) via `0x089BFDF4(0x54)` +
  `0x089D1EE8(holder, handle, 1, -1)`, calls `+0xF0`, sets every holder mask to 7 (1 when `+0x12D` is 0), then
  `+0xC8`. 2P `+0xB8` `0x089E7D4C` does the same with the small portrait `0x2D/0x2E` (call `0x089E82B8`, ra
  `0x089E82C0`). CPU `+0xB8` `0x089E85C0` only calls `+0xC8`.
- `+0xC0`: 1P `0x089E7B20`, 2P `0x089E83A0` unload the portrait (`0x089D248C(holder, 3)`, `0x08840640`); CPU
  `0x089E59CC` is empty.
- CPU update `0x089E85EC`: when the fighter is active and `0x0899A5DC()` (target check) holds, projects the head
  (`0x089D3800`) and writes int offsets to `[obj+0x70]` and `[obj+0xAC]` `+0x18/+0x1C`; visibility `obj+0x12C`.

**Descriptor tables:** 16 entries of 20 bytes (AGS, RHG, slot name, p1, p2); the load stores the table pointer at
`obj+0x108` and base methods read the names from it **every time** they attach (so a table must live as long as
its object). Element 0's name is the slot in the root; elements 1-14 are slots inside element 0's AGS; element 15
(lightning) also goes in the root slot. 1P table: 0 body `0x45/0x46` `BTL_HP_MAIN_1P`, `BTL_HP_A/B/C`, ki
`BTL_KIRYOKU` (with `GAGE`/`WAKU` inside it), 11 `BTL_CHARA` with AGS 0 (portrait added by `+0xB8`), 12
`BTL_NAME` (no such slot in battle_ui), 13 `BTL_HP` digits `0x2F/0x30`, 15 lightning `0x15/0x16`. Name strings at
`0x08A72218..`, `0x08A723CC` (`BTL_HP_MAIN_2P`), `0x08A72520` (`TEXT_PLAYERNAME`).

**Element holders** (0x54 bytes, ctor `0x089D1EE8`, at `obj+0x70+4k`): `[0]` AGS instance, `+8` slot, `+0x14/+0x15`
visible flags, `+0x18/+0x1C` int offsets added to the position, `+0x20/+0x24` scale, `+0x2C/+0x30` position,
`+0x40..+0x4C` colour, `+0x50` mask. The bar draw `0x089E5674` copies each holder into its instance and calls
`0x089D1B94`, which applies the mask: bit 1 position from the slot rect (`0x08840B04`, slot `+0xE4..+0xF0` ints
x, y, w, h), bit 2 colour from the slot (`0x08840BA4`), bit 4 scale from the slot matrix diagonal (`0x08840C14`,
slot `+0x40`, `+0x54`), then the instance's position (`+0x90`), scale (`+0x88`) and colour virtuals. Mask 1 (CPU)
gives dark, unscaled bars.
- **[CD] Slot rect vs scale:** the slot rect is the world rect, already carrying the AGS size, scale and the
  parent's transform, normalized to the min corner (the mirror sign is lost); the slot matrix read 1.00 for every
  scaled or mirrored slot. So the game draws every attached piece at scale 1: a smaller or mirrored slot only moves
  and resizes rects. Negative scale inside an AGS's own elements does work (entry 83 uses it).
- **Draw filter in `0x089E5674`:** draws only when `obj+0x6C` and `obj+0x12C` are set and, with view = virtual
  `+0x90` of `[obj+0xC]`, view `+4` (team) equals the fighter's team or view `+0x14` (target id) equals the
  fighter id: only the targeted opponent is drawn.
- **Portrait attach, base `+0xF0` `0x089E642C`:** attaches holder `+0x9C` to the `BTL_CHARA` slot with state 1 for
  a teammate of the view; for others state 4 (when `0x088587F8(..) == 2`) or `0x0885851C(id)`, which leave the
  portrait blank. It runs again on hits. It needs element 0's instance to exist (`[holder]` and `+0x30`).

**Union counter** (class `0x089F52BC`, vtable `0x08A73120`): bind `+0xA8` `0x089F6474` (`+0x80` = fighter); the
value is **per team**: `0x08927308([fighter+4]) + 0x2D8`. Load `0x089F5B14` (energy_bar `0x8E/0x8F` at
`0x089F5B98`, ra `0x089F5BA0`); slot attach `0x089F62A0` with the string `0x08A731D0` `BTL_UNIONSTOCK_1P` (holder
`+0x74`); the digit is a separate object `+0x78` placed at slot `BTL_UNION_1P` (`0x08A731E4`) inside the counter's
AGS; draw `0x089F6060`.

**Ability icons** (class `0x089D5B20`, vtable `0x08A71270`): 4 holders `+0x70..+0x7C`; attach `+0x90`
`0x089D60E0` binds `+0x80` to the local player (`0x0885862C`) and names the slots with `0x089D6090` from the format
`0x08A71320` `BTL_ABILITY_MAIN_%d`; state per ability `0x089128B4(fighter, n, -1)`; draw `+0x68` `0x089D5F44`;
other class methods `0x089D5C88` (+0x10), `0x089D5DDC` (+0x60), `0x089D64C8` (+0xD0), `0x089D67CC` (+0xD8).
`0x0894075C(entry)` returns a fighter's current target index.

**battle_ui entries** (code index; base 0 = code - 1). The three language paks have 276 entries, alignment 64; only
58 entries differ (text RHGs in trios en/es/fr). Root `0x0A` (RHG `0x0B`) holds the slots `BTL_HP_MAIN_1P/2P`,
`BTL_UNIONSTOCK_1P`, `BTL_SENZU_MAIN_1P/ENEMY`, `BTL_RESTTIME`, `BTL_RADER`, `BTL_DEFEAT`, `BTL_HARD_BATTLE`,
`BTL_COMMAND`, `BTL_ABILITY_MAIN_1..4`. P1 set: body `0x45/0x46` (190x48; slot `01_normal` at (2, 13), `00_open`
enters from x -260), life `BTL_HP_A` `0x33/0x34` (states `00_green`, `01_yellow`, `02_red`, mask, frame; life is
animation time 0..200: 0..170 scales the bar X 8.8125 -> 0 anchored left, 170..200 empties the diagonals), damage
trail `0x39/0x3A`, background `0x3F/0x40`, ki `0x54/0x55` (`40_main` fill, levels, `49_waku`), lightning
`0x15/0x16`, reserve digits `0x2F/0x30` (12x16). Partner set `0x35/0x36`, `0x3B/0x3C`, `0x41/0x42`, body
`0x47/0x48` (190x54), ki `0x56/0x57`, lightning `0x17/0x18`, digits `0x31/0x32`. CPU set `0x37/0x38`,
`0x3D/0x3E`, `0x43/0x44`, overhead bar `0x49/0x4A`, tags `0x1F/0x20` (1P..4P, COM), lightning `0x19/0x1A`.
Energy bar (union) `0x8E/0x8F`; ability icons AGS code 8 (base 0 7); target ring code 131 (base 0 130); timer
code 117 (base 0 116).

---

## 40. Input facts for the PC controls (porting session of 2026-09-27, twenty-ninth)

### 40.1 Local player and context signals [CD]
- `0x0885862C()` returns the local player's fighter slot (the `+0x2C` index of its combatant entry, the index into
  `0x08B61178`). Correct in single player and in WLAN with two instances (each instance gets its own). It only reads
  (checked: `0x088585E4`, `0x08811A58`, `0x088118D8`, `0x08858574`, `0x08857734`, `0x088585D0`). The port calls it
  from the animation-events hook to aim rumble.
- Battle: the task walker `0x08901E10` runs every battle tick at 30 and 60 fps. The port's `battle_frame` is only
  set at 30 fps when the store census runs, so it is not a battle flag at 30.
- **The battle pause menu keeps the walker running but stops the fighters' animation events `0x089B1A58`.** Battle
  "live" = walker and animation events both recent (the port uses 4 and 20 vblanks).
- The story field runs with overlay `13933_366D` (packfile index 13932) loaded and no battle. Confirmed in game.

### 40.2 The command prompt (follow-up inputs during specials) [CD for codes, C for the class]
- The loader at `0x089D840C` loads battle_ui AGS code `0x92` (entry 146, prompt states `10_COMMAND_up`..`18_r`).
- The class update `0x089D8528` (for the local fighter) asks the battle engine predicates `0x0899A298`,
  `0x08999A58`, `0x08999978`, `0x089997F4`, `0x08999B2C`, `0x08999E6C` which command is available, then calls
  `0x089D82A0(obj, n, fighter, list)` **every tick while a command is shown** (from `ra 0x089D88CC`), or
  `0x089D8148(obj, k)` / `0x089D826C` for other prompt kinds.
- From `0x08999E6C` the input list (`sp+0x5C`, count `sp+0x80`) is expanded into the display list at the caller's
  `sp+0x9C`: every code `0x10..0x13` is followed by an inserted `0x20`. Measured: `14 10 20 1` after special
  attack 2 (the player answers stick up + Square), `15 11 20 1` after attack 3 (down + Square). So
  **`0x10..0x13` = up, down, left, right, `0x20` = Square**; `0x14`/`0x15`/`0x01` are display parts (not inputs);
  after special attack 1 the list was `n 1` with code 0.

### 40.3 Clash activity and the struggle [CD]
- The clash manager `0x0893BD50` reads its object from `[0x08A7DBC8]` and keeps the state at `+0x40`. Measured
  during a beam clash: object `0x08ECA400`, states 2, 4 (about 212 vblanks), 5, 6, 7, 0.
- **The struggle input is Circle, Cross, Square, Triangle pressed in turn** (rolling the thumb over the face
  buttons; the user's rule). Circle alone counts one press in four. The port maps each PC press to four
  consecutive buttons of the cycle (40 ms each) and wins against the AI like the original.

### 40.4 Memory note [CD]
- With the port's larger heap (`TTT_HEAP_KB` 40960) guest heap objects live above `0x0A000000` (the clash object
  and fighter tables were). Pointer sanity checks must accept `0x08800000..0x10000000`; a `0x0A000000` limit
  silently disables the check's caller.

---

## 41. Session 30: button textures and the text glyphs (item 16b)

### 41.1 Button textures [CD]
Every texture that shows a PSP button (his complete list, measured pixel by pixel; rectangles in the handoff 18.3
and `games/ttt/button_icons.txt`):
- `Main/system_xx/3_interface/007_buttons.atex` (unified `Shared/Main/interface/buttons.atex`): 31 textures of
  32x16, 4 bpp: the **inline glyphs of the text engine** (START, SELECT, Circle, Square, Triangle, Cross, L, R,
  stick, stick + arrow x4, doubled buttons, buttons with a "hold" arrow, D-pad directions, plus "+", "x", TM,
  brackets, slash, (R), arrow).
- `navbar.rhg/02.png` (64x64): navbar button icons (menus and story navbars).
- `battle_ui_xx/1_battle_ui/149_buttons.rhg` (entry 149): `01.png` is the command prompt atlas used by AGS entry
  145 (two empty dark circles, four red arrows, white symbols Circle, Cross, Square, Triangle, R, L drawn as
  separate elements over a circle); `02.png` the "¡Potenciación!" title; `03.png` the stick background.
- `battle_ui_xx/2_life_bars/080_partner_hud.rhg` `01.png`/`03.png`: partner HUD with SELECT (fusion request answered
  in WLAN), Triangle (double blast) and Cross (team combo).
- `battle_ui_xx/6_beam_clash/240_clash_hud_1.rhg`: the clash button (two frames, Circle art).
- `Story_Mode/.../press_x_anim.rhg`: story "press X" (two frames).
- `Menus/menu_title/22..24_press_start_{en,es,fr}.rhg.png`: the title text with the word START.
- `Menus/Training/menu_training_xx/73/75/77_tutorial_21..23.rhg.png`: tutorial screenshots with Cross, Triangle,
  SELECT baked in.
- `Menus/menu_story_mode/02_chapter_select_header.rhg`: chapter select header with L and R baked in (turn pages).

### 41.2 Text glyphs [superseded by 42.1-42.3]
- The text engine shows each inline glyph **by its own box**, not the whole 32x16 texture: the L glyph (top 7 rows)
  is drawn vertically centred on the line. Boxes are the original art sizes: buttons 14x14, L/R 14x7, SELECT/START
  30x10, stick + arrow 24x14 or 27x12. A glyph metric table must exist (per glyph width/height, maybe offsets);
  not found yet.
- Command lists (battle pause skill list: e.g. Kaioken "L + Circle", skill 2 "L + up + Circle"; tutorials; the
  Controls screen) are drawn as a sequence of these glyphs with "+" glyphs between them. Whether the sequence comes
  from per-character command data or from txt1 tokens is not known.
- The game's sprite quads sample slightly past their box in atlases: content drawn up to a box edge bleeds into the
  neighbour's quad (seen as a thin line above the navbar START icon).

### 41.3 Contexts seen by the port [CD]
- The battle pause menu and the Controls screen (settings, types A/B) run in the port's **menu** context although
  they describe battle controls.
- The dragon walker menu (story chapter/map menu) and the story pause run with overlay `13933_366D` loaded, so the
  port's context is **story**; those menus read the D-pad, not the analog stick. A guest signal for "a menu is open
  in story mode" is not known yet (next task).

### 41.4 Open questions [answered in 42, except the command prompt slots]
- Where the skill list/tutorial glyph sequences are built and where the glyph metric table lives.
- What draws the command prompt slots (`COMMAND_01..09`, 17.5 of the handoff) and the charged attack Triangle
  animation (release to fire), to show the charge key and the 3/4/5 keys instead.
- The story menu signal (pause, dragon walker).

## 42. Session 31: the text engine, story menus, charge indicators (item 16b)

### 42.1 Glyph characters and the metric table [CD, read in code and data]
- Inline button glyphs are UTF-16 characters **U+FF67..U+FF9F** (halfwidth katakana range) inside normal strings.
  Character `0xFF67 + k` binds texture `k` of `buttons.atex` through the ATEX binder `0x08804B68(handle, k)` and
  takes metrics from the table at **`0x08A78B08`** (static EBOOT data, writable; 22 bytes per entry): `+0` advance,
  `+2` frame count, `+4` y offset, then up to two frames `(u, v, w, h)` at `+6` and `+14`. The sprite is drawn at
  `(x + [font+0x10], y + yoff + [font+0x14])` with size `w x h` and UV `(u, v)..(u + w, v + h)` (1:1; box = UV
  rect). Frame = `([0x08A78B04] >> 3) mod frames` (global counter `0x08A78B04`, ticked by `0x08831EB4`).
  `0xFFE5` maps to `0x5C`.
- Only entries 0..30 are glyphs (31 textures); entries 31+ of the range check (`0xFF86..0xFF9F`, up to `0xFF9F`
  = 57 entries) overlap other game variables (the step word `0x08A78E0C` is inside) and must not be written.
- Original entries: button faces `adv 14, yoff 2, 0 0 16 16`; START/SELECT `adv 28, 0 0 32 16`; **L and R `0 0 32
  16` with yoff 5** (art in the top 7 rows, hence the small centred L); doubled buttons (15-18) are 2 frames of
  16x16 at u 0 and 16.
- Glyph names by character: FF67 `+`, FF68 START, FF69 SELECT, FF6A cir, FF6B squ, FF6C tri, FF6D cro, FF6E L,
  FF6F R, FF70 stick, FF71-74 stick up/down/right/left, FF75-78 double cir/squ/tri/cro, FF79 squ hold, FF7A tri
  hold, FF7B-7E D-pad up/down/right/left, FF7F `x`, FF80-85 TM, brackets, slash, (R), arrow.
- Port (session 31): the table entries of L and R are rewritten at every icon epoch to the face-button box
  `{14, 1, 2, 0, 0, 16, 16}` (`icons_update`, patch `button_icons`). A 24-wide box was tried and rejected: the
  Controls screen puts the text at a fixed column, so wider glyphs overlap it.

### 42.2 Text draw functions [CD]
All read the table (lui `0x08A8` + addiu `-0x74F8`: sites `0x08831FCC` fp, `0x08832600` a2, `0x08832E04` a2,
`0x08833E70` a3, `0x088345BC` a2, `0x088356C8` a3, `0x08835E70` a2, `0x088366C4` a3; none in a delay slot):
- `0x08832530(ctx, x, y, str=a3, ...)` draw string, 24 callers (tutorial texts: `ra 0x08A8275C`).
- `0x08834518 -> 0x08832DC4(..., str=a3)` draw string, 32 callers (memory stick messages).
- `0x08835D70 -> 0x08834574(..., str=a3)` draw string: **the battle pause skill list** (`ra 0x08835DA0`).
- `0x08831F68(ctx, str=a1)` and `0x088320CC(ctx, str=a1)`: measure/layout helpers.
- `0x08835DCC` (str converted by `0x08A50F10`, result `v0` at `0x08835E10`) and `0x088365E8` (one char, `a3`): no
  direct callers (function pointers).
- Char loop: newline `0x0A`, `0x0D` skipped; ranges `0xFF67..0xFF9F` glyph path, else font.

### 42.3 Command strings as drawn [CD, TTT_TEXT_LOG, Spanish assets]
Separate short strings with a **plain ASCII `+`** between glyphs (not the `+` glyph), e.g. skill list
`{L}+{stick_down}+{cir}`, `{L}+{SELECT}, {L}+{stick_up}+{SELECT}`, `{L}+{stick_up}+{SELECT}`, `{left}/{right}`,
single `{cro}`, `{tri}`; tutorials embed glyphs in sentences (`...solicitud de fusión con {L}+{stick_up}+{SELECT}.`,
`Si pulsa {SELECT}, se realizará la fusión.`); memory stick messages use FF84 (R). One skill used
`L + down + Circle`, which is not among the port's keyboard specials (skill 1 L+Circle, skill 2 L+up+Circle): a
character-specific combination.

### 42.4 Story field vs story menus [CD, per-window function sets]
- Walking in the field and dialogues run animation events `0x089B1A58` and the overlay-13933 function
  **`0x08AADCF8`** (13 calls/vblank walking, 4 in dialogues). The story pause, the dragon walker menu, the story
  character select and customize character: `0x089B1A58` stops in pause and dragon walker (0 calls); in character
  select it keeps running (models animate) but `0x08AADCF8` stops in all of them. Other field-only overlay
  functions: `0x08A89004`, `0x08A8C1D0`, `0x089C5AC4`.
- `0x08AADCF8` falls mid-function in overlay `56_38` (plain `sw`, safe for a probe); `0x08A8C1D0` falls inside
  functions of six other overlays (not used).
- Port context: story = bank 13932 and `0x089B1A58` in the last 20 vblanks **and** `0x08AADCF8` in the last 20
  vblanks; otherwise menus.

### 42.5 Charge indicators and other screens [CD, per-window texture sets]
- Holding a chargeable special (animated Triangle): `149_buttons.rhg` `01.png` + `02.png` (the prompt atlas, same
  as the command prompt). The follow-up prompt after a special: `01.png` + `03.png` (stick background). No other
  texture is involved.
- Customize character (story pause): the L/R plates of the orange header are in
  `Story_Mode/UI/sm_ui_xx/001_char_stats.pak/02_stats_bg.rhg.png` (128x64; unified as
  `Shared/Menus/char_stats/stats_bg.rhg.png`): L `1 41 15 9`, L highlighted `24 40 16 11`, R `1 53 15 9`, R
  highlighted `24 52 16 11`. `stats_panel_03` has a D-pad left/right icon at `69 37 25 25` (not mapped).
- Title screen: accepts only Start (also to leave the attract demo, which runs as a battle).

### 42.6 Moving the glyph metric table [CD, session 32]
The 8 readers (42.2), disassembled: `0x08831FCC addiu fp, fp, -0x74F8` (lui earlier; fp then only indexed:
`addu a0, a0, fp`), `0x08832600 a2` (lui at `0x088325F8`), `0x08832E04 a2` (`0x08832E00`), `0x08833E70 a3`
(`0x08833E68`), `0x088345BC a2` (`0x088345B8`), `0x088356C8 a3` (`0x088356C0`), `0x08835E70 a2` (`0x08835E68`),
`0x088366C4 a3` (`0x088366C0`). After each addiu the register is stored to the stack or used as an index base; no
negative-offset access reaches the frame counter `0x08A78B04` through it (that uses its own `lui`). So a probe
before the addiu that sets the register to `new + 0x74F8` moves the table. The emitter keeps `lui` and `addiu` as
separate statements (checked in `f_02.cpp`). With a 57-entry table and a 57-part `buttons.atex`, chars
`0xFF86..0xFF9F` draw parts 31..56 (confirmed in game). All 8 sites sit in `f_02.cpp` of the generated code.

### 42.7 The prompt atlas `149_buttons.rhg` pieces [CD from his screenshots, session 32]
- The red arrows of `01.png` (`1 22 15 16`...) are used twice: the stick directions of the follow-up prompt, and
  the **press/release animation** above the glyph while a chargeable special is held (down then up, tinted by
  vertex colour: a light glyph turns yellow).
- The two circles `21..41` / `43..63` x `0..21` are the round backgrounds behind the glyphs (prompt and charged
  indicator).
- The white "+" between the stick part and the button of the follow-up prompt is in `01.png` at `0 0 21 22`
  (inferred: blanking that area removed it; `03.png` was already blank).
- After the input ends, the release animation (charged special) and the answer animation (follow-up) keep drawing
  the page for a few seconds (his words); [C-1] the prompt function `0x089D82A0` is no longer called then (the
  port's prompt list expires after 4 vblanks), which is why the port latches its states while the page is bound.

### 42.8 battle_ui entries for the charge list (item 17) [CD names from his es pak; C for roles]
Code = base 0 + 1. Entries with names found in the AGS data:
- 8 `BTL_ABILITY_MAIN_1..4` (+ `_down` states): ability icons. 10 root `0x0A`: `BTL_ABILITY_MAIN_1..4`,
  `BTL_COMMAND`, and since session 32 the slot `BTL_CHARGE_LIST` (4, 80, 220, 120).
- 27 `TEXT_COMMAND`; 69/71/73/277 `TEXT_PLAYERNAME`; 75 `btl_icon_special_1p_normal`; 88 `TXT_NAME`.
- **129 the technique-name window** (shown when a special runs): states `00_special_open`, `01_special_normal`,
  `02_special_close`, `03_union_ability_open`, `04_union_ability_normal`, `05_union_ability_close`, elements
  `50_special_window`, `51_union_ability_window`, text slot **`TEXT_SPECIAL`** (the name is drawn by the font
  engine into this slot: names are text, not images). Its RHG is code **130 `130_skill_bg.rhg`** (white pieces).
- 133 `00_command01`, `01_command02..05`; 146 command prompt (`10_COMMAND_up`..`15_COMMAND_batsu`, `COMMAND_01..08`).
- 160 `CMN_TEXT_02`; 162 `00_1P_PAUSE`..`03_4P_PAUSE`; 169 pause (`03_open_nomenu`, `04_normal_nomenu`,
  `05_close_nomenu`, `51_windows_nomenu`, `CMN_PAUSE_TOP`, `CMN_TEXT_02`); 171 `CMN_PAUSE_TOP`; 187 `BS_TEXT_01`,
  `CMN_PAUSE_WINDOW_L/S`.
- **175/177 the pause skill list** `SKILLDATA` (`SKILLDATA_SCROOL`, `_TUB`, `_WINDOW`; rows `text_01..06`, states
  `05_text01_ON/OFF`...). Its strings go through `0x08834574` (42.2, 42.3).
- 230 `01_max_hit`, `02_max_damage`, `04_special_clear`; 243 `BUTTON_A`, `BUTTON_B`; 247 `BOOST_TEXT_1/2`.
- 279 BT3 root (port patch; `BTL_ABILITY_2P/3P/4P_*`, ..., `BTL_CHARGE_LIST` (4, 80, 220, 120)).
- **280 `280_charge_list.ags`** (port patch, 220x120, paired with RHG 130): states `00_open` (6), `01_normal` (20),
  `02_close` (6), `50_row_1`..`54_row_5`; per row `CHARGE_ROW_N`, background, `TEXT_CHARGE_KEY_N` (0, y+2, 60, 16),
  `TEXT_CHARGE_NAME_N` (68, y+2, 150, 16), rows at y 0, 23, 46, 69 (20 tall) and 92 (26 tall; texts at y 97). Text
  slots copy `TEXT_SPECIAL`'s configuration.
- Open for item 17: the class that loads 129/130 and how it fills `TEXT_SPECIAL`; the source of each fighter's
  technique names and combo strings used by the pause list; the fighter's sparking state (all found: 42.9).

### 42.9 Session 33: technique window, technique records, ki, font vertices (item 17) [C read in code; CD where noted]

- **Technique-name window class** (child `+0x70` of the battle UI manager, ctor `0x089D4CD4`): ctor `0x089F1824`
  (0x94 bytes; `+0x44` = state handler table `0x08A7FB50`, `+0x68` = -1), vtable `0x08A72E10` (pairs `short off,
  fn`): `+0x08` dtor `0x089F1910`, `+0x10` load `0x089F1E68` (`0x088404D8(0x08B48200, [[0x08A7F280]+0x10], 0x81,
  0x82)` -> `+0x68`; holder `0x089BFDF4(0x54)` + `0x089D1EE8(holder, handle, 0, 5)` -> `+0x6C`; then `0x089F1C50`),
  `+0x18` unload `0x089F1878`, `+0x40` hidden test `0x089D1648` (`+0x48 == -1`), `+0x60` update `0x089F1F28`,
  `+0x68` draw `0x089F2194`, `+0x78` start `0x089F2490` (= `0x089D1694(obj, 0)`), `+0x80` stop `0x089F24AC`
  (`0x089D1694(obj, 2)`), `+0x88` setup `0x089F24C8` (`+0x74 = a1`), `+0x90` set animation state `0x089F24D0`
  (holder list lookup by state id, time `anim+0x2C = 0`, holder `+0x10` = float step `0x08837A0C()`), `+0x98` open
  with index `0x089F25E0` (`+0x70 = a1`, then start).
- **Base state machine** (all HUD children): `+0x48` current state, `+0x4C` previous, `+0x50` requested (-1 none),
  `+0x5C` restart; `0x089D1694(obj, s)` requests s (same state = restart); `0x089D1658` clears to -1; the handler
  `[+0x44][state]` runs each tick; `0x089D177C(obj)` = "entered this tick". Technique window handlers: open
  `0x089F1974` (anim 0, or 3 when `+0x70 >= 5`; at the end requests 1), normal `0x089F1A68` (anim 1 or 4; at the end
  calls stop: closes by itself after 20 frames), close `0x089F1B5C` (anim 2 or 5; at the end -> -1). The update
  advances `anim+0x2C += holder+0x10` until the last frame (`[[anim]+0x198]+0x3C` frames).
- **Holder** `0x089D1EE8(holder, handle, first, last)`: one AGS instance per state first..last, list of (state id,
  anim) pairs (`+4` list, `+0xC` count), `[holder]` = current anim; `+8` attached slot, `+0x10` step, `+0x20/+0x24`
  scale, `+0x50` mask (as in 39). **Attach to a root slot** (base method `0x089ED35C`, union vtable `+0x98`): slot =
  `0x08840DC4([[root holder]]+0x30, name)`, `holder+8 = slot`. The HUD manager's root holder is `mgr+0x70`.
- **Scene nodes:** `0x08840DC4(x, name)` = `0x0882502C([x], name, 0, 0)` (name search); node `+0x20..+0x2C` colour
  floats (alpha `+0x2C`), `+0xE4..+0xF0` world rect ints, `+0xC4` first child, `+0xC8` next sibling, `+0xFE` byte
  checked by the tree walkers `0x08820074`/`0x08820CA4` (**rewritten by the game every frame: not a usable
  visibility switch** [CD]).
- **Technique window draw** `0x089F2194`: slot `TEXT_SPECIAL`, colour `0x08840BA4` (alpha from `+0x2C`), list
  `0x08838054`, font `[0x08A78EEC]` `0x08832448`, style (8 words; `+8` colour ABGR, `+0xC` byte shadow on, `+0x10/+0x14`
  shadow offsets, `+0x18` outline) `0x088321EC`, text `0x0883EE74([+0x78 + 4*[+0x70]], -1)`, draw `0x08832530(font, x,
  y, str, -1, -1)`, `0x08832500`, `0x08838120`, `0x08837F54(0x08B4E690, list, 0)`. Colour orange `0x134AFF` for
  techniques (`+0x70 < 5`), blue `0xFF4B13` for union abilities. `0x089F1C50` fills `+0x78..+0x88` with the local
  player's first 5 records' `w1` and `+0x8C/+0x90 = 0x2D3/0x2D4`.
- **Running technique:** `0x08998BE4(fighter index)` = index 0..6 of the one-tick flag set among fighter
  `+0xEDA..+0xEE0` (0..4 the character's techniques = records 0..4, 5/6 union abilities), else -1; the window's
  update opens with it.
- **Technique records** [CD]: `[[0x08B61178 + 4*idx] + 0xBC]` (= `+0x14` struct `+0xA8`), 0x20 bytes each until
  `w0 == -1`: `w0` pause page, `w1` name text id, `w2` combo text id, `w3` condition (0 always, else must equal
  `clamp(byte [[0x08A7F708]+0x52C5], 0, 1) + 1`), `w7` flag. The pause list `0x08A2AD5C` copies them into rows
  {w1..w7}; `0x08A29118` draws them (`0x08A28F38` generic text, combo with `t1 = 1`). Goku: records 0..4 = L+O,
  L+up+O, L+△, L+up+△, L+down+△.
- **Text by id** `0x0883EE74(id, -1)`: searches the 16 loaded txt1 tables at `0x08A78EF8`; unknown -> empty string.
- **Font engine:** `0x08831F68(font, str)` returns the widest line in px; `0x0883218C` = line count. Glyphs are 16x16
  sprites; vertices u16 u, u16 v, u32 colour, s16 x, y, z (stride 16), `sceGuDrawArray` `0x08A642D4(6, 0, n, 0,
  verts)` (vtype 0 = keep the current one); no scale anywhere [CD: scaling the vertices works].
- **Ki** [CD]: fighter `+0x1A34` life, `+0x1A40` ki (bar = 20000), `+0x1A44` ki max (100000 on Goku = first, yellow,
  full bar; not sparking), add `0x08927570(f, n)` (clamps to max), check `0x089275B8(f, n)` (ki >= n), spend
  `0x089275DC(f, n, force)` / `0x08927638(f, n)` (both also clear `+0x1A54`; `0x089275DC` with force 0 spends nothing
  while flag `+0xDDB`/`+0xF7D` is set); gradual ki drain in `0x08929E88` (`+0xAD8` pending, `+0xADC` per tick; flags
  `+0xF6A`, `+0x110C`). Accesses use the base `f + 0x1A34` with small offsets (`+0xC` ki, `+0x10` max, `+0x20` =
  `+0x1A54`).
- **Sparking** [C, CD by his test, session 34]: `+0x1A54` is the orange gauge while charging past a full ki bar
  (grows from 0) and the sparking timer after it. The explosion (`0x08928718` at `0x089295C8`, also `0x08929840`)
  sets ki = max, `+0x1A54 = 30000` and flag `+0xDDB = 1`; `0x0894AFE4` (at `0x0894B410`) subtracts per tick and at 0
  clears `+0xDDB` and `+0xF7D`. `0x08996C68(fighter index, on)` forces it (on: ki + 100000, `+0x1A54 += 30000` capped,
  flag set; off: flags cleared); its only caller is `0x089A5FE8`. `0x089277D0` (hit/technique effects) can also set
  `+0x1A54 = 30000` and the flag. Rule used by the charge list: on at `+0x1A54 >= 30000`, off at 0.
- **Fighter flag blocks** [C]: bytes at `+0xDC8 + n` (block A), `+0xF6A + n` (block B), `+0x110C + n` (block C),
  0x1A2 apart; setters follow `if (byte +0xDD4 < stamp) save old; flag = 1; stamp = +0xDD4` with stamps at
  `+0x1463..` / `+0x15D0..`. Flag 0x13 (`+0xDDB`/`+0xF7D`) = sparking; flag 0xD6 (`+0xE9E`/`+0x1040`) = ki spent by a
  technique this tick (set after `0x089275DC(f, n, 1)`, e.g. `0x08972FCC`); the HUD ki bar shows state 2 for it.
- **Actions** [CD]: fighter `+0x984`: 12 idle, 16 move, 60 charging (L held), 73, 188, 189 (combos, rush), 286
  Kamehameha (costs 60000 ki). Handler table `0x08A7DC98`: 12 `0x089643C8` and 60 `0x08960C7C` are unique entries.
- **Combo counter** [CD, his editor session]: not in the HUD roots; full-screen AGS `combo_hits` (entry 40, code 0x28,
  RHG 41, slots `btl_hits_moji`, `btl_hits01/02`, `btl_hits_x01/02`) and `hits_small` (entry 140, code 0x8C, RHG 141,
  `30_btl_hits_small01..05`); left and right player states and `_fr` variants; moved up 35 px by the port's asset
  patch (hits y 93..110, damage y 104..124).
- **`149_buttons` prompt pieces on screen** [CD, session 34]: `03.png` is a big sector piece (not a stick
  background); the "+" region `01.png (0, 0, 21, 22)` is drawn from a thin strip only.
- HUD bar class notes: `0x089E59D4` caches life/ki into `+0x10C..+0x118`, `+0xFC = ki / 20000`; `0x089E87A8`
  writes the ki state `+0x128` (0 normal, 1 `ki == [+0x1A44]`, 2 flag 0xD6 technique spend, 3 a bar boundary crossed [?])
  and the life state `+0x120` (3 while sparking flag `+0xDDB`/`+0xF7D`: the life bar sparks); `0x089E8FB0` compares
  `+0x128` with 3.

---

## 43. Session 35: local multiplayer and split screen (item 20) [C] static, [CD] confirmed in game

### 43.1 Pads and the human/CPU flag [CD]
- Raw pads: `0x08AF31A0 + k*16` (SceCtrlData: `+0` timestamp, `+4` buttons, `+8` lx, `+9` ly), 4 players.
  `0x0881A140` reads the local pad (`sceCtrlPeekBufferPositive(0x08AF31A0, 1)`, masks HOLD `0x20000`).
- `0x08819FA0(k)` converts raw pad k into the pad table **`0x08B4E990 + k*0x58`** (4 entries, `0x160` bytes, zeroed
  in `0x08811BC8`; `+0x0C` buttons, `+0x10` previous, `+0x14` pressed edge, `+0x00/+0x04` analog floats, `+0x2C`
  buttons read by menus, `+0x48` analog). **The stride is 0x58, not 0xD8** (older notes were wrong).
- Main loop `0x088044B0`: in WLAN (mode 11..14 with network ok) `0x0881A280` converts all 4 entries (the lockstep
  fills the raw pads); otherwise `0x0881A1A0` = `0x0881A140` + `0x08819FA0(0)` (only player 0).
- Per fighter tick `0x08931BE4(f)`: copies table entry `f+0x18` to `f+0x5A0`; `0x089315B4` builds the command word:
  **if byte `f+0x1690` != 0 it uses the AI word `f+0x1694` (analog `+0x1698/+0x169C`, written by the AI module
  `0x089B4EE0..0x089B5144` and `0x0898FD34`), else the pad copy.** So `+0x1690` = CPU flag, `+0x18` = pad index.
- `+0x1690` is set once at fighter creation (`0x0890EE40`, in `0x0890ED64`, called from `0x0890F470`) from
  `0x08858830(team, member)` = 1 when battle setup `0x08B48A20 + team*0x1D0 + member*0xD8` field `+0x13C == 2`
  (CPU). `[0x08B48A20 + 8]` = game mode (7 free battle demo/title, 0 free battle seen; 11..13 WLAN, `0x088585E4`).
- Fighter: `+4` team, `+8` member, `+0xC` active, `+0x2C` slot = `2*team + member` (the camera/HUD index; early in
  a battle the partners' `+0x2C` read 0 until they are set up).
- Port (session 35): forcing `+0x1690 = 0` and `+0x18 = k` per tick, and filling raw pad k + `0x08819FA0(k)` after
  `0x0881A1A0`, makes a second device drive the opponent perfectly [CD].

### 43.2 Cameras [CD]
- Camera manager `[0x08A7E260]`: **one camera per fighter slot** at `mgr + 0x720 + k*0x290` (k = slot). The battle
  tick `0x0885AC80` updates all 4 each tick (`0x089ACD40(k)` select + `0x089AC608(k)` update, k -> team `k>>1`,
  member `k&1` via `0x08858998`), then the camera loop `0x089ACDA8` picks the visible one.
- `0x089ACD40(k)` sets `mgr+0x1160` and the current camera `[0x08A7E25C]`. `0x089ACDA8`: scripted cameras first
  (`0x089AA7BC(n)` active, `0x089AA5D4`, `0x089AAE1C`; fighter special cameras via `0x0893C044`/`0x0893C0E8`), else
  `0x089ACA2C()` = camera index for the local player `0x0885862C()` (falls back when the fighter is not active),
  `0x089ACD40`, `0x089ACD80(1)` (`0x089AC060` on `mgr+0x1160`), `0x089AC284` (local player again).
- The intro/scripted camera seen in game: `0x08ECD4C0` (not a fighter camera). This is how WLAN shows each console
  its own fighter; all four cameras are always simulated.
- Other local-player users of `0x0885862C`: 73 call sites (HUD, camera, rumble, prompts, charge list...).

### 43.3 Battle draw and render packets [CD]
- Battle draw `0x0885AD48` (called from `0x0885ADC0` <- `0x089C48F4`): `0x088068FC(cam)`, `0x0880740C(cam)` (cam =
  `[0x08A7E25C]`), `0x089BDE94`, `0x0880BD3C`, `0x089BDFB4`, `0x0880BCF0`, `0x0887BAA4(1)` (render step, 29.3),
  `0x089BDFE4`, `0x08904EA0`, `0x089BE034`. It emits no GE commands directly (libgu context `[0x08B478D0]` read as `[0x08B478D0]` was 0; that address was a typo, see 46.6).
- **Render packets:** `0x08838054` opens a packet at nesting depth 1 (`[0x08A78E88]`): entry of 12 bytes in table
  `0x08B2D848` (count `[0x08B2E448]` < 0x80, parity `[0x08B2E44C]`), `+8` = `0x0882F838()` = sceGuStart (`0x08A634CC`,
  mode 3) at `[0x08AF3200 + parity*4] + [0x08AF3218]` (capacity `[0x08AF320C]`, active `[0x08AF321C]`).
  `0x08838120` closes (depth 0 -> `0x0882F8BC`: `0x08A63EE4` finish, offset += size aligned 64). `0x08837F54(q, node)`
  appends to a queue. `0x0882F910` resets the offset and flips the parity each frame.
- **Frame composer** `0x08837B68` (main loop `0x08804728`; `0x08837A74` is the other variant): sceGuStart of the
  main list, `0x08837F94(queue)` writes `BASE` + `CALL node+8` for each queued packet in insertion order,
  `0x08A63EE4` finish, `0x08838038`, `0x0882F910`, `0x088373FC`.
- libgu: list context `[0x08B478D0]` (`+8` current pointer); `0x08A63FA8` current pointer, `0x08A63FE4` set pointer,
  `0x08A642D4` sceGuDrawArray.
- **Measured main list of a battle frame (session 35, 2 passes):** a few setup packets (no primitives), then per
  pass: the pass's first packet (camera setup, no primitives), **`CALL 0x041E0100`: the map, a prebuilt display list
  in VRAM calling ~90 lists at `0x0A53xxxx` (7597 3D primitives + 1 2D)**, then fighter/effect packets (364, 376,
  47 3D primitives...), a shared list `0x08AF0B00` (3 2D primitives); after all passes the HUD packets (`0x08C18440`,
  75 2D) and `0x08A689D0`, `0x08A78E80`.

### 43.4 Misc
- `0x08905D60`/`0x08906614`: camera/intro target setup objects (write `+8/+0xC/+0x18/+0x1C/+0x28/+0x2C/+0x38`),
  not fighter setup.
- Heap addresses from a PPSSPP memory viewer (`0x0971xxxx`) are useless for the port (different heap layout);
  camera-related values shown there (-10.30, 1.81, 7.5) are not EBOOT or overlay constants. The model disappearing
  near the camera (a friend's lead) needs the PC of the instruction reading it (memory breakpoint), parked.

## 44. Session 36: split screen performance and fixes (item 20) [C] static, [CD] confirmed in game

### 44.1 Per-model visibility and detail [CD]
- Battle tick `0x0885AC80` calls `0x089AF124(?)`, then **`0x089AF33C(0)`** (at `0x0885AD20`) and `0x089AF48C(0)`,
  `0x0887B234(1)` after the camera update, i.e. with player 1's camera.
- `0x089AF33C(view)`: skips unless `[0x08B48A20+0x5C60] & [0x08A6FAD8] == [0x08A6FAE0]`; walks the model list
  (entity at node `+0x10`, flags bytes `+4/+5`); for each model sets `[ent+0xB10] = ent+0xA70 + view*0x50` and calls
  `0x089AECE0(ent, block)`; stores the current camera `[0x08A7E25C]` in the list header `+0xC`; ends with
  `0x089AEFB8` (draw list: memset 0xC4, lists by flags in `[0x08A7E278]+0xE0000-0xD4C + view*0x104`). Two block
  sets exist (`view` 0 or 1): the engine supports two views natively.
- `0x089AECE0(ent, block)`: clears the 0x50 block, `block[0] = [ent+0xA60]` flags, `0x089AE6E8` (visibility bit 2),
  **`0x089AE9F4` = frustum test (bit 2 cleared when outside)**, then distance to the camera from the view matrix
  (`+0x40`) = detail level (the point-cloud LOD of far fighters).
- `0x089AE9F4` reads the **camera matrix globals copied by `0x089AC060`**, not `[0x08A7E25C]`: re-running
  `0x089AF33C` for another view needs `0x089AC060(cam, 1)` first.
- `0x089AF48C(view)`: `[s0] = 0`, `8(s0) = view ? 2 : 1`, ORs every block's flags into `ent+0xA64` and into the
  global `[s0]`.
- Per view in the port (`lmp_draw`): `0x089AC060(cam,1)`, `0x089AF33C(0)`, `0x089AF48C(0)` before the draw; player 1
  last reproduces the tick's state. Fixed "fighters vanish in their own view when player 1 does not look at them"
  and the per-player LOD.

### 44.2 Camera matrices [C]
- `0x089ACD80(flag)` = `0x089AC060([mgr+0x1160], flag & 0xFF)` with mgr `[0x08A7E260]`.
- `0x089AC060(cam, flag)` copies the camera's matrices (`cam+320`, `cam+384`, 64 bytes each) into the buffers
  pointed by `[0x08B4E718]` and `[0x08B4E714]`, calls `0x0880F19C` (builds a render packet: `0x08838054` open,
  `0x08A642A8` sceGu call, `0x08838120` close, `0x08837F54` queue) and writes `[0x08A7E25C] = cam`. Callers:
  `0x089AAE1C` (x2), `0x089AC4B8`, `0x089AC504`, `0x089ACD80`.

### 44.3 Frame packet buffers [CD]
- Init `0x0883754C`: `0x088373C0`, `0x0882F648` (zero all globals), **`0x0882F6F4(0x68000, 0x800)`**, `0x0883801C`.
- `0x0882F6F4(cap, extra)`: `0x0882F68C` (free old), `[0x08AF320C] = align64(cap)`, `[0x08AF3210] = align64(extra)`,
  `[0x08AF3218] = 0`, allocates `2*cap + extra` with `0x089BFD60(size, 0x40, 0, 2)`; `[0x08AF3200] = base`,
  `[0x08AF3204] = base + cap`, `[0x08AF3208] = base + 2*cap` (extra area).
- `0x0882F68C`: frees `[0x08AF3200]` with `0x089BFDB0` and zeroes the globals. **The only free of the buffers.**
- `0x0882F838`: `sceGuStart(3, [0x08AF3200 + 4*[0x08AF3214]] + [0x08AF3218], [0x08AF320C] - [0x08AF3218])`
  (stub `0x08A634CC`), `[0x08AF321C] = 1`. `0x0882F8BC`: finish (stub `0x08A63EE4`), offset += size aligned 64.
  `0x0882F910`: offset 0, parity `[0x08AF3214] ^= 1`. **libgu never checks the end**: several views overflowed the
  416 KB buffer during attacks and ki charge and corrupted the heap (audio thread exit, hangs). Port fix: both
  buffers moved to reserved memory 5x larger; the free wrapper gives the game its own block back.

### 44.4 Threads and audio [CD]
- Thread 0: main, entry `0x08804160`, prio 61. Thread 1: audio output, entry `0x08831928`, prio 67
  (`sceAudioOutput2OutputBlocking`, loop in `0x088313B4`/`0x08A55944`). Thread 2: **ATRAC stream (music and
  voices)**, entry `0x0883ABC8`, prio 16, stack 0xA040, created by `0x08839C1C` (`sceKernelCreateThread` at
  `0x08839F04`, started with the object pointer); object built by `0x08839B38` (`+0` lwmutex object, `+0x10 = -1`,
  `+0x18/+0x19` bytes 0).
- Thread 2 loop: exits with `sceKernelExitDeleteThread(0)` (`0x0883E234`) when the byte `obj+0x18` is non-zero
  (`0x0883E220`), or at once when its stack is not 64-aligned; idles with `sceKernelDelayThreadCB(8000)` while
  `[0x08B48A10] & [0x08B48A14] & ~8` is non-zero; decodes with `sceAtracLowLevelDecode` under
  `sceKernelLockLwMutexCB`. Nothing in the game sets `+0x18` during play (no wait/delete of this thread found):
  its exit means memory corruption.
- Stubs: `0x08A669A4` CreateThread, `0x08A6696C` StartThread, `0x08A669CC` ExitDeleteThread, `0x08A66A04`
  ExitThread, `0x08A66974` WaitThreadEnd, `0x08A669EC` WaitThreadEndCB, `0x08A669FC` DeleteThread, `0x08A669BC`
  DelayThreadCB, `0x08A66924` DelayThread, `0x08A66884` LockLwMutexCB, `0x08A66874` UnlockLwMutex, `0x08A666DC`
  sceAtracLowLevelDecode, `0x08A666EC` LowLevelInitDecoder, `0x08A666FC` GetAtracID, `0x08A666F4`
  ReleaseAtracID, `0x08A66424` sceUmdGetDriveStat, `0x08A6641C` sceUmdWaitDriveStatCB.

### 44.5 Target ring (yellow lock-on ring) [C]
- Class ctor `0x089F283C` (0x78 bytes; base `0x089D1538`; vtables `+0x40 = 0x08A72EC0`, `+0x44 = 0x08A7FB80`;
  `+0x68 = -1` AGS handle, `+0x6C` holder, `+0x70` fighter binding, bytes `+0x74..+0x76`). Two instances
  `mgr+0x84/+0x88` bound to player 1's opponents (39).
- Vtable `0x08A72EC0` (pairs `(0, fn)`): `+0xC 0x089F2930`, `+0x14 0x089F2FFC` load, `+0x1C 0x089F2898` unload,
  `+0x64 0x089F30B4` update, `+0x6C 0x089F3404` draw, then `0x089F351C 0x089F3538 0x089F3554 0x089F355C 0x089F3580
  0x089F3BE4 0x089F3D74 0x089F36D0 0x089F3650`.
- Load `0x089F2FFC`: battle_ui pak `[[0x08A7F280]+0x10]`, AGS/RHG `0x83/0x84` (entry 131, target ring) into `+0x68`,
  holder `0x089BFDF4(0x54)` + `0x089D1EE8(holder, handle, 0, 5)` into `+0x6C`.
- Update `0x089F30B4`: needs `+0x75` and `+0x70`; picks by the view's target (`0x089F2704`, fighter table
  `[0x08A7DBC8]`, stride 0x1A90) and starts/stops the animation (`0x089D15F0`).
- Draw `0x089F3404`: needs `+0x70`, `+0x74`, `+0x75`, holder `+0x15`; copies the holder into its instance (slot `+8`,
  offsets `+0x18/+0x1C`, position `+0x2C/+0x30`, **three floats `+0x34..+0x3C` (likely the world position)**,
  scale `+0x20/+0x24`, colour `+0x40..+0x4C`, mask `+0x50`) and calls `0x089D1B94`. The projection seems to happen
  at draw time with the current camera [C-1]; it is drawn once, in the HUD, full screen.

### 44.6 Render targets in battle [CD]
- With `TTT_SCALE` the display buffers are relocated to `0x10000000` and `0x11320000` (3072 wide at scale 6);
  `0x13060000` (384 wide = 64 real px) is the small target the fighters' shadows use: ~180 primitives and ~4 000
  vertices per view with 4 fighters. Drawing it once per frame and reusing it in the other views gives the same
  image (checked by him), so its content does not depend on the camera.

## 45. Session 37: shadows, libgu map, special cameras, per-player HUD classes (item 20) [C] static, [CD] confirmed in game

### 45.1 Fighter shadows [CD]
- Work buffer `0x08837454()` = VRAM base `[0x08B2D840]` + `0x158000` (PSP `0x04158000`; the port relocates it: at
  scale 6 `0x13060000`, at scale 4 `0x11580000`). Also used by `0x0880A66C` (from `0x089AF5AC`), `0x0883851C`,
  `0x089BF278`.
- Battle draw calls `0x0880BD3C`: after the fighters' packet it opens a packet and sets the draw buffer to the work
  buffer (`0x088374F0(addr, psm 2 = 4444, 64, 64, 64)`), offset `0x800,0x800`, viewport 64x64 at `0x7E0`, scissor
  1..62, disables depth, alpha test, blend, texture, stencil; `sceGuColor`-like `0x08A64534(-1)` (white).
- Silhouettes: for each shadow-casting model (flags `ent+0xA60` bits 2 and 0x10, block flags 2 and 0x10, `0x10000000`)
  it calls **`sceGuPixelMask(table[ent+0x16B8])`**, table `0x08A78844` = `0xFFFFFFEF, DF, BF, 7F` (red bits 4..7),
  `0xFFFFEFFF, DFFF, BFFF, 7FFF` (green bits 12..15), then `0x0880E480(ent)`. So fighter k writes **only bit k** of
  the 16-bit pixel (bits 0..7, up to 8 casters). `0x0880E480`: `ent+0x16B8 = [0x08A78A10]++` (sequential index),
  near (distance < 300) = model matrices + `sceGuCallList([ent+0x16C0])` (the silhouette list); far = a 8x8 white
  sprite at (28,28)-(36,36). Pixel mask reset to 0 at `0x0880C2C0`.
- Shadows (`0x0880EA94` per model, from the second loop): texture = work buffer (`0x088374BC`:
  `sceGuTexImage(0, 64, 64, 64, addr)`), `sceGuTexMode(6 = T16)`, `sceGuClutLoad(1, 0x08A78880)` (entries 0 = 0,
  1 = `0xFFFFFFFF`), and per shadow **`sceGuClutMode(3, shift = ent+0x16B8, mask 1, 0)`** (`0x08A647C8` at
  `0x0880EC24`): index = (pixel >> k) & 1, so each shadow samples only its own fighter's bit.
- Port bug fixed in session 37: the GL path translated the pixel mask to `glColorMask` (whole channels), so every
  silhouette wrote every bit and every shadow showed all nearby fighters. The software rasterizer was right.

### 45.2 libgu functions identified [C]
`0x08A64240` sceGuDisable(state), `0x08A641E8` sceGuEnable(state), `0x08A6491C` sceGuPixelMask (writes GE 0xE8 and
0xE9), `0x08A647C8` sceGuClutMode(cpsm, shift, mask, a3) (GE 0xC5), `0x08A64804` sceGuClutLoad(blocks, addr),
`0x08A64704` sceGuTexImage(level, w, h, stride, addr), `0x08A64588` sceGuTexMode(psm, ...), `0x08A64534(v)` a state
setter through `0x08A65374(ctx, 7, v)`, `0x08A638D8` sceGuCallList, `0x08A642A8` sceGuSetMatrix(type, m)
(0 projection, 2 model, 3 texture: the shadow projection uses the texture matrix), `0x08A63F00` sceGuGetMemory, `0x08A642D4` sceGuDrawArray,
`0x08A634CC` sceGuStart, `0x08A63EE4` sceGuFinish. libgu context `[0x08B478D0]`.

### 45.3 Camera loop and special cameras [CD]
- `0x089ACDA8` (camera loop), in order: (1) cman 0 active (`0x089AA7BC(0)`): `0x089AA5D4(0)`, `0x089AAE1C(0)`,
  visibility mask 0x1F; (2) a fighter cman (`0x0893C044` fighter, `0x0893C0E8` active): cman of that fighter's
  `+0x30`; (3) **fighter special camera**: `0x089ACCC4()` scans the 4 fighter cameras (manager `[0x08A7E260]`, field
  **`+0x9A8 + k*0x290`** = priority, start -9999) and returns k when exactly one camera has the maximum and it is
  > 0, else -1; then that camera is selected (`0x089ACD40(k)`, `0x089ACD80(1)`), owner 0, mask 0x1F.
  Transformations and attacks with a shot use this path: the normal fighter camera following a bone; (4) cman 1..2
  for the local player (`0x0885665C`); (5) otherwise the local camera `0x089ACA2C()` + `0x089AC284`, and the mask is
  computed per fighter (`+0x30` group).
- Visibility struct `0x08B4E5F0` (= `0x08B48A20 + 0x5BD0`): `+0` visible-fighter mask (`0x08856564` set,
  `0x08856578(i)` test), `+4` owner (`0x0885659C` set, `0x088565B0` get), `+8/+0xC` masks of cman 1/2
  (`0x08856624(n)`, `0x0885665C(n, i)`). Scenes hide the other fighters through this mask.
- Port (session 37, [CD]): split screen draws full screen when the current camera is not player 1's (cman) or
  `0x089ACCC4() >= 0` (special camera of any fighter).

### 45.4 Per-player HUD classes [C] (for the per-player HUD, item 20)
Classes whose methods call the local player `0x0885862C` (73 call sites; vtables found from the ctor's `lui/addiu`
store; loads read from `0x088404D8` calls in their vtable methods). Most are created by `0x089D4CD4` (method +0x14
of class `0x089D3930`, vtable `0x08A710F8`, created by `0x0885A8DC`).

| Ctor | Vtable | AGS code (battle_ui name) | Role |
|---|---|---|---|
| `0x089E9E78` (2 instances) | `0x08A72710` | 40 `combo_hits` | hit combo counter |
| `0x089EAA14` | `0x08A727B0` | 140 `blast_hits` (RHG 141) | damage / blast hits counter |
| `0x089D72F4` | `0x08A71410` | 146 `buttons` | command prompt and charge indicator (update `0x089D8528`) |
| `0x089F283C` (2) | `0x08A72EC0` | 131 `target` | target ring (44.5) |
| `0x089F1824` | `0x08A72E10` | 129 `skill_bg` | technique name window (42.9) |
| `0x089D6390` | `0x08A71338` | 90 `action_text` | action texts |
| `0x089EBF08` (by manager `0x089E2EFC`) | `0x08A729C0` | 38 `partner_status` (RHG 39) | partner status |
| `0x089DB5A0` | `0x08A717C0` (+ `0x08A7F908`) | 237 `clash_arrows`, 239/241 `clash_hud_1/2`, 256 `clash_result`, 263 `versus`, 270 `clash_result_2` | beam clash HUD |
| `0x089D5B20` | `0x08A71270` | 8 | ability icons (39) |
| `0x089F52BC` | `0x08A73120` | 142 / 144 | union counter (39) |
| `0x089E19B0` | `0x08A71958` | 10 root | HUD manager class |

Other local-player users by function (not yet mapped to classes): `0x089D44C0`/`0x089D499C` (vtable near
`0x08A71178`, doubtful), `0x089D8E0C`, `0x089DAA94` (ctor `0x089D9B10`, vtable `0x08A7F8A8`), `0x089EB238`,
`0x089EF3B8` class (`0x089EFBA0`, vtable `0x08A7FB20`), `0x089F2704`, `0x089F55E4`; camera and scene code
`0x08905D60`, `0x08906614`, `0x08A18730`. The arrows pointing to the enemy are not identified yet.

## 46. Session 38: HUD tree, HUD container, lists, loaders (item 20, per-player HUD) [C] static, [CD] confirmed in game

### 46.1 HUD node tree [CD]
- Every HUD object derives from base `0x089D1538`; vtable pointer at `+0x40`, entries of 8 bytes (`int16` this
  adjust at `+0`, function at `+4`); a virtual "at +X" means entry `vt+X` (function at `vt+X+4`). Base layout used
  by every class: `+0x08` destructor (a1 = 3 deletes), `+0x10` load (called at registration), `+0x20` update
  wrapper `0x089D18A4` (calls `+0x58`, `+0x60` update), `+0x30` draw wrapper `0x089D1948` (calls `+0x68` draw),
  `+0x40` "hidden" query, `+0x78` start (`0x089D15F0`), `+0x80` stop (`0x089D161C`), `+0x88` bind fighter entry,
  `+0x90` show/event.
- Node fields: `+0x0C` parent, `+0x10`/`+0x14` child list head/tail (children linked by `+0`), `+0x08` priority
  byte, `+0x2C..+0x31` enable bytes, **`+0x34` pass mask**. `0x089D0310(parent, child, prio, 0)` inserts by
  priority and calls the child's load; `0x089CFD08(parent, child)` unlinks.
- **Update walk `0x089CFEA4(node, ctx)`**: children first (recursive `jal`), then the node's `+0x20`.
- **Draw walk `0x089CFFFC(node, ctx)`**: draws the node only if `(1 << [ctx]) & node+0x34`, then recurses into its
  children whatever the mask. Setting `+0x34 = 0` hides one node and keeps its children (used by the port).
- **Root draw `0x089D070C(root, pass)`**, root `[0x08A7F768]`: opens a list (`0x08838054`), state setup, walk,
  closes and queues it (`0x08838120`, `0x08837F54(0x08B4E690, list, 0)`). Called by `0x0885ADC0` right after the
  battle draw `0x0885AD48` (ra `0x0885AE74` / `0x0885AE88`, pass 0 or 3). Root update `0x089D06F8`.

### 46.2 HUD container (class `0x089D3930`, size `0xAC`) [CD]
Created by `0x0885A8DC`, stored at **`[0x08A7B850]`** (getter `0x0885AC68`, 58 callers), registered under the root.
Load **`0x089D4CD4`** creates the children (alloc `0x089BFDF4(size)`, ctor, store, then `0x089D0310(ct, obj, 0x80,
0)` for all at the end):

| Offset | Ctor | Size | What |
|---|---|---|---|
| `+0x68` | `0x089E19B0` | | HUD manager (bars, rings: 39, 44.5) |
| `+0x6C` | `0x089D6390` | `0xA4` | action texts |
| `+0x70` | `0x089F1824` | `0x94` | technique window; bound with `+0x88` to `base + 0x1A90 * local` right after creation |
| `+0x74` / `+0x78` | `0x089E9E78(o, 1 / 0)` | `0x94` | combo counters (update `0x089E9898`, draw `0x089E9AF0`, local fighter by `0x089EA2F0`) |
| `+0x7C` | `0x089EAA14` | `0x94` | damage counter (blast_hits 140) |
| `+0x80` | `0x089DAC90` | `0x74` | **battle_text (AGS 14)**: Ready / ¡A luchar!, ¡Primer ataque!, ¡Explosión! |
| `+0x84` | `0x089EEA00` | `0x74` | AGS 77 pieces (events from the container update) |
| `+0x88` | `0x089D72F4` | `0xDC` | command prompt and charge indicator (update `0x089D8528`, draw `0x089D8B2C`) |
| `+0x8C`, `+0x90` | `0x08A17324`, `0x08A195A8` | | mode/overlay HUD (AGS 0xA2.. range) |
| `+0x94` | `0x089EE614` | | AGS 77/88/89, events `+0xE0..+0xF8` |
| `+0x98` | `0x089DB5A0` | | clash HUD |
| `+0xA0`, `+0xA4`, `+0xA8` | `0x08A24878`, `0x08A15C2C`, `0x08A2B770` | | mode HUDs |

- Unload `0x089D39B4` (vt `+0x18`) unregisters and deletes each child **by its pointer** (not by list); destructor
  `0x089D3DD4`.
- **Update `0x089D5164`** (vt `+0x60`): reads the local fighter's per-tick flag blocks (`+0xF30`, `+0x10D2`,
  `+0x1274`, `+0x1416`, stride `0x1A2`) and fires its own events: `+0xA0` (-> `+0x80` battle_text, codes 7, 4),
  `+0xA8` (-> `+0x84` vt `+0x90`, codes 2..11), `+0xB0` (-> `+0x84` stop). Event methods: `+0x98` `0x089D3FEC`
  (-> `+0x70` vt `+0x98`), `+0xA0` `0x089D4030`, `+0xA8` `0x089D4074`, `+0xB0` `0x089D40B8`, `+0x108..+0x128` prompt
  (`0x089D43C8` .. `0x089D4498`, no direct callers).
- Game code calling the container through the getter (vt offset: functions): `+0xA0`: `0x08906614`, `0x08907064`,
  `0x089098D0`, `0x08909E9C` (battle flow, Ready/Fight); `+0xF0`: `0x0885A0F4`, `0x0885A5AC`, `0x089094F8`,
  `0x0893AEE8`; `+0xC8`: `0x0885B304`, `0x08909134`; `+0x130`: fighter code (`0x0893A568`, `0x08977544`,
  `0x0897DC98`...); `+0x150`, `+0x148`, `+0x140`: `0x08939128`, `0x0893B210`; `+0x158..+0x170`: `0x08909814`,
  `0x089098D0`; `+0xF8`, `+0x100`, `+0xC0`, `+0xD0`, `+0xE8`: one or two each.
- Fighter entries: `base = [[0x08A7DBC8] + 4]`, entry `i` at `base + 0x1A90 * i` (`+4` team, `+8` member, `+0xC`
  active, `+0x2C` slot); the local index from `0x0885862C` indexes entries directly here.

### 46.3 Target ring details [CD]
- Created by the manager init `0x089E2EFC` (`0x78` bytes each, at `0x089E3048`/`0x089E3070`), bound with vt
  `+0x88` (`0x089F3554`, stores `+0x70`) to the same opponents as the bars, registered under the manager.
  Manager start `0x089E1F78` -> rings `+0x90(1)`; stop `0x089E22C0` and hide `0x089E26F8(a1 = 0)` -> `+0x90(0)`
  (`+0x75` visible, clears holder `+0x15`).
- `0x089F3580` (vt `+0x98`): world position from the bone, projected with **the current camera's matrix
  `[0x08A7E25C] + 0x140`** through **`0x089D3800(out, mtx, in, n)`**: `in` 4 floats (x, y, z, w = 1) per point,
  `out` 2 floats (screen x, y in 480 x 272 units); returns non-zero when on screen (`+0x74`). Holder `+0x18/+0x1C`
  get the integer position: the ring is 2D at a CPU-projected point.
- Fighter world position: `entity_of(entry) + 0x950..0x958`.

### 46.4 Prompt class (`0x089D72F4`) [C]
Update `0x089D8528`: hidden when the container says so (vt `+0x40`), reads the local fighter (`0x0885862C`) and
its command list (`0x0899A298`), drives its own state with `0x089D8148`, `0x089D826C`, `0x089D839C`, `0x089D83D0`
and the list `0x089D82A0` (ra `0x089D88CC`). Draw `0x089D8B2C`: holder draws gated by holder `+0x15`. It polls;
no external events are needed for a per-player copy.

### 46.5 Per-frame lists and the HUD list [CD]
- **`0x08838054`** opens a list: nesting counter `[0x08A78E88]` (nested calls return 0 and draw into the open
  list); **list table of 128 per frame**, count `[0x08B2E448]`, parity `[0x08B2E44C]`, 12-byte entries at
  `0x08B2D848 + parity * 0x600`; past 128 it returns 0. `0x08838120(list)` closes; `0x08837F54(queue, list, prio)`
  appends to the queue `0x08B4E690`. Measured: 34-47 lists per frame in 2 and 4 views (63 on the first 4-view frame).
- The HUD root draw makes one list from the packet buffer (`0x0882F838`); it is CALLed at top level like the
  battle packets, so per-pass ranges work for it.

### 46.6 libgu list pointer [C]
`sceGuGetMemory` `0x08A63F00` reads the context at **`[0x08B478D0]`** (`lui 0x8B4; lw 0x78D0`), current write
pointer at `+8`. Earlier sections wrote `0x08B378D0` (typo, corrected here and above): the session 35 conclusion
"the libgu context is 0 during the battle draw" was read at the wrong address and should be re-measured before
relying on it. During the HUD draw the context is live: the port reads `[[0x08B478D0] + 8]` before and after each
node to get the node's range in the list.

### 46.7 Loaders and the AGS draw path [CD]
- **`0x088404D8(mgr 0x08B48200, pak, ags, rhg)`** -> `0x088403F0`: finds a free slot in a 0x200-entry table, allocs
  a 0x1C handle (`0x089BFDF4`), loads with `0x088412F4(handle, ags, rhg)` and returns the handle's first word (the
  data pointer). No sharing: every call loads again. `0x088404F4` is the same with explicit codes (one caller,
  `0x088405AC`).
- **AGS instance draws do not go through `sceGuDrawArray` `0x08A642D4`**: the AGS draw `0x089D1B94` reaches the GE
  through virtual calls (static call tree ends at `0x08840B04`, `0x08840BA4`, `0x08840C14`). Only font text
  (`0x08832530` path) uses `sceGuDrawArray`. Other direct PRIM emitters found by `lui 0x40x`: `0x08A63FF4`,
  `0x08A64A58`, `0x08A64ECC`, `0x0880A66C`, `0x08806BB8`, `0x0882EBA4`.

### 46.8 battle_ui section 1 names (`assets/.../battle_ui_es/1_battle_ui`, his listing)
`001_empty.bin 002.bin 003..007_cman_1..5.cma 010_tex_empty.ags 011_tex_empty.rhg 012_arrow.ags 013_arrow.rhg
014_battle_text.ags 015/016_empty.bin 017_battle_text.rhg 018..020_empty.bin 097_radar_1.ags 098_radar_1.rhg.png
099_radar_2.ags 100_radar_2.rhg.png 101..108 radar_dots_1..4 (ags + rhg.png) 109_radar_3.ags 110_radar_3.rhg.png
111..114 radar_dots_5, 6 115_ready_text.ags 116_ready_text.rhg 129_skill_bg.ags 130_skill_bg.rhg 131_target.ags
132_target.rhg.png 133_partner_state.ags 136_partner_state.rhg.png 140_blast_hits.ags 141_blast_hits.rhg.png
146_buttons.ags 149_buttons.rhg 279_hud_root_bt3.ags 280_charge_list.ags` (134, 135, 137..139, 147, 148, 150..152
empty). **`012_arrow` is the enemy-direction arrow candidate** (class not mapped yet: find the `0x088404D8` caller
with codes 12, 13).

## 47. Session 39: allocation gate, battle arenas, aura particle pools (item 20, 4-view hang) [C] static, [CD] confirmed in game

### 47.1 Allocation gate [C]
- **`0x089BFD60(size, align, a2, a3)`**: `memalign(align, size)` (`0x08A50A18`, its only caller) then `memset(p, 0, size)`.
  Wrappers: `0x089BFDF4(size)` and `0x089BFE3C(size)` (align 0x40, a3 = 2). **The whole game allocates through it.**
- **`0x089BFDB0(p)`**: free; skips pointers for which `0x088401F0(p)` is non-zero (resource region), else `free`
  `0x08A50A64` (other caller `0x08A59728`, libc internal). `0x089BFE18(p)` = free if non-null.
- With 4 local players and every per-player HUD copy the game heap (40 MB in the port) **returned null for the
  2 003 968-byte battle arena block** [CD]. The port's `heap_spill` patch serves such requests from port memory.

### 47.2 Battle arena system (object `[0x08A7D4D0]`, 0xDC bytes) [C], effect [CD]
- `0x088FE300(a0, flag)`: allocates the object (`0x089BFD60(0xDC)`), `+0xD8` = arena enable mask (2 or 0x3FFE),
  total size `0x088FDFC8()` (sum of enabled arenas: `0x8400`, `0x121000`, `0x6000`, `0x1C00`, `0x15400` x3 ...),
  block `0x089BFD60(total)` into `+0xD0`; **if the block is null it returns without carving the arenas, but the mask
  stays set**. `0x088FE0F4` carves: `0x088FE0E0(arena, size, ptr)` = `+8` size, `+0` base, `+4` current.
- Arena `i` = 16 bytes at `obj + i*16` (`+0` base, `+4` current, `+8` size, `+0xC` used). `0x088FE538()` = current
  arena index `+0xD4`; `0x088FE528(i)` sets it.
- **`0x088FE410(i, size)`**: if mask bit `i+1` is set, bump allocation **without any bound check** (`v0 = +4`, `+4 +=
  size` rounded to 32); else `0x089BFD60`. `0x088FE49C(i, p)`: free only for non-arena allocations; `0x088FE4E8(i)`
  resets an arena; `0x088FE3BC` frees the block and the object.
- **Failure mode [CD]:** null block -> arenas with base 0 -> allocations at addresses `0x0000xxxx`; the aura manager
  landed at `0x00008F80`, nodes at `0x00009420`, and the PSP scratchpad `0x00010000` (used by the matrix code
  `0x089B2AB0..0x089B2ABC`, `0x089B6FC4`, `0x089B5F5C` every tick) overlapped node 132: its link was overwritten,
  the particle list pointed to garbage and the aura update spun forever (also effects vanished).

### 47.3 Aura particle pools (manager `[0x08A7C790]`) [C], lists [CD]
- Manager fields: `+4` capacity of pool B (200 measured), `+8` capacity of pool A, `+0xC` pool B nodes, `+0x10` B
  free list, `+0x14` B active list, `+0x18` pool A nodes, `+0x1C` A free list, `+0x20` A active list, `+0x24` B used,
  `+0x28` A used, `+0x490` another block; `+0x494/+0x495` flags. Freed by `0x088B6A5C` (arena `0x088FE49C`).
- Pool B: node `0xD0` bytes, next `+0xC0`, `+0` flags (bit 4 = done), `+7` owner byte (aura id), `+9` slot index.
  Alloc `0x088B2F24` (pop free, else carve from `+0xC`, null when full), free all of an owner `0x088B4418(owner)`.
- Pool A: node `0xB0`, next `+0xA0`, owner `+4`; alloc `0x088B24CC`, free all of an owner `0x088B2554`.
- Aura update **`0x088B446C(aura, owner)`** walks the whole B active list, calls `0x088B3F54(aura, owner, slot, 1)`
  for its dying particles and moves dead ones to the free list. A broken link makes it loop forever.
- All 24 functions that read `[0x08A7C790]` are in `0x088B2000..0x088B7FFF` (the aura module).

### 47.4 Other facts [C]
- `0x08840640(mgr, data)` (-> `0x088405C8`) unloads what `0x088404D8` loaded; 104 callers. HUD classes call it in
  their unload/destructor (AGS 77 `0x089EEA50`, prompt `0x089D7378`).
- The AGS 77 class (`0x089EEA00`, vtable `0x08A72C00`) and the prompt class load through a global first-use init
  (`[0x08B48A08]`: `0x088402C0(0x08B48200)`, `0x08A5916C`).
- Prompt class `0x089D72F4` derives from `0x089ED290` (vtable `0x08A72AA0`, `+0x68` = value of its `+0x88`), then
  vtable `0x08A71410`; its update `0x089D8528` and everything it calls (`0x0899A298`, `0x08999A58`, `0x08999978`,
  `0x089997F4`, `0x08999B2C`, `0x089849F8`, `0x08999E6C`, `0x089D7B78`) only read fighters. When the local entry is
  inactive it shows the prompt of the team partner (`entry +0x1A5D`). Holder instances append to the resource
  handle's instance vector (`handle +0xC..+0x14`, `0x089D1EE8`).
- Fighter entry `+0x1690` = CPU flag (byte), `+0x18` = pad index; per-fighter pad words `0x08B4E990 + idx*0x58`.

## 48. Session 40: AGS load sites, pak header, root slot attach sites (item 20, multiplayer HUD layout) [C] static, [CD] confirmed in game

### 48.1 AGS loader and pak header [CD]
- `0x088404D8(mgr 0x08B48200, pak, ags, rhg)` calls `0x088403F0`, which reads the entry offsets as `lw [pak + 4*code]`
  (little endian): **the AGS/RHG code is the 1-based file number** (`279_hud_root_bt3.ags` = code 279 = `0x117`).
  The u32 at `pak + 0` is the entry count (battle_ui with the session 40 patch: 295); a code is present when
  `code <= count`. The port redirects a load by rewriting `a2` before the call (asset patch entries).
- battle_ui pak pointer: `[[0x08A7F280] + 0x10]` (also `a1` of every load below).

### 48.2 battle_ui piece load sites (`jal 0x088404D8`; ra = jal + 8) [CD]
| AGS | Piece | jal | ra | rhg arg |
|---|---|---|---|---|
| 10 / `0x117` | HUD root | `0x089E2F68` | `0x089E2F70` | 11 |
| 14 | battle_text | `0x089DB190` | `0x089DB198` | `s2` (16/17/18 by language) |
| 40 | combo hits counter | `0x089E9F94` | `0x089E9F9C` | language trio 42..44 |
| 90 | action texts | `0x089D683C` | `0x089D6844` | `s2` (92..94) |
| 129 | technique window | `0x089F1EC8` | `0x089F1ED0` | 130 (`0x82`) |
| 140 | damage / blast hits | `0x089EAB28` | `0x089EAB30` | 141 |
| 146 | prompt / charge indicator | `0x089D847C` | `0x089D8484` | `s2` (148..150) |
| 10 | other caller (not the battle root) | `0x089C0CA4` | | |
- "¡Primer ataque!", "¡Explosión!" and the other action texts are regions of the localized RHG of AGS **90** (states 3
  to 12), **not** battle_text 14. "¡Potenciación!" is `149_buttons/02.png` (AGS 146, state 25).

### 48.3 Root slot attach sites (string `lui/addiu` refs) [C]
- `BTL_SENZU_MAIN_1P` (`0x08A71C10`) in `0x089E4B58`; `BTL_SENZU_MAIN_ENEMY` (`0x08A71C40`) in `0x089E51B0`
  (attach through the object's vt `+0x98`, then holders `+0x7C/+0x80`).
- `BTL_COMMAND` (`0x08A729A0`, partner command "Normal") in `0x089EBD28` (holder `+0x74`).
- `BTL_RESTTIME` (`0x08A73024`, round timer, infinity in training) in `0x089F4C8C` (two refs `0x089F4CF0`,
  `0x089F4CFC`). The digits are right-anchored: a third digit grows to the left.
- Enemy arrows: AGS 12 loaded in `0x089D9210` (jal `0x089D9278`); AGS 13 loaded at `0x089F999C`, `0x08A0BF84`,
  `0x08A2F960`, `0x08A2F9A4`.
- Union counter digit: separate object `+0x78` of the union counter (`0x089F52BC`, 39), placed at `BTL_UNION_1P`.
- Game rule confirmed again: every attached piece is drawn at scale 1; the slot rect only moves it.

## 49. Session 41: HUD piece classes, digits, clash page, SFX listener, union energy (item 20) [C] static, [CD] confirmed in game

### 49.1 AGS instance draw and slot rects [C], used and confirmed [CD]
- `0x089D1B94(inst)` draws one AGS instance. Instance fields: `+0`/`+4` int position, `+8`/`+0xC` int offset added to
  the position, `+0x20`/`+0x24` float scale, `+0x30` AGS data, `+0x34` slot, `+0x4C` byte draw flag, `+0x50` mask
  (bit 1 position from the slot rect through `0x08840B04`, bit 2 colour from the slot, bit 4 scale from the slot
  matrix). A holder (0x54 bytes: `[+0]` instance, `+8` slot, `+0x15` visible, `+0x18/+0x1C` int offsets, `+0x20/+0x24`
  scale, `+0x2C/+0x30` position, `+0x50` mask) is copied into its instance field by field right before the draw.
- `0x08840B04(slot, &x, &y)` returns the slot rect min corner **as ints** (`slot+0xE4` x, `+0xE8` y, `+0xEC` w, `+0xF0`
  h; truncated). Child slot rects follow the parent instance transform (position + int offset, scale), with the
  mirror sign lost (min corner). Truncation makes mirrored children land up to 1 px left; the port places right-bar
  pieces from the P1 bar's layout instead (handoff 6.1). [CD]
- Drawing the same instance twice in one frame is harmless (digits draw one instance per value at several slots).

### 49.2 Generic digit object [C], confirmed [CD]
`[d + 4*v]` instance for digit value v (0..9), `+0x28` slot pointer array (slot i = digit i, i 0 = ones, right
anchored), `+0x2C` slot count, `+0x30` value, byte `+0x34` fixed count flag (else count = highest nonzero digit + 1,
min 1). Used by the senzu count (`senzu+0x84`), the union digit (`union+0x78`), the round timer (`timer+0x94`).

### 49.3 Senzu, partner command, round timer [C], confirmed [CD]
- Senzu classes `0x089E465C` (P1 team, vtable `0x08A71AB0`, manager `+0x9C`) and `0x089E4CB4` (enemy, `0x08A71B60`,
  `+0xA0`) share the draw `0x089E4354` (vt `+0x68`): holder `+0x7C` (attached to root slot `BTL_SENZU_MAIN_1P/ENEMY`),
  holder `+0x80` (child slot inside +0x7C), digit object `+0x84`.
- Partner command class: vtable `0x08A72984` (attach vt `+0x90` = `0x089EBD28`, draw vt `+0x68` = `0x089EBAB8`): holder
  `+0x74` (root slot `BTL_COMMAND`) and holder `+0x78` (the command text, child of +0x74).
- Round timer: attach `0x089F4C8C`, vtable `0x08A72F60`, draw `0x089F4990`: holder `+0x74` (root `BTL_RESTTIME`, or the
  infinity variant), holder `+0x90`, digit object `+0x94`.
- Union counter (`0x089F52BC`, vtable `0x08A73120`): draw `0x089F6060` draws holder `+0x74` then digit object `+0x78`;
  bind vt `+0xA8` = `0x089F6474` (`+0x80` = fighter); state `0x089F55E4` computes the gauge from `0x08927308([+0x80]+4)`
  (team leader) `+0x2D8` and writes it to the instance `+0x2C`.

### 49.4 Enemy arrows class [C]
Class ctor `0x089D9B10` (0x94 bytes, vtable `0x08A71588`: load vt `+0x10` = `0x089D9210` loads AGS 12, update `+0x60`
= `0x089D943C`, draw `+0x68` = `0x089D9738`), created by the manager init `0x089E2EFC` at `0x089E31F0` and stored at
**manager `+0xAC`**. Not copied per player yet (plan: like the target rings).

### 49.5 Clash page per-player entries and the side pick [C], confirmed [CD]
- Page (vtable `0x08A717C0`, draw vt `+0x68` = `0x089DFBD0`): entries `+0xC8`/`+0xCC` are the two clash participants
  (`+0x34` fighter table index, `+4` holder of their button); the animated button to press is holder `+0x9C`, attached
  to a fixed slot (left side, the local player's) and shown from tick 10 of state 2 (34.2).
- `0x089E0974(a, b, list, mode)`: compares the teams of two fighters (`[a+4]` vs `[b+4]`) and returns the slot named in
  table `0x08A7F960 + 12*(team differs)` +8: same team as the local player -> left slot, other team -> right slot.
  The start of a page animation is `0x089E09CC(page, k, flag)`.
- The port draws the button holder again mirrored (`x' = 480 - x - w`) for a human of team B (handoff 5.5). [CD]

### 49.6 SFX volume and pan by distance [C], confirmed [CD]
`0x0893D440` (battle SFX requests, 18.3) calls `0x0893CFD8(entry, &vol, &pan)` 5 times: it transforms the source
position by the **current camera** `[0x08A7E25C] + 0x40` matrix, derives volume 0..128 from the distance between the
two float limits in `f12/f13` and the pan from the angle (`0x0893CC58`, `0x08857734`; `0x089CABB8` = `0x089C9ECC(0)`
lowers the volume by 0x20 in some maps). Pure (no side effects): calling it once per camera is safe. The port picks
the loudest result over every human's camera (handoff 5.2).

### 49.7 Union energy [C], measured [CD]
- Energy lives in the team leader: `[fighter + 0x9D0] + 0x2D8` (int, max **500000** = `0x7A120`; 100000 = one unit).
  `0x08927308(team)` = first fighter of that team in the fighter table.
- Per-fighter reservations `fighter + 0x1A48 + 4*i` (i 0..2): `0x08927734(f, i, cost)` reserves, `0x08927754(f, i)`
  subtracts the reservation from the leader and clamps 0..500000, `0x08927744(f, i)` cancels; `0x08927794(f)` sums the
  three. `0x08927710(f, delta)` adds with clamp (27 callers: regen `0x08910E80`, others).
- Measured (session 41): ability costs 100000/200000/300000; reserve from `0x08983B00`/`0x08985428`, spend from
  `0x0898012C`/`0x08982274`, cancel from `0x08981B88` right after the spend and `0x0898D2EC/0x0898D2F8` (idle).
  **Regeneration is fast in VS: 300000 back to 500000 in about 4 s, both teams.** Team B (human P2) spends correctly.
- `0x0890FBD0` (from `0x08910508`) sets the leader energy to 500000 when the fighter or its partner has bit
  `0x02000000` in `leader + 0xC + 0x38 + 24*form` (`0x08926E94` = form index): a full refill event. [C-1]
- Solved in session 42 (50.1): the state `0x089F55E4` rebinds `+0x80` to the local player's fighter every frame.

## 50. Session 42: union state, pause, arrows lifecycle, team sizes, camera struct (item 20) [C] static, [CD] confirmed in game

### 50.1 Union counter state [C], fix confirmed [CD]
State table at `0x08A7FC00` (enter `0x089F55DC`, update `0x089F55E4`, exit `0x089F5B0C`). The update starts with
`0x0885862C()` (local slot), finds that fighter in `[0x08A7DBC8]` (falls back to the partner `slot^1` when the entry
`+0xC` is 0 and `+0x1A5D` set, else -1) and **stores it at `+0x80` every frame**, then writes the gauge (instance
`+0x2C`, `(energy % 100000) * 199 / 100000` style, cap 199) and the digit (`[+0x78] + 0x30`). Any counter copy must run
this state with the local player overridden to its fighter (port: wrapper `0x089F55E4`, `lmp_local` = bar fighter slot).

### 50.2 Battle pause Start check [C], used [CD]
- Struct `0x08B40A60` (accessor `0x08904ED8`): `+0` pad count, `+4` index of the pad that paused. `0x08904DE8` (battle
  setup, from `0x0885A9A8`) sets the count to **4 in WLAN, 1 otherwise** (`0x08904F04(n)`, also clears `+4`).
- `0x08904F30` (in state tables `0x08A7D8F8/9B8/A78`): outside WLAN, for pads `0..count-1`: menu word `+0x30` bit
  `0x1000` (Start edge) and `+0x2C` bit `0x4000` (L) not held -> `+4 = k`, return 1; fallback `0x08857734() == 8` and pad
  0 Start. In WLAN it returns 0 (the lockstep handles pause). `0x08905008` (tables `0x08A7D898/8B0/928`) is the same
  check without storing the index (skips). `0x0890509C` count getter, `0x089050BC` sets `+4`, `0x08909B14`: count 1 ->
  `+4 = 0`, else `0x08856870()`. No reader of `+4` found.
- Menu words `0x089C7008(k)` (from `0x08819FA0`), PSP bit -> game bit: Left 0x80->1, Right 0x20->2, Down 0x40->4,
  Up 0x10->8, 0x10000->0x10, 0x20000->0x20, 0x40000->0x40, 0x80000->0x80, Circle 0x2000->0x100, Cross 0x4000->0x200,
  Triangle 0x1000->0x400, Square 0x8000->0x800, **Start 0x8->0x1000**, Select 0x1->0x2000, L 0x100->0x4000, R
  0x200->0x10000 (bit 0x8000 and 0x20000+ from other checks). `+0x2C` held, `+0x30` edge (with repeat).
- Pause menus read pad 0. Port: count = local players during these checks, pad 0 gets the pauser's word while his
  pause runs, `0x0885862C` = his fighter. [CD]

### 50.3 Pause title (AGS 162) [C], fix confirmed [CD]
Pause page loader `0x08A182A4`: AGS pairs 0x9A..0xBD; the title holder `+0xA4` = `0x089D1EE8(holder, pak 0xA2/0xA3, 0,
3)` = states 0..3 `00_1P_PAUSE`..`03_4P_PAUSE` (holder list `+4` pairs (state id, anim), count `+0xC`). `0x08A16E60`
(page method, callers `0x08A17734/178DC/17BC0`) picks the entry with **state id 0** at `0x08A17270` (sets `[holder]`,
anim `+0x2C = 0`, calls anim vt `+0x40` with the visible flag). Port swaps the ids of state 0 and state k during the call.

### 50.4 Enemy arrows lifecycle [C], confirmed [CD]
Class `0x089D9B10` (0x94): load vt `+0x10` = `0x089D9210(this)` (globals only; loads AGS 12/13 into `+0x6C`), update
`0x089D943C`, draw `0x089D9738`, holder `+0x70`. The manager: init `0x089E2EFC` creates it at `0x089E31F0` and attaches it
as child (`0x089D0310(mgr, o, 0x80, 0)` at `0x089E38AC`); setup `0x089E38D4` calls vt `+0x88(o, mgr+0x70)` (root
attach); start `0x089E1F78` -> `0x089D15F0(o)` (vt `+0x78`); stop `0x089E22C0` -> `0x089D161C(o)`; teardown `0x089E1A3C`
detaches `0x089CFD08` and calls vt `+8(o, 3)`. A copy made later needs load + attach (if setup already ran) + start/stop.
Its holder may still be empty at its first update; drawing works once attached.

### 50.5 Battle setup team sizes [C], confirmed [CD]
`0x08858974(team)` = `[0x08B48A20 + team*0x1D0 + 0xC0]` = members in that team. **Team stride is 0x1D0** (member stride
0xD8; `0x08858830` uses the same: `0x08B48A20 + team*0x1D0 + member*0xD8 + 0x13C`). Creation loop `0x0890F470`: entry
`+0xC` active = `member < count(team)`; absent members get no `0x0890ED64` (no `0x08858830` call). In VS free battle
the game's setup marks extra members human (`+0x13C != 2`): a fighter with no player then has no AI unless the port
returns 1 from `0x08858830` at creation. [CD]

### 50.6 Camera struct (per fighter, `[0x08A7E260] + 0x720 + slot*0x290`) [C], used [CD]
- `+0x260` eye position (vec4, w 1), **`+0x270` rotation angles (X, Y, Z radians; not a target)**, `+0x288` value from
  `0x0898F22C` (lens/fov). Update `0x089AC608(k)`: `0x0898F130(fighter, cam+0x260, cam+0x270)`, then `0x089AC4B8(cam,
  flag)`.
- `0x089AC4B8(cam, f)`: `0x089ABEE0(cam, cam+0x40, eye, angles)` (rotation from the angles via `0x088101B0`, X rotation
  first, translation by -eye; writes `angles+12 = 1.0`), `0x089ABE54(cam, eye)` (derives `+0x80`, `+0xC0`, `+0x140`,
  `+0x180` from `+0x40`, copies eye to `+0x220`, **sets the current camera `[0x08A7E25C] = cam`**), and with `f`
  `0x089AC060(cam, 1)` (copies `+0x140`/`+0x180` to the culling globals, `0x0880F19C`). Pure apart from that global:
  a port-owned 0x290 copy with its own eye/angles renders correctly as a view camera.
- World up is **-Y** (camera eyes sit at negative Y above fighters near 0). [CD]

### 50.7 DS4/DualSense over Bluetooth [CD]
The first output report switches the pad to its extended input report (0x11 / 0x31); the basic report 0x01 stops and
Windows keeps its last state forever (until the pad turns off). A D-pad held in that last 0x01 report becomes a stuck
arrow in Windows UIs that accept gamepads (Start menu, capture tool). The port sends the first output report only after
12 consecutive basic reports at rest (handoff 7.1).


## 51. Session 43: scenes, pages, menu widgets, holders, pak loader, fades, menu SFX (item 20e) [C] static, [CD] confirmed in game

### 51.1 Scene system [CD]
- Scene manager object `[0x08A7EA50]`: `+0x10` current scene (passed as a1 to the dispatcher), `+0x14` start page
  (a2), `+0x18` requested scene. `0x089C34AC(mgr, s)` requests scene s (writes `+0x18`), `0x089C34A4(mgr, p)` writes
  `+0x14` (inside a scene it switches page: the multiplayer room list uses it for pages 1 and 3), `0x089C34A0` writes
  `+0x14` (a2), `0x089C34B4` reads `+0x18`. Dispatcher `0x089C3294(obj, scene, page)` (jump table `0x08A70420`,
  cases scene-1) builds the scene object; caller `0x089C3434`.
- **Scene numbers do not match overlay slot order.** Requests seen [CD]: boot 1, 1 (`0x08A83550`), 3
  (`0x08A826CC`), 6 (`0x08A8DA38`); main menu (`17_11`, site `0x08A82D7C`, scene = item value + 1) -> Multijugador
  **4**, -> Batalla **3**, whose overlay then requests **2** (`0x08A81F3C`) and `0x089C48BC` requests 0 with start
  page 1. Leaving multiplayer requests 1 (`0x08AB9B14`) and lands in the main menu.
- Before the request the main menu calls `table[v](0)` (17_11 table `0x08A84908`, v = scene - 1): preloads of the
  next scene with `0x08830274(0x08B5F0C0, packfile index)`: v0 `0x089C4A20` (13932.. story), v1 `0x089C4F08` (31, 32,
  33: `32_20.elf`, battle selection pak), v2 `0x089C4E60` (23, 30: `24_18.elf`), v3 `0x089C4FF4` (55, 56, 63:
  `56_38.elf`, multiplayer pak), v4 `0x089C5170` (64, 71), v5 `0x089C51D8` (47, 54: training), v6 `0x089C5240` (20,
  21, 22: settings), v7 `0x089C494C` (12, 13, 14). It also sets `[0x08A05FC0()] + 0x2E8 = 1` (object `0x08B63D88`).
- Multiplayer scene ctor `0x089C4214`: 7 page objects `{id, vtable, ...}` (ctors `0x08AB97AC` id 0, `0x08AB9D6C` 1,
  `0x08AB7E2C` 2, `0x08AB82D8` 3, `0x08AB8904` 4, `0x08AB9190` 5, `0x08AB8EE4` 6) added with `0x089C2F30`; scene
  object `+0` pages begin, `+4` end, `+0xC` current page; page lookup by id `0x089C3144`. Page vtable (8-byte entries):
  `+0x08` dtor, `+0x10` enter, `+0x18` update, `+0x20` draw, `+0x28` exit (called through `0x089C2E50/2E88/2EC0/2EF8`).
- Overlays start with their scene task class at `0x08A814B0` (56_38: vtable `0x08ABA860`; `0x08A814E4` initialises
  sound and the network object `0x088119CC`, i.e. entering scene 4 starts the WLAN layer).

### 51.2 Multiplayer page 0 (room list) [C], used [CD]
- Vtable `0x08ABD0C8`: enter `0x08AB9884` (screen `0x08AA81D4`, 0x47C bytes, registered under the menu root
  `[0x08A7F768]` with priority 0x80, stored at `page+0x10`), update `0x08AB9B3C`, draw `0x08AB9C44` (generic: opens a
  list, `0x089D070C(root, 0)`), exit `0x08AB9CC4` (unregister + delete `page+0x10`, `0x0883A5A4([0x08A78EE8], 0)`).
- Update: **first ticks the network** (`net = 0x08811A58(); if net 0x088113DC(net)`), then `0x08811520(net)` (error
  -> message box `0x08A82940`, state 1), root update `0x089D06EC(root, 0 or 3)`, then the state `page+8`: 0
  `0x08AB98FC` (reads the screen result `0x08AA84AC` = `[scr+0x68]` when `0x08AA84A4` = `[scr+0x6C]` is 0: 1 back,
  2 page 1 via `0x089C34A4(mgr,1)`, 3 page 3), 1 `0x08AB9A20` (box done -> disconnect `0x08811568(net)`, fade
  `0x089BFA48(0,0,1.0)`, state 2), 2 `0x08AB9AC4` (waits `[0x088113B8(net)]` = 0x12, 3 or 0 and fade done
  `0x089BF9CC(0)`, then requests scene 1, state 3).
- Room list children: `0x08AAC88C` list (pieces from table `0x08ABCAA8`: 8/9, 6/7, 10/11+lang, 17/18, 19/20, 4/5),
  `0x08AB0B70`, `0x08AA9B48`; title/background loader `0x08AA9490` (AGS 2/3, 67/68, 69/70, 71/72; header class with
  titles 76/83/90 + lang). Circle in the list opens the 56_38 yes/no helper `0x08A827C8` (box 0xB8 `0x08A3A2DC`,
  registered, `0x08A3B28C(box, cfg)` from `0x08A8283C`, opened `0x089D15F0`); exit question id **206**.

### 51.3 Menu widgets (HUD node classes used by menus) [C], used [CD]
- Base `0x089D1538` (vtable `0x08A70E08`): `+0x44` state table (0 = none), `+0x48/+0x4C/+0x50` states, `+0x60` pak
  loader, `+0x64` input-enable flag read by children (`0x089D168C`). Update wrapper `0x089D18A4`: fires the loader
  callback (`0x089D1858`: when `[L] == 3` and `L+0x1C` clear, sets it and calls `[L+0x20]([L+0x24])`), state machine
  `0x089D16BC`, then `+0x58` (only when parent `+0x64` and own `+0x2F`) and always `+0x60`. Draw wrapper `0x089D1948`
  calls `+0x68`. Virtual `+0x50` = `0x089D1668` returns `[[w+0x60]+0x14]` (pak data).
- Pak loader (0x28 bytes): ctor `0x089D26A0` (vtable `0x08A70DF8`), `0x089D2828(L, packfile index)` queues the load
  (`0x0882FFA4(0x08B5F0C0, L, idx)`, data `L+0x14`), `0x089D28A0(L, cb, arg)` callback, `0x089D27D0(L, 3)` free.
- AGS handle `0x088404D8(0x08B48200, pak, ags, rhg)` (entry numbers = file numbers; text RHG = base + language,
  `0x0884F328()` en 1, es 2, fr 3; lazy manager init `[0x08B48A08]`, `0x088402C0(0x08B48200)`), free
  `0x08840640(0x08B48200, handle)`.
- **Holder** (0x54) `0x089D1EE8(h, handle, first, last)`: list `h+4` of {state id, instance} (count `h+0xC`), `[h]`
  current instance, `+8` slot, `+0x10` frame step (float), `+0x15` visible, `+0x18/+0x1C` int offsets, `+0x20/+0x24`
  scale, `+0x28`, `+0x2C/+0x30` position, `+0x34..+0x3C`, `+0x40..+0x4C` colour, `+0x50` mask (default 7). Free
  `0x089D248C(h, 3)`. **Set state (game pattern, Entrenamiento `0x08A87648`):** step = `0x08837A0C()` as float into
  `+0x10`, old instance frame 0, `[h]` = instance of the state, its frame `+0x2C` = 0. **Advance** (`0x08A883D0`):
  `0x089D19D0(inst)`; if the anim loops (virtual `+0x70` of `[[inst+0x30]]`) or the frame is not the last
  (`[[[[inst+0x30]]+0x198]+0x3C] - 1`), `inst+0x2C += h+0x10`. **Draw** (`0x08A88584`): copy holder fields into the
  instance (`+0x34` = h+8, `+8/+0xC`, `+0/+4` = h+0x2C/0x30, `+0x4C` = 1, `+0x40..48` = h+0x34..3C, `+0x20/24/28`,
  `+0x10..1C` = h+0x40..4C, `+0x50`) then `0x089D1B94(inst)`. One holder draws one instance; a child piece is its own
  holder with `+8` = slot from `0x08840DC4([inst+0x30], name)` of the parent instance (slots change with the
  parent's state).
- Header class `0x08A2D7B4(obj 0x1FC, pak, ags, rhg, title table {ags, rhg, 0, 0} x n, n)`, title/slot attach
  `0x08A2E0BC(hdr, title index, slot)`. Button bar class `0x08A104B4(obj 0x25C, pak, navbar pak entry)`, attach
  `0x08A10CFC(nav, slot, count, {button, text, scale float} x count)` (Entrenamiento {6,1,1.0},{5,0,1.0}).
  [C, session 48, deduced by his editor session from three results] `button` = icon state of the navbar AGS's
  sub-AGS 2 (4 triangle, 5 circle, 6 cross, 7 square, 8..10 d-pad, 11 analog, 12 SELECT, 13 L R, 14 START); `text` =
  text state of sub-AGS 5/6/7 (en/es/fr; 57_menu_multiplayer entry 73): 0 Confirmar, 1 Atras, 2 Cancelar, 3
  Siguiente, 4 Cerrar, 5 Datos, 6 Tutorial, 7 Aleatorio, 8 Quitar, 9 Cambio personalizado, 16 Pasar pagina, 17
  Detalles, 20 CPU, 21 Saltar; his pak adds 10 Comenzar and 11 Cambiar pestana. `{13,0}` showed a second Confirmar.
- Text box of Entrenamiento: game font `[0x08A78EEC]`, `0x08832448` begin, `0x08832530(font, x, y, utf16, -1, -1)`,
  `0x08832500` end.

### 51.4 Fades, sounds, input [C], used [CD]
- Fade `0x089BFA48(layer, dir, f12 time)`: dir 0 out, 1 in (layers 0..2, state at `0x08B40CE0 + layer*0x60`); done
  `0x089BF9CC(layer)`. The main menu does not fade before Batalla.
- Menu SFX `0x0881B170(bank, id)`: (1,0) cursor, (1,6) confirm [CD], (2,0) back [CD], (1,3) and (2,8) other.
- Menus read pad table entry 0 (`0x08B4E990`): `+0x14` edge, `+0x2C` menu buttons.

### 51.5 Main menu (17_11) [C]
- Confirm site `0x08A82C50..0x08A82DA8`: value = `[w + 0x74 + 4*[w+0x70]]` (`0x08A846D0`) or 7 when `w+0x90`;
  `0x0883A6E8([0x08A78EE8], 0, 1000.0)`, `table[v](0)`, `0x089C34AC(mgr, v + 1)`, `0x089D1694(w, -1)`,
  `[0x08B63D88+0x2E8] = 1`. Sounds (1,0) cursor, (1,3)/(1,6), (2,0) back.

## 52. Session 44: room list ownership, network object lifecycle, resource cache list, scene requests, pak load paths, free battle paks (item 20e) [C] static, [CD] confirmed in game

### 52.1 Room list and its yes/no box [CD]
- Room list screen `0x08AA81D4` (0x47C, vtable `0x08ABC760`: `+0x0C` dtor `0x08AA841C`, `+0x14` load `0x08AA84B4`,
  `+0x1C` `0x08AA827C`, `+0x64` `0x08AA8534`, `+0x6C` `0x08AA8AB0`) embeds three children: `+0x70` list
  `0x08AAC88C` (0x1E4 bytes), `+0x254` `0x08AB0B70`, `+0x304` `0x08AA9B48`. Its load queues packfile 56 (the same
  `57_menu_multiplayer.pak`) with a loader at `+0x60`.
- The list child keeps its yes/no box at **`+0x1E0`** and its state at `+0xB4`: `0x08AADD48` and `0x08AADFC8`
  delete an old box (`0x089CFD08(child, box)` + dtor via vtable `+8`, flag 3) and create a new one with the 56_38
  helper `0x08A826A0(child, kind, 0)` (allocs 0xB8, ctor `0x08A3A2DC`, registers it under the child with priority
  0x80, `0x08A3B28C(box, cfg)` from `0x08A8283C`, opens it `0x089D15F0`). **The child's dtor `0x08AAC948` deletes
  `+0x1E0` again**: deleting the box from outside and then the list is a double free [CD].
- Network check in `0x08AADD48`: `[0x088113B8(0x08811A58())]` and import `0x08A663FC`.

### 52.2 Network object lifecycle [C], used [CD]
- 56_38 scene task init `0x08A814E4`: `0x08A663F4(0xDE, 0x6F)`, `0x08A816C0`, **`0x088119CC`** (alloc 0x2D60, ctor
  `0x088110AC`, global `[0x08A78A28]` = `0x08811A58()`, then `0x0881271C`), **`0x08811A9C`** (alloc 4, ctor
  `0x08811A64`, global `[0x08A78A30]`), `0x089D08D4([0x08A7F778])`.
- Task dtor (`0x08A8154C`): `0x089BF938(0,0)`, `0x089D08D4`, **`0x08811AE4`** (destroys `[0x08A78A30]`, `0x08811A70(o,
  3)`), **`0x08811A20`** (`0x08812764` destroys `[0x08A78A38]`, then `0x08811210([0x08A78A28], 3)`), `0x08A663F4(0x14D,
  ...)`, `0x088512AC(0)`.
- Disconnect `0x08811568` = `0x08817CD4(0x08811384())`. Calling destroy + create in the multiplayer scene after the
  state is 0x12/3/0 gives a working fresh session (sceNetTerm .. sceNetInit, phase 0) [CD].

### 52.3 Resource cache list and loader wait [C]
- `0x08840924(obj, key)`: walks a circular list at `[obj+0x108]` (next `+0`, key `+0xC`, refcount `+0x10`, value
  `+8`; on a miss creates through the virtual `+0xA0`); called from `0x08840F88` with `obj = [0x08A78F78]`. A cycle
  there was the visible symptom of the double free [CD].
- Pak loader clear `0x089D2738` (called by the dtor `0x089D27D0`): **waits in a loop** (`0x0883FB6C`,
  `0x08A669BC(0x1F40)`) while `[L] != 3` (load pending), then frees `L+0x14`.
- AGS handle table: `0x088403F0`/`0x088404F4` scan 512 slots and return 0 when full (no loop).

### 52.4 Scene requests [CD]
- The scene flow is script-driven: `0x0884BA44` (returns `0x089C34B4(mgr)` = requested scene) is registered as a
  script command at `0x0884CBEC` (table write `+0xC0` in `0x0884CADC`). The manager update `0x089C33E0` (called from
  `0x088047FC`) only rebuilds when `[mgr] != [mgr+0x10]`; same number = page switch to `[mgr+0x14]`.
- `[mgr+0x10]` is 4 in the main menu, 8 in the multiplayer scene, 6 in free battle, 3 at boot: not the request
  numbers. **A request of 3 (Batalla) made from the multiplayer scene is ignored (black screen)**; made from the main
  menu (bank 17_11) it works. Free battle Back requests 1 from `0x08A81F3C`; battle end requests 2 from `0x0885B2D8`.

### 52.5 Pak loads [C], used [CD]
- `0x0882FFA4(0x08B5F0C0, L, idx)` (index in a2, s16) and preload `0x08830274(0x08B5F0C0, idx)` (index in a1) both
  read the file table `0x08AF3240 + idx*16` (`+0x14` size) and queue a request from the pool `0x0882FE78`.
- Free battle (scene 2, overlay 32_20) loads `26_menu_free_battle_en..` by language: index 24 + language slot (ja en
  es fr de it = 24..29) from `0x089C4EA0` (preload) and `0x089D2880` (loader); the LAN variant is 57..62
  (`58..63_menu_free_battle_multiplayer_*`) [CD: swap loads without errors].

### 52.6 Font [C]
- `0x08832530(font, x, y, utf16, t0, t1)`: t0/t1 are stored as limits (-1 = none), not colours; the colour is not an
  argument (not found yet).

## 53. Session 45: free battle overlay 24_18, config block, rows, start state (item 20e) [C] static, [CD] confirmed in game

### 53.1 Who is who [CD]
- Overlays share the load address `0x08A814A0` (data from file offset 0x54); the same address means a different
  function in each overlay. **24_18 (scene request 3, `[mgr+0x10]` 6) is the whole free battle**: team screen,
  character select and stage select are internal pages/states of one widget. **32_20 (request 2 from the main menu)
  is "Seleccion de batalla"** (mode list, pak 33_menu_battle_selection). Request 2 issued by 24_18 is "start battle"
  (loading screen, then 0 from `0x089C48BC`, start page 1). Scene numbers are mapped by the scene script
  (`0x0884BA44`), so the same request means different scenes from different callers.
- 24_18 widget W: vtable `0x08A83C50` at `W+0x40`; pages (main-EBOOT classes, `0x089BFDF4` new + ctor): `+0x80`
  team screen root (`0x08A0C9C4`, 0xE0, vtable `0x08A745F0`), `+0x84/+0x88/+0x8C` character select (`0x089F8FB8`
  0x46C, `0x089F708C` 0xC4C, `0x089FA978` 0x348), `+0x90 0x089FEF78`, `+0x94 0x089FC144`, `+0x98 0x089FCE20`,
  `+0x9C` stage select (`0x08A03C0C`), `+0xA0 0x08A0EDAC`, `+0xA4 0x089F6494`, `+0xA8 0x08A0B368`, `+0xAC 0x08A01050`
  (0xB58), `+0xB0 0x089FDC74`. Show/hide a page: `0x089D15F0(page)` / `0x089D161C(page)` (vtable +0x78 call).
- Per-player cursor objects `W+0x70 + 4p` (class `0x08A06368`, 0x14C): `+0x78` current state (`0x08A064F0`), `+0x7C`
  next (`0x08A064B0` set, `0x08A064F8` get), `+0x8C + 4*state` cursor per state (12 states, copied to/from
  `G + p*0x30`), `+0xEC + 4*state` flag (`0x08A065BC` returns it xor 1). States: 0 team screen, 1 and 5 character
  select, 7 stage select. Page callback `0x08A82F74` (W vtable +0xC8, a1 = 0 ok / 1 back): state 0 ok -> rows
  `+0x58`/`+0x48`, state 1, show +0x84/+0x88/+0x8C; state 1 back -> all cursors next 0 (team screen); state 5 done ->
  every active row must have a fighter (`!= 0x63`) -> stage group (state 7).

### 53.2 Config block G = `0x08A05FC0()` = `0x08B63D88` [C], used [CD]
- Static ctor `0x08A0B2C0`: `+0xC0 = -1` (never configured), `+0x2E0..+0x2E8 = 1`.
- `+0x00 + p*0x30`: 12 cursor words per player. `+0xC0`: mode word (free battle 0; LAN modes 0xB..0xD,
  `0x08A08470` tests them). `+0xC4 + p*0x6C` rows: `+0x00` 0x40 bytes profile (row 0 from `[0x08A7F708]+0x40`),
  `+0x40` team, `+0x44` active, `+0x48`, `+0x4C` CPU, `+0x50` CPU level (-1..4, default 2; `0x089CE9D4` maps it),
  `+0x54` local human (row 0), `+0x58` pad (row 0 = 0, others -1), `+0x5C` 1. `+0x274 + p*0x18` fighters: `+0` char
  (`0x63` = none), `+4` (0x46 default, through `0x08A06B78`), `+0xC`, `+0x10` colour+1, `+0x14`. `+0x2D4` stage
  block: `+0` stage (`0x24` = random in this 24_18, drawn with `0x089C044C(0x23)` filtered by `0x08A07170`), `+4`, `+8`
  counter 0..4, `+0xC`/`+0x10` per-team values. `+0x2E8`: set to 1 by the main menu.
- Init `0x08A825B8` (24_18): if `[G+0xC0] != -1` copies `G+0xC0` (0x228 bytes) into `W+0xB8` (mode forced 0), else
  defaults; then **rows forced: team A = rows 0-1, team B = rows 2-3** (`+0x40`), row 0 active and human, rows 1-3
  CPU (`+0x4C = 1`), their `+0x44` kept from G (mode 0). **Start state = `[G+0x2E8] ? 0 (team screen) : 1 (character
  select)`** (as after a battle). Enter shows `+0x80` (state 0) or `+0x84/+0x8C/+0x88` (state 1).
- Confirm `0x08A81E38` (on close): request `[W+0x6C]` (2 battle, 1 back), copy `W+0xB8 -> G+0xC0` (0x228), cursors
  -> `G + p*0x30`, rows without CPU flag clear `+0x48` and fighter `+0x14`; result 2 -> `0x08A81B28` builds the
  battle: `0x08857960()`, random stage, `0x08857A70(0, mode, [S+4]+8, counter, 0, stage, 0, 0)`, `0x088584FC(t, m,
  -1)` reset, per active row `0x088584FC(team, member, row)` and `0x08857C80(team, member, cpu ? 2 : 0, 0,
  0x08A06B78(char+4), [fighter+0xC], 0, 0x089CE9D4(level), f12 = 100.0, stack {ptr, 0, -1, -1, -1, 0, -1})` (ptr =
  `[0x08A7F708]+0x40 + char*0x80 + colour*0x20 + 0x164`), then `0x08857B18(team, count, 1, 0, [S+0xC/0x10])`,
  `0x08857F9C(-1, 0, 0)`, `0x088584E0()`. Result != 2 -> `0x088512AC(0)`.

## 54. Session 46: the character outline post-process (item 20, two screens) [C] static, [CD] confirmed in game

### 54.1 Builder `0x0880A66C` [C], passes confirmed by a runtime log [CD]
- Builds a hand-made GE list at `0x08AF0900` (`s5`); `0x08A66B04()` returns the EDRAM base. Prepares a 64-entry
  16-bit ramp palette at `edram + 0x780`, a 256-entry palette at `0x08AF0900` (entry 0 `0xFFFF`, the rest flat grey `0x8410`, or `0x528A`
  when the argument is 1: the outline tint) and the vertex data of 15 sprites of 32 px covering 480x272
  (`0x08AF0D00`, through mode, vertex type `0x800182`, 30 vertices per PRIM).
- Two sub-lists, one per display buffer (`s1` = 0 and 1; buffer 1 = `edram + 0x88000`), each with two passes:
  - **Pass A:** target = buffer `B = 0x08837454()` (VRAM `0x04158000` here), PSM 5650, width 512; texture = the
    display buffer `D` read as **CLUT32** (`C3 = 7`), CLUT mode `C5 = 0x7F60` (index = alpha byte, mask 0x7F),
    palette = the ramp; blending off, alpha test off, z off; first PRIM plain, second PRIM (blur taps) with blending.
    It turns the display's alpha (the PSP stencil written by the fighters) into an edge mask.
  - **Pass B:** target = `D`, PSM 8888; texture = `B` read as **CLUT16** (`C3 = 6`, `C5 = 0xFF14`: shift 5, mask 0xFF)
    with the grey palette; blended (`DF 0xA0`, fixed colour `E1`); 180 vertices (the outline drawn over the screen).
- Port logs (session 46): `dual: posproceso cuadro N pasada P destino 0x11580000 ancho 2048 textura 0x10000000|
  0x10880000 n 30` (pass A twice), then `destino 0x1000.../0x1088... textura 0x11580000 n 180` (pass B); at scale 4
  `B` = high-res dir `0x11580000`, the display buffers `0x10000000` / `0x10880000`.

### 54.2 In split screen the list runs inside each view's pass [CD]
- The CALL to `0x08AF0900` is outside the battle packet buffer, and the port's GE rule keeps the current view for
  CALLs outside the registered ranges (`gpu/ge.cpp` `split_of` returns -1). The log shows the whole post-process
  once per view (pass 2, then pass 1) every frame, over the full screen each time.
- Consequence for any per-view routing (two screens): the intermediate `B` must exist per screen and both passes must
  run for each screen, otherwise a screen reads the other screen's alpha (seen: swapped outline and a ghost of P1's
  life bar, whose alpha is in P1's image).

## 55. Session 47: message boxes, rejection text, phase manager tables, intro skip, pad flow in WLAN (items 18/19) [C] static, [CD] confirmed in game

### 55.1 Text by id and message boxes [CD]
- `0x0883EE74(id, -1)` returns a UTF-16 string (txt1 tables, 52 / 43). The font measures lines (`0x088320CC` = total
  height) and draws centred with `0x08834518(font, x_centre, y, str)`; `\n` and `\r\n` break lines; **no word wrap**.
  Callers centre the block vertically on their slot, so a 2-line text fits where the game shows one line.
- **Notice box** (OK only, 0x9C bytes, ctor `0x08A2B770`, vtable `0x08A75898`, draw `0x08A2C314` composes every frame
  from `+0x80` text id, `+0x84` second id, `+0x8C` byte = room info mode): 56_38 helper `0x08A825C0(owner, kind)`, kinds
  table `0x08ABA900` (16 bytes: id, -1, byte, word): 0 `0x194` (room info), 1 `0x1A7`, 2 `0x1B0`, 3 `0x1A8`, 4 `0x1AA`,
  5 `0x1AD`, 6 `0x1B2`; config copy `0x08A2BF84(box, cfg, flag)` into `+0x80..+0x8C`, `+0x99`.
- **Yes/no box** (0xB8, ctor `0x08A3A2DC`, vtable `0x08A763E8`): `0x08A826A0(owner, kind, 0)` builds 0x18-byte cfgs
  {-1, text id, `0x20D`, `0x20E` (button labels), bytes, `0x1E0`, `0xFB`}; kinds 0/1 id `0xCE` (206, exit question), 2
  `0x1B8`, 3 `0xD8`; `0x08A3B28C(box, cfg)` copies into `+0x8C..`; text drawn with `0x0883EE74([+0x90])`, colour `0xFF404040`.
- **Room box** (0x2AC, ctor `0x08AA4948`, helper `0x08A82880(owner, kind)`, `0x08AA5768(box, kind)` sets mode `+0x88`):
  draws room info (labels `0x198..0x19E`: J1-J4, Modo, Usar personaje personalizado) and its top text at `0x08AA6714`:
  **`0x1AB` "Esta sala ya no esta reclutando."** (kind 4) or `0x1A9` (kind 3); mode 2 draw `0x08AA7184` uses `0x1A4`/`0x1A6`.
  **This is the box the player sees when a join is denied (M_DENY)** [CD]; the notice kind 1 (`0x1A7`) is also created
  (`0x08A82670`) but never drawn.
- Join flow in the room list child (`0x08AAE658`, `0x08AAE840`): `0x088116A4` (deny/full) -> notice kind 1, state 5;
  `0x08811880` = join result `[net+0x2AC+0x2688]` (setter `0x08818E80`, cleared `0x0881845C`; event handlers in the
  state vtables `0x08A67F50..`, `0x08A68000..`): <0 or >=2 -> notice kind 4, 1 -> room box kind 3, 0 -> room box kind 4.

### 55.2 Battle phase manager [C], used [CD]
- Manager `[0x08A7D880]` (alloc 0x12C, `0x089052C0`): `+0` current phase (`0x63` = end), `+4` phase block passed to
  every phase function (`[+4]` = Start handler), `+8` sub-state, `+0xC` counter, `+0x104` table. Reset `0x08905180`
  picks the table by mode `[0x08B48A28] - 1` (jump table `0x08A6B7A0`): default `0x08A7D884`, `0x08A7D944`, `0x08A7DA04`,
  **WLAN (11..13) `0x08A7DAC4`**. Entry 0x18 bytes: `+0` pre-init, `+4` init, `+8` update (returns next phase), `+0xC`
  exit, `+0x14` Start handler (copied into the block by `0x0890510C`). Update `0x08905388`.
- Phases (default table): 0 camera intro (`0x089087A8`, scripted cameras `0x089AA7BC`), 1 fighter intros (`0x0890807C`),
  2 team banners before Ready (`0x089094F8`, states 0..6 via `0x08A6BD00`, skip with the confirm mask `[0x08A793D4]` in
  pad `+0x30` space: `0x100`/`0x200`; in WLAN it advances only on lockstep frames, `0x08811424`), 3 Ready/Fight
  (`0x089098D0`), 4 combat (`0x08909134`), 5, 6 network end (`0x08907A88`), 7.
- Start handlers: `0x08905008` = **skip** (phases 0, 1, 6), `0x08904F30` = pause (phase 4); both walk the local players
  `[0x08B40A60]` pads (`+0x30 & 0x1000` Start edge, `+0x2C & 0x4000`) and return 0 in WLAN (`0x088585E4`).
  **The WLAN table has no handler in any phase** (`+0x14` = 0): intros cannot be skipped and there is no pause [C].
  Port: writes `0x08905008` at `0x08A7DAD8` / `0x08A7DAF0` (phases 0 and 1 of the WLAN table) [CD].
- **The intros run outside the lockstep:** network phase 16 (host) / 15 (client) during phases 0..1; the barrier is the
  12 -> 14 / 11 -> 13 handshake before phase 2 [CD]. A skip on one machine only makes it wait for the other.

### 55.3 Pads in WLAN [C], used [CD]
- Main loop (`0x088044B0`): with a network object, `0x0881A140` reads the local pad into raw entry 0 (`0x08AF31A0`,
  4 entries x 0x10: `+4` buttons (PSP ctrl bits; bit 0x20000 cleared), `+8/+9` analog); the network tick sends
  raw[0] (`0x08811C34(0)`), clears all raw entries (`0x08811BAC` -> `0x0881A090`) and writes every player's synced
  input (`0x08811C94/0x08811CBC/0x08811CE4(k, v)` = buttons, analog x, y; getters `0x08811C34/54/74`, raw entry
  `0x0881A26C(k)`); then **only when the frame is ready** (`0x08811424`) `0x0881A280` computes the 4 pad entries
  (`0x08819FA0(k)`, stride 0x58 at `0x08B4E990`: `+0xC` held, `+0x14` edge, `+0x2C` menu buttons, `+0x30` menu edge).
  Without network: `0x0881A1A0` = `0x0881A140` + pad 0 only. The full 32-bit button word travels in the lockstep.
- Sync check `0x088155C0` (host) / `0x08814674` (client): a0 = the phase object, **frame number `a0+0x10` on both**;
  the client applies inputs inside phase 13 itself (`0x08814718`), only the host uses `0x0881548C`.
- Mode word: `[0x08B48A28]` = `0x08857734()` (11..13 WLAN).

## 56. Session 49: multiplayer scene pages, room list states, option screens, player name, fades (item 21) [C] static unless marked

### 56.1 Scene 8 pages [C]
- `0x089C4214` builds 7 page objects (alloc `0x089BFDF4`, ctor `(page, index)` stores the index at `+0` and the vtable
  at `+4`, then `0x089C2F30` registers it): 0 `0x08AB97AC` (vtable `0x08ABD0C8`, room list), 1 `0x08AB9D6C`
  (`0x08ABD128`, enter `0x08AB9E1C` builds a 0x340 screen ctor `0x08AB31DC`), 2 `0x08AB7E2C`, 3 `0x08AB82D8`
  (`0x08ABCF48`), 4 `0x08AB8904`, 5 `0x08AB9190` (`0x08ABD068`), 6 `0x08AB8EE4` (`0x08ABD008`).
- Page request `0x089C34A4(mgr = [0x08A7EA50], page)`; callers set the page state `+8` = 3 afterwards. Page update
  dispatch (page 3 `0x08AB8684`): ticks the network, root update `0x089D06EC`, state `+8`: 0 normal, 1/2 error and exit,
  3 waiting.
- Page 0 normal state `0x08AB98FC`: screen result `[scr+0x68]` (when `[scr+0x6C]` = 0): 1 back, **2 page 1**, 3 page 3.
- Page 3 normal `0x08AB8420`: screen `+0x10` (class 0x88, ctor `0x08A9E72C`, vtable `0x08ABC368`); acts only when
  `[scr+0x84]` = 0, then result `[scr+0x70]`: 1 back (disconnect), 2 host `0x0881158C` + page 4, 3 host + page 5 (both
  clear byte `0x1959` of `0x08A816E8()`). Page 5 normal `0x08AB92D8` has the same shape with screen class 0xA4 (ctor
  `0x08A9EF94`, vtable `0x08ABC3F0`, result `+0x70`, gate byte `+0x7C`; results 2/3 -> pages 1/2).
- **Not confirmed in game:** which page shows "Crear nueva sala" (Modo / Usar personaje personalizado). Hooks on pages
  1..6 logged nothing in session 49 (port handoff 0.2/11.8).

### 56.2 Page 3 screen (0x88) [C]
- `+0x84` = 1 from load (`0x08A9E994`) until a close callback (`0x08A9EAFC`, referenced from data `0x08ABD24C`) clears
  it: it means "open", not "busy".
- Rows object `+0x7C` (mode value `+0x68`, input gates bytes `+0xB8`, `+0xB9` via `0x08A9DA84/8C`), second row object
  `+0x80`; per-player states `+0x68/+0x6C` and boxes `+0x74/+0x78` (indexed by `0x088118D8(net)`).
- Input `0x08A9EB58`: confirm mask word `[0x08A793D4]`: result = rows `+0x68` > 0 ? 3 : 2, close `0x089D161C(scr)`,
  SFX (1,6), then deletes `+0x74/+0x78` and zeroes `+0x68/+0x6C`. Cross on a row opens a box `0x08A826A0(scr, 1, row)`.

### 56.3 Room list child (`scr+0x70`, 56_38) [C], create/join used [CD]
- State `+0xB4` jump table `0x08ABCB98` (11 entries): 0 `0x08AADD48`, 1 `0x08AADDFC`, 2 `0x08AADEB8`, **3
  `0x08AADFC8` input**, 4 `0x08AAE658` join box, 5 `0x08AAE840`, 6 `0x08AAEA38`, 7 `0x08AAEB20`.
- State 3 needs `[0x088113B8(net)]` = 4. Cursor byte `+0xC0` (1 = "Crear nueva sala" entry), rows `+0xB8` (cursor) +
  `+0xBC` (scroll); room count `0x088117C4(net)`. Confirm (mask `[0x08A793D4]`): on Crear nueva sala -> state 7; on a
  room -> `0x0881166C(net, row)` then a 0x2AC box `0x08A82880(child, 5)` (`+0x1DC`; kind 3 when the room is full) and
  state 4 (6 when full).
- State 4: box done `[box+0x48]` = -1 (`0x08AA5864`), result `[box+0x94]` (`0x08AA5874`): non-zero -> back to state 3;
  0 -> `0x088116A4(net)`, box `0x08A825C0(child, 1)` at `+0x1D8`, state 5.
- State 7 waits for the `+0xA0` object's animation to reach its last frame, then `0x089D161C(child)` and
  `+0x1D4` = 2 (the screen result read by page 0). **Skipping the page draw froze this wait [CD].**
- SFX in the list: (1,3) cursor up/down and scroll limits, (1,6) confirm, (1,0) other moves [CD for (1,3) as cursor].

### 56.4 Game data and fades [C]
- Player name: `[0x08A7F708] + 0x40`, 10 UTF-16 chars (14.6/15.1); the port's online account follows it [CD].
- Fade `0x089BFA48(layer, dir, f12)`: **layer 1 is a white fade** [CD]; layer 0 is used by scene and page exits.

## 57. Session 50: page 0 screen of scene 8 (list, "Crear nueva sala", room), game network API, fades, room info (item 21) [C] static, [CD] confirmed in game

Supersedes 56.2/56.3 where they differ: "Crear nueva sala" and the room are **children of the page 0 screen**, not
pages. Overlay `56_38` loads at `0x08A814A0` (file offset `va - 0x08A814A0 + 0x54`).

### 57.1 Scene manager [C]
- `[0x08A7EA50]` = mgr: `+0` current scene, `+0x10` requested scene, `+0x14` requested page, `+0xC` scene object.
  `0x089C34A4(mgr, page)` only stores `+0x14`; `0x089C34AC` stores `+0x18`. Tick `0x089C33E0`: scene change first
  (`+0` vs `+0x10`), else page change when `0x089C31B4(scn)` (= `scn+0x14`) differs: `0x089C2EF8` (exit, vtable
  `+0x2C`), `0x089C318C(scn, page)` (sets `scn+0xC` page object, `+0x14` index), `0x089C2E50` (enter, `+0x14`).
- Scene build `0x089C3294(mgr, scene, start page)` -> builder `0x089C4214`. Page vtables: 8-byte entries, enter `+0x14`,
  update `+0x1C`, draw `+0x24`, exit `+0x2C`. Page 1 (`0x08ABD128`) keeps its state at `+0xC`, page 0/3 at `+8`.

### 57.2 Page 0 screen `scr` (page `+0x10`) [CD]
- Generic widget state machine (`0x089D1694(obj, s)` requests: `+0x4C/+0x50` pending, `+0x48` current; table `+0x44`,
  8-byte entries). Parent table `0x08ABD2DC`: 0 `0x08AA8BD4` (reopen list `+0x70` via `0x089D15F0`), 1 `0x08AA8D00`
  (list active; child result `0x08AACC44` = list `+0x1D4`: 1 -> sets `scr+0x68 = 1`, state 7 path; **2 -> state 2 +
  `0x08AA8C24(scr, 1, 1)`** (create); **3 -> state 4 + `0x08AA8C24(scr, 1, 2)`** (joined); waits while
  `0x08AACC3C(list)` is busy, i.e. the list closing animation, about 1 s), 2 `0x08AA8EC4` (opens child `+0x254`,
  flags `+0x9F = 0`, `+0x283 = 1`), 3 `0x08AA8F14` (child `+0x254` result `0x08AB0E48` = `+0xA8`, busy `0x08AB0E40` =
  `+0xA6`: 1 -> state 0, 2 -> state 4), 4 `0x08AA8FFC` (`+0x9F = 0`, `+0x283 = 0`, `+0x333 = 1`, opens child `+0x304`,
  state 5), 5 `0x08AA904C` (room child result: 1 -> state 0, 2 -> state 6), 6 `0x08AA9124` (toward battle, unmapped),
  7 `0x08AA93B8`. `0x08AA8C24(scr, a, b)` switches the background animation player `+0x454` (`0x08A2E0F4`).
- Children are inline objects: list `+0x70` (56.3), "Crear nueva sala" `+0x254`, room `+0x304`; ctors called at
  `0x08AA8204` (`0x08AB0B70` for `+0x254`) and `0x08AA820C` (`0x08AA9B48` for `+0x304`); `0x08AA9E10(room, 2)`.
- List child extra: state 5 (`0x08AAE840`) waits for game net state 6 (deletes boxes `+0x1D8/+0x1DC`, state 8); net state
  4/5 -> error boxes (`0x08A82880`, `0x08A825C0`) and state 6 (join failed or refused) [CD]. State 8 (`0x08AAEBE0`):
  `0x089D161C` (close) and result 3. State 7 (create): waits for the `+0xA0` animation's last frame, then result 2.

### 57.3 "Crear nueva sala" child `+0x254` (ctor `0x08AB0B70`, vtable `0x08ABCBC8`, states `0x08ABD450`) [CD]
- States: 0 `0x08AB2CB8` (opening), 1 `0x08AB2F80` with sub-state `+0x9C`: 0 -> 1 (`0x08AB2DA8`), 1 input
  (`0x08AB2DB4`), 2 close with result 1 (back, `0x08AB2F28`), 3 close with result 2 (created, `0x08AB2F54`).
- Input `0x08AB2DB4` (pad `0x08B4E990 +0x30` menu edges): `8`/`4` row `+0xA0` (0 mode, 1 custom), `2`/`1` toggle `+0xA4`
  (mode, 0 = Batalla libre) or `+0xA5` (custom); Start `0x1000`: `0x088115F8(net, A4 ? 2 : 4, A5)`, if nonzero SFX
  `0x0881B170(1, 6)` and `+0x9C = 3`; back mask `[0x08A793D0]` -> `+0x9C = 2`.

### 57.4 Room child `+0x304` (ctor `0x08AA9B48`) [C] unless marked
- Sub-state `+0xC0`, dispatch table `0x08ABCA00` (7 entries): 0 `0x08AAB0E4`, 1 `0x08AAB0F0` (main: switch on game net
  state 4..13, table `0x08ABC9D8`; ✕ (`[0x08A793D4]` mask on pad `+0x30`) needs `+0x1D1 >= 2` members, SFX (1,6)),
  2 `0x08AAB438`, 3 `0x08AAB5B8`, 4 `0x08AAB664` (**join request box** `+0x148`: `0x08811848(net, room+0x10C)` still
  pending? else close box; answer `0x08AA5874(box)` when `0x08AA5864(box)` done; nonzero -> `0x08811708(net,
  room+0x10C)`, zero -> `0x088116D0(net, room+0x10C)`; then `+0x140 = 0x1E`, `+0xC0 = 1`), 5 `0x08AAB7A4`, 6
  `0x08AAB8DC` (calls `0x0881158C`, `0x08811930`). Another box `+0x144` (`0x08A825C0(room, 2)`, `+0xC0 = 6`) opens
  when `0x0881176C(net)` is nonzero. Leaving calls `0x08811640`.
- **`0x08811708(net, req)` rejects** [CD]: called with the pending request, the guest received matching event 4 and its
  list went to state 6. Hence `0x088116D0` accepts [C-1].
- Members drawn by `0x08AAAC10` area from the room info (`+0x1D1` count, `+0x1D2` max).

### 57.5 Game network API (net = `0x08811A58()`; these go through `0x08811384` / `0x088113B0` to sub-objects) [C]
- Game net state `[0x088113B8(net)]`: 0 idle, 1 connecting, 4 ready (list), 5 joining, 6 joined (guest), 7 hosting.
- `0x088115F8(net, mode, custom)` create room (mode 4 = Batalla libre, 2 = Seleccion de batalla) [CD];
  `0x0881166C(net, row)` pick room; `0x088116A4(net)` ask to join [CD]; `0x088117C4(net)` rooms seen; `0x08811880(net)`
  join result (used by the list state 5); `0x08811568(net)` reset; `0x08811848`, `0x08811708`, `0x088116D0` (57.4).
- Room info `0x088118AC(net)` = `0x08819BBC(0x08818454(net))` = net `+0x2AC +0x1D4C`, 0x1D4 bytes (cleared by
  `0x088184A4`/`0x08818558`), the same 468 bytes sent as matching HELLO data: header `+0` 32 UTF-16 = the host's
  profile name, shown as "Servidor" [CD: overwriting it shows the room name]; members of 0x74 from `+0x40`
  (`0x08818E88` returns `+0x40`): name UTF-16 `+0` (copied by `0x08811DEC` from `[0x08A7F708]+0x40`), MAC `+0x40`, flag
  `+0x46`, `+0x4C` 0x20 bytes from save `+0x184`; `+0x1D0` role (1 host), `+0x1D1` members, `+0x1D2` max. Member add
  `0x08818E94`.

### 57.6 Fades [C]
- `0x089BFA48(layer, dir, f12 time)`: dir 0 out (copies the layer's colours from the table at call time), 1 in.
  Colour table `0x08A7E830`, 32 bytes per layer (two RGBA float4): layer 0 black, 1 and 2 white. Callers: layer 0 x15
  (page/scene fades), 1 x2, 2 x3 (only `0x08853xxx`).

## 58. Session 51: own online room, room child mapped, battle handover, room info layout (item 21) [C] static, [CD] confirmed in game

Supersedes 57.4/57.5 where they differ. All [CD] items were proven by the port's own room driving these calls.

### 58.1 Connecting without the list (list child states 0..2) [C], used [CD]
- State 0 `0x08AADD48`: net state != 0 -> state 3. Else `0x08A663FC()` (an empty `jr ra` stub, so v0 is left over and
  non-zero) -> box kind 2 `0x08A826A0(list, 2, 0)` at `+0x1E0`, state 1; state 1 `0x08AADDFC`: box done -> if its result
  != 1, `0x08A663F4(0x14D, 0x14D, 0xA6)` (empty) and `0x08811994(net, 1)` (byte `+0x268C` = 1), then state 2.
- State 2 `0x08AADEB8`: net state 0 -> box `0x08A825C0(list, 0)` at `+0x1D8` and **`0x08811544(net)` = connect**
  (`0x08817CB8`); net state 4 -> delete box, state 3. The net object is ticked by the page update (`0x088113DC`).
- `+0x268C` (written only by `0x08811994` and cleared by `0x088184A0`) picks the adhoc group in `0x088185A4`: 1
  `"DBG00333"` (`0x08A68288`), 0 `"DBG00222"` (`0x08A68294`) [CD: both instances connect to DBG00222 with the flag 0].
- List pre-dispatch each frame: `0x08AADB1C` (animation check), `0x08AADCA8` (cursor clamp by `0x088117C4`),
  `0x08AAD708` (copies rows from `0x08811798(net)` = rooms array getter, `0x08819580` returns `+8`, stride 0x1D4).
  None of them makes network syscalls.
- Rooms seen `0x088117C4` -> `0x08818DFC` (count `+0x1D48`), filled by matching HELLO events only.

### 58.2 Room child `+0x304` sub-states (table `0x08ABCA00`, stubs `0x08AAB9F4..`) [C], copied [CD]
- 1 `0x08AAB0F0` switches on game net state - 4 (table `0x08ABC9D8`): 4 `0x08AAB3A0`, 6 `0x08AAB2F8`, 7 `0x08AAB13C`,
  8/9/11/13 `0x08AAB344`, 5/10/12 nothing.
  - 7 (host): confirm mask with `+0x1D1 >= 2` -> SFX (1,6), box `0x08A82880(room, 2)` ("start?") at `+0x148`, sub 2;
    back mask -> SFX (1,0), box `0x08A82880(room, 0)` ("close room?"), sub 3; else if `0x0881181C(net)` (request
    pending) and `--[+0x140] < 0`: copy `0x088117F0(net)` 0x74 bytes to `room+0xCC` (`0x08A6687C` = memcpy(dst, src,
    n)), box `0x08A82880(room, 1)`, sub 4.
  - 6 (guest): back -> `0x08811740(net)` (= `0x088193DC`, leave as guest) [CD], SFX (1,0), sub 5.
  - 8/9/11/13: box `0x08A825C0(room, 2)` at `+0x144`, sub 6.
  - 4: delete `+0x144`; box `0x08A825C0(room, 0x08811880(net) == 2 ? 5 : 6)`, sub 5 (room ended; reason 2 seen [CD]
    for both a host close and a rejected join).
- 2 `0x08AAB438`: members < 2 -> close box, sub 1; box done: result != 0 -> sub 1; 0 -> **`0x0881176C(net)` = start**
  (`0x0881945C`) [CD]; non-zero -> box (2) at `+0x144`, sub 6.
- 3 `0x08AAB5B8`: result 0 -> **`0x08811640(net)` = host closes the room** (`0x088188B0`) [CD], sub 5.
- 4 `0x08AAB664`: request box; `0x08811848(net, room+0x10C)` not pending -> close; answer: non-zero `0x08811708`
  (reject) [CD], zero `0x088116D0` (accept) [CD]; `+0x140 = 0x1E`, sub 1.
- 5 `0x08AAB7A4`: waits the box, closes, result `+0xC8 = 1` (left).
- 6 `0x08AAB8DC`: net state 13 or 14 -> close box, close parent `0x089D161C([room+0xC])` and itself, `+0xC8 = 2`,
  **`0x0881158C(net)`**, `r = 0x08811930(net)`, `0x089C03DC([r+8])` [CD]. Observed sequences: host 7 -> 8 -> 10 -> 12 -> 14,
  guest 6 -> 8 -> 9 -> 11 -> 13 [CD].
- Room result getters: `0x08AA9E74` (`+0xC4` busy), `0x08AA9E7C` (`+0xC8`).
- Matching events seen on the guest during a join [CD]: 1 HELLO (468 bytes = room info), 6 accept (32), 7 established,
  11 data (468, room info update), 10 at start; reject = event 4 (4 bytes) then net state 4. Host: 2 request (116 =
  0x74 member + header), 7, 12, 3 (guest left).

### 58.3 Parent state 6 `0x08AA9124` (toward battle) and page 0 result [C], copied [CD]
- First frame: background `0x08AA8C24(scr, 2, -1)` and `0x08A10F94`; waits until `+0x454` and `+0x450` animations end
  (vtable `+0x40`), then `scr+0x6C = 0` and fills the battle data `gd = 0x08A816E8()`:
  `changed = gd[0] != 0xB`; `gd[0] = 0xB`; `gd+0x1958 = max >= 3`; `gd+0x195A = 1`; for i 0..3 with `ri = 0x088118AC(net)`:
  `gd+0x228+0x22i = 0`; `p = gd+4+0x6Ci`: memcpy(p, ri+0x74i, 0x40) (member name), `p+0x40 = i/2 != 0`, `+0x44 = i <
  max`, `+0x4C = empty (i >= count)`, `+0x54 = !empty`, `+0x48 = empty`, `+0x58 = empty ? -1 : i`, `+0x50 = 2`;
  `s4 = gd+0x1B4+0x18i`: `+0x14 = empty`, `[s4] = 0x63` if empty; `s2 = gd+0x60i`: `+0x2B0 = i`, `+0x2C4 = i`, and if
  changed `+0x2D0 = 2`, `+0x2D8 = 1`, `+0x2DC = 1`; then `gd+0x214+8/0xC/0x10` = `gd+0x2D0/0x2D8/0x2DC`;
  `scr+0x68 = max >= 3 ? 2 : 3`.
- Page 0 normal `0x08AB98FC`: `0x08811520(net)` non-zero -> error box `0x08A82940`, page state 1; else result
  `0x08AA84AC(scr)` (when `0x08AA84A4` not busy): 1 -> `0x08811568(net)` reset, page state 2 (exit); **2 -> page
  request `0x089C34A4([0x08A7EA50], 1)`, state 3; 3 -> page 3, state 3** [CD: 2 players -> page 3 = Seleccion de
  batalla; 3 players -> page 1].
- Original page 0 enter `0x08AB9884` only builds the screen (`0x08AA81D4`); update `0x08AB9B3C` ticks the net
  (`0x088113DC`) and runs the root update; neither makes network syscalls by itself.

### 58.4 Room info layout (corrects 57.5) [C], [CD]
- `0x088118AC(net)` 0x1D4 bytes = **4 members of 0x74 from `+0`** (name UTF-16 `+0` 0x40 bytes, MAC `+0x40`), `+0x1D0`
  role (1 host), `+0x1D1` members, `+0x1D2` max. What 57.5 called the "header" (shown as "Servidor") is member 0's
  name (the host). `+0x1D2` defaults to 4 for mode 4 (Batalla libre) and 2 for mode 2 (Seleccion de batalla); lowering
  it after creating the room is honoured by the HELLO data, the guest's view and the battle data [CD].

### 58.5 Font helpers [C], used [CD]
- `0x08831F68(font, utf16)` widest line in px; `0x088321EC(font, style)` copies 8 words into the current style at
  `[[font] + 0x10000 - 0x76E8]` (`+8` colour ABGR, `+0xC` shadow byte, `+0x10/+0x14` shadow offsets, `+0x18` shadow
  colour, `+0x1C` variant < 4). Set before `0x08832530` and restored after [CD: selected button orange].

### 58.6 Port facts (runtime, not game code)
- `net.h` delivers matching/adhocctl events to the game only inside a network syscall (`net_hle` -> `net_deliver`);
  the original WLAN screens triggered them (inferred: the pilot joined through them), the port's room does not and polls with `psp_net_poll` [CD].

## 59. Sessions 52/53: boot, title and Options flow, boot sequence host, music, button bar (accounts, item 21) [C] static, [CD] confirmed in game

### 59.1 Scene requests (log `menu: escena -> S (desde ra-8), actual [mgr+0x10], pagina inicial [mgr+0x14]`) [CD]
- Boot: Savedata mode 22 at frame ~5 (`0x08839258`); two requests of scene 1 from `0x08A83550` (7_7, actual 1 then
  actual 3). The title requests from `0x08A826CC`: **3** continue (Savedata mode 4 load, then request 6 from
  `0x08A8DA38`, start page 3 -> main menu, actual 4), **2** new game (OSK from `13_D` `0x08A8BE44 jal 0x08A6661C`,
  then request 5 from `0x08A8BEC0`, start page 2).
- Redirecting the boot requests (`0x08A83550`) to scene 4 is ignored. **Redirecting the title request to 4 breaks the
  title**: `0x08A87F14` then requests scene 1 with start page 1 (Instalar datos) and every title choice ends there.
- Main menu (actual 4) requests from `0x08A82D7C`: 7 Options (actual 11), 8 back to the title, 4 multiplayer.
  Options exits with `0x089C34AC([0x08A7EA50], 1)` at `0x08A88730` (21_15), followed by `0x089D1694(s0,-1)` and
  `0x088512AC`; a direct port request without those two works.
- OSK start wrapper `0x08A6661C` (close `0x08A665AC`) is called by `13_D` (`0x08A8BE44`, ra `0x08A8BE4C`) and `21_15`
  (`0x08A8D228`, ra `0x08A8D230`). Overlays share the base `0x08A8xxxx`; bank index = pak number - 1 (`7_7` 6,
  `13_D` 12, `17_11` 16, `21_15` 20, `56_38` 55).
- Options = `22_menu_settings.pak`: AGS 7 (name row states 10/11), text table entry 70, background entries 3/4
  (Kame House) and 5/6 (Roshi + turtle).

### 59.2 Boot sequence object of 7_7 and where a screen can wait [C], hosting [CD]
- Object B (ctor `0x08A83148`, vtable `0x08A83770`): `[0]` = credits player (`0x08A825D0`, 0x30 bytes), `[4]` = the
  notices owner wrapper (`0x08A81828` -> owner `0x08A81760`, 23.1), `[8]` state. Update `0x08A832D4`: state 1 runs the
  notices (`0x08A819E8` -> owner update `0x08A81980`); non-zero -> state 2, notices destroyed, credits started
  (vtable `+0x10`); state 2 runs the credits (`+0x28`) until done -> state 0 -> returns 1 -> `0x08A83520` requests
  scene 1 at `0x08A83550`.
- The owner update calls the root list update `0x089D06EC([0x08A7F768], 0)` before the active sub-state; the owner
  draw `0x08A81A10` calls the sub-state draw then the root draw `0x089D070C`. **Any widget registered on the root list
  during the notices is updated and drawn.**
- Sub-state 3 state 2 (`0x08A82260`) polls the savedata manager (`0x0883963C`, then `0x08839268` from ra
  `0x08A82288`) and stays while `0x08839268` returns 0. Holding that return at 0 keeps the boot before the credits;
  the port's start screen runs there (widget on the root list, multiplayer pak 57 loaded with the normal loader,
  game font `[0x08A78EEC]` and menu SFX already available) [CD].

### 59.3 Music [C], [CD]
- Sound object `[0x08A78EE8]`. `0x0883A7F4(obj, ch)` non-zero = channel playing; `0x0883A430(obj, ch, 0, id, 0, 0,
  f12 0.0)` play; `0x0883A6E8(obj, ch, f12 ms)` fade out (menus use 1000.0); `0x0883A5A4(obj, ch)` stop.
- Every menu screen starts its own track on channel 0 only when nothing plays: main menu `0x1126` (17_11
  `0x08A82A40`), Options `0x1129` (21_15 `0x08A8859C`, also `0x08A84D54`, `0x08A898DC`), multiplayer `0x112A` (56_38
  `0x08AA8D00`), title `4390` (13_D `0x08A81594`) plus channel 1 id 74.
- Options fades channel 0 when the name row opens the OSK (`0x08A8CCE4`) and on exit (`0x08A88694`); the main menu
  fades on confirm (`0x08A82C48`); entering the main menu stops channels 1..5 and 0 (`0x08852D4C`..`0x08852D88`).

### 59.4 Button bar class (navbar) [C], [CD]
- `0x08A104B4(obj 0x25C, pak, navbar pak entry)`, vtable `0x08A74858` (anim `+0x64` `0x08A11764`, draw `+0x6C`
  `0x08A11EE0`). `+0x7C` loader, **`+0x80` root holder of the navbar AGS** (drawn only when `+0x15` is set; the icons
  and texts are drawn through it: hiding it hides the whole bar [CD]), `+0x84` 11 holders, `+0xB0` 22 holders,
  `+0x10C`/`+0x178`/`+0x1E8` three text blocks.

### 59.5 Holder animation [C]
- Instance update `0x089D19D0`: when the AGS state loops (virtual `+0x70` of `[[inst+0x30]]`) it wraps the frame with
  `fmod` (`0x08A5B1F0`); the port's advance only adds the step, so looping states never need a manual restart.

---
## 60. Session 54: room mode at handover, submenu row states, partner command box (items 21/22) [C] static, [CD] confirmed in game

### 60.1 Battle setup page chosen by the room mode [CD]
- The game's room kinds: create `0x088115F8(net, mode, cust)` with mode **4 = Batalla libre** (room max defaults to 4)
  and **2 = Seleccion de batalla** (max 2). The original parent state 6 picks the setup page from the room max (>= 3
  -> page 1, else page 3) and writes `0x08A816E8()+0x1958 = (max >= 3)`; with default maxima that equals "mode is
  Batalla libre" (inferred).
- The port lowers the room max to the players chosen, so the max no longer identifies the mode: the handover uses the
  room mode instead (host `mo_cmode`, guest the service's `mode`): Batalla libre -> `+0x1958 = 1`, page 1;
  Seleccion de batalla -> `+0x1958 = 0`, page 3. **Page 1 with 2 players works** (Batalla libre 2/2 reached combat). [CD]

### 60.2 Multiplayer submenu (AGS 97) row states [CD]
- Rows 6/7 Local off/on, 8/9 LAN, 10/11 Online, **12 Online disabled** (greyed, already in his asset): used when the
  player has no Steam account; the cursor then cycles Local/LAN only.

### 60.3 Partner command box and the CPU flag [CD]
- `0x089EBAB8` draws P1's partner command box ("Normal"...: holders `+0x74/+0x78`). The partner is the other active
  fighter of P1's team in `[0x08A7DBC8]` (`+4` team, `+0x2C` slot, stride 0x1A90; P1 = `0x0885862C()`); `+0x1690` is
  the CPU flag (43.1). Skipping the draw when the partner is human or absent hides the box; nothing else depends on it.

### 60.4 Per-frame hooks [CD]
- The pad read `0x0881A1A0` (player 0 only) runs in the main menu, title and battle, **but not while the port's
  multiplayer submenu / En linea / room screens (scene 8 pages driven by the port) are open**: per-frame port logic for
  those screens must run from the page update (`mpm_w_anim`), not from the pad-read wrapper.

## 61. Session 55: WLAN lockstep protocol (items 21/22, netcode) [C] static, [CD] confirmed in game

### 61.1 Phase handlers (corrects older notes: a phase's handler is not the writer of that phase)
- Client: **phase 11 handler `0x08814D4C`** (writes 13), **phase 13 handler `0x08814718`** (writes 15). Host: **phase 12
  handler `0x08815BF8`** (writes 14), **phase 14 handler `0x08815610`** (writes 16). Every call of the handshake phases
  first checks a stopwatch (`0x088134EC`, limit `[0x08A67AA0]` client / `[0x08A67E20]` host, 30 s) -> `0x08817390`
  (error, phase 18). Client 11 timeout path `0x08814F14`; host lockstep peer timeout inside `0x0881548C`. [C]

### 61.2 Slot states (`player+0x46`, players via `0x08819D00(list, slot)`, own slot `0x08819E2C`) [C]
- 0 empty, **1 waiting for the handshake, 2 active, 3 dropped**. Client 11 sends **packet type 1** (1 byte) to the
  host every call; host handler **`0x088173C4`** sets that slot 1 -> 2. Host 12 waits until no slot is 1
  (`0x08818110`: true when every existing slot != 1), then sends **packet type 2** (1 byte, unicast to each slot in
  state 2, `0x08813208(sock, 1, mac at slot+0x40)`) and writes 14. Client handler **`0x08817428`** sets every slot
  1 -> 2; client 11 then sees `0x08818110` true and writes 13.

### 61.3 Input entries and the ring [C]
- Entry 16 bytes: `+0` frame (s32, -1 empty), `+4` rand count, `+8` buttons (u32), `+0xC` analog x, `+0xD` analog y
  (missing = 0 / 0x80 0x80). Ring per slot at `net+0x29B0 + slot*0xA4`, **10 entries**, write index `net+0x29AC +
  slot*0xA4`. **Lookup `0x088174AC(net, slot, frame)`** returns the entry pointer or 0 (callers: client gather
  `0x0881481C..0x0881487C`, host gather `0x08815714..0x08815774`, store, builder). **Store `0x088174FC(net, slot,
  entry)`** skips an existing frame (callers: client own `0x08814A2C`, host own `0x088158AC`, parsers `0x0881767C` type
  3, `0x088177BC` type 4). **Clear `0x08816E24`** (all rings to -1; at every lockstep exit).
- Phase 13/14 per call: if the end flag (`obj+8`, `0x0881343C`) is set, only send; else at frame f > 0 gather the 4
  slots' entries of **f-1**, check presence (`0x08814594` client), on success compare rand counts (`0x08814674` /
  `0x088155C0`), set ready (`obj+0x14`), store the own entry of f and f++ (frame `obj+0x10`). The game is ready only
  when every remote entry of f-1 is present: one frame per half round trip.
- **Builder `0x08818194(net, buf, frame)`**: own entries of f, f-1, f-2 (14 bytes each: frame, rand, buttons, ax,
  ay). Client sender `0x088182B0`: **type 3, 43 bytes**; host sender `0x08818340`: **type 4, 47 bytes** = the same
  plus 4 bytes, one per slot, 1 when the host sees that slot in state 2. Both sent every call.
- Receive loop **`0x08817878`** drains the PDP socket every frame (loops until empty); dispatch by type: 1
  `0x088173C4`, 2 `0x08817428`, 3 `0x08817580`, 4 `0x088176C4`. **Type 4 parser**: stores the host's 3 entries, then
  for each slot whose local state is not 0/3 and whose host byte is 0 sets the slot to **3 (dropped)**.
- Step for the frame length: `0x08A78E0C` (1 = 60 Hz logic, 2 = 30); vblank counter `0x08A78E14`. In network combat
  the logic runs at 30 (menus and character select at 60).

## 62. Session 56: battle result, combatants in network combat (items 21/22, ranking) [C] static, [CD] confirmed in game

### 62.1 Battle result block [C]
- Battle config block `0x08B48A20` (`+8` battle mode, 11..13 in WLAN). Result block at `+0x608` = **`0x08B49028`**:
  word `+0` result, word `+4` flags. Setter **`0x088566C4(word, flags)`** (leaf: `sw a0,0x608; sw a1,0x60C`); readers
  `0x088566DC` (word bit 8), `0x08856708` (flags `0x18000`), more getters up to `0x08856B3C`.
- Script command `0x089CCF7C` -> `0x089A68B8(a0)`: a0 0 -> set(2,1), 1 -> set(1,1), 2 -> set(2,4), 3 -> set(1,4)
  (word 1/2, flags 1/4: likely won/lost by KO or by time); a0 comes from the script argument reader `0x089C9234`
  (script object `[0x08A7F54C]`). Other callers set (8, 8/0x10/0x8000/0x200000) from story/mission code
  (`0x08A12xxx`, `0x08A146xx`, `0x08A16B14`, `0x08A1DA40`, `0x08A24BE8`, `0x089091DC`, `0x089D4CC0`).
- **[CD] In a WLAN free battle (Seleccion de batalla, KO, until the score screen) the setter is never called** (session
  56 wrapper logged nothing on both instances). The network result must come from elsewhere (fighters' life or the
  score screen).
- Post-battle scene request: `0x0885AF2C` (only caller `0x089C48E0`) reads the result block (`s1 = 0x08B49028`) and
  the battle type `0x08857734` (4, 5, 7...) and requests the next scene through `0x089C34AC(mgr, n)` (1, 2, 10, 11)
  at `0x0885B2D8` (52.4: "battle end requests 2").

### 62.2 Fighters in network combat [CD]
- Combatant table `[0x08A7DBC8]` -> `{count, base}`, combatant `base + 0x1A90*k`, entity slot `+0x2C`, entity
  `[0x08B61178 + 4*slot]`. In a 2-player WLAN Seleccion de batalla both machines show **entity slots 0 0 2 0** for
  combatants 0..3 (team A = combatants 0/1, team B = 2/3; the absent partners point to slot 0). Entity fields used by
  the port's state check: action `+0x984`, position `+0x950/954/958` (**life/ki are on the combatant entry, 63.1**; the
  entity's `+0x1A34` is not life).
- Lockstep scenes: `[0x08A7EA50]+0x10` = scene **8** for both the network character select and the combat;
  `+0x14` = page **1** (select/menu, logic 60 Hz) and **2** (combat, logic 30 Hz).


---
## 63. Session 57: fighter life, KO in network scenes, battle teams, local fighter, multiplayer pages 3/5/6, leaving a network session (items 21/22, ranking) [C] static, [CD] confirmed in game

### 63.1 Fighters, life and the result block [CD]
- The fighter is the **combatant entry** of `[0x08A7DBC8]` = `{count, base}`, stride `0x1A90`: `+4` team (0 A, 1 B),
  `+8` member, `+0xC` active, `+0x18` pad index, `+0x2C` entity slot (index into `0x08B61178`), `+0x1690` CPU flag,
  **`+0x1A34` life, `+0x1A38` max life** (30000 on the characters seen; absent tag partners: max 0, life 0, active 0),
  `+0x1A40` ki. **`[entity + 0x1A34]` is NOT life** (pointer-like values; session 56/57 notes that said "fighter
  +0x1A34" meant this entry). Fighter count is 4 in 1v1 and 2v2 (absent partners included).
- KO: the loser's life reaches **0** (offline: CPU 0 at vblank 4841 the same frame the result is set; human 0 at 10014).
- Offline (`Batalla libre` vs CPU) the result block `0x08B49028` is written at the KO: **1/0x1 won, 2/0x1 lost**, later
  8/0x8000 and 0 around the score screen. In WLAN battles the setter `0x088566C4` is never called (62.1).
- `0x08927464(f)`: count of fighters of f's team with life > 0 (two callers: `0x0890E820` in the battle record
  evaluator `0x0890D978`, `0x089847D4`). `0x0890D978` (per fighter) sets battle record bits through `0x08856BF0(team,
  member, code)` -> `0x08856B7C(record, code)` = set bit `code` in a 64-bit array at `0x08B48A20 + 0x698 + 0x30*slot + 8`
  (e.g. code `0x67` when life == 1 and the team's other fighters are down: likely a "won at 1 HP" record). The record
  words change at the KO (seen `0x0100007F` -> `0x0200007F`). `0x08926E94(f)` returns `[f+8]` (index into the
  56-byte records of `[f+0x9D0]`; 49.7 calls it the form index).

### 63.2 KO in network battles [CD]
- In a WLAN battle **the KO ends the lockstep scene**: the scene ends with the loser still > 0 and the next scene
  (a few hundred frames, the KO/score sequence) starts with the loser already at 0. Tag-partner swaps and survival
  wave changes are new lockstep scenes too; between survival waves there are short scenes (40..60 frames) that start
  with the previous CPU fighters at 0.
- Survival ends (time out or the human team down) with network **phase 17** (`0x08817D04`, normal disconnect) on both
  machines, then **page 6**.
- Entity addresses differ between the two machines in every run (e.g. `0x08ED60D0` vs `0x08FE0410`): heap layout is
  machine-specific, harmless for the lockstep so far.

### 63.3 Teams and the local fighter [C], [CD]
- Battle config `0x08B48A20 + 0x464` (= `0x08B48E84`): `int[2][2]` room player index of team t member m (-1 empty);
  fighter slot = 2t + m (`0x08858574(p)` searches it). WLAN free battle 1v1: A {0,-1}, B {1,-1}; survival: A {0,1}, B {2,3}
  (2, 3 are CPU slots).
- `0x0885862C()` = the local player's fighter slot: in WLAN (`0x088585E4` true) `0x08858574(0x088118D8(0x08811A58()))`
  (room player index -> slot). Pure; safe to call from a wrapper. [CD: matches the table on both machines]
- Battle mode `0x08B48A28`: **11 WLAN Batalla libre, 12 WLAN Supervivencia**, 13 presumably Batalla 100 [C-1]; 8 in the
  multiplayer menus.

### 63.4 Multiplayer pages 3, 5, 6 (scene 8, overlay 56_38) [C], [CD]
- **Page 3** (Seleccion de batalla mode selector, lockstep scene): normal handler `0x08AB8420`; screen `[page+0x10]`,
  mode row value `[[scr+0x7C]+0x68]` (**0 Batalla 100, 1 Supervivencia**), result `[scr+0x70]` (`0x08A9E928`), open flag
  `[scr+0x84]` (`0x08A9E920`). Result 1: `0x08811568(net)` (leave) and state 2; result 2: `0x0881158C(net)`, page 4
  request (Batalla 100), byte `0x1959` of `0x08A816E8()` = 0; result 3: `0x0881158C(net)`, **page 5** request,
  `0x1959` = 0. [CD: row 1 -> result 3 -> page 5 -> page 1 (character select) -> combat mode 12]
- **Page 5** = the survival menu (one confirm, result 2 -> page 1). The port's ranked survival handover returns page 5
  directly after clearing `0x1959` (what page 3 does) [CD, both machines].
- **Page 6** = the original **survival records** ("Clasificacion" with the local top runs: pair, "Derrotados N", score,
  rank letter). Vtable `0x08ABD008`: `+0x0C` enter `0x08AB8F00`, `+0x14` `0x08AB8F8C`, `+0x1C` update `0x08AB9020`, `+0x24`
  draw `0x08AB908C`. Update: root update `0x089D06EC([0x08A7F768], 0)`; screen `[page+8]`; when `0x08A9C698(scr)` = 0 and
  `0x08A9C6A0(scr)` = 1 it requests **scene 1** (`0x089C34AC([0x08A7EA50], 1)`), which leads to the main menu [CD].
  Skipping its update and draw and requesting scene 1 at once works [CD].

### 63.5 Leaving a network session [CD]
- `0x08811568(net = 0x08811A58())` -> `0x08811384` + `0x08817CD4(net)`: the normal leave (phase 17 if a session
  exists, else 2); used by page 3 back and by the port's room. **Called from inside a battle it left the other machine
  stuck** (informe10).
- `0x08817390(netobj = [0x08A78A28])`: `0x08816F74(net, 0)` then phase 18 (session failure). This is what a lost peer
  triggers in battle (`fallo de sesion desde 0x088156C4/0x088149D4`); the game then reaches the main menu on its own.
  Calling it on both machines (the port's abandon) ends a network battle cleanly [CD].
- Phase setter `0x08817100(netobj, phase)` (`+0x2950` phase, handler table `+0x2954`).
- The pad read `0x0881A140` (from `0x0881A1A0`) does **not** run during lockstep combat; the sync checks
  `0x088155C0` (host) / `0x08814674` (client) and the lockstep lookup `0x088174AC` do.

## 64. Session 58: bar names, name plate, pak offsets, shadows, sun vector (items 7, 23-25) [C] static, [CD] confirmed in game

### 64.1 Names on the battle bars [CD]
- Bar classes (1P/2P/CPU, vtables `0x08A71D80/0x08A71E90/0x08A71FA0`) share virtual `+0xF8` = **`0x089E6604`**, called at
  the end of the bar draw `0x089E5674` (`0x089E58F8`). It finds slot `[[obj+0x108]+0xF8]` (descriptor element 12,
  `BTL_NAME`; CPU table `TEXT_PLAYERNAME`) inside element 0's instance (`[[obj+0x70]]+0x30`, `0x088208E8`), reads its rect
  (`0x08840B04`) and draws the **character name** left-aligned at the rect min corner with the game font
  (`[0x08A78EEC]`, style: white, byte `+0xC` = 1, outline `0xFF404040`, `+0x1C` = 2; `0x08832530`). It skips fighters of
  the local player's team. Original battle_ui has no `BTL_NAME` slot (**corrected in 142.3: with the original bars it draws the opponent's name on its floating bar through `TEXT_PLAYERNAME`, seen in the original game**).
- Name text id: group = `0x08852B58(sysid)` (`asset_group_tab`), sysid = `[[0x08B61178 + 4*[f+0x2C]] + 8]` (entity +8);
  id = `[0x08A72100 + 4*group]` (70 words, same values as the select table `0x08A70E90` read by `0x089D365C`);
  `0x43C` -> `0x496` when byte `[0x08858698(team, member) + 0xC]`; `0x471` when byte `f+0x1A5C` or (id `0x455` and that
  byte). Text `0x0883EE74(id, -1)`. `0x08858698(t, m)` = `0x08B48AE0 + t*0x1D0 + m*0xD8 + 8` (pure).
- `0x08A1D25C` (survival record writer, modes 3/12) picks the character name or, in mode 12, the room player name
  `0x088118AC(net) + 0x74*i`: proof that room info stays valid in network battles.

### 64.2 Player name plate (main menu, Options) [CD]
- Class ctor `0x08A304D0(obj 0x78, pak, entry)`, vtable `0x08A75BA8`: 17_11 creates it with entry **26** of the main menu
  pak (`18_menu_main.pak`, at `0x08A8337C`, obj `+0xA4` of the menu), 21_15 with entry **67** of `22_menu_settings.pak`.
  Load `+0x10` `0x08A309A8`: nested pak = `pak + entry offset`, `0x088404D8(0x08B48200, nested, 1, 2)` (**ra
  `0x08A30A28`**), holder states 0..2. Draw `+0x68` `0x08A30BC4`: `[0x08A7F708]+0x40` at slot `PLAYERNAME` (string
  `0x08A75C30`), alpha from the slot colour. The Zeni plate next to it is class `0x08A2C838` (value `+0x100`).

### 64.3 Pak entry offsets [C]
- `0x088403F0` reads `[pak + 4*code]` and **byte-swaps it (`wsbw`)**: entry offsets are big endian (the count at `pak+0`
  too); entry address = `pak + (bswap(word) & ~3)`. RHG blobs can be located from the file layout alone (22.1).

### 64.4 Fighter shadows, near/far, bit order [CD]
- `0x0880E480(ent)` (silhouette): returns early unless `[ent+0x16AC]+0x2010` and `[..]+0x2018 > 0.01`; assigns
  `ent+0x16B8 = [0x08A78A10]++`; **near if `[[ent+0xB10]+0x40] < 300.0`** (render block distance to the current camera):
  model matrices + silhouette list `[ent+0x16C0]`; far: an 8x8 white sprite at (28,28)-(36,36) (a diamond on the ground).
- Both the bit index and near/far depend on the camera of the pass: drawing the target once and reusing it in other
  views (port patch `split_rt_once`) gave diamonds and the opponent's shadow in split screen.
- Shadow matrix `0x0880E320` uses the light vector from `0x089ADAC0` (64.5); a projection along d and -d is the same
  shadow, so the shadow never shows the sign of the vector.

### 64.5 Map sun vector [CD]
- `0x089AD8D4()` = `[0x08A7E278] + 0xDF270` = the MAPD slot 1 block in memory (position xyz 1.0, direction xyz 1.0);
  `0x089ADAC0(out)` copies the direction (`+0x10`). Used by the shadow (`0x0880E320`). For fighter lighting the vector
  must be used **as stored** (a run with it negated lit the models from the wrong side).

### 64.6 Fighter draw state [CD, TTT_LIGHT_LOG]
- Fighters are drawn skinned with **no normals, no vertex colour, GE lighting off**, texture function 4 (add) with
  colour 0: the shading is painted in the texture. Material diffuse `0x808080`, matupd 7.

## 65. Session 59: fighter draw, part layers, pMdl in memory, aura colour (item 25) [C] static, [CD] confirmed in game

### 65.1 Fighter model draw and its list writer [C, markers CD]
- The battle draw `0x0880BD3C` opens a packet (`0x08838054`), takes the libgu write pointer (`0x08A63FA8`), writes
  `BASE` + `CALL 0x08A788C0` (a small static block: texture scale/offset `0x48..0x4B`), then for every model entity of
  `[0x089AD8A8(0)]` (count `+0xC0`, pointers from `+0`) calls **`0x0880CAF4(ent, ptr)`, which writes the whole model
  into the list at `ptr` and returns the new end**; the loop chains the returned pointer, then sets the libgu pointer
  (`0x08A63FE4`) and closes the packet. Second caller `0x0880C868` (function `0x0880C520`, same pattern).
- Port use: wrapper `0x0880CAF4` writes GE NOP markers (`0x00E1RRGG`, `0x00E2BBII`, `0x00E3 phase<<8 | k+1`, end
  `0x00E40000`) before/after each fighter (k = index in `0x08B61178`); NOP is ignored by hardware, the port GPU reads
  it at list execution [CD]. Splits and replays carry the markers with the list.
- Inside `0x0880CAF4` the parts loop (`0x0880D20C`, second model loop `0x0880D650`) walks `s1 = [model+0x60]` (stride
  0x20, count `[model+0x5C]`). Per part it writes **stencil test `0xDCFF0001 | ref << 8`** with
  `ref = (s16 [part+0]) + 15 * [[sp+0x4C]+0x28] + 1`, remapped 2->0x0E, 0x10->0x1D, 0x11->0x1C, 0x30->0x3A, and 0x3F when
  bit 0x20 of the entity flags is set: the **outline layer id = material id of the part + 15 x slot** (what the
  post-process outline reads back). Then per group `BASE`/`VADDR` (`t7 + [group+0xC]`, `t7 = [part+4]`) and `PRIM`.

### 65.2 pMdl and the character pak in memory [CD]
- On load the pMdl header offsets become **absolute pointers** (`+0x60` part table, part `+4` geometry); the magic
  `pMdl` stays at the header. Part `+0` material id (u8), `+0x0C` low 16 bits flag: **6 = face part** (Goku: part 0),
  1 and 2 also seen (equipment).
- The **whole character pak stays resident**: pak base = model - BE offset of entry 2 (e.g. pak `0x08FB1880`, model
  `0x08FB4880`), count 497 BE, last entry readable. A vertex address can be mapped to its part by scanning back to the
  `pMdl` magic (port `toon_part`, `gpu.cpp`).

### 65.3 Aura colour per fighter [C, values CD]
- `0x088B540C(node, idx)` runs every tick from the aura update (`0x088B5818`) and init (`0x088B5514`); it does not save
  `s0..s3` (they belong to the caller). It calls `0x0898D328(idx)` = aura type: byte 3 of the character data
  `[[0x08B61178 + 4 idx] + 0x91C]`, or **3 when `[ent+0xA60]` bit `0x40000` is set (Kaioken)**, or `0x0899E788`
  for the combatant path. Then `0x088B50B4(node, idx, type, [..+0x91C] halfword)` copies colours (scaled by 1/255) from
  `[0x08A7C794] + type*0xD0 + 0x510/0x520/0x560/0x5A0` (or `+0xC60/0xC70/0xCB0/0xCF0` for types 8..10 with flag 0x80)
  into node **`+0x3F0` (colour 1, drops to 0 at times), `+0x400` (colour 2, stable, use this)**, `+0x410/+0x450/+0x490`.
  Node `+0x14` raw type, `+0x10` type, `+0x4C` intensity 0..1 (about 0.5 while charging), `+0x60` = combatant `+0x1034`
  x 0.0517 capped at 0.7.
- Measured (sysid = entity `+8`): Goku base (3) type 5 (146 90 169); Goku SSJ (4) and Gohan SSJ type 8 (136 121 57);
  Goku Kaioken type 3 (148 106 113); Jeice (89) type 3; a transient type 0 (0 0 0) during changes.

### 65.4 MAPD in memory [CD]
- There is no `MAPD` magic within 0x800 bytes before the sun block `[0x08A7E278] + 0xDF270` (64.5): the map data is
  parsed into a struct, not kept raw. The light colours of DATA_A 9/11/13/15 (GU_Mapas_BMA_TTT 10-bis) must be found in
  that struct (or read from the pak) before using them.

## 66. Session 60: stage manager, aura draw, libgu context, character pak layout, BT3 shading layer (item 25) [C] static, [CD] confirmed in game

### 66.1 Stage manager block [C]
- `[0x08A7E278]` = a 0xDF700-byte block allocated by `0x089AE428` (`0x089BFD60(0xDF700, 0x40, 0, 2)`), zeroed, then init calls
  `0x089AF9A0, 0x089ADD90, 0x089ADB18, 0x089ADC4C, 0x0880EA14, 0x0880EDA8, 0x089ADA28, 0x089AD78C, 0x089AF5A4`.
- Getters (all `[0x08A7E278] + 0xE0000 + imm`): `0x089AD8D4` = `+0xDF270` (sun block, 64.5), `0x089AD774` = `+0xDF2A0`
  (0x19C bytes, flags word at `+4`, bit set/clear `0x089AD7B8/0x089AD808`, first free bit `0x089AD83C`),
  `0x089AD8A8(i)` = `+0xDF2B4 + 196 i`, `0x089AE370` = `+0xDF43C`. `0x089ADA28` writes the default sun
  `(0.34, -0.006, 0.94)` (same default as BT3 `BtlObjLight_Init`).
- **MAPD is not resident** [CD]: a scan of 0x08800000-0x0A000000 for `MAPD` with header `+4 = 0`, `+0xC = 0xB0` and DATA_A[1]
  direction equal to the live sun found nothing on three maps. The parsed values live only in this block; DATA_A colours
  (9/11/13/15) were not located in it.

### 66.2 Aura draw [C, CD that it runs]
- Aura class vtable `0x08A7C778`: `+0` update `0x088B5674`, `+4` init `0x088B5498`, `+8` `0x088B5628`, `+0xC` stub,
  `+0x10` `0x088B5CB4` (calls `0x089026CC`), `+0x14` `0x088B64A8` = draw method, which calls **`0x088B5CD0(node, f12)`** (draw
  of one aura, 0x1D0 stack, uses camera matrices, two `sceGuDrawArray`).
- When `0x088B5CD0` runs, the libgu context `[0x08B378D0]` is 0 [CD]: the aura is not written to the libgu list at that
  time (queued for a later pass; its assets come from the system pak). Port markers there do nothing.

### 66.3 libgu [C]
- `0x08A642D4` = `sceGuDrawArray(prim, vtype, count, idx, vtx)`: context `[0x08B378D0]`, list write pointer at context `+8`;
  writes VTYPE (0x12), BASE (0x10), VADDR, PRIM (0x04).

### 66.4 Character pak layout and pMdl tables [CD on the ported Goku SSJ]
- The colour pak is flat: **497 entries**, `1_p` = 0..49, `2_anims` = 50..489, `3_effects` = 490..496 (template
  `tools/lists/paks/ttt_char.txt`). A file added inside `1_p` with number 050 would shift every animation: the port puts
  any `.tpal` last (entry 497).
- pMdl file: `+0x5C` part count, `+0x60` part table (32 B: `+0` material u8, `+2` 0xFFFF, `+4` geometry offset, `+8` geometry
  size, `+0xC` flag (6 = face)); `+0x54` material count (15) and `+0x58` material table offset (0xA0, 32 B entries `{id, 0xF,
  ...}`). In memory only `+0x60` and part `+4` are relocated (65.2), so `count + material + size` per part is a stable model
  signature (port `psp_tpal_sig`).

### 66.5 BT3 shading layer (Tenkaichi3Decomp, `src/sys/gfxm_d_c.c` `ObjSeam_Draw`, `src/battle/btl_obj.c`) [C on BT3]
- Layer 1 TEX0_2: `TBP = (raw & 0x3FFF) + 0x3D40` = a **shared light texture** (texture 0 of the light table in BT3
  **common file 2** = `pzs3us1.afs` index 1, uploaded by `BtlObjLight_FindRes0`), `CBP = (raw >> 37) + model->clutTbp`: the
  colours come from the model's CLUT, the light texture gives the index per light level. Blend `0x48` = additive with
  source alpha; vertex colour 128. u = 0.5 + 0.5 (L.N), v = 0.
- The 16x16 PSMCT32 images of a BT3 character (`011_textures_tex16..25` of the ported Goku) read as 16 palettes of 16 colours
  (8x2 blocks) are **constant colour per palette** (e.g. tex17 palettes 12/13 = `2A2715`, 14 = `816317`, 15 = `5F4F13`): they
  are not light ramps. Without the light texture the BT3 index-per-light mapping is unknown.

## 67. Session 61: BT3 shading data decoded, map lightning, stage light override [C] static, [CD] confirmed in game

### 67.1 BT3 shading light texture (`pzs3us1.afs` index 1 = `resident_battle_param.pak`, member 1) [CD on the files]
- Common file id 2 = afs index 1 (`id - 1`); its member 1 (word at `+4`) is a texture file with 2 textures (0x40-byte entries,
  `+0` packet offset in words, `+0x30` TEX0). Texture 0: CT32 128x2 (DBW 2), uploaded to TBP `0x3D40`; texture 1: CT32 16x1
  grey `808080`, alpha 0 (`BtlObjLight_FindRes1`, uploaded over the model CLUTs for flag `0x80000`).
- Read back through GS memory swizzling as **PSMT8 TBW 4 (256 wide), row 0** it is a ramp: `index = 255 - u` (u = texel
  0..255, small glitches). Sample at step centres (16 steps): indices `247 231 216 199 183 167 151 135 119 103 87 71 55 38 23 7`
  (port `tp_bt3_idx`, `ui/tpal_editor.h`). Swizzle tables used (GSdx): blockTable32/8, columnTable32, columnTable8.
- BT3 Goku SSJ (`Goku_4_1p.pak`, entry 2 model, entry 11 texture file): model `+0x50 clutFirst` 16, `+0x51 clutCount` 10 ->
  textures 16..25 = shading CLUTs (CT32 16x16, CSM1: logical index = row-major position with bits 3 and 4 swapped).
  Mesh TEX0_2: TBP 0, TBW 4, **PSMT8**, 256x256, TFX decal, TCC 1, CBP 0,4,...,36 (+clutTbp) = shading CLUT per mesh; base
  TEX0_1 PSMT4 with CLUTs 0..15. Hair: base textures 0 and 3 (palettes `3F2B09..ECA220`, orange), shading CLUT 4 (tex17).
- Effective ramp of tex17 (shadow -> light, 16 steps): 12 x black, 2 x `2A2715`, `5F4F13`, `816317`: BT3 **adds** colour only on
  the lit side; the shadow side is the plain texture. His exported PNGs are vertically flipped vs the raw data.

### 67.2 Pak entry range getter [C]
- `0x088404D8(out, pak, i, j)` -> `0x088403F0`: reads BE words `[pak + 4i]`, `[pak + 4j]` (start and end of an entry range).
  Its 212 callers pass menu/UI entry numbers; none is the map loader (the map PCK1 is not read through it).

### 67.3 Map lightning [CD]
- Rule (his `MAPD_RAYOS_TTT.md`): lightning = PCK1 entry 13 not empty **and** MAPD slot 10 (ambient particles, 24-byte block:
  vel xyz, size, `+0x10` on, `+0x16` count) on. Confirmed reading the served map file: `Maps/01_map_rocky_area.pak` entry 13
  704 B, particles on; `Maps/00_map_wasteland.pak` entry 13 0 B, off. Map paks are `Maps/NN_map_<name>.pak`.
- The lightning texture bank is not resident as in the file (RAM scan for the bank header found only 16..128 px banks with
  flag 0). GPU-side identification failed: map scenery uses GE blend `0x76` too (sky layers, rocks), appears/disappears with
  camera culling, and textures live in port-heap buffers (`0x0A4xxxxx`) allocated at battle start. The port fakes the flashes
  (handoff 13.7).

### 67.4 Stage light override, a lead for water (item 25e) [C-1]
- `0x089AF124` (called from `0x0885AD18`, per frame): if `0x089B721C()` is true, fills `(10, 10, 40, 64)` and passes it to
  `0x089B9E28` and, when `0x089BA0F8()` returns an object, a light colour from its bytes `+8..+0xB` (RGBA) via `0x089AD8EC`
  (writes `(0, -1.6, 0, 1)`) and `0x089AD9E8` (copies 16 bytes to sun block `+0x20`). Then loops over the fighter list
  (`fp = node + 0x10`, flags `+4`, `+5`, `+0xC90`) calling per-fighter updates.
- `0x089B721C` (35 callers): `[0x08A7E678]` (stage struct, 10.4) non-null, a 64-bit mask test of `[0x08B48A20+0x5C60]` against
  `[0x08A6FFB0..]`, and `[stage+0x34] & 1` clear. `0x089BA0F8`: `[[stage+0x30]+0x78] > 0` -> returns `[..+0x7C]`.
  **Unverified meaning**: a stage-side light/colour override (water, event or area volume). Check it first for the
  underwater state.

## 68. Session 62: water, game camera, animation events for screen effects (item 25e, 25.2) [C] static, [CD] confirmed in game

### 68.1 Underwater code inherited from BT3, half removed [C]
- **`0x089B9940(float* out)` = `BtlStage_GetWaterLevel`**: if `0x089B721C()` and the parsed MAPD exists, reads MAPD slot 0
  (`[[stage]+0x30]+0x14`): `+4 & 2` = has water, `+8` = level; caches them in `0x08A7E6E0` (byte) and `0x08A7E6E4` (float);
  forces the level to 0 when `0x08A6336C()` is true. 15 callers (effects, `0x0880BB28`, `0x089A4840`...).
- **`0x0880BB28` = `GfxWater_Draw`**: needs `[0x08A7E260]`, camera `[0x08A7E25C]`, inverts its matrix at `+0x40` (VFPU) and
  calls the view draw when `level < inverse[3][1]` (camera Y). **The view draw `0x0880BB20` is `jr ra` (empty) in TTT**, and the
  colour setter `0x0880BA78` is empty too: TTT has no underwater filter at all. Called once per battle frame from `0x089BDFE4`
  (from `0x0885AD94`, right after the render step `0x0887BAA4` at `0x0885AD8C`; then `0x089BEE4C`, `0x0880B8F0`, `0x089BC660`).
  The libgu list pointer is 0 when it runs [CD]: GE markers cannot be written there.
- `0x0880BA80` = `GfxWater_LoadStageColor`: MAPD slot 16 getter `0x089BA018` -> colour bytes `+4..+7` (no flag test) to the
  empty setter for both views; default `(0x80,0x80,0x80,0x80)`.
- MAPD slot getters (all `[0x08A7E678]+0x30` = parsed MAPD, slot n pair at `+0x10+8n`, count then pointer): `0x089BA018`
  slot 16, `0x089BA0F8` slot 13 (so 67.4's "stage light override" colour comes from **MAPD slot 13**), `0x089BA130` slot 14,
  `0x089BA088` slot 10, `0x089BA0C0` slot 11, `0x089BA050` slot 18, `0x089B9F64` `+0x40/+0x44` slot 6 (16-byte records),
  `0x089B9F20` `+8/+0xC` (second table, 64-byte records), `0x089BA790` slot 0 `[+0]` (stage index, -1 without stage).
- BT3 reference (decomp `src/sys/gfxm_b.c`): `GfxWater_DrawView` copies the view to a half-height buffer and draws it back
  through a 6 x 10 grid displaced by two cosine ring waves (centres 0.2/0.8 of the view, phase speeds 0.06/0.04 per frame,
  3 px), modulated by the stage water colour (default `5C5C80`, alpha `0x80`). `StgDepthTint` index 1 under water.

### 68.2 Camera and GE matrices in battle [CD]
- GE **view matrix = diag(1, -1, -1)**, no translation; the **world matrix carries the camera** (map: 16384 x camera rotation
  + camera translation; fighters: camera rotation + translation, bones do the rest). The GE projection is a standard
  perspective (`m[0]` 1.8104, `m[5]` 3.1528, `m[11]` -1): the eye is the view-space origin.
- `[[0x08A7E25C]+0x40]` (4x4, row vectors, world -> eye before the GE flip) is the real camera: its inverse translation
  Y = eye Y (checked against the map world matrix: -14.81 vs -14.78). Eye-space point -> world Y:
  `wy = dot(inv_col1, p_eye) + c` with `p_eye = vp * view^-1` (undo the flip first).
- World **Y points down** (fighters standing on the island ground: y 0 to -15). **The MAPD water level is stored with Y up**:
  `02_map_island` level -15 -> water surface at world y = +15 (fighters' feet at 0 are dry). Islas original: level -30.
- Water visuals on `02_map_island`: the static surface = blended triangles at the level drawn **before** the fighters with
  depth write (that write hid the other side: the original "two worlds" bug). A camera-attached blended mesh (texture
  `0x08DF3E20`, ~100 triangles, drawn after the fighters) is not the sea surface.

### 68.3 Animation event bits used by the port [CD]
Bit = `8 * trigger_byte + log2(flag)` of the animation addon's `event.triggers[0..7]` (64-bit event word at event `+0`, frame
at `+8`, events at anim `+0x94 + 16 i`, count `anim+1`; layer 0 track `entity+0xB60`, id `+0xB68`, layer 1 id `+0xC00`).
- 1 combo hit (`unk_2`), 12 VFX4, 13 VFX5, 33 rush damage, 45 pad vibration, 46 camera shake.
- Rush victim animations `skill_003/004/005_enemy_1..5` and `_assault` = ids **289-294, 323-328, 357-362**. VFX5 seen in
  324 (f22) and 326 (f31); **VFX4 never seen in them yet** (frame 0 of a new animation is read since entrega11). VFX4 seen
  in the attacker's animations 295 f23 (blast 2 charge), 318 f49, 320 f35, 321 f62. The user says the blur event lives in the
  victim's animations: [?] open. The rumble window (`rumble.inc`) skips frame 0 of a new animation. BT3: `EftFollow_UpdateLight` (eft_i.c) turns a radial `StgBlur` on/off by the technique's
  light on/off VFX bits (fade in 0.1/frame, alphas 32/64/128 centre/mid/edge).
- Hit events fire on whiffs too. A hit connected = a hit event (1 or 33) of a **human** fighter and a life loss
  (`combatant+0x1A34`) of the other team within 0.4 s, in any order [CD, 100% in a long test].
- Throw animations 148-157 and 390-394 (`throw_*`, `giant_throw_*`); blast blocks 261-294 / 295-328 / 329-362
  (34 each, the last 6 of each = rush victim); ki volley 412 (outside the blocks).
- Combatant `+0x1690` != 0 = CPU fighter (used to exclude the CPU partner) [C-1, behaves as expected].

## 69. Session 63: outline layers, battle depth mapping, shadow silhouette read (items 24, 26, 27) [CD] runtime logs

### 69.1 Outline layers in the display alpha [CD]
- The per-part stencil REPLACE of the fighter draw (65.1) leaves `layer = material + 15 x slot + 1` (remapped values)
  in the display alpha; the port collects the refs of the stencil test of every skinned draw per frame: **22 to 26
  distinct layers** in a 1v1, **0 shared** with stencil writes of scenery draws (log `borde: ... capas de luchadores
  N, compartidas con el escenario 0`). Scenery pixels still carry alpha values (texture alpha written with the stencil
  test off), so `alpha != 0` alone does not mean "fighter".
- When the opponent is far (beyond the distance where the game drops his outline) the map gets the same alpha values
  as some of his layers at other depths: a layer test needs that layer's depth range too [CD by the bug].
- Pass B of `0x0880A66C` (54.1) is recognisable in the stream: texture = the edge mask target read as **CLUT16, shift 5,
  mask 0xFF**, destination = the display buffer. The mask target is `0x11580000` 2048 wide fmt 0 at scale 4 (same
  address as the shadow target, different width).

### 69.2 Battle projection [CD]
- Least-squares fit of the fighters' GE screen z (0..65535) against `1/vz` (view space) gives exactly
  **`z = -5.0 - 337555 / vz`** in every battle frame of session 63 (several maps): one fixed battle projection.
  Linear depth from the depth buffer: `vz = 337555 / -(z + 5)`.

### 69.3 Shadow silhouette read [CD]
- The ground shadow samples the 4444 silhouette target `0x11580000` (64 native wide, 256 at scale 4) as a **256x256
  CLUT16 (fmt 6)** texture with a one-bit CLUT mask per fighter (mask 1, shift 0 seen for the first fighter), never as
  64x64 (log `sombra: silueta leida del destino 0x11580000, mascara 1, desplazamiento 0, textura 256x2048`).

## 70. Session 64: fighter texture binding, loading on the guest thread, materials (item 28, Fase necesaria) [C] static, [CD] confirmed in game

### 70.1 One texture per fighter model [C]
- In the model draw `0x0880CAF4` (65.1), the block `0x0880CFC4..0x0880D0C4` writes the texture state **once per model,
  before the parts loop** (`0x0880D20C`): texture object `t = [[s5 + 0x30] + 0x10]`; `[t + 0x54]` = texture address
  (low 24 bits into `TBP0` 0xA0, bits 24..27 into `TBW0` 0xA8 high bits), `[t + 0x58]` = CLUT address (`CBP` 0xB0 /
  `CBW` 0xB1), `([t + 0x28] >> 8) & 0xFF` = log2 of the size: when `1 << n == 0x80` the 128 variant (`CLOAD` 0xC4 2,
  `TBW` 0x80, `TPSM` 0xC3 4 = CLUT4, `TSIZE` 0xB8 0x0707), else the 256 variant (`CLOAD` 0x20, `TBW` 0x100, `TPSM` 5 =
  CLUT8, `TSIZE` 0x0808). The parts loop then only changes the stencil reference (outline layer) and `BASE/VADDR/PRIM`
  per group. **A per-material texture cannot come from the game's draw: the port substitutes per part** (handoff 13.14).

### 70.2 sceIoRead holds the guest scheduler [C on the port]
- The port's `io_read` (`core/boot/loading.inc`) builds or reads the whole container on the calling guest thread while
  it holds the scheduler baton (`core/threads.cpp` `give_turn/wait_turn`, one guest thread runs at a time): a slow host
  build inside `sceIoRead` freezes every guest thread, including the loading screen animation (1.9 s seen for two
  uncached character containers). On the PSP the reading thread blocks and the others run.

### 70.3 Materials of Goku Base and empty voice slots [CD logs]
- Goku Base pMdl in memory: 15 parts, material/flag per part `0/1 1/0 1/6 2/0 3/0 4/0 5/0 6/0 7/0 8/0 9/0 10/0 11/0 11/6
  12/0` (flag 6 = face part): materials 0..12, all drawn as distinct parts (tint test). Second model of that battle: 7
  parts `0/0 1/0 1/6 2/0 3/0 4/0 5/0`.
- Voice `.unk` entries of the manifest with size below one frame (152 bytes) are the game's own empty slots: 1122 on his
  assets, the most common size is **0**. The port serves them as zeros; a mod WAV without samples turns any voice into
  such a slot.

## 71. Session 65: extra faces, bone matrices, move lists, BT3 P file (items 29, 29.2, G 61) [C] static, [CD] confirmed in game

### 71.1 Extra faces in the fighter draw [C, used CD]
- `0x0880CAF4(ent, list)` calls `0x089B40F4(ent)` at `0x0880CBC0`: `ctrl = [ent + 0x16A8]`; when `ctrl` and
  `0x089B35B4(ent + 0x14, [ctrl + 0x1C])` (`[ent + 0x14 + 0x40 + 4 (k - 1)] != 0`) it returns `[ctrl + 0x1C] - 1`, else -1.
  **`[ctrl + 0x1C]` = shown face + 1 (0 = the model's own face)**; face model pointers at `[ent + 0x54 + 4 i]`
  (`ent + 0x14 + 0x40`), i = 0..7 = pak entries 3..10 (1..3 = talk 1..3 in BT3). Result stored at `sp+0x58`.
- With a face shown, the first parts loop (`0x0880D18C`) draws that face model (`[ent + 0x54 + 4 face] + 0x5C/0x60`), and
  the second loop skips the model's face parts (`0x0880D7BC`: `bgezl` on `sp+0x58`). TTT reads the talk faces but never
  selects them by itself; the port drives them from the voice audio (handoff 14.3).
- Bone matrices per fighter: `[[ent + 0x16B0] + 4 [ent + 0x16B4] + 0xC]`, **128 bytes per bone id** (two 4x4; the first
  4x3 rows are the bone's own matrix, emitted as `BONEMTXDATA` by `0x0880CAF4`). Writing bone `0x31` there for one draw
  and restoring it right after turns the mouth bone without touching game state (port lip sync, bone mode).
- The fighter header `[ent + 0x14]` is the relocated pMdl (65.2). `ent + 0xB10` flags, `ent + 0xA60` draw flags.

### 71.2 pMdF (extra face model) [CD on Dabura 008_face_6]
- Same layout as pMdl (65.2, 66.x) with magic `pMdF`: version 6, the full bone table of the character (same bone
  records), its own material table (1 entry: the material of the model's face) and **one part** (material = face
  material, flag 6, bone 0x30 groups, VTYPE as the model). Bounding values at `+0x18` are the face's own.

### 71.3 Move list records `1_p/043_move_list_name.dat` [C, CD]
- 32-byte records, ended by a record whose first word is `-1`: `+0` category (0 specials, 1 rush/heavy techniques,
  2 characteristic and combos, 3 transformations and fusions), `+4` name text id, `+8` command text id, `+0xC` variant
  (1/2 seen on the two "Otro ataque" rows; it selects the subtitle), `+0x10` and `+0x14` small values (costs: Kamehameha 3,
  Energy Bomb 5), `+0x18` flag (1 on unblockable/rush rows), `+0x1C` flag (1 on specials and transformations).
- Every text goes through **`0x0883EE74(id)`** (returns a UTF-16 string pointer): system txt1 ids 0..6209 (the system
  txt1 of each language starts at id 0, `[N]` = id N - 1), other txt1 from 10000 (`assets/txt1.txt`). **Free ids: 6210..9999
  and 24xxx..32767 minus used ones; the port uses 7000..9999 and 30000..32767** (handoff 14.5).
- Command strings are glyphs U+FF67.. (42.1) with plain ASCII `+`, `(`, `)`, `/` and a leading condition
  ("Durante ataque frenético, ｪ"). Specials never use the held-button glyphs (FF79/FF7A); combos do (`ｫｺ` = square,
  held triangle).
- Readers seen through the port: the battle pause skill guide and the port's charge list (handoff 6.3) both read the
  043 ids through `0x0883EE74`.

### 71.4 BT3 P file facts (PS2, `<name>_<n>p.pak`) [CD on Goku_0_4p]
- 252 LE entries, index then data at `0x400`. Entries (his list `tools/lists/bt3/bt3_char_p.txt`): 0 `000_hud.dbt` (2
  textures: HUD left/right portraits), 1 hurtbox (identical format to TTT), 2 `pmdl` model, 3..10 faces (3 damage, 4..6
  talk 1..3, 7..9 Cara_1..3, 10 unused), 11 main CTEX, 12 blink CTEX (1 texture, the eyes-closed face, same size as the
  face texture), 13..16 CTEX of faces 7..10, 17..27 params (17, 18, 19 differ from TTT; his converter rules, handoff 14.1),
  35 stand loop anm, 40..42 CMAn cameras (same `CMAn` v6 as TTT), 43..51 move list texts (43 jp, 44 us, 45 es, 46 uk,
  47 sp, 48 de, 49 fr, 50 it, 51 kr), 52..251 `LIPS` lip sync per voice (obsolete in the port).
- Faces are loose geometry groups after an 8-byte chain word (`0x6000xxxx`, 0), all on bone 0x30; their textures use
  the main CTEX (CBP = entry) except faces 7..10 with their own CTEX, mapped by TBP0 order (his addon rule).
- **Move list texts: the index points 8..16 bytes after the real start** (the UTF-16 BOM); the text runs from the BOM to
  its NUL. Format: `!F$<cat><title>` sections (0 specials, 1 rush, 2 characteristic, 3 combos), `!F*abc<name>` records
  (a = unblockable mark, b/c costs), `!F%0` condition, `!F%1` note, `!1#`/`!D#<PAD=...>` PS2 command, `!2#` Wii command,
  `!8#`/`!4#` other pads, `!F@` end. Names "0" are hidden rows. **Languages of one character can differ in records**
  (Goku: en/fr 50 rows, es 27 visible rows with other names and costs).
- PAD symbols: `Ｌ２ Ｒ２` = L/R of the PSP layout, `○ □ △ ×`, arrows `↑↓→←`, `♂` = hold (charge), `†上 †振縦` Wii.
- BT3 vertex V is stored in -1..0 and wraps: **V on the PSP = 1 + v** (`-v` mirrors every texture).
- Port-only field: pMdl/pMdF built by the port from BT3 carry `0x8000 | texture key` (u16) at part record `+0x10`; the game
  never reads it (parts loop reads `+0`, `+4`, `+0xC` only); the outline material at `+0` stays at most 14.

## 72. Session 66: animation reader, effect containers TTT vs BT3 (item 29) [C] static, [CD] confirmed in game

### 72.1 How 2_anims entries are read [C], used by the port since session 66 [CD]
- `0x089B0278(obj, a1, i, a3)`: animation `i` of a fighter. For `i < 0x19E` (414) it takes the pointer at
  `obj + 0x14 + 0xAC + 4i` and calls **`0x089C6BB8(src, dest_or_0, out_size_ptr)`**; for `i >= 0x19E` it returns the
  pointer itself and sets `*a3 = 1` (data used in place, not decompressed).
- `0x089C6BB8` (only caller `0x089B02C4`): `size = wsbw([src])` (**big-endian size**), stores it to `*out_size_ptr` when
  given, allocates `size` bytes with `0x089BFD60(size, 0x40, 0, 2)` when `dest == 0`, then
  `0x08A62C44(dest, size, src + 8, 0)`; the result **must equal `size`** or the buffer is freed (`0x089BFDB0`) and 0
  returned. So a 2_anims entry is `{BE size, BE compressed size, zlib stream}` = `.tanm`; the second word is not read.
- `0x08A62C44` = zlib wrapper (sceZlibDecompress-like): header byte 0 low nibble must be 8 (deflate), FDICT bit clear,
  then `0x08A57540` (the hand-written inflate of 10.5) and the Adler-32 read back (not checked with `a3 = 0`).
  `0x08A629B4` = gzip twin (checks `1F 8B 08`), only caller `0x08831284`.
- The animation data inside (ANM) is identical in BT3 and TTT; BT3 `.canm` = `{LE size, LE BPE size, BPE}` (byte pair
  encoding, his `anim_converter.py`). The port serves BT3 animations re-compressed as zlib (handoff 14.8). `.anm`
  (uncompressed) appears only in `1_p` (supports, demos) and is read raw.

### 72.2 Effect containers (character `3_effects`) TTT vs BT3 [CD] (byte comparison, Goku)
- TTT `3_effects`: `00..04_skill_00N.pak` (VFX), `05_effect_common.pak` (11 entries: `00_common_param.dat` 64 B,
  `01_charge_aura 02_kidan 03_charge_kidan 04_unused 05_ki_wave 06_energy_wave` VFX, `07_skill_cameras` (pak of 4 CMAn
  `.cma`), `08_jetpack 09_unused 10_absorb`), `06_patch_param.dat` (Goku: 704 B, 58 non-zero; its use is unknown).
- BT3 `<name>_eff.pak`: the same first 6 entries, little-endian index (`count 6`). **Every non-texture file of a VFX is
  byte-identical** between the games (main.dat, shapes `V000`, shaders, anim.dat, cameras); only the pak index endianness
  (TTT big-endian, BT3 little-endian; parts aligned to 64 in both) and the textures differ.
- VFX pak layout (his VFX tool naming): skill paks `00` model pak (pMdl/DBES) or empty, `01` skill.cma, `02` ground.dat,
  `03` main.dat (header byte 4 = number of particle types, 0x20 per type, 0x40 per particle), then files; particle paks
  (effect_common) start with main.dat at `00`.
- Textures: TTT `.atex` (CLUT8 format 9, swizzled, palette alpha **0..0x80**) at **half** the BT3 size; BT3 `.dbt` (CTEX,
  psm 19 CLUT8 / 20 CLUT4, alpha 0..0x80 too: a BT3 palette can be copied as is). Same orientation (no flip). TTT's
  effect ATEX headers differ from `construir_atex` only in unread fields (`+0x10` = pixel bytes / 64, header `+8/+0xC` =
  sums, `+0x2A` = 2), consistent with 22.2.
- Unused VFX: TTT = a pak of **one empty entry** (BE `00000001 00000040 00000040`, 64 B); BT3 = 0 bytes.

### 72.3 Other facts used in session 66 [CD]
- Fighter world position `entity +0x950/954/958` per tick: a rush flight moves 0.33..0.57 of the distance to the rival
  per tick; a still pose 0.000..0.001 (dash blur gate). The slot table `0x08B61178` (4 entities) and the animation id at
  `entity +0xB68` (minus `rumble_shift`, 6 in his build) as in 68.3.
- An animation id slot means different things per character: BT3 Goku's attack 3 (a blast that starts a rush) holds a
  still pose at the id TTT Goku uses for the rush flight (346).

## 73. Session 67: roster expansion facts (item 29.3) [C] static, [CD] confirmed in game

### 73.1 Numbering and tables [CD]
- Menu number 0x00..0xA6 (0x46 Random, 0x47..0x4B reserved markers), system id = BT3 id 0..160, asset group k 0..160
  (70 originals; group of an original = its index in the vanilla system id list, see handoff 15.1).
- `roster_tab` 0x08A73F60: 48 blocks of 24 bytes (6 words: menu numbers of the cell, base first, 0xFF ends); `id_tab`
  0x08A73EA0: 48 words (cell id per position); `grid_tab` 0x08A743E0: 161 bytes, system id -> menu number (0xFF none);
  `sysid_tab` 0x08A70588: 80 words, menu number -> system id; `asset_group_tab` 0x08A69720: 161 bytes, system id -> group;
  `sfx_tab` 0x08A7F38E: 161 halves (PACKFILE index of the group's sfx entry); name tables A 0x08A70E90 and B 0x08A72100:
  70 words (text ids per group); `voice_line_tab` 0x08A7941C: 70 x 126 bytes; `voice_base_tab` 0x08A7B690: 70 halves.
- Readers replaced by the port (`[after]` sites, handoff 15.2): tables at `0x08A0660C 0x08A069A8 0x08A08504 0x08A08840
  0x08A0889C` (tab) and `0x08A067A4 0x08A069A4 0x08A084C0 0x08A08500 0x08A08898` (id_tab); cell count limits `0x08A069D4
  0x08A08524 0x08A08878 0x08A088C0 0x08A084D4 0x08A09618 0x08A09624 0x08A096F0 0x08A0973C`; wraps `0x08A0959C 0x08A09714
  0x08A09760` / `0x08A095A4 0x08A09718 0x08A09764`; page `0x08A096EC`; slider step `0x089F9314` (float 1/(rows-6));
  Random cell index `0x08A0690C 0x08A08980 0x08A0916C 0x08A0936C 0x08A094A8 0x08A09554 0x08A09610 0x08A097A0 0x08A09828`
  and overlay `ori 0x63` sites `0x08A82A6C 0x08A82AE0 0x08A831D8 0x08A8F394 0x08A91088 0x08AA45BC 0x08AA48BC 0x08A8DD68
  0x08A8E4D0 0x08A8E550 0x08AA930C 0x08AB77A4 0x08AB7824`; CPU pick `0x08A08720`; validity `0x08A33384 0x08A33654
  0x08A0874C 0x089CEE60 0x089FA294 0x089FA768 0x089F7718 0x089F7C60 0x089F8508 0x089FBBBC 0x08A0314C 0x08A3E398 0x08A0662C
  0x088573A8 0x08857464`; availability `0x08A06698 0x08A06700` (v0); reserved-marker loops `0x089F9B6C 0x089FB2AC
  0x089FF6F0` (s1/s4), `0x08A01AD8` (s0/s1), `0x08A0294C` (s0/s2); table bases sysid `0x089C60D8`, names `0x089D3664`
  (A) `0x089E68AC` (B), voices `0x088531A4` (line) `0x088531C4` (base).
- Grid draw `0x089FA314`: a1 = locked-frame flag for the position's number s0; an empty position (0xFF) must get 0.
- Unlock bitmap: `[0x08A7F708] + 0x184`, bit per menu number.

### 73.2 Select-screen classes [C] (sized by `patch_roster.py`, his patch_select/patch_sala)
- Classes in the main image: pantalla `0x089F706C..0x089F8FA0`, grilla `0x089F8FA0..0x089FA978`, caja
  `0x089FA978..0x089FC124`, forma, sala; per-number arrays sized `4*n` with n = 0xA7; constructors called from overlays
  24_18 32_20 48_30 56_38 65_41 with the size in an `ori a0` before the `jal`. Extra limit sites `0x089C60F8 0x089C619C`
  (0xF), `0x0886FEF4` (0x4D), `0x089CEE90 0x0885745C` (0x46).

### 73.3 PACKFILE index and character entries [CD]
- Index buffer 0x08AF3240, 0x38000 bytes; index read sites: LBN `0x0882FBE8`, sectors `0x0882FBF8 0x0882FC94`, count
  `0x0882FBFC`, buffer `0x0882FB84 0x08830074 0x088301C0 0x08830298 0x08830B8C 0x08831010 0x08831448 0x088315D4 0x0883177C
  0x08831CC4`, header `0x0882FCE8`. Entry: +0 sector ^ 0x4B636150, +4 size ^ i, +8 alt ^ 0xAAAAAAAA, +C tail; **the
  reader at `0x088301D8` treats only the vanilla "none" alt (0xE1C9CBFA after xor) as none**: 0xFFFFFFFF leads to a
  `memset 0x08ECED00 + 0xAAAAB000` crash at battle start.
- Model entries 1427 + 5k + colour (k = group, colour 1..4, +5 = sfx; `0x089C6CE4 0x089C6D80`, inverse `0x089C6DC0`),
  voices 4441 + 126k + line (`0x08852C28 0x08852C98`, inverse `0x0885312C`, sub `0x08853188`, flag `0x08853220`).

### 73.4 AGS layout [CD] (361 of 363 files)
- 0x20 header; per state a 128-byte header; per state the element heads (64 B each) first, then bodies: 32 B,
  [anim: 64 B counts + 32 B x sum], ref block 48 B (tag 0x10524847 "RHG", texture id, packed w/h, clip flag at +0x1C),
  [clip header 48 B with count at +4, 32 B per clip point, 32 B per frame]. Pools: info 32 B per row; pool0 8 B per entry
  aligned 16; pool1 8 B; pool2 16 B aligned 16; colour 16 B; names; aligned 16; file padded to 64.
- Character select per-number descriptors (state index = menu number): 015 mid, 017 small, 025 names, 029/031 form
  labels; they must all have the same state count.

### 73.5 Big render pair loader [C]
- `0x088404D8(mgr 0x08B48200, pak, ags, rhg)` -> `0x088403F0`: offsets `wsbw([pak + 4*code]) & ~3` (BE, 1-based entries,
  whole pak in memory), finds a free slot in `mgr+4..` (512), allocates 28 B and calls `0x088412F4(obj, ags_ptr, rhg_ptr)`;
  returns `[obj+0]`, a serial from the counter at `0x08A78F80` (not a slot index). Callers: select `ra 0x089F8D08`
  (AGS 41+n, RHG 184+n), room `ra 0x08A01AD0` (AGS 112+n, RHG 184+n); s0 = menu number.

## 74. Session 68: roster editor facts (item 29.3 stage 2) [C] static, [CD] confirmed in game

### 74.1 Asset group k [CD]
- `asset_group_tab` 0x08A69720 (BT3 id -> group k) is **not** the order of the 70 original BT3 ids by menu number
  (`sysid_tab`): 31 of 70 differ (39->24, 40->25, 41->26, 42->27, 44->22, 45->23, 46->29, 47->30, 49->31, 50->32, 52->34,
  56->28, 82->40, 83->41, 84->42, 85->39, 88->47, 90->45, 99->69, 100->53, 101->54, 102->55, 103->56, 104->57,
  109->58, 111->63, 112->64, 114->65, 116->66,
  117->67, 133->68). Everything per group (name tables A/B, PACKFILE model entry `1427 + 5k`, voices `4441 + 126k`, SFX) must
  use this table; the port keeps it as `roster::GROUP[161]` (`group_vanilla`, `sys_of_group`). Proven: the names of the
  editor were crossed (Trunks, Androids, Cui/Zarbon/Dodoria...) until the table was used.
- Name text id of group k: `[0x08A70E90 + 4k]` (select) = `[0x08A72100 + 4k]` (battle bar); the text is system txt1 id
  (`[N]` = id N - 1) of `Packfile/Main/system_<en|es|fr>/2_general/003_system.txt1` (6210 strings per language).

### 74.2 char_select paks [CD]
- `char_select{,_en,_es}.pak`: 255 entries: 1..40 interface, 41..111 select AGS (41 + menu number), 112..183 room AGS
  (112 + n; 183 extra), 184..253 big render RHG (184 + n), 254 Random RHG, 255 render_unknown. The pair loader takes any
  index (no 255 limit): new characters append AGS (copy of 041), room AGS (copy of 112) and RHG after 255 and work.

### 74.3 Character pak 1_p HUD entries [CD]
- `044_hud_1.ags` and `046_hud_2.ags` (1920 bytes) are byte-identical in Goku and Kid Gohan: the HUD layout, not
  character data. `048_hud_clash.ags` (640 bytes) differs by the clash portrait shape (Goku: 4 clip points, texture
  128x64; Kid Gohan: 6 points, 256x64). Portrait RHG sizes: 045/047 64x32, 049 128x64 (Goku) or 256x64 (Kid Gohan).

### 74.4 BT3 P move list texts (PS2, `<name>_<n>p.pak`, entries 43..51) [CD on Goku_0/1/2]
- The index of entries 43..51 is not reliable: a text can start 28..40 bytes after or before the indexed offset, spill
  into the next entry, or be missing (Goku_1 has nothing at 46/47). Every UTF-16 BOM (`FF FE`) between entry 43 and 52
  starts one text; a BOM inside the first chars of a text marks a cut copy (skip it).
- Language by the first category label (`!F$0<label>`): `必殺技` jp, `Special Attack` en (us and uk, same), `Ataque
  especial` es (complete), `Spezialangriff` de, `Attaque spéciale` fr, `Attacco Speciale` it, `필살기` kr, and an
  unlabeled `!F$00` list in Spanish that is partial (Goku_0 27 of 50, Goku_1 13 of 52, Goku_2 32 of 56); Goku_1 has only
  the partial Spanish one.
- Some files add a condition id after the line kind: `!F&086*002...`, `!1&086#<PAD=...>` (Goku_1 specials and
  transformation, 162 lines); with the `&NNN` removed they are ordinary records.
- Goku_1's English list names its specials in Spanish ("Denme su energia!"): as stored in the file.

### 74.5 What a BT3 colour lacks against a TTT 1_p (497-entry character pak)
- BT3 opened layout gives 1_p 000..042 (+ 043 move list as TTT); TTT also needs `000_hud.atex`, `011_textures.atex`,
  `012_face_blink.atex` (BT3 has `.dbt` folders, not entries), `013..016_unused.dat`, HUD `044..049`. 2_anims (440 canm on
  the TTT names) and 3_effects (00..06) are complete. The port adapts them (handoff 15.6): textures from the `.dbt`
  PNG folders, 013..016 empty, portraits 64x32/64x32/128x64 with the BT3 image, the three AGS read from the game files.

## 75. Session 69: colour count, select labels, VFX model paks [C] static, [CD] confirmed in game

### 75.1 Colour count per character [CD]
- `Main/system_<lang>/2_general/037_color_count.dat` (flat system pak, entry 37 of the template `system.txt`): 4-byte
  header (0) then **161 records of 60 bytes indexed by BT3 id**; the colour count is the byte at record `+6` (u16, high byte
  0), file offset `4 + 60 * id + 6` (Goku id 3 = `0xBE`, Broly id 133 = `0x1F36`, as his old `EditorColores.pyw`). His ISO
  sets 4 for every id. The select menu shows exactly that many colours. The port patches it in the served container
  (handoff 15.10); the game reads nothing else for the count (proven: menu followed the patched values).
- Original game counts (his list, BT3 ids): Goku family 3/4/5/6 and Kid Gohan 13 = 3; Saibaiman 79, Freezer soldier 99, Cell
  Jr 109 = 4; every other original = 2.

### 75.2 Names on the life bars [CD]
- The bar name virtual `0x089E6604` path (64.1) reads the name text id from the **name table B** by group: with the roster
  active the port must read the relocated table (`ro.name_b`, 161 groups), not `0x08A72100` (70 entries): reading the
  original showed no name for new characters.

### 75.3 Select screen labels (char_select pak `1_interface`) [CD]
- 025 `char_names.ags` + RHG (`Shared/Menus/char_select/char_names_<lang>.rhg`, multi-texture folder), 029
  `char_forms_right.ags` + **030 `char_forms_right.rhg.png`**, 031 `char_forms_left.ags` + **032 `char_forms_left.rhg.png`**:
  the form label RHGs are **one 256x256 texture each** (loose `.rhg.png`, palette PNG; rows "Super Saiyan", "Super Saiyan
  2", "Super Saiyan 3", gap, "Post-Transformation", "1st Form" ... "Legendary Super Saiyan", ~14 px per row; free space at the
  right of each row and at the bottom). States: 75 (names), 72 (forms); **state index = menu number**; off states (no
  label) exist in the form AGS (element ref texture -1).
- A label element: ref `+4` texture id, `+8` w | h << 16 (declared texture size), clip points index **pool0** (8-byte xy
  pairs after the info pool, count at state header `+20`); the element body `+0` is its info pool index; info entry `+4` =
  **center (pivot) index in pool0, in the same texture units as the clip**. Moving a clip without moving the center by the
  same delta shifts the drawn label by that delta (seen: imported form label one row lower in select and room).
  **Pool values are shared/deduplicated** (MENU_EDITOR writer): never rewrite a pool entry in place, append new ones and
  raise the count (header `+20`); blocks are position independent (sizes only), states start 16-aligned.
- His `transforms.py` (MENU_EDITOR) is the reference: `_retarget` = clip to the cell and `center += (x - old_x, y - old_y)`.

### 75.4 VFX model pak, TTT vs BT3 [CD]
- Entry 0 of a skill VFX pak = a model pak = a P-style pak whose only used entries are **002 model and 011 textures**
  (his words, matches both games). BT3: LE pak of 252 entries, 002 `pmdl` (BT3 block chain, lowercase magic), 011 CTEX with
  the main CLUT4 image plus a 16x16 CT32 shading image. TTT (his `02_skill_003` pair): BE pak of **250** entries, 002 `pMdl`
  v6 with **u8 UV (byte/128, range 0..2, the model UV scale 0.5 as fighters), s16 positions scaled by header `+0x40..0x48`,
  u8 weights** (VTYPE `0x4301`), 011 ATEX with **one CLUT8 256x256 texture** (66688 bytes). The TTT texture is a different,
  redrawn image (not a conversion of BT3's).
- The game binds texture 0 of 011 to the model and **draws model textures only as CLUT8**: a CLUT4 ATEX there shows
  garbage. The port's float pMdl (VTYPE GE floats) is accepted by the game in a VFX model.

## 76. Session 70: new maps in the port, map select assets [C] static, [CD] confirmed in game

### 76.1 The toolkit's stage patch mapped to the port [CD]
Every site of section 8 is intact in the port's `EBOOT.OLD`. In the port the counts are answered at run time (`[after]`
sites, `core/hooks/stages.inc`) instead of patched immediates: Random index N (`0x08A04808 0x08A04A08 0x08A053DC
0x08A07300 0x08A0752C 0x08A07108`), draw N-1 (`0x08A04A10`), cells N+1 (`slti` at `0x08A048C0 0x08A04170 0x08A05164
0x08A053F4 0x08A05930 0x08A0753C`), prefetch `< N` (`0x08A07118`). The availability check `sub_08A07170(flag, idx)`
(`0x08A0717C sltiu s1, a1, 0xa`, then the bitmap at `[0x08A7F708]+0x21A4` or, with flag, the network object's `+0xC`
word, both by `sllv 1 << idx`) is wrapped instead: indices >= 10 would alias bits mod 32. Story and new-game sites keep 10.

### 76.2 Per-map states and the `$s6` double use [CD]
`0x08A05054 addiu s4, s2, 6` (thumbnail), `0x08A0505C addiu s6, s2, 1` (name), `0x08A05098 addiu a2, s2, 5` (big):
an `[after]` on each maps the logical index. In the delay slots of `jal 0x08837A0C` (the frame counter accessor, not a
state setter): `0x08A041BC 0x08A043DC addiu s4, s4, 5` (big), `0x08A042CC addiu s4, s4, 1` and `0x08A044E8 addiu s3, a0,
1` (name); the input is result - imm. `0x08A05160 move s2, s6` recovers the next index: s6 1..10 -> s6, 11 (Random's name
state) -> N+1, >= 12 -> s6-1. After the state number the code walks the holder's state list (`+4` entries of 8 bytes,
count `+0xC`, key = state number, value = state object, time at `+0x2C` reset to 0): new states are found there (proven by
a diagnostic, informe3 of session 70).

### 76.3 Object tail, constructor and destructor [CD]
Constructor `0x08A03C0C`: vtables at `+0x40/+0x44`, four `-1` words at `0x74`, then zeroes the 38 words `0x84..0x118`
(loop at `0x08A03C74`); the three arrays (`0x8C`, `0xC0`, `0xEC`) are inside that range. Destructor `0x08A03C9C`: for each
of the 38 words, non-zero -> `0x089D248C(elem, 3)` and zero. With the arrays moved to the tail (`0x13C + 4*127*k`, 27
accesses in `0x08A03A00..0x08A05E24`, none in the `sala` range `..0x08A03C0C`) the port wraps both to clear and free the
tail. Allocation `ori a0, 0x13C` before `jal 0x08A03C0C` in 24_18 (`0x08A82904`), 48_30 (`0x08A8E35C`), 56_38 (`0x08AB47DC`,
the `ori` is further back than 16 bytes).

### 76.4 Battle: the map getter [CD]
`sub_08858764` is a 4-instruction leaf (`lw v0, 0x2C(B_08B48A20)`), called from 63 sites. The 50 tournament-idiom
callers (`slti 0xb` and `slti 0xa` within 15 instructions after the jal; ra list in `stages.inc` `ST_TOUR_RA`) and the two
BT3 switches (`jal` at `0x0887BF94`, `0x089149A4`) are told apart by `ra` in a wrapper (the port calls leaves as functions,
so a wrapper on a leaf works).

### 76.5 Overlays as found in his `game/overlays` [C]
His overlays already carry the toolkit's 36-map patch: 24_18 `0x08A81B88 ori a1, zero, 0x24` / `0x08A81BAC ori a0, zero,
0x23`, 48_30 `0x08A81934/0x08A81954` the same, 56_38 `0x08AB9FA0/0x08AB9FA8 ori a0, zero, 0x24`, `0x08AB9FB8 0x23`; select
object allocated `0x2F8` (= `0x13C + 12*37`). The main EBOOT was vanilla for stages. Other overlays have different code at
those addresses (checked: only these three match `ori` from zero into a0/a1 with imm >= 9).

### 76.6 Map select assets (his opened assets) [CD]
- `map_renders_big.ags` (16 states): 0..4 layout (`00_open 01_normal 02_change 03_close 04_return`), 5..15
  `40_stage_thumb_L_01..11` one element each, RHG texture i, **no clip points**, ref size 300x152 (the PNGs are 300x152,
  not 480x272 as section 8.1 says).
- `map_selector_bg.ags` (18): 0..3 layout, 4..5 tabs, 6..16 `40_stage_thumb_s_01..11` clipped from texture 10 (128x256
  atlas, 64x44 cells, two columns; Random state 16 has two elements), 17 `_off`.
- `map_names_bg.ags` (12): state 0 `40_stage_name00` = the bar (10 elements of texture 0, 128x40, static: no animation,
  no per-map width table in the EBOOT or overlays, searched), states 1..11 = [AGS ref to state 0 at (151,156) centre
  (151,16), RHG texture 1 clipped 256x22 rows, element at (22,142)]; the names atlas is 256x256 with 11 rows of 22, text
  right aligned ending at x 254 (widest: es "Estadio de Juegos de Celula" from x 37).
- States 1..11 differ only in pool values (clip y and centre y). **The first clip corner of the template is
  (0.000106812, 0), not 0**: any code that classifies corners must compare against the clip centre, not the exact
  minimum (the port's `ags::remap` did and skewed the quad, 11.27 of the handoff).
- The three AGS are shared by every language (Shared root); only `08_map_names_bg.rhg/02.png` differs per language
  (`map_select.pak` = fr, `_en`, `_es`); `01.png` is a link.
- Map paks: 26 entries (`01_stage.bma7 02_data.mapd 03..05 intro .cma ... 26_combat_zones.bmp`), SFX paks 2 entries
  (`1_sfx.vagp` (11 wavs) `2_index.pphd`). A pak's first big-endian word is its entry count (character paks `0x1F1` =
  497).

## 77. Session 71: costume break (damaged variant) leftovers, change queue, throw block, change loader [C] static, [CD] confirmed in game

BT3 reference (decomp `z3xox/Tenkaichi3Decomp`, cloned in /home/claude/decomp in session 71): the damaged costume is
**variant 1** of a character (file `0x590 + chara*10 + costume + 4`); BT3 reloads the whole character through its change
queue (`btl_char_ctl_b.c`), the battle frozen while the files load (`timeStop`). Triggers (all copied in the port, 77.5):
(1) a blast record of a technique with **attribute `0x80000`** (flags word 2, `BtlSuper_GetFlags`), not a throw
(`BtlSuper_IsThrow`: any react byte `== 0x22`), victim with variant 0 -> held flag 0xAB -> **action 0x104** (motion 0x172,
camera cut `0x21 + player`), whose phase 0 does `work |= 1; BtlAct_SetFormCurrent` when variant 0 and frame 1 requests
the reload (`btl_scene.c` `BtlScene_CheckStageChange` hit 2, `btl_char_api.c` `BtlCharApi_CanTechniqueFinish`);
(2) throws: `BtlColl_StartThrow` sets `thr.unk4C` (0x80000, victim) / `thr.unk48` (0x2000, attacker), the rush sequence
reloads at step `thr.unk1C` / the last step (`btl_act_f.c` 0x12D.. handler); (3) beam technique with 0x2000 reloads the
user at frame 1; (4) loser of a beam struggle -> action 0x104. Life only matters for the stage destruction rule (hit 1:
rule word, def flag 0x200000, target below half HP), which has priority. Transformations copy the variant
(`btl_act_j.c`; a per-form param bit can clear it). Gauge variant = gauge `+0x20` (member word `+0x60`).

### 77.1 Technique table and classes in TTT [C, values CD]
- Same struct as BT3 `BtlSuperData` at **character object `[0x08B61178 + 4 slot] + 0x92C`** (slots 2..4, arrays by
  slot - 2): `+0x0` flagsA[3], **`+0xC` flags[3]**, `+0x18` id[3], `+0x93` shots, `+0x141/0x144/0x147/0x14A` react bytes,
  `+0x19C` ki. Raw file = `1_p/023_blast_param.dat` (640 bytes, identical format in BT3 and TTT, LE). Skills: `+0x930`.
- Getters: `0x089A1F88` flagsA, **`0x089A1FB8` flags (73 callers, none tests 0x80000)**, `0x089A1FE8` id. A combatant
  (`+0x2C` = slot) is passed in a0.
- **Class of an action: `0x08948C40(?, action)`** (`0x08948CB8(comb)` uses `+0x984`): `0x114` -> 4; `0x10C..0x111` ->
  skills 0/1; **`0x115..0x14A` -> `(a - 0x115) % 3 + 2`**; else -1. TTT super actions = BT3 + 0xF (BT3 0x104 = TTT 0x113).
- Goku Base data: flags `0x00040014` (Kamehameha, action 0x11E), `0x00418000` (0x12E), **`0x000C0000` (ultimate,
  actions 0x114/0x117)**. Rush ultimates of other characters run as action 0x13E with 0x80000 (react 0x22).

### 77.2 What TTT stripped [C, CD]
- **`0x0898EFB4` = BtlCharApi_CanTechniqueFinish: a stub `jr ra; move v0, zero`.** Its caller `0x0887CAB8` (BT3
  BtlScene_CheckStageChange; gates `0x088585E4`, `[0x08A7BBE0]`, mode 5..8, time, `0x08904EBC`) never reached it in
  normal battles (port test: no call); `0x0898EE4C` = IsTargetBelowHalfHp (combatant with `+0xC != 0 && +0x2C == id`).
- Held flag of the finisher = byte **`+0xEA3`** (mirror `+0x1045`, stamp `+0x152B`, save `+0x11E7`); set only by
  `0x0887CDF0`; checked in the transition checker `0x0894A614` (`0x0894A9F4`: clear and `+0x988 = 0x113`). Other
  requests of 0x113: `0x08972700` (struggle loser), `0x0897A94C`, `0x088C60E8`.
- **Action 0x113 = `0x08972760`** (BT3 0x104 ClashLost): phase 0 plays 0x172, cut `0x21 + [comb+4]`, and **clears**
  `work +0x400` bit 1 (BT3 sets it with SetFormCurrent when variant 0); phase 1, `+0x9A0` (action frame) == 1 and bit 1:
  SavePlacement `0x08935F08`, RequestChara `0x08933D80`; then IsLoadedFor `0x08933E90` -> anim `0x08915ACC(0x172)`,
  SetReady `0x08933EC4`; then `0x08915DB4`, `0x08915E30`, SetDone `0x08933EF4`.
- **`0x0891DF68` = BtlColl_StartThrow(atk a0, def a1, slot a2, technique flags a3)**, v0 = 1 when started; throw block
  at fighter `+0xBC0` (`+0xBC0` tech, `+0xBC4/+0xBC8` sides, `+0xBCC` slot, `+0xBD0` steps, `+0xBD8` unk18, `+0xBDC`
  unk1C, `+0xBE0..+0xBEC`), **bytes `+0xBF6` (BT3 unk48) and `+0xBF7` (BT3 unk4C) always written 0** (`0x0891E250`) and
  copied to the victim (`0x0891E364`). The rush handler `0x08977544` keeps BT3's reload steps reading them
  (`0x08977B34`: `+0xBF7` and `+0xBDC == level` -> SetFormCurrent `0x08949998` + RequestChara, IsLoadedFor `[+0xBC8]`,
  SetReady, SetDone). Second writer `0x08923E98` (same zeroes).
- The beam handler `0x08972FCC` still reloads the user on 0x2000 (`0x08973224` SetFormCurrent).

### 77.3 Change queue and form [C, CD]
- Queue = **`[0x08A7DBC8] + 0x198`**: 16 requests of 0x24 bytes (`+0` player, `+4` kind, `+8` chara, `+0xC` costume,
  **`+0x10` variant (byte)**, `+0x14/+0x18/+0x1C`), `+0x240` cur, `+0x244/+0x248` write/read (`& 0xF`), `+0x24C` state
  (BT3 states 0..5), `+0x250` loaded, `+0x253` time stop. Functions: Reset `0x08933CC8`, Update `0x08933CF4` (from
  `0x08912190`), Alloc `0x08933BF8`, RequestChara `0x08933D80(player, chara, costume, variant, t0, t1, t2)`,
  RequestObject `0x08933DE4`, SetTaken `0x08933E40`, SetLoaded `0x08933E64`, IsLoadedFor `0x08933E90`, SetReady
  `0x08933EC4`, SetDone `0x08933EF4`; getter of the current request `0x08997CC0` (out pointers, variant to `*a2`).
- Fighter form: `+0x16EC` chara, `+0x16F0` costume, **`+0x16FC` variant byte**, `+0x1700..+0x1708`. **SetFormCurrent
  `0x08949998`** = current member (`[+0x9D0] + 0xA8 [+8]`: `+0xC` chara, `+0x10` costume) with variant 1. `0x089493E8`
  fills the form from the clash data. Swap `0x0890FBD0` (from `0x08910574`) copies chara/costume to the member and
  **the variant to gauge byte `+0x24` = combatant `+0x1A58`** (the damaged state; transformations keep it).
- Member table: combatant `+0x9D0`, stride 0xA8 (`+0xC` chara, `+0x10` colour).

### 77.4 Change loader and model index [C, CD]
- `0x08854414` builds a load job per request (job `+0x18` chara, `+0x28` costume, **`+0x2C` variant**, `+0x2D`), job
  handler **`0x088553F0`**: `0x089C6CA0(chara, costume)` at **`0x08855440` (ra `0x08855448`, job in s0)** gives the
  PACKFILE index (`group*5 + colour + 0x593`, 0-based entry = `disc_pk[index]`; `0x089C6C88` for chara >= 0xA1);
  **the variant is never used** -> TTT reloads the same pak. `0x08852854(index, buffer, size)` reads through
  `0x0882FFA4`; staging struct `[0x08A7F280] + 8` (`+0xC` buffer and `+0x3C` size 1 MB at battle start `0x08856054`;
  a 1.3 MB pak loads fine, not a limit). Object job: `0x088542F4`/`0x088550F8`. Index -> character id `0x089C6DB4`
  (`(index - 0x593) / 5` and table), used by `0x089AE04C` (model object `+8`). Battle start member models:
  `0x08855D4C` -> `0x089AE388(slot, chara, costume, flag)`.
- After a reload the fighter's model moves (`0x093B48C0` -> `0x09FB4980` seen); pMdl header `+8` = bone count
  (0x41 TTT Goku, 0x4A BT3 damaged Goku), `+0x5C` parts.
- BT3 damaged P vs normal (Goku_0_1p vs _1p_dmg): entries 2..7, 11..13 differ (44..51 move texts too); hurtbox, params,
  HUD, cameras identical; the damaged model has 74 blocks (extra cloth bones 0x47..0x4B) vs 69, same rest positions for
  shared ids. Reloading through the change queue rebuilds the skeleton: the full damaged model works [CD].

## 78. Session 72: throws and the finisher rule, gauge, volumes and the Options audio page, Japanese PACKFILE [C] static, [CD] confirmed in game

### 78.1 Rush reload steps (`0x08977544`, step code `0x08977B34..0x08977E6C`) [C, CD]
- Same as BT3 `btl_act_f.c` (decomp lines ~2252..2330): both fighters run the handler; `work +0x400` bit 1 = attacker.
  Victim path (`+0xBF7` and `+0xBDC == level`): step 0, victim only, on the step's first animation frame
  (`0x089162CC` = BtlAnim_IsNew: `+0xE16 | +0xFB8`): SetFormCurrent `0x08949998` + RequestChara `0x08933D80(player, form
  chara +0x16EC, costume +0x16F0, variant +0x16FC, +0x1700, +0x1704, +0x1708)`; advance on event flag 0x31 (`+0xE1C |
  +0xFBE`); step 1: IsLoadedFor(`+0xBC8` def side) -> victim: `0x089360E4` (ResetUnk1310), SetReady, anim restart;
  step 2: victim SetDone(`+0xBC8`), `0x08936128` (RequestPlaceRelative), flag 0x55. Attacker path (`+0xBF6`, last step
  `+0xBD0 - 1`) mirrors it with `+0xBC4`.
- **[CD]** Rush ultimate `084B0000` (technique `0x2BC`, 5 steps, reload step 4): queue went 0 -> 1 (`parada` 1) -> 3
  (`cargado` 1) while the victim kept taking damage: **the time-stop byte (queue `+0x253`) does not stop the battle logic
  or the animations in TTT**. The freeze came from a port rule that switched the victim to action 0x113 mid-rush (its
  react bytes are not 0x22, so not detected as a throw by BT3's IsThrow test); with the victim out of the handler nobody
  confirmed the load. With the victim skipped while its attacker stays in a technique, rush and blast break normally.
- Throw start log values (his run): attacker action `0x12F` then `0x13E`, victim `0x14A`; sides `0/2`.

### 78.2 Gauge and life [C]
- Combatant `+0x1A34` = gauge struct: `+0` life (s32), `+4` (**`+0x1A38`**) max life, `+0x24` (`+0x1A58`) variant byte.
- `0x0898EE4C` IsTargetBelowHalfHp(a0 attacker id, a1 target id): finds both combatants (`+0xC != 0`, `+0x2C == id`),
  false if any life <= 0, true when `life(target) < max(target) / 2` (signed, rounded toward zero).
- [CD] Goku-hit Piccolo: max 30000; level 1 fired at 14850 and 14960.

### 78.3 Volumes (profile object `[0x08A7F708]`) [C]
- `+0x52C2` music, `+0x52C3` effects, `+0x52C4` third category (voices, inferred [C-1]), 0..10 each. Applied by
  **`0x0883A998([0x08A78EE8], category, value * 0.1f)`** with category 0 = `+0x52C2`, 1 = `+0x52C3`, 2 = `+0x52C4`.
  Boot/load apply `0x089CF110` (clamps each to 10 and applies the three); defaults path `0x089CEEE4` (sets 9..10).
- The Options page writes: music row `+0x52C2` (category 0); effects row `+0x52C3` **and** `+0x52C4` with the same value
  (categories 1 and 2, `0x08A8F978..0x08A8F9FC`): voices have no own row in the original game.
- Other profile bytes: `+0x52C5`, `+0x52C6`, `+0x52C7`, `+0x52C8` used by Options and battle. **Correction (session 73,
  [CD]): `+0x52C9..+0x52D7` are NOT free.** No direct `lbu/sb` with those offsets exists, but they are read/written
  through indexed access (story mode progress): writing an id string there marked 3-4 story stages as cleared ("Fase
  superada" on save) and the game rewrote the bytes. Never store port data in the profile (see 79.1).

### 78.4 Options audio page (overlay 21_15 at `0x08A814A0`) [C]
- Slot strings: `volume_bar_1` `0x08A91500`, `VOLUME_BAR` `0x08A91510`, `volume_bar_2` `0x08A9151C`; also `setsumei`
  `0x08A90FA8`, `arrow_L` `0x08A90EC0`, `type_text` `0x08A90ED0`, `menu_%02d` `0x08A910E0`.
- Page object: `+0x84` page AGS holder (AGS 33 of `Menus/menu_settings.pak`), `+0x88` row 1 holder (AGS 26), `+0x8C`
  bar 1 holder (AGS 24), `+0x90` row 2, `+0x94` bar 2 [C-1], `+0xA4` cursor row 0/1, `+0x0C` description object,
  `+0x48` flag (description shown when 1). Holder -> `[holder]` instance; instance `+0x30` AGS data, `+0` current
  state record, `+8` slot, `+0x10` time base (float of `0x08837A0C()`), `+0x14` restart flag, `+0x2C` state time;
  state list `+4` (records `{id, ptr}` 8 bytes), count `+0xC`; vfunc `+0x40` of `[[inst+0x30]]` restarts.
- `0x08840DC4(ags, name)` slot by name; `0x08840BA4(slot, &x, &y, &w, &h)` and `0x08840B04` read slot rect/colour.
- `0x08A8F1C4` (refresh selection): row 1 state `cursor==0 ? 1 : 0` bound to `volume_bar_1`, row 2 `cursor==1 ? 3 : 2`
  to `volume_bar_2`; description `0x08A87080(desc, 0x5211 | 0x5212)` (text ids of `70_settings_info.txt1`, id =
  21000 + pointer index - 12), `-1` hides. `0x08A8F450` refresh after a change; `0x08A8F5F8` bar fill (reads
  `+0x52C3`, `min(v, 10)`); `0x08A8F7A0` input: cursor moves with SFX `0x0881B170(1, 3)`, left/right change the
  selected row's value (rows 0 effects, 1 music), call `0x0883A998` and `0x08A8F450`; `0x08A8FC08`, `0x08A8FE70` other
  handlers; `0x08A8FFC4` per-frame layout over holders 0..N (holder 6 bar of row 1 placed from `volume_bar_1` +
  `VOLUME_BAR`, holder 8 row 2), copies slot rects into the holder instances (`+0x18`, `+0x40..+0x4C`).
- Function prologues in the page range: `0x08A8EF0C`, `0x08A8F1C4`, `0x08A8F450`, `0x08A8F5F8`, `0x08A8F7A0`,
  `0x08A8FC08`, `0x08A8FE70`, `0x08A8FFC4`. Constructor and holders: found in session 73 (79.2).

### 78.5 Japanese PACKFILE (his ISO) [CD]
- 14097 entries like US, same index layout and paths by index (`extract_assets.py` with the US lists names them
  right); file 495863808 bytes; **data sector 112** (pass `--sector-datos 112`: without the EBOOT the guess picks 111).
- US entries 2..4 (`system_en/es/fr`) are empty in JP, JP entry 1 (`system_jp`, 1715904 bytes) full; colour paks same
  size, different bytes; only 124 entries with data are byte identical. Voices: same slots, other sizes (Goku
  `001_intro_1` 5168 US / 7904 JP); 8319 AT3 converted, 4106 empty slots.

## 79. Session 73: audio categories, the audio page object, colours 5..10 and the colour selector [C] static, [CD] confirmed in game

### 79.1 Sound categories and volumes [C, CD]
- Sound manager `[0x08A78EE8]`: 8 category blocks at `mgr + 0x1C + 0x40 k` copied from a 0x40 config (`0x08839F5C`):
  cfg `+0x8` event callback (fn), `+0xC` user data, `+0x10` volume. Seen from a stream (`[obj+0x18] + cat << 6`): `+0x24`
  callback, `+0x28` data, `+0x2C` volume. Setter `0x0883A978` (cat 0..7) via `0x0883A998(mgr, cat, f12)`; getter
  `0x0883A9F0`/`0x0883A9CC`. **Only settings code calls the setter** (defaults `0x089CEEE4`, profile apply `0x089CF110`,
  audio page in 21_15); no overlay calls the getter.
- AT3 stream start `0x0883A430(mgr, a1 = category/channel, a2, a3 = sound id, t0, t1)` -> `0x0883A234`: the category is
  stored at stream `+0x24` (also the "kind": 0 music 304-byte frames, non-zero voice 152); the four AT3 player copies
  multiply by `[stream+0x18] + cat<<6 + 0x2C` (sites `0x0883B2E4 ..B3C4 ..B4B4 ..C00C ..C0EC ..C1DC ..CD78 ..CE58 ..CF48
  ..DAA0 ..DB80 ..DC70`). Category 0 = music; **1 = character voices** (e.g. `0x08849164`, id from `0x089C6EA8`);
  **2 = announcer lines** (`a2 = 5`: Ready/Fight `0x089CA144`, `0x088530A0/E4`). The same category is the channel used
  by stop/fade/is-playing (`0x0883A5A4/6E8/7F4`): never remap it.
- VAG SFX: `0x0881B13C` (menu cursor SFX `0x0881B170` included) -> `0x0881AB5C` -> **`0x0881AA74(v)` = clamp(trunc(vol(cat
  2) * v), 0, 127)**, the only caller of the getter. So in the original game the effects row (cat 1 and 2) drove voices,
  announcer and SFX together.
- Port (patch `audio_menu`): the setter wrapper forces categories 1 and 2 to the voices byte `+0x52C4`; the SFX scale
  wrapper uses the effects byte `+0x52C3` directly. [CD] voices 0 = silent voices and announcer, SFX still audible.

### 79.2 Options audio page (21_15), complete [C, CD]
- Allocation in the page task `0x08A887D4` (`new 0xAC`), ctor `0x08A903E0` (vtable `0x08A91478`; floats `+0x98/+0x9C/
  +0xA0` snapshots; `+0x68..+0x70` three AGS handles = -1; `+0x74..+0x94` nine holders = 0; `+0xA4` cursor; `+0xA8`
  cancel flag), init **`0x08A90930(page, pak)`**: `+0x68` = `0x088404D8(0x08B48200, pak, 0x18, 0x19)` (AGS 24 bar),
  `+0x6C` = (0x1A, 0x1B + lang) (AGS 26 rows + RHG 27..30), `+0x70` = (0x21, 0x22 + lang) (AGS 33 page + RHG 34..37);
  holders by `0x089BFDF4(0x54)` + `0x089D1EE8(holder, handle, first_state, last_state)`: `+0x84` page (33, states 0..2),
  `+0x88` row 1 (26, 0..1), `+0x90` row 2 (26, 2..3), `+0x8C` bar 1 and `+0x94` bar 2 (24, 0..0). **Holders `+0x74..+0x80`
  are never set** (free slots the generic loops visit).
- `0x089D1EE8(h, handle, first, last)`: records `{id, scene}` for states first..last (scene from the handle's vfunc
  `+0x28`; missing state = null scene), `[h] = 0` (no current record), `+0x15` visible = 1, `+0x50` = 7.
- Vtable entries (fn at entry + 4): `+0x10` open snapshot `0x08A8FB70` (bytes -> floats), `+0x18` close/unload
  `0x08A8FC08` (restores the three bytes when `+0xA8` is set, then deletes all nine holders `0x089D248C(h, 3)` and the
  three handles `0x08840640`), `+0x60` update `0x08A8FE70` (advances every holder: record `+0x2C += holder +0x10` unless a
  non-loop state ended), `+0x68` draw `0x08A8FFC4` (holder 6/8 = bars placed from the page slot rect `0x08840BA4` and the
  row's `VOLUME_BAR` slot `0x08840B04`; every visible holder copied into its record and drawn `0x089D1B94`). State
  table `+0x44` = `0x08A91858` (`0x08A904DC` open: page state 0, refresh `0x08A8F1C4`, bars `0x08A8F5F8` effects /
  `0x08A8F450` music, then `0x089D1694(page, 1)`; `0x08A90674` normal: input `0x08A8F7A0`).
- Bar fill: state 0 record time = `min(v, 10) * 0.1 * 2 * 10` (= 2v frames), holder `+0x10 = 0`, `+0x14 = 0`, restart(0).
- Input `0x08A8F7A0`: pad `0x08B4E990` (`+0x30` pressed, `+0x34` repeat); mask `[0x08A793D0]` = cancel (SFX (1,0),
  `+0xA8 = 1`), `[0x08A793D4]` = confirm-leave (`0x089D1694(page, 2)`, SFX (1,6)); bit 8 up -> cursor 0, bit 4 down -> 1
  (no wrap, 2 rows hard-coded); repeat bit 1 left -1, bit 2 right +1, clamp 0..10, apply, SFX (1,3).
- Port: rows 3/4 are extra holders created after init (AGS 26 states 6/7 and 8/9, bar 3 from AGS 24), driven by running
  the game's own update/draw a second time with only them in holders 0..2; page AGS 33 -> 71 (asset patch) when a voice
  pack exists. Row bind = copy of `0x08A8F1C4`: holder `+8` slot, `+0x10` step, record by state id, `+0x14 = 1`,
  restart(1) through `[[rec+0x30]]` vfunc `+0x40`.

### 79.3 Colours: count readers and model index [C, CD]
- `037_color_count.dat` count (`record + 0xA` from the file base = record `+6`) is read only by the colour input
  **`0x08A06BB8`** (select manager state; `0x08A06DA4`) and the CPU random colour `0x08A08A78` (`rand(count)`). Nothing
  limits the colour to 4: with the served count the menu cycles up to 10.
- Colour input `0x08A06BB8(mgr)`: pad index `[mgr+0x80]`, pad `0x08B4E990 + 0x58 * index` (`+0x30` pressed, `+0x34`
  repeat); repeat bit 8 = previous (wraps to count-1), bit 4 = next (wraps to 0); colour per player at `[mgr + 0x8C + 4 *
  [mgr+0x78]]`, copied to the selection record `+0xC` (`[mgr+0x68] + 0x1B4 + ...`); confirm/cancel through `[mgr+0x12C]`
  vfunc `+0xC8` (modes 0, 1, 5).
- Model entry = `0x593 + 5 * group + colour` (16-bit) in **two** functions: `0x089C6CA0(sysid, colour)` (`0x08852B58` sysid
  -> group, ids >= 0xA1 to `0x089C6C88`) and **`0x089C6D60`** (loader path, `0x088551FC`); callers pass the colour from
  job `+0x18`/`+0x28` (`0x0885520C`, `0x08855440`) and `0x089AE3C0`. A colour >= 4 would hit the SFX entry or the next
  character: the port serves colours 5..10 as extra entries.

### 79.4 Colour selector class (char_select AGS 37 + RHG 38) [C, CD]
- Vtable `0x08A73598` (fn at entry + 4): `+0x10` load `0x089FC8AC` (AGS 37/38 pair; holders `+0x78` frame states 0..2,
  `+0x7C` row 1 states 3..4, `+0x80` row 2 5..6, `+0x84` row 3 7..8, `+0x88` row 4 9..10; state 11 = title, drawn by
  reference), `+0x60` update `0x089FCA48`, `+0x68` draw `0x089FCC08`, `+0x88/+0x90` setters `+0x6C/+0x70`.
- Update: selection record = `[obj+0xC]` vfunc `+0xA0` with `[obj+0x68]` (player); when record `+0xC` (colour) differs
  from the cached `[obj+0x8C]` it calls **`0x089FC394(obj, 1, 1)`**: frame state, then rows k = 0..3 bound to slot
  `30_color_%02d_on` (format `0x08A73640`) with state `colour == k ? 4 + 2k : 3 + 2k`, `+0x14 = 0` and restart(0) (play
  once), visible `+0x15 = k < count`; caches the colour at `+0x8C`.
- Port (patch `colour_select`, always on): the refresh runs with the colour forced to 0 (single row on), then row 1 gets
  `+0x14 = 1` and restart(1) (looping arrows); the draw adds "Color N" at slot `COLOR_TEXT` (origin = centre x, top y);
  the input keeps only left/right (bits 1/2 -> 8/4, up/down removed).
- char_select (`assets/Shared/Menus/char_select/char_select{,_en,_es}.pak`, opened folders, nested in several menu
  paks; the unsuffixed one is French): 255 entries; code 37/38 colour selector, 35/36 form selector, 39/40 customise, 41+n
  big render AGS, 112+n room crops, 184+n render RHG (handoff 15, 20).

## 80. Session 74: main menu wheel, slot binding, menu helpers for the Character Reference (G 63) [C] static, [CD] confirmed in game

### 80.1 Main menu wheel (overlay 17_11) [CD]
- Main widget `w` (input `0x08A81DC0`, draw `0x08A8229C`, confirm/leave `0x08A82BA0`); its list object `[w+0x94]` (alloc
  **0xA4** at `0x08A8321C`, ra `0x08A83224`; ctor `0x08A83AE4`, vtable `0x08A84838`; load `0x08A83554`, unload
  `0x08A836F0`, logic `0x08A837A4`, draw `0x08A83910`, scroll animations `0x08A83DC8`/`0x08A843C8`).
- A wheel of **7 items** shown in 5 rows: `+0x70` cursor row (0..3), `+0x74..+0x84` item value per row, `+0x88..+0xA0`
  one holder per item. Item v uses AGS **8** of `18_menu_main.pak` states `2v` (off) / `2v+1` (on), RHG `9 + language`
  (en 10, es 11, fr 12); root slots `menu_01..05`. Rotation `0x08A83508(list, d)` adds d modulo 7 (hard-coded 7 / -7 / 6).
  Load ends with a rotation chosen from the previous scene `[mgr+8]`.
- Value getter `0x08A846D0(list)` = `[list + 0x74 + 4*[list+0x70]]`. Description text id `0x4E20 + v` (`0x0883EE74`, ra
  `0x08A82440`).
- Input: pad `0x08B4E990`, `+0x30` pressed edges, `+0x34` repeat (bits: 8 up, 4 down, 1 left, 2 right in the menu space);
  cancel mask `[0x08A793D0]`, confirm mask `[0x08A793D4]`. Input only when `[[w+0x7C]]` (holder instance) ended.
- Confirm: v = getter (or **7** when `w+0x90` = back to title); `table[v](0)` preload (table `0x08A84908`, 8 entries),
  BGM fade, characters fly out (`0x08A816D8(w,2,0)`), then `0x089C34AC(mgr, v+1)` at `0x08A82D7C`, `0x089D1694(w,-1)`,
  `[0x08B63D88+0x2E8] = 1`. Items: v0 story ... v3 multiplayer (scene 4), v6 Options (scene 7); request 8 = title.
- **Menu SFX ids** (`0x0881B170(bank, id)`): cursor (1,3), confirm (1,6), back (1,0). (The handoff's old "(1,0) cursor"
  for the multiplayer submenu is the back sound.)

### 80.2 AGS instance draw and slots [CD]
- Pak entry codes for the pair loader `0x088404D8(mgr, pak, ags, rhg)` are **1-based** file numbers (`[pak + 4*code]`,
  BE); code 0 is the entry count. Passing 0-based indices gives empty instances (scene `+0x30` null, slots -1).
- Instance draw `0x089D1B94(inst)` with a slot (`inst+0x34`, copied from holder `+8`) uses the instance flags `+0x50`
  (holder `+0x50`, default 7): bit 1 position = slot rect x,y (`0x08840B04`: slot `+0xE4..+0xF0` ints x, y, w, h),
  bit 2 colour = slot `+0x20..+0x2C` floats RGBA (`0x08840BA4`), bit 4 scale = slot matrix diagonal `+0x40`/`+0x54`
  (`0x08840C14`), passed to the scene's vtable `+0x88`. Without bit 4 the holder's `+0x20/+0x24` scale is used.
- Slots of converted BT3 menus read scale **1.0** on that diagonal even when their `$info` scale is 0.708 x 0.607: the
  rect (w, h) is right but the part is drawn at its canvas size. Fix used: flags 3 and holder scale = rect / canvas.
- Holder without slot (`+8` = 0): position = holder `+0x18/+0x1C` (ints), scale `+0x20/+0x24`, colour `+0x40..+0x4C`.
- Slot lookup by name `0x08840DC4(scene, name)` -> `0x0882502C` -> `0x088208E8`: node name `[n+8]`, sibling `+0xC8`,
  child `+0xC4`; order = self, siblings, then children (first match). Element by index: `0x08840E00(scene, k)`.
- Frame count of an instance: `[[[[inst+0x30]]+0x198]+0x3C]`; current frame float `inst+0x2C`; step global
  `[0x08A78E0C]` (`0x08837A0C`). States converted from BT3 carry the loop flag (the loop test of `+0x70` is true), so the
  game's "ended" test never fires: the port times them itself.
- Nested `ags_ref` elements play with the parent's time (no own loop): a 200-frame ref inside a 400-frame state vanishes
  from frame 200 [C-1, seen in game].

### 80.3 Widget tree, scissor, font [C]
- `0x089D0310(parent, child, prio, a3)` inserts children sorted by priority (head `+0x10` = highest, `+4` next, `+0`
  prev, tail `+0x14`); the draw walk `0x089CFFFC` draws a node then its children from the tail, so the **highest priority
  is drawn last (on top)**. Draws are immediate GE commands.
- `sceGuScissor` = `0x08A6495C(x, y, w, h)` (context `[0x08B478D0]`, writes 0xD4/0xD5 via `0x08A6554C`).
- Font: begin `0x08832448(font)`, style `0x088321EC(font, style)` (style +8 colour ABGR, +0xC 1, +0x10/+0x14 1, +0x18
  shadow colour, +0x1C 2; reset +8 = -1, +0xC 0, +0x1C 0), draw `0x08832530(font, x, y, utf16, -1, -1)`, end
  `0x08832500`; font `[0x08A78EEC]`. Scaled text = the charge list's vertex scale on `sceGuDrawArray` (`cl_gu`).
- Header class `0x08A2D7B4(obj 0x1FC, pak, ags, rhg, titles, n)` + `0x08A2E0BC(obj, title index)` (third argument unused);
  navbar `0x08A104B4(obj 0x25C, pak, nested pak code)` + `0x08A10CFC(obj, slot, n, table)`: without a `guide` slot it is
  drawn at the top of the screen.

### 80.4 Scene manager rebuild [CD]
- Manager update `0x089C33E0`: rebuilds when `[mgr] != [mgr+0x10]` (exit and dtor of `[mgr+0xC]`, dispatcher
  `0x089C3294(mgr, [mgr+0x10], [mgr+0x14])`). Writing `[mgr] = 0` while in the main menu recreates it with its own entry
  animation (used to return from the Character Reference). A request of 1 from the main menu would only switch page.

### 80.5 Big renders for any screen [CD]
- Free battle paks (PACKFILE 25/26/27 = `26..28_menu_free_battle_en/es/fr.pak`) hold `12_char_select.pak` (nested, offsets
  BE); inside: RHG `184 + menu number` = big render (272x176, 49152 bytes), 255 = render_unknown (2368 bytes). A pak built
  in port memory (BE count 2, offsets 64-aligned, the screen's AGS + a copied RHG) loads with `0x088404D8(mgr, fake, 1, 2)`.

## 81. Session 75: AT3 voice streams called from a menu, BT3 voice/text ids [C] static, [CD] confirmed in game

### 81.1 AT3 stream API [CD]
- `[0x08A78EE8]` = sound manager value (not the address). Every API below takes that value in `a0` and reads `[a0]` itself.
- Start `0x0883A430(mgr, a1 = category, a2 = stream slot, a3 = sound id (s16), t0, t1)`, `f12` = 0 (fade, scaled by
  0.0215 into stream `+0xC`, min 1.0) -> `0x0883A234([mgr], cat, slot, id, ...)`: slot must be `< [obj+4]`, stream =
  `[[obj+8] + 4*slot]`, id stored at stream `+0x2A`; the id is checked by `0x08831CAC(id)` = `[0x08AF3240 + id*16 + 0x14]`
  (PACKFILE file table size): **the sound id is the PACKFILE index** (so it must stay below 32768).
- Character voice line (battle `0x08849164`): `start(mgr, 1, 1, id, 0, 0)`, id = `0x089C6EA8` -> `0x089CAD24(group, line)`:
  range table `0x08A70838 + 8*(group-1)` `{first, end}`, id = first + line if inside the range else -1. Music = `(0, 0)`.
- Stop `0x0883A5A4(mgr, slot)` (-> `0x0883A49C`); is-playing `0x0883A7F4(mgr, slot)` (-> `0x0883A71C`, v0 != 0 while it plays;
  right after a start it can still read 0 for a few frames: wait until it reads 1 once, with a timeout).
- [CD] Session 75: the Character Reference plays its own appended PACKFILE entries (WAV-backed AT3, `Menus/chara_reference_*`)
  with `(1, 1)` from the menu: voices volume and the voice language packs apply, the port's lip analysis runs on them.

### 81.2 BT3 PS2 data used by the Character Reference [CD]
- AFS ids (decomp `docs/systems/files_and_assets.md`): id 1..0xD47 = `PZS3xx1.AFS` index id-1, id >= 0xD48 = `PZS3xx2.AFS`
  index id-0xD48. PAL disc `SLES_549.45` names them `DATA/PZS3EU1.AFS`/`PZS3EU2.AFS` (65201 entries in EU2), US/Latin mod
  `SLUS-21678` `DATA/PZS3US1/2.AFS` (also 65201 in US2).
- Chi-Chi menu lines: `0x82B7 + line` (`CHARREF_VOICE_BASE`), second set `+0x55C`; character sample `chara*100 + line +
  0x8D4E`, second set `+0xCC32`; lines 0/1 (BT3 picks `rand() % 2`). Comment k of character i = line `9 + first[i] + k`.
- **Measured: the first set (no offset) is Japanese, the second set (`+0x55C`, `+0xCC32`) is English** (PAL). On the Latin
  mod ISO the English set holds the Latin dub. All 1094 lines are ADX 24000 Hz (Latin also 48000), 0.4..7.2 s.
- Character Reference text pak: PAL `PZS3EU1.AFS` entries 466 en, 497 es, 528 de, 559 fr, 590 it (0-based index); LE pak of
  one CMP1 block (BPE, header `{raw, packed}` LE) -> LE pak of 29 sections (20 comments, 21 names, 22 forms, 24 voice
  actor/profile pairs, 25 first, 27 count, 26 pose; strings = LE pak of UTF-16LE with BOM).

## 82. Session 76: battle modules inside the menu (Character Reference 3D viewer), objects, faces and blink, render lists and GU states [C] static, [CD] confirmed in game

### 82.1 Battle modules without a battle (BT3 ChrView style) [CD]
- Init, in the main menu scene (4), once: BtlObj_Init `0x089AE428(0, 0)` (object pool, no model buffers), BtlCam_Init
  `0x089AC58C` (camera manager `[0x08A7E260]`, camera template at `+0x720`, 0x290 bytes), `0x0887B228(0)`, BtlScene_Init
  `0x0887B340(0, 0, 0)` (small arenas, as the story field), StgFx_Init `0x089BDD88`.
- Term: `0x0887B770`, stage term `0x089B733C` (only if `[0x08A7E678]`), zero battle resources `0x08B41A08 + 0xC` (map buffer)
  and `+0x3C` (size), free the map buffer `0x089BFDB0`, `0x089BDE00`, `0x089AC5C8`, `0x089AE4F0`.
- Map: read the stage pak with File_Request `0x08852854(index, 0, 0)` (returns the buffer it allocates), wait for
  `0x08852768()` == 1 (all pending requests done, global), size `0x08831CAC(index)`; bind `[0x08B41A14] = buf`,
  `[0x08B41A44] = size` (= battle resources `+0xC`, `+0x3C`), then StgModel_InitStage `0x08804DA0` (stage object
  `[0x08A7E678]`, lives in the map buffer). A 5.4 MB non-map pak there crashed every time (session 76).
- Battle work `0x08B48A20` read by the modules: `+0x5C60` bits `0x100` (pause) and `0x2000` (loading) must be clear,
  `+0x24 = +0x2C = 0`, `+0x5BD0 = 0x1F`, `+0x5BD4 = 0`.
- Per frame, after the scene page draw (wrapper of `0x0880BBF4`, frame end: calls `0x089D1254` then `0x089BFCCC`): UpdateAll
  `0x089AF124`, `0x089AF33C(0)`, `0x089AF48C(0)`, stage `0x089BAA70`, `0x0887B9AC`, stage `0x088068FC(cam)` +
  `0x0880740C(cam)`, `0x089BDE94`, object draw `0x0880BD3C`, `0x089BDFB4`, `0x0880BCF0`, `0x0887BAA4(1)`, `0x089BDFE4`,
  `0x089BE034`. Current camera = `mgr + 0x1160`.

### 82.2 Objects [CD]
- Create `0x089AE0A4(2, rec, 1, -1)` -> id, `rec = {+0 pak buffer, +4 size, +8 PACKFILE index}`; object =
  `[0x08A7E278] + 0x16E0*id + 0x10`, valid when `obj+0xC == id`; 48 nodes, ids recycle. Destroy `0x089AE1FC(id)` (the pak
  buffer stays the caller's). Init chain: `0x089AE074` -> `0x0880E100` (clears 0x16D0) -> `0x0880E064` (`0x089B42A0`,
  `0x0880DDD0`, `0x0880DF74`, `0x089B4618`, `0x089B2890`, `0x089B1F5C`, face ctrl `0x089B3FA0`, `0x0880E884`, `0x089B02E4`).
- Model animations: pointer table `obj+0x738 + 4*n` (n 7 = `035_stand_loop.anm`); play `0x089B14C8(obj, n, 2)` (2 =
  loop). Speed float `obj+0xCA0` (battle steps at 30 Hz: halve it at 60 Hz). pMdl at `obj+0x14` (bone count `pMdl+8`).
- Model index of a character colour: `0x089C6CA0(sysid, colour) & 0xFFFF` (PACKFILE index).
- Object draw `0x0880BD3C`: walks the object list, per object `0x0880CAC0` -> `0x0880C9BC`; the per-object body at
  `0x0880CB90` reads `obj+0xA60` bits 2/0x80 and the face (82.3) and builds the draw commands immediately (the face picked
  then is the one drawn).

### 82.3 Faces and blink [CD faces, C-1 blink]
- Face ctrl: created by `0x089B3FA0(obj)` in object init when `obj+0x48 != 0` (flag bit 0, blink) or the model has extra
  faces (`0x089B35E0`, flag bit 1); 0x70 bytes from `0x089ADCA8`, stored at `obj+0x16A8`, flags at `ctrl+4`; freed by
  `0x089B4068` (`0x089ADCE4`). Goku TTT: flags 3.
- Face getter `0x089B40F4(obj)`: `ctrl+0x1C` = face + 1, validated by `0x089B35B4(obj+0x14, f)` (face model
  `[obj+0x14+0x40+4*(f-1)]` = `obj+0x54+4i` non-zero), returns face or -1. Callers: object draw `0x0880CBC0`, `0x089A54D8`.
  **UpdateAll rewrites `ctrl+0x1C` every frame**: a forced face must be written right before `0x0880BD3C` [CD].
- Expression setter `0x089B36A0(obj, type, a2)`: needs flag bit 1, `type < 15` stored at `ctrl+0x18`, jump table at
  `0x08A6FEE0`; many battle callers (taunts, damage).
- Per-object face update `0x089B3F38(obj)`: flag bit 0 -> blink `0x089B3440(obj, ctrl)`, flag bit 1 -> `0x089B3F0C`.
- Blink `0x089B3440`: `obj+0xA60 & 0x04000000` -> `ctrl+0x10 = ctrl+0x14` (forced index set by `0x089B4090(obj, n)`, which
  also sets that bit); else `& 0x08000000` -> `ctrl+0x10 = 1` (eyes closed); else timer `ctrl+8` (random 90+) and duration
  `ctrl+0xC` (random 3+, rand `0x089C044C`), `ctrl+0x10` = 1 while closed. **Setting `0x08000000` on the viewer object did
  not close the eyes (session 76)**: the reader of `ctrl+0x10` and whether `0x089B3F38` runs inside UpdateAll are unchecked.

### 82.4 Render lists and GU states [CD]
- `0x08838054()` opens a render list (per-frame table of 128, `[0x08B2E448]` counts them), `0x08838120(list)` closes it,
  `0x08837F54(queue, list, 0)` appends it to a queue (linked head/tail; main queue `0x08B4E690`), flushed by `0x08837F94`.
- sceGuEnable `0x08A641E8(state)`, sceGuDisable `0x08A64240(state)` (state mask `[0x08B47888 + 0x44]`, bit = 1 << state;
  emitter `0x08A64A58`); state 1 = depth test. **2D text drawn after the battle 3D in the same frame must disable the depth
  test**, else the map hides it [CD].
- Menu font from a port list: begin `0x08832448(font)`, style `0x088321EC(font, style)`, draw `0x08832530(font, x, y, utf16,
  -1, -1)`, end `0x08832500(font)`, width `0x08831F68(font, utf16)`, font `[0x08A78EEC]`, scissor `0x08A6495C(x, y, w, h)`.

## 83. Session 77: character select page, stage select, GE markers, object animation state, bones, navbar, music [C] static, [CD] confirmed in game

### 83.1 Character select page (free battle) [CD]
- Page class `0x089F708C`, held by the free battle widget (overlay 24_18) at `W+0x88`; vtable at `page+0x40`.
- It loads the 0xA7 big renders through the pair loader `0x088404D8` called from ra `0x089F8D08` with `fp` (r30) = the
  page. Holders: big render `page+0x1A8+4n`, name `+0x458+4n`, form label `+0x6FC+4n` (n = menu number).
- AGS instance draw `0x089D1B94(a0 = instance)`: the big render shown is the instance of `[page+0x1A8+4n]`
  (`[holder] == instance`). Skipping the call hides that render only.
- Menu number n to sysid: `n < 70` -> `VANILLA[n]` (`roster_def.h`); `n >= 0x4C` -> the free sysid of rank `n - 0x4C`.
- Free battle setup copy: stage index `[0x08B63D88+0x2D4]` [C-1]. Widget vtable `0x08A83C50` and the stage cursor
  `W+0x70` (`+0x8C+4*7`) [?]: not found by a tree walk from the menu root.

### 83.2 Stage select [C]
- Big map image state sites `0x08A05098` (`addiu a2, s2, 5`), `0x08A041BC` and `0x08A043DC` (`addiu s4, s4, 5`, delay
  slots of `jal 0x08837A0C`): the map index shown is `reg - 5` after the instruction. Map PACKFILE entry `0x495 + 2i`
  (originals); `0x089C6E68` sits in the middle of a function (calling it returns 0).

### 83.3 libgu context and port marker words [CD]
- Current libgu context = `[0x08B478D0]`; `+8` = display list write pointer (`0x08B378D0` in older notes is a typo).
- Render packets (82.4): `0x08838054` returns 0 when nested (counter `[0x08A78E88]`); queued packets run in insertion
  order. Words written at the write pointer between open and close end up in the GE list: GE NOP words `0x00TTxxxx`
  (command 0) are ignored by the GE and serve as port markers (`0xE3`/`0xE4` cel, `0xE7`/`0xE8`/`0xE9` panel).

### 83.4 Object animation state and bones [CD unless marked]
- Play `0x089B14C8(obj, n, mode)`: mode at `obj+0xC94` (1 = once, becomes 0 when the animation ends; 2 = loop); frame at
  `+0xC98` [C-1, float not proven]; speed float `+0xCA0`; animation pointers `obj+0x738+4n`, n < 8 (6 free for a port
  animation, 7 = stand loop).
- Bone matrices: table = `[[obj+0x16B0] + 4*[obj+0x16B4] + 0xC]`, 128 bytes per bone id, row-vector order:
  `out[c] = x*m[c] + y*m[4+c] + z*m[8+c] + m[12+c]`. Writing them right before the object draw `0x0880BD3C` changes the
  drawn pose (blend from a snapshot works).
- Bind positions: pMdl (`obj+0x14`) `+0x50` bone table (relative to pMdl when < `0x08000000`), 0xA0 per bone, id low
  byte `+0xA`, absolute bind position `+0x10` (x, y, z; up is -Y). Head bone id `0x2F`. Height = highest bone x 1.08.
- File read `0x08852854(idx, buf, size)` (buf 0 = it allocates); `0x08852768() == 1` when all requests are done. The
  port builds a container on the first read on the game thread: 150-350 ms for some characters, ~40 ms from its built
  cache (stall reports, session 77).

### 83.5 Navbar class (button bar) [CD]
- Constructor `0x08A104B4(obj, pak, entry)`; set entries `0x08A10CFC(nav, slot, n, table)` (immediate) or `0x08A10DE8`
  (same args, crossfade); table entries `{icon, text, scale}` (12 bytes); draw `0x08A11EE0(nav)`; animation
  `0x08A11764`. Icons: 4 triangle, 5/6 circle/cross (swapped by region), 7 square, 9 d-pad left/right, 10 d-pad up/down,
  11 stick, 13 L R. Text holders at `+0xB0+4k` (22).
- A widget in the tree is drawn by the tree walk; root holder `+0x80`, its byte `+0x15` = visible (0 hides it without
  removing it; a nested pak loads only when the widget is in the tree).

### 83.6 Music on channel 0 [CD]
- Start `0x0883A430(mgr, 0, 0, sound, 0, 0)` with f12 0 (channel 0 = music, sound = PACKFILE index, e.g. 4410
  `Music/4410_ost_sm_4`); is-playing `0x0883A7F4(mgr, 0)`; stop `0x0883A5A4(mgr, 0)`; fade-out stop `0x0883A6E8(mgr, 0)`
  with f12 = 1000. mgr = `[0x08A78EE8]` (81.1).

## 84. Session 78: select page cursor, selection record, bone matrices, stage select burst [C] static, [CD] confirmed in game

### 84.1 Character select page update and the real cursor [CD]
- Page `0x089F708C` (83.1) update `0x089F8624`: `obj = [page+0xC]` (the free battle widget W of 24_18), entry `+0xA0`
  of `[obj+0x40]` (`lh` offset at +0, function at +4) called with `(obj + off, [page+0x68])` (player row). In 24_18 that
  function is `0x08A8169C`: returns **`W + 0x26C + p*0x18`, the selection record** of player p (the W copy of the setup
  fighters, G `+0x274 + p*0x18`, 53.2). Record `+4` = **menu number under the cursor** (cell id; 0x46 Random), `+0xC` =
  **colour** written live by the colour selector (79.4) [CD].
- `[page+0x998]` = menu number whose big render is shown (-1 none; written at `0x089F818C`, `0x089F8478`). The update
  compares it with the record `+4`; when they differ and the page anim states `[page+0x48]` and `[page+0x50]` are not 3
  (a transition running) it calls **`0x089F728C(page, 3, 0)`** (render/name/label change, slide-out then slide-in) and
  `0x089D1694(page, 2)`. **The render, name and form label follow the cursor only after the running transition ends**:
  quick moves chain transitions (1-2 s lag). Port: follow the record, not the drawn render [CD].
- Page draw `0x089F8800`: loops the 0x1FD holders from `page+0x1A4` and draws every holder with visible byte `+0x15`
  (copy of holder fields into the instance as in 79.x, then `0x089D1B94`). The holder change code (`0x089F77xx`,
  `0x089F7Dxx`) resets the instance frame `+0x2C` to 0 (entrance animation) and looks the state up in the holder list.
- Neighbour entry `+0xA4` of the same vtable: `0x08A816D4` returns `W + 0x2CC` (stage block copy).

### 84.2 Stage select images at page load [CD]
- The stage page builds every map's big image once when it is created: the ST_BIG sites (`0x08A05098`, `0x08A041BC`,
  `0x08A043DC`, 83.2) run for indices 0..n in the same frame. Only a single index in a frame (more than 5 ms apart) is a
  cursor move [CD, port rule `st_shown`].

### 84.3 Bone matrices and model space [CD]
- The bone matrix table (83.4) is **filled when the object is drawn** (`0x0880BD3C` path): an object created and not
  drawn has empty or unposed matrices; one drawn with the GPU clip reduced to one pixel gets them. A reader placed right
  before the draw sees the previous frame's matrices (the 32-frame blend written there still shows) [CD].
- **TTT models keep their vertices normalized per axis** (model box; PMDL_TTT docs): the skinning matrix rows carry the
  per-axis scale. Goku idle head matrix (row vectors): rows `(-9.317 0.112 0.743)`, `(-0.184 18.647 -5.112)`,
  `(-0.232 -0.768 -2.793)`, translation `(0.241 3.351 -1.634)`; row norms 9.3, 19.3, 2.9. World position of a bone =
  `sum_i bind[i] * row_i / |row_i| + translation` (bind position absolute, pMdl `+0x50` table +0x10). Converted BT3
  models have norms 1.0. Using one uniform scale doubles the heights [CD].
- First frames after creation: the matrices give bind x per-axis scale with no pose (Goku head y -300 = -16.3 x 18.4).

### 84.4 Colour selector visibility [C]
- Colour selector draw `0x089FCC08` (79.4): row 1 holder `[obj+0x7C]` byte `+0x15` = visible; while visible the
  selection record `+0xC` changes with left/right [CD].

### 84.5 Port GE marker 0xEA (gpu.cpp) [CD]
- GE NOP `0x00EA0001` / `0x00EA0000` inside a panel (E7/E8..E9): every draw clipped to one pixel at the panel's top left
  (scissor `x1 = x0`, `y1 = y0`), reset at E9. Used to draw an object only for its bone matrices.
- Marker `0xE3` bit 11 (session 78): fighter draw marked with cel off; the GPU applies cel only to draws with vertex
  normals (BT3 models).

## 85. Session 79: select render textures, head bones, capture markers (item 33 part 2) [C] static, [CD] confirmed in game

### 85.1 GE texture space of the select renders and HUD portraits [CD]
- The char_select big render (RHG 184+n, 272x176) is bound as a 512x256 GE texture (power-of-two texture size, the
  image in the top-left 272x176, UVs scaled by the game). A 68x48 mid/small cell or clash box image of a mod is padded
  the same way (128x64). The port's `tex_png_buscar` reproduces this (texel fit: the PNG is placed into the POT size the
  game set). **A replacement image must be given to `tex_png_buscar` before that fit**: returned after it, it fills the
  whole POT space and shows 2x/zoomed [CD].
- HUD portraits of the colour's `1_p`: `045_hud_1.rhg` and `047_hud_2.rhg` are 64x32 (the shape of HUD2 is 64x31 at the
  bottom rows: a portrait drawn one row high if padded at the top), `049_hud_clash.rhg` is 128x64 (type 1, one 68x48
  box at 0,0) or 256x64 (type 2, three 68x48 boxes at x 0, 70, 140) [CD].
- Mid renders: `Shared/Menus/char_renders_mid/char_renders_mid.rhg` (atlas pages, texture name = page number), cells
  placed by the char_select AGS 015 states; small: `Shared/Menus/char_select/char_renders_small.rhg` with AGS 017. Big: `Menus/char_select/renders/` file 184+n (n = menu number), new slots by the port's
  own entries (`ro_big`, 15.5 of the handoff). The pak key alone does not identify them (Shared links): resolve the real
  file of the link [CD].

### 85.2 Head bones and world sizes [CD, port census]
- TTT and converted BT3 models: bone `0x2F` = head, `0x2E` = neck, `0x03` = waist. Bones `0x30`, `0x31`, `0x33` sit on
  the same posed position as `0x2F` in the posed matrices (they never move away from it), so they give no face measure.
- Posed idle (select camera pose), world units: Goku head to waist **5.5**; Goku's eyes about **0.98** above the neck
  bone. Neck below head bone varies **0.17 (Zarbon) .. 1.1**: the head bone sits anywhere between the chin and the
  eyes depending on the model (A17, Zarbon, Frieza low), so the neck is the stable reference. Samples (sysid: neck below
  head): 3: 0.78, 5: 0.69, 6: 0.95, 13: 0.52, 14: 0.57, 17: 0.86, 21: 0.85, 23: 0.55, 26: 0.31, 27: 0.68, 28: 0.83,
  36/37: 0.39; 25 colour 1: 0.71, colour 2: 0.19 (colours can differ).

### 85.3 Depth of the 3D select scene [CD]
- The viewer scene drawn in the select (82.1 style) uses depth test GEQUAL (reversed depth): a clean capture clears
  depth to 0 (not 1) before the first draw.

### 85.4 Port GE markers (gpu.cpp) [CD]
- `0x00EB0000` / `0x00EC0000`: begin/end of a render capture (the model is drawn zoomed on the main screen target and
  read back at EC). `0x00ED0000`: a new viewer object (forget the cached face/toon part decisions of the previous one).
  Marker `0xE3` bit 12 = force toon on that fighter draw (only for capture tests). All written in a port list queued
  with `0x08837F54(0x08B4E690, list, 0)` as E7/E8/E9 (83.3).
- Blink (82.3): the port skips the blink face while capturing.

## 86. Session 80: object draw list, objects from a PACKFILE entry in a menu, free battle game room, select grid page, char_select pak layout (item 33 complements) [C] static, [CD] confirmed in game

### 86.1 Object draw list [CD]
- `0x0880BD3C` (object draw, 82) draws only the objects in the list returned by `0x089AD8A8(0)`: object pointers from
  `+0`, count at `+0xC0` (up to ~48 seen). Writing one pointer at entry 0 and count 1 draws that object alone; several
  calls in one frame (each with its own camera/GE state) draw several objects separately. Restore the entries and the
  count afterwards [CD].
- The game fills an object's bone matrices only when it is drawn (84.3); a new object's matrices hold the **bind pose
  during the first frames**, the idle pose settles after ~10 frames (measured with head y steady within 1.5% of the
  head to waist span for 4 frames) [CD].

### 86.2 An object from a character colour outside battle [CD]
- `0x089C6CA0(sysid, colour) & 0xFFFF` = PACKFILE index (77, 79); `0x08831CAC(idx)` = size; `0x08852854(idx, 0, 0)` =
  asynchronous read, returns the buffer; `0x08852768() == 1` once the pending reads are done. A 0x40 record {buffer,
  size, index} passed to `0x089AE0A4(2, record, 1, -1)` creates the object (82); `0x089AE1FC(id)` frees the object,
  `0x089BFDB0(buffer)` the buffer. One creation per frame keeps the menu smooth [CD].

### 86.3 Free battle game room ("Sala de juego") [CD]
- Each player's row draws that player's big render (char_select RHG 184+n texture) as a quad; rows J1..J4 are 54 PSP px
  apart, row k centred at y ~ 60 + 54k. The entrance fade draws thin slices (< 24 px wide) of the same texture.
- The selection records of the free battle widget W (`[select page +0xC]`, vtable `+0xA0`/`+0xA4` getter, players 0..3:
  `+4` menu number, `+0xC` colour, 84) stay valid in the room. The Character Reference screen also draws a big render
  texture: tell them apart by the owning widget.

### 86.4 char_select pak layout [CD]
- `Shared/Menus/char_select/char_select_<lang>.pak`: 255 entries. 1..40 = interface (`1_interface`: odd entries AGS,
  even entries their RHG), 41+n = select AGS of menu number n, 112+n = game room AGS, 184+n = big render RHG.
- Interface AGS used by the select screen: 11, 13, 15 (mid cells), 17 (small cells), 19, 21, 27, 35 (form selector),
  37, 39 (Personalizar); RHG 22 holds the check icon (texture 5) of the edited layout.

### 86.5 Select grid page [C]
- Grid page class (vtable ~`0x08A733D8`, [C-1]): load `0x089F98CC`; holders `+0x74` AGS 11, `+0x78` AGS 17, `+0x7C`
  AGS 19, `+0x80` AGS 13; instances `+0x1C0`, `+0x1C4`, `+0x1CC`, `+0x1D0`. Draw `0x089F9F34`: AGS 11, 19, 13, then
  the cells and the cursor.
- Form selector: pair loads of AGS 35 at `0x089FF4FC` and AGS 15 at `0x089FF554`; it does **not** apply the slot scale
  of AGS 35 to its thumbnails (87.1).

### 86.6 Port GE marker 0xEE (gpu.cpp) [CD]
- `0x00EE000k`: the next object draw is game room row k (panel = full width x the row's height, model anchored by its
  face to the row's render); bit `0x10` = draw hidden (only for the bone matrices). Closed by E9 (83.3).

## 87. Session 81: form selector draw, boot credits player, char_select sections [C] static, [CD] confirmed in game

### 87.1 Form selector draw `0x089FF8C8(sel)` [CD]
- Object fields (load `0x089FF4C0..0x089FF6FC`): `+0x74` holder of AGS 35 (pair `0x088404D8(mgr, pak, 0x23, 0x24)`), `+0x78`
  holder of AGS 15 (`0x0F, 0x10`), `+0x7C` instance of AGS 35 state 2 (`0x089D1EE8(inst, holder, 0, 2)`), `+0x80` instance of
  AGS 15 state 0x4B (the cursor frame), `+0x84 + 4*m` one AGS 15 instance per menu number m = 0..0xA6 (state m: the mid
  thumbnail). Each instance: alloc `0x089BFDF4(0x54)`, `+0x10` = frame step float from `0x08837A0C`.
- Draw: vtable `+0x40` gate first; AGS 35 background instance drawn bound to its slot (flags `+0x50` copied). Then for
  s = 1.. (list `[sel+0x68]` through `[sel+0xC]` vtable `+0xA0`, entries until 0xFF): slot name `sprintf("30_thumb_m_%02d",
  s)` (string `0x08A73868`, helper `0x089FF878`), lookup `0x08840DC4(scene, name)`, rect `0x08840B04` (x, y, w, h) and
  colour `0x08840BA4`; the thumbnail holder `[sel + 0x84 + 4*menu]` gets **position = slot x,y** (`+0x18/+0x1C`) and colour
  (`+0x40..+0x4C`), **no slot binding**, so its scale is the holder's own `+0x20/+0x24` (80.2: holder without slot), copied
  into the instance each frame before `0x089D1B94`. The cursor holder `+0x80` gets the slot of the current form the same
  way. **The slot scale of AGS 35 never applies.** Port fix: wrapper scales `+0x20/+0x24` of holders `+0x80..+0x80+4*167`
  for the call and restores them (`select3d.inc s3d_form_draw`, `TTT_SEL3D_FORM_SCALE`, default 2 with the 3D layout).
  The scale grows from the slot origin (top-left), confirmed in game.

### 87.2 Boot credits player (overlay 7_7) [CD]
- Credits player object (0x30 bytes) = `[B+0]` of boot object B (59.2). Ctor `0x08A825D0`: vtable `0x08A83738` at `+0x2C`,
  sub-object vtable `0x08A83728` at `+0x14`. Vtable entries (8 bytes, fn at +4): `+0x08` dtor `0x08A82618`, `+0x10` start
  `0x08A82670`, `+0x18` `0x08A826F8`, `+0x20` `0x08A82788`, `+0x28` update `0x08A82B1C`, `+0x30` draw `0x08A827F0`.
- Start: `+0 = 1`, `+4/+8/+0xC = 0`, async pak load `0x0882FFA4(0x08B5F0C0, this+0x10, 8)` (PACKFILE entry 8 =
  `intro_credits`), `[0x08A83808] = -1`, utility module `0x08A6658C(0x108)`.
- Update: state `+0 == 1` waits for the load (`[+0x10] == 3`), then `+0 = 2`, `+4 = 1`, page index `+0x24 = 0`, page count
  `+0x28 = size / 0x7F800`, and **preloads PACKFILE entries 12 and 13** (`0x08830274`, the title paks). State `+0 == 2` runs
  pages (`+4` sub-state, `+8` frame counter from `0x08837A0C`, fade `+0xC`); Start/confirm skips a page once `+0x24 != 0`.
  After the last page: `+0 = +4 = 0`, returns 1; B then goes to state 0 and requests scene 1 (title).
- **Skip point:** ending the sequence from B (`0x08A832D4`, `[B+8] = 0`) while the player is still in state 1 hangs the
  game (title paks never queued). Ending it from the player update when `+0` becomes 2 (pak loaded, title paks queued) with
  the last-page exit works [CD]. Port: `wrappers60.inc boot_credits`, option "Skip intro credits" (`TTT_SKIP_CREDITS`).

### 87.3 char_select pak sections [CD]
- The opened `NN_char_select.pak` folder of every language menu has sections whose file numbers restart (`1_interface`
  1..40, renders, renders_ags...): 255 pak entries but only 112 distinct leading numbers. A count of distinct numbers is not
  an entry count (the session 81 restore tool got this wrong).

## 88. Session 83: change loader job and the transformation loop [C] static, [CD] confirmed in game

### 88.1 Change loader job handler `0x088553F0` (a0 = job; the job of 77.4) [C, CD]
- Job fields: `+8` state, `+0xC` (used by states 1/3), `+0x10/+0x14` object path args, `+0x18` chara, `+0x1C..+0x24`
  object args, `+0x28` costume, `+0x2C` variant, **`+0x2D` kind (0 = character pak, else object)**.
- State 0 (character): `0x089C6CA0(chara, costume)` at `0x08855440` (ra `0x08855448`) -> PACKFILE index; `0x08852854(index,
  [staging+0xC], [staging+0x3C])` starts the **asynchronous** read; state++ and **returns 0**. State 1: `0x08852768()` polls the
  read (1 = done), then state++ (returns 0). States < 0 or >= 3 return 1 (finished). Returning 0 without touching `+8` keeps
  the job waiting harmlessly [CD]: the port gates state 0 this way (`wrappers60.inc tw_wait`).
- On the PSP the read is async, but in the port the host serves `sceIoRead` synchronously: an uncached container stalls the
  whole game there (the "transformation stall").

### 88.2 Transformation action loop (handler entry `0x0897DC98`; reload code at `0x0897DD70..0x0897DE6C`) [C, CD]
- At action frame `+0x9A0 == 1`: RequestChara `0x08933D80(player [+0], chara +0x16EC, costume +0x16F0, variant +0x16FC,
  +0x1700, +0x1704, +0x1708)`.
- By current motion `+0x9B0`: `0x18F` intro (when `0x08915E70(f, 0)` ends -> `0x08915B6C`), **`0x190` the loop**: every tick
  `0x08916004(f, 0)` then **IsLoadedFor `0x08933E90(player)`**; when true -> `0x08915ACC(f, 0x191, 0.0)` (end motion),
  `0x08927754(f, 1)`, SetReady `0x08933EC4(player)`. Motion `0x191`: on BtlAnim_IsNew `0x089162CC` -> SetDone `0x08933EF4`.
- So the loop lasts exactly as long as the change job is not finished: delaying the job's state 0 lengthens the loop with
  no side effect [CD: Goku, Kid Trunks, Gotenks, GT Goku forms; 2 s extra each].
- RequestChara has 25 callers, IsLoadedFor 22 (`0x0893A49C..0x0893AA8C` battle start/partner region, `0x08972828`
  action 0x113, `0x08973244` beam, `0x089779B8..0x08977DA0` rush, `0x0897DDA0..0x089815BC` transformation-type actions).

## 89. Session 84: battle phases, pause, fighter manager word, music ring loop, savedata GETSIZE [C] static, [CD] confirmed in game

### 89.1 Battle phase manager and phases [CD]
- `[0x08A7D880]` = manager, `+0` current phase (55.2). Default phase table `0x08A7D884`, entries 0x18 bytes (`+0` pre-init,
  `+4` init, `+8` update, `+0xC` exit, `+0x14` Start handler):
  0 `0x08908608 0x0890867C 0x089087A8 0x08908980` Start `0x08905008` (skip); 1 `0x0890634C 0x08907D50 0x0890807C
  0x08906448` skip; 2 `0x08909384 0x089094F0 0x089094F8 0x089097D8`; 3 `0x08909814 0x089098C8 0x089098D0 0x08909B0C`;
  4 `0x08909098 0x0890912C 0x08909134 0x0890937C` Start `0x08904F30` (pause); 5 `0x08909E9C 0x0890A03C 0x0890A044
  0x0890A0D0`; 6 `0x089075E0 0x08907740 0x08907A88 0x08907C88` skip; 7 `0x08909C24 0x08909D64 0x08909D6C 0x08909E60`; 8 empty.
- Order seen in a free battle won by KO [CD]: 0 camera intro, 1 fighter intros, 2 team banners, 3 Ready/Fight, 4 combat,
  5 KO, 6 victory poses (Start skips), 7 the end menu (rematch, main menu...), then 99 (`0x63`, end) and the manager gone.
  The walker `0x08901E10` and the fighters' animation events keep running in phases 6 and 7.

### 89.2 Battle pause [CD]
- The phase 4 Start handler `0x08904F30` returning 1 opens the pause, and **it is not called while the pause is open**:
  its next call means the battle resumed (closing times 51..556 vblanks matched his pauses, also during the ulti
  minigame and the ulti animation).
- Pause page class: vtable `0x08A74D00` (8-byte entries, function at `+4`): `+0x14` loader `0x08A182A4` (50.3), `+0xC`
  `0x08A1763C`, `+0x1C` `0x08A173C8`, `+0x2C` `0x08A16CA4`, `+0x64` update `0x08A17D04` (reads `+0x9C`, tests the 64-bit
  flags `[0x08B48A20 + 0x5C60]` with masks `0x08A74F20/28`), `+0x7C` `0x08A1826C`, `+0x84` `0x08A18288` [C]. Not needed in
  the end (89.2 first bullet was enough).
- `[0x08B48A20 + 0x5C60]` is a 64-bit flag word set/cleared with masks from tables (`0x08A6B798` = `0x8000` used by the
  helpers at `0x08905494`/`0x089054DC`); 136 code sites touch it [C]. Which bit is "paused" was not resolved.

### 89.3 Fighter manager word +0x40 [CD]
- `[[0x08A7DBC8] + 0x40]` (the port's `psp_input_clash()`) is non-zero during almost the whole battle (every pause in a
  normal 1v1 saw it set), so it is not a clash/struggle flag. Manager: `+0` fighter count, `+4` base, stride 0x1A90;
  fighter `+4` team, `+0xC` active, `+0x2C` slot, `+0x1A34` life (78.2).

### 89.4 Music loops by reading the entry as a ring [CD]
- Answers 20.5: there are no loop points. At the end of a music entry the player keeps reading the same entry as a ring;
  the entry is `frames x 304 + 1` trailing byte, so after the wrap every frame the decoder receives starts 1 byte later
  (a port marker at entry offset 304*k arrives at offset 1 of the copied frame). Seen on `ost_battle_1` (4066 frames) and
  `ost_unused` (4261). Tracks that end without looping were not seen (menus fade or stop them first).

### 89.5 Savedata GETSIZE at boot [CD in 90.1]
- Boot runs savedata mode 22 (GETSIZE) at frame ~5 (59, 14.3). Confirmed in session 85: the title's default cursor
  ("Load" vs "New game") depends on that result (90.1).

## 90. Session 85: savedata GETSIZE, select grid cursor [C] static, [CD] confirmed in game

### 90.1 Savedata GETSIZE (mode 22) at boot [CD]
- The boot asks GETSIZE three times: gameName `ULUS10537`, saveName `DAT0`, `DAT1`, `DAT2`, fileName empty, buffer 0;
  each request has a size info block with **1 secure entry and 0 normal entries**.
- Result in the param block `+28` (common.result): **0 = data exists** (title cursor on "Cargar partida"),
  **`0x80110327` (RW_NO_DATA) = no data** (cursor on "Nueva partida"). PPSSPP answers RW_NO_DATA when the folder
  `gameName + saveName` does not exist (`SavedataParam::GetSize`), not the file.
- With "no data" the game checks the free space in the size info block and shows "Espacio insuficiente en el Memory
  Stick... se necesitan 160 KB... ¿Iniciar juego?" when it looks short. Layout (PPSSPP `PspUtilitySavedataSizeInfo`,
  pointer at param `+0x5FC` = 1532): `+0` numSecureEntries, `+4` numNormalEntries, `+8` secureEntries ptr, `+12`
  normalEntries ptr, `+16` sectorSize, `+20` freeSectors, `+24` freeKB, `+28` freeString[8], `+36` neededKB, `+40`
  neededString[8], `+48` overwriteKB, `+52` overwriteString[8]. Writing from `+0` (old port) clobbered the entries and
  left garbage where the game reads the free space.

### 90.2 Select grid cursor frame [CD]
- Grid page draw `0x089F9F34` (86.5), loop over 24 cells: the cursor frame (holder `+0x1C8`) is drawn on the cell whose
  id `0x08A0679C(row * 4 + col)` equals **`[grid + 0x1BC]`**; `[grid + 0x1B8]` is the first visible row. `0x08A0679C(i)`
  = word i of the cell id table `0x08A73EA0` (vanilla: 0, 13, 12, 14, 4, 5, ... 48 cells; the port's roster can
  relocate it, roster.inc `RO_IDTAB`).
- At `0x089FA23C` the draw copies **word +0 of the selection record** (`[[grid+0xC]+0x40]` vtable `+0xA0` with
  `[grid+0x68]`, 84.1) into `[grid + 0x1BC]` while the page anim states `[grid+0x48]` and `[grid+0x50]` are not 2.
  Record `+0` = cell id under the cursor, `+4` = menu number (84.1), `+0xC` colour.
- **Game bug (his item 43):** when the select opens for player 2/3/4 after player 1 chose, the record has `+4 = 0`
  (Goku: the big render shows him) but `+0 = 99` (no cell has that id): no frame, and Start (skip) gives a random
  character. The first move treats 99 as position 0 (moving right gave id 13 = position 1). Record `+4 = 70` (0x46,
  Random) passes briefly before 0. Port fix: handoff 27.2.

### 90.3 Select big render texture size [CD]
- The big render image is 264x172 game texels (`width0/height0`); the GE declares a POT space around it (85), so the
  served image is padded to 1024x512 at quality 2 (the 524288-pixel textures of the stall logs). Generated renders
  at quality 2 are 544x352 and are stretched to 528x344 (session 85 log `render: big 544x352 ajustado ... a 528x344`).

## 91. Session 86: battle voice subtitles, font style, partner command draw, main menu WLAN check, root slots [C] static, [CD] confirmed in game

### 91.1 Voice subtitle callback [CD]
- Registered as a sound-manager callback at `0x0885AA48` (`lui/addiu 0x0885332C`), called as `0x0885332C(kind, a1, snd, op)`:
  only `kind == 1`; `op` 1 = start, 3 = stop; needs the HUD container (`0x0885AC68` != 0).
- `0x0885311C(snd)`: character index `(snd - 0x1159) / 126` for `0x1159 <= snd < 0x33CD`, else -1. `0x08853154(snd)`: text id
  (system voices `0x355..0x3EB` -> `snd + 0x12C7`; character voices through the tables `0x08A7941C` (per character, 126
  bytes, -1 = none) + `0x08A7B690` (u16 base per character)).
- `0x0885320C(snd)` = centred: `0x355 <= snd < 0x3EC`, or a character voice with `(snd - 0x1159) % 126 < 43` (intro and
  victory lines). Centred start: `[0x08A7B71C] = text id`; stop clears it when equal. Init/reset `0x08853270`/`0x08853280`
  (-1), called from `0x0885AA28`/`0x0885AB8C`.
- Not centred: duration `t0 = trunc((0x08831CAC(snd) / 0x98) x 0.023220 x 30) + 5` (30 Hz frames; `0x08831CAC` = PACKFILE
  entry size), then container vt `+0xE0`(text id, `0x089D365C(0x0885311C(snd))`, a1 - 1, t0); stop = vt `+0xE8`(text id).
  The tab is `scoreboard.ags` (battle_ui AGS 88, state `50_btl_message_bg`). The port's WAV-backed voices hold 2048
  samples per 152-byte frame, so this duration is half (handoff 28.1).

### 91.2 Centred subtitle draw [CD]
- `0x08853290` (from the battle draw `0x0885ADC0` after the HUD root draw `0x089D070C`, skipped when `0x08857734()` = 8,
  story, which calls the overlay `0x08A8E528` instead): if `[0x08A7B71C] >= 0`: open list `0x08838054`, font begin
  `0x08832448([0x08A78EEC])` (call at `0x088532C4`, ra `0x088532CC`), `0x08834518(font, 240, 224, 0x0883EE74(id, -1))` (ra
  `0x088532F0`), font end `0x08832500`, close `0x08838120`, queue `0x08837F54(0x08B4E690, list, 0)`.
- The font begin enables states 9 and 4 and disables 0x15 but leaves the **depth test** as the 3D left it: the text is hidden
  by the map unless `sceGuDisable(1)` follows (port does it, handoff 28.1).
- `0x08834518` y = top of the first line; `0x088320CC(font, str)` = block height; lines split on `\n`, each centred.

### 91.3 Font style and partner command draw [C]
- `0x088321EC(font, style)`: copies 8 words of `style` into the current style `[[font] + 0x10000 - 0x76E8]`; word `+8` = text
  colour (ABGR, `0xFFFFFFFF` white), `+0x18` outline colour (`0xFF404040`), `+0x1C` mode (`< 4` also selects a table word).
  The bar name draw `0x089E6604` builds the same struct on its stack.
- Partner command draw `0x089EBAB8`: returns if `[o+0x7C]` is null, the virtual `+0x40` says hidden, or the fighter's
  `+0x1A5D` byte is set; for holders `+0x74` and `+0x78` copies into the instance: slot `+8 -> +0x34`, int offsets
  `+0x18/+0x1C -> +8/+0xC`, position, `+0x34..+0x3C -> +0x40..+0x48`, scale `+0x20/+0x24`, `+0x28`, **colour `+0x40..+0x4C ->
  +0x10..+0x1C`**, mask `+0x50`, then `0x089D1B94`. Without mask bit 2 the holder colour (alpha) is used.

### 91.4 Main menu Multiplayer item [CD]
- Overlay 17_11 main menu input `0x08A81DC0`: on confirm, `0x08A846D0(list)` (selected item, leaf) == 3 (Multiplayer) ->
  import `sceWlanGetSwitchState` (`0x08A66804`, call at `0x08A81EC8`); 0 -> notice box (`0x089BFDF4(0x9C)` + ctor
  `0x08A2B770`). In the port this first network import runs `net_init` (handoff 28.5).

### 91.5 battle_ui root slots [CD from his files]
- Root `0x0A` (`010_tex_empty.ags`, Shared `battle_ui/battle_ui/tex_empty.ags`, states `00_open`, `01_normal`, `02_close`, 15
  slots): `BTL_HP_MAIN_1P` (2, 13), `_2P` (-5, 219) 190x54, `BTL_SENZU_MAIN_1P` (380, 36), `_ENEMY` (398, 36), `BTL_RADER`
  (420, 4) 64x64, `BTL_UNIONSTOCK_1P` (35, 66), `BTL_COMMAND` (114, 261), `BTL_HARD_BATTLE` (332, 21) 94x19, `BTL_RESTTIME`
  (363, 5) 60x16, `BTL_DEFEAT` (291, 6) 150x16 (50x36 in open/close), `BTL_ABILITY_MAIN_1..4` (114/135/156/177, 3),
  `BTL_CHARGE_LIST` (-12, 144) scale 0.6.
- `BTL_DEFEAT` is filled by AGS 153 (`DEFEAT_1..3`, digit states `defeat_00..09`, RHG 154 en / 155 es): defeated-enemies
  counter. `BTL_HARD_BATTLE` by AGS 38 (`player01/02` with `10_1P..10_4P`/`10_COM` over `20_window`): "1P VS COM".
- Other battle_ui state names seen: `partner_hud.ags` (77) `00_open, 01_fusion, 02_potara, 03_w_chase, 04_w_blast,
  05_w_air_combo, 06_normal, 07_focus, 08_split, 09..12 fusion/potara 2 (+blink), 13_close, 50_window`; `partner_status.ags`
  `10_1P..10_4P, 10_COM`; `partner_state.ags` (133) `00_command01..01_command05`; `scoreboard.ags` (88) `10_challenge,
  50_btl_message_bg, 51_btl_message_bg close`.


## 92. Session 87: survival replacements, change queue, defeated counter, intro wait, voice channel end [C] static, [CD] confirmed in game

### 92.1 Clash event state machine and the survival replacement [C, CD]
- `0x0893A10C(state)` returns the next state; called from the clash event manager `0x0893BD50` (at `0x0893BED8`). Jump table
  `0x08A6D1A8` for states `0x0E..0x26` (25 entries; state `0x26` and out of range -> `0x0893B1C4`). Battle mode `0x08857734()`
  (= `[0x08B48A28]`) 3 or 12 = survival branches at the start (`0x0893A148`).
- Survival wave change seen [CD]: `0x0E -> 0x0F -> 0x10 -> 0x11` (request of the first replacement from `0x0893A4A4`) `-> 0x1B`
  (waits IsLoadedFor `0x08933E90([s2+0x14]+0)`, then SetReady, copies member data `+0x15C`/`+0x1AC` of the member table) `-> 0x1C`
  (SetDone of the first, then `0x089493E8(f)` and RequestChara `0x08933D80(f, +0x9D8, +0x9DC, +0x9E0 byte, +0x9E4, +0x9E8, +0x9EC)` for
  the second, `f = [[0x08A7DBC8] + 0xCC + 0x10]`) `-> 0x1D` (waits IsLoadedFor of the second, then SetReady). The second fighter's
  next form lives at `+0x9D8..+0x9EC`; `0x08936E5C(f)` builds a request from `+0x1724/+0x1728` (next character, costume).
- [CD, port] In the port the second request is consumed by the queue (read index advances, state 0) without a load job, so
  `0x1D` waits forever (the KO'd enemy lies down, camera locked). The queue code translates correctly; the real cause was not found
  (the trace that would name the caller was flooded by empty pops). The port re-issues the 0x1C request when 0x1D runs with the
  queue idle (handoff 29.1). The same happens with original bars and without the transformation wait.

### 92.2 Change queue internals (`[0x08A7DBC8] + 0x198`, layout in 77.3) [C, CD]
- Update `0x08933CF4` (from `0x08912190` inside `0x08912128`, the battle step; it runs only while the 64-bit battle flags
  `[0x08B48A20 + 0x5C60]` match the masks `0x08A6BD58/0x08A6BD60` = bits `0x100` (pause) and `0x2000` (loading) clear): state 5 ->
  state 0, loaded 0, cur 0; if cur == 0, pop `0x08933C6C` (returns the next request or 0 when write == read; read index & 0xF) ->
  cur, state 1, time stop `+0x253 = 1`.
- Taken `0x08933E40` (state 2, from `0x08997D68` called by the job builders `0x08854414`/`0x088542F4`), loaded `0x08933E64` (state 3,
  `+0x250 = 1`, from `0x08997D84` called by the job handler), ready `0x08933EC4(player)` state 4, done `0x08933EF4(player)` state 5
  (both only when `cur.player == a0`). IsLoadedFor `0x08933E90(player)` = `+0x250` when `cur.player == a0`.
- Has-request `0x08997C18(slot)`: cur != 0, `cur+4` (kind) == 0, `cur+0 == slot`, state 1. Job builders run in the battle frame
  `0x0885AC80` (`0x08854414` character jobs, `0x088542F4` object jobs) one per fighter slot.
- Flags seen in survival [CD]: `0x200`, `0x400`, `0x800` set during scenes, never `0x2000` at the stuck moment.

### 92.3 Round timer class = survival defeated counter [C, CD]
- Class load `0x089F4C8C` (vtable around `0x08A72FF4`): mode 3 or 12 -> slot `BTL_DEFEAT` (`0x08A73018`) and digit slots
  `DEFEAT_1..3` (`0x08A73040/4C/58`); otherwise `BTL_RESTTIME` (`0x08A73024`) and `resttime_1..3` (`0x08A73064/70/7C`). Digit
  slot handles at `+0x84..+0x8C`; the digit group `[+0x94]` gets `+0x28 = this + 0x84` (slot array), `+0x2C` count, `+0x34 = 0`.
  Draw `0x089F4990`. So any port change to the round timer digits also moves the defeated counter [CD: session 87 bug].

### 92.4 Phase manager block and the fighter intro wait [C, CD]
- Phase update `0x08905388`: entry of `[[0x08A7D880] + 0x104]` (0x18 bytes per phase) called through `0x0890510C(fn, phase)`,
  which copies the Start handler into `m+4` and calls `fn(m + 4)`. **Block `b = m + 4`: `b+0` Start handler, `b+4` sub-state
  (= `m+8`), `b+8` fighter index (= `m+0xC`), `b+0xC` (`m+0x10`, != -1 selects the voice check variant), timer at `b+0x40`.**
- Phase 1 update `0x0890807C` (jump table `0x08A6BC50`, sub-states 0..8; 0/1 -> `0x08908194` for the current fighter, then 4/5
  and 8 for the next ones): waits `0x08995B80(fighter)` (motion `+0x9B0` in 0x181/0x183/0x184 or 0 = intro loop reached), then the
  voice: `0x08907D24(fi)` / `0x08853044(fi)` = `0x0883A7F4([0x08A78EE8], fi + 1) == 0` (channel fi+1 not playing); otherwise
  `0x089CFAA0(b+0x40)` timeout (about 12 s [CD]). Phase 6 update `0x08907A88` has the same structure (jump table `0x08A6BC00`).
  `0x08853044` callers: phases 1 and 6 plus `0x08942DD4`, `0x089CC30C`, `0x089CC5B0`.
- Seen [CD]: Goku sub 1 from 23 ms, motion 0x180 -> 0x181 at 2185 ms, advance only at 12169 ms (timeout) before the port fix.

### 92.5 AT3 player channel states and end [C, CD]
- Player thread function `0x0883ABC8` (one of four copies, 20.2): channel state `+0x38`, jump table `0x08A68D90` (states 0..8;
  4 = playing at `0x0883B30C`). Is-playing `0x0883A71C` reads `[[obj+8] + 4*ch] + 0x38 != 0`.
- State 4 leaves to 7 (end) only when the ring bytes left `+0x60` reach 0 with the reader flag `+0x54` 0 or 3. The ring is fed
  at `0x0883B6C0..` (`+0x5C` base, `+0x64` size, `+0x68` cursor, `+0x60` left); start `0x08839300` sets `+0x38 = 1`, `+0x60 =
  0x08A68CA8` (a pointer, later replaced), reset path `0x08839560` (`+0x30 = 4`, `+0x5C8 = 3`).
- [CD, port] With WAV-backed voices the channel stays in state 4 after the decoder is released (`atrac: liberado`), so no end
  event (callback `0x0885332C` op 3) arrives until something stops it; the intros wait for the 12 s timeout and the centred
  subtitle (global `0x08A7B71C`) is never cleared. Why `+0x60` never reaches 0 is not known (reader side over port-served entries).
  The port stops the channel with `0x0883A5A4(mgr, ch)` once the entry's real duration has passed (handoff 29.4).
- Voice sound callback `0x0885332C(kind 1, a1 = channel, snd, op)`: battle voice lines use channel 1 (P1) or 3 (opponent) [CD].

### 92.6 Battle voice line and the speaker [C, CD]
- `0x088490D0` (animation event handler): group `[[0x08A7F778] + 0xF84]`, line from `0x089C6E8C` -> `0x089CACAC`, id
  `0x089C6EA8(group, line)` -> `0x089CAD24` (range table `0x08A70838`), start `0x0883A430(mgr, 1, 1, id, 0, 0)`.
- [CD] Reading `entity_of(fighter) + 0xF84` gave 0 for all fighters: `[0x08A7F778]` is not the fighter entity (unknown object).
- [CD] **The sound id is the PACKFILE index of the voice entry**: its folder (`Characters/<name>/...`) identifies the speaker; the
  port compares it with the character folder of the fighter's model pak (works for WAV and original voices).

### 92.7 Font style shadow [CD]
- Style fields used for subtitles (58.5/91): `+0xC = 1` shadow on, `+0x10/+0x14` offsets 1/1, `+0x18 = 0xFF000000` black;
  set with `0x088321EC` before `0x08834518`, restored after.

## 93. Session 88: special camera smoothing, VFX types 0x0A and 0x10, attack node end [C] static, [CD] confirmed in game

### 93.1 Fighter special camera (mini-camera aimed at bones) [CD]
- Active while combatant byte `+0xECE` or `+0x1070` is set (`0x0898F22C` returns 1 = priority for `0x089ACCC4`, 45.3).
  Combatant `+0x460` eye, `+0x470` angles (X, Y, Z radians); `0x0898F130` copies both into camera `+0x260/+0x270` (50.6).
- `0x08919674(combatant)` (called by the fighter update at `0x0890D648`, once per battle tick, 60 Hz with the base layer):
  builds the target angles on its stack, then if smoothing is enabled (`+0xEC8/+0x106A` and `+0x120D/+0x13AF` clear) does
  `angles += (target - angles) * k` with VFPU (`0x08919A18..0x08919A34`, `vsub`, `vscl`, `vadd`), else copies the target.
  The eye is computed after by `0x089AC748` from the angles and the target point (this is the `+0x460` writer) [CD by watchpoint].
- `0x089167E0(combatant)` returns `k` and stores it at `+0x450+0x94`: default 0.5; while the countdown `+0x450+0x9C` > 0 it
  decrements it and uses 0.2; flags `+0xECA|+0x106C` -> 0.3 (countdown cleared), `+0xECB|+0x106D` -> 0.25, more cases follow.
  Only caller `0x08919A08`. Factors and countdown are per 30 Hz tick: at 60 the transition ran 3x faster in time [CD].
- Port: wrapper converts `k` to `1 - sqrt(1 - k)` and holds the countdown on odd ticks at 60 (handoff 30.1) [CD].

### 93.2 VFX per-type modules [C]
- Destroy dispatcher `0x0889AF68`: `switch (type)` table `0x08A6ACF0` (19 entries). Types with a module: 0, 2, 5, 9, 0x0A, 0x0C,
  0x0E, 0x0F, 0x10, 0x11, 0x12. Creation of type 0x0A at `0x08899804`.
- **Type 0x0A**: descriptor `0x08A7CF60` (update `0x088E2448`, init `0x088E0460`, destroy `0x088E3A74`, post `0x088E2758`,
  `+0x10` `0x088E3A58`, draw `0x088E367C`); destroy case `0x088E3C78`. The draw copies `[0x08A7E25C]+0x140` (camera matrix) to
  the global `[0x08B48A18]`, adds the emitter origin (data `+0x40`) to each particle (`vadd.q`), and `0x088E31D0` projects 4
  corners on the CPU (`vtfm4` with `[0x08B48A18]`, divide, `vf2iz` scale 4 = 12.4 screen units, offsets `0x7100/0x7780` =
  1808/1912), culls when any coordinate is <= 0 or >= 0x10000, and queues the quad in the ordering table (`0x08808758`, key from
  z). Born at beam clashes (33.4).
- **Type 0x10** ("iluminación" in his editor): descriptor `0x08A7D158` (update `0x088E94EC`, init `0x088E8754`, destroy `0x088E8AB4`,
  post `0x088E8AC0`, `+0x10` `0x088E8AC8`, draw `0x088E8AE4`); destroy case `0x088E8E98`. Data (`node+0x38`): `+0x90/+0x94/+0x98`
  **colour** 0..255 as floats (fades), `+0xB0` flags (bit 0x20 tests `0x0887BF70`, bit 8 gates the draw), `+0x34` record (byte 5
  count, word 0 bit 2 selects `0x088E8454` vs `0x088E8178`). Draw: camera matrix to `[0x08B48A18]`, then `0x08881794` (bit 1 of
  the record word, sizes x 1/16) or `0x0888131C`; vertices go straight into the open list through libgu memory `0x0882F934`
  (`0x088085EC` writes them) [C].
- Type 0x10 GE state [CD]: 3D quads prim 5, z ~6200, GEQUAL (func 7), no z write, blend 0x0A6/0x076; **full-screen through-mode
  quads** (s16 positions, z = 0xFFFF, GEQUAL, blend 0x2A6/0x0A6). Through-mode z is unsigned on the hardware (PPSSPP
  `Step_PosS16Through`), so the flashes cover the whole scene.

### 93.3 GE lighting registers used by the port [C from PPSSPP]
- Light position 0x63.. (LX/LY/LZ), direction 0x6F.. (LDX..), attenuation 0x7B.. (LKA/LKB/LKC), spot exponent 0x87.. (LKS),
  cutoff 0x8B.. (LKO), colours 0x8F.. (LAC/LDC/LSC). Attenuation `1/(a + b d + c d^2)` clamped 0..1 scales ambient, diffuse and
  specular of point and spot lights; spot `dot(dir, L) * rsqrt(|dir|^2) >= cutoff` then `pow(., exp)`. No point/spot light seen
  in battle (no `ge: luz` line in his tests).

### 93.4 Attack node end (lead for 52b) [C]
- The attacker leaves the launch loop when the attack's task node dies: the destructors of 14 attack classes (33.4) call
  `0x08894ACC`, which sets combatant `+0xEA0` (one-tick flag block 33.6). Hence a blast whose node lives on after its hits
  keeps the attacker in the loop (his item 52b). Mapped in 94.1.

## 94. Session 89: attack nodes and hits, fighter colour effects, close camera silhouette [C] static, [CD] confirmed in game

### 94.1 Attack classes, lifetime and hits [CD]
- Spawner `0x08894D14` (from `0x08894E50`): record = attack instance `s1` (`+0` fighter id, `+0x28` spec = the character's
  blast_params entry); class = table **`0x08A7C044` + 12 * (spec byte `+0x0D` + 1)** (`-1` -> row 0), word `+4` = descriptor:
  row 0 `0x08A7C0E0`, kind 0 `0x08A7C5A8` (beam/blast, update `0x088A1AC0`), 1 `0x08A7C110`, 2 `0x08A7C5D8`, 3 `0x08A7C488`,
  4 `0x08A7C6D0`, 5 `0x08A7C4E8`, 6 `0x08A7C578`, 7 `0x08A7C4B8`, 8 `0x08A7C670`, 9 `0x08A7C6A0`. The spawner writes the
  lifetime in ticks to **`spec+0x28`** (seconds x 30) and creates the control slot node (`0x088A53A0`, class `0x088A7870`).
- Instance pointer inside the node data by kind: 0/1/8 `+0x90`, 2 `+0x5E0`, 3/9 `+0x60`, 4 `+0x524`, 5 `+0xA0`, 6/7 `+0x80`.
- Kind 0 data: `+0x00` state flags (`0x40` charge, `0x10` launched, `0x2000` impact, `0x20` contact, bit 0 end phase with timer
  `+0x18` vs `+0x1C`, bit 1 kill next update -> `0x089026CC`), life counter **`+0x2A4`** (also `+0x2C4`, `+0x2E4`) +1 per tick
  from launch; at `spec+0x28` the node ends. Measured: 60 and 75 ticks, 1.1-1.9 s after the last hit.
- Spec bytes seen: `+0x00` u16 id (`0x012C`, `0x0268`), `+0x02` u16 damage base (`0x0226`, `0x0384`, copied to hit info `+0x0C`),
  `+0x04` type (0 = no attacker release), **`+0x0A` = hits - 1** (5 for 6 hits, 3 for 4) [CD by behaviour], `+0x30` 1.0,
  `+0x34` 37.04.
- Hits: every hit goes through the victim's hit receive **`0x0892424C`(a0 victim combatant, a1 record, a2 hit info, a3 kind)**
  (called from `0x08924998` at `0x08924D64`); hit info `+0x70` attack node, `+0x74` attack instance. a3 = 3 normal hit, 0xE/0xF
  heavy/final hit. Damage `0x08928060(a0 victim, a1 amount, a2 flags, a3 attacker or -1 = victim +0xD14)` writes life `+0x1A34`
  (from `0x089245DC`); the training regeneration writes life from `0x08927514`.
- Release of the attacker: `0x08894ACC(fighter id)` sets combatant `+0xEA0`; calling it early (port `be_*`) ends the launch loop
  and plays the out animation correctly [CD].
- The kill function `0x089026CC(node)` only sets node byte bit 0; the walker unlinks and destroys.

### 94.2 Fighter colour effects in the fighter draw `0x0880CAF4` [CD]
- Fighters draw with lighting off and `tfunc 0x104` (ADD): the material ambient (`0x55`, alpha in `0x58`) is added to the
  texture. Ambient source `s1`: render flags `0x40000` -> `0x804000FF`, `0x400000` -> `0x80FF4466`, then effect A
  `0x089B2E7C(ent)` (block `[ent+0x16A0]+0x1A000`: colour vector `+0..+0xC`, intensity `+0x10`); else effect B
  **`0x089B303C(ent)`** = team glow: enable byte `+0x1C`, phase `+0x18` (ping-pong 0..2), lerp of `[ent+0x91C]+0x10..0x12` to
  `+0x14..0x16`, alpha 16. Flag `0x800000`: grey pulse from the frame counter (sin). Flag `0x80000`: diffuse FFFFFF, alpha FF.
- Team glow on/off: `0x089B2F20(ent, on)` from `0x0892C5E0` (combatant flags `+0xDDD`/`+0xF7F` turn it on, `+0x1121`/`+0x12C3`
  off; `0x089B2F78` = is on). Seen only in 2v2, on one team (J1 and partner).

### 94.3 Render flag builder and the close camera silhouette [CD]
- `0x089AECE0(ent)` runs every frame: block = `[ent+0xB10]` = `ent+0xA70` (memset 0x50), flags `+0` copied from `ent+0xA60`
  (`0x10010016` in normal combat), `+0x40` a camera distance (~39 normal, 18.7 with the mini camera).
- If **`ent+0xA60` bit `0x02000000`** (set by the mini camera aimed at a bone) it builds the model box with the VFPU, scales it by
  **2.2** (`0x089AEE1C`) and tests the camera point (`0x089AEE8C..0x089AEF34`); inside -> flags `&0xFF00FFFF | 0x200000`, then
  `0x089AE834`, clears bit 3, and clears bit 4 when `+0x40 >= 400`.
- Fighter loop `0x0880BD3C`: flag `0x200000` -> `0x0880B920(1)` arms the pass `0x0880B930` (no depth, no texture, blend,
  stencil test equal) that paints a flat colour over the fighter; clears flag bit 2 when `+0x40 >= 650`. Fighter draw: flags
  `0x300000` -> `PMSKC 0xFFFFFF` (colour writes masked, `0x0880D0CC`); flag bit 2 -> stencil value per part (bones 0x0E, 0x1C,
  0x1D, 0x3A, 0x3F; `STENCILTEST` `0xDC`). Result: the flat translucent silhouette with the camera close.

## 95. Session 90: map drawing, animated map parts, fighter group bone slots [C] static, [CD] confirmed in game

### 95.1 Battle map lists [CD]
- Every battle pass CALLs the prebuilt map list in VRAM **`0x041E0100`** (same address on every map tested: wasteland, mountain
  road, Namek BT3 port). Inside it, CALLs to per-part lists in the heap (`0x0A8xxxxx`). Measured per 600 passes: 1738 to 6759 map
  prims, all static (UV offset/scale, TBP, CLUT, texture and vertex data never change; world matrix changes only with the camera,
  because the world matrix carries the camera, 68).
- Map draw states [CD]: blend `0x76` (2·As / 1−2·As, PS2 style), GEQUAL depth; sky = parts with depth test off and alpha test
  GREATER 0x08; base layers alpha test GREATER 0x78 with depth write; overlay layers (fades between surfaces) depth test without
  depth write (pass only at equal depth: needs the 16-bit depth tolerance of the PSP).
- List builders (write UOFF/VOFF -48, USCALE/VSCALE 48 = the map UV convention): `0x08806BB8` (called every frame from
  `0x0880740C`), and the header block inside `0x0880740C` itself. `sceGuTexOffset` = `0x08A64784` (callers `0x088C84E0`,
  `0x088F7E4C`, both with offset 0: not the map).

### 95.2 Animated map parts (BMA7 group 7: rivers, skies, flowing water) [CD]
- **`0x0880740C`** (caller `0x0885AD64`) draws them every frame outside the VRAM list: global `[0x08A7E678]+0x24` = lists,
  `+0x30` and `+0x38` = `{u32 count, u32 array}` of part records (`[rec+0] == 1` filter, `+8` part display list, CALLed).
- Part record **`+0x1C` = `{s8 speedU, s8 speedV, u8 phaseU, u8 phaseV}`**. Per draw (`0x088078A4..0x088079CC`):
  `phase = trunc(phase + speed * 0.1)` wrapped 0..255 (`f30` 0.1, `f20` 255.0), written back to `+0x1C`; the packet gets
  `UOFF/VOFF = phase * (1/255) + (-48)` (`f28` = 0x3B808081, `f24` = -48), command words at `t1`/`t1+4` (e.g. `0x08C01270/74`).
  Mountain road river: speed 50 -> 5 phase steps per draw. **The step is per draw, so at 60 fps it ran twice as fast** (item 86).
- Port fix: wrapper `0x0880740C` restores the `+0x1C` words after the call unless 2 vblanks passed since the last step.

### 95.3 Fighter group record, several bone slots [C, CD with BT3 skirts]
- Fighter draw loop `0x0880D478` (and the twin at `0x0880DA64`): group record 16 B = `{u16 count, u16 slots, u8 bone id[4],
  VTYPE word, vertex offset}`. For each slot k < slots: bone id `[rec+4+k]`, matrices `id * 128` = **two 64-byte matrices per
  bone (the bone and its parent pair)**, emitted as BONEMATRIX data (`0x2B` words). VTYPE weights = 2 x slots, weight pair
  `(w, 1-w)` per slot. The port's BT3 loose triangles (skirts, capes) use 3 slots per triangle and draw correctly [CD].

## 96. Session 91: BT3 fighter shading and glow, decoded for the port's "Cel BT3" (BT3 decomp `z3xox/Tenkaichi3Decomp` + his files `Goku_4_1p.pak`, `Vegeta_2_1p.pak`, `resident_battle_param.pak`) [C] decomp, [CD] his files and in game

### 96.1 Shading layer blend: SUBTRACTIVE (corrects 66.5 and 67.1) [C, CD visually]
- `ObjDraw_SetLight` (`src/sys/gfxm_d_c.c`) picks the light per view flags. Normal battle (flag `0x10000`): light = `BtlObjLight_GetDir`
  (stage vector B, `BtlObj_UpdateAll` -> `BtlStage_GetLightVecB` every frame; default `(0.34, -0.006, 0.941)`), FRAME_1 mask
  `0xFF000000`, **ALPHA_2 `0x8000000062` = `Cd - Cs * FIX/128` (FIX 0x80): the shading CLUT colour is SUBTRACTED from the textured
  layer 0**. Only flag `0x80000` uses `0x48` (additive, with the grey 808080 CLUT of texture 1). Flags `0x20000` (camera light) and
  `0x400000`/`0x40000` (rim from camera to node 3 + 0.7 camRight) also subtract.
- Layer 0: model texture, vertex colour = `view->color` = 128 (texture as is). Layer 1: TEX0_2 PSMT8 256 wide at TBP `raw + 0x3D40`,
  CBP `raw + model->clutTbp`, u = 0.5 + 0.5 x (-L . N) with N skinned by the same bone pair (VU1 program 0), v = 0.
- Result: shadow side = texture minus the CLUT colours (darker and hue shifted: hair `FFF59D - 246E6F = DB872E`, gi `ECA220 - 2A2715`),
  lit side = plain texture. Confirmed in game by the port's "Cel BT3" against his PCSX2 screenshots.

### 96.2 Light texture (`resident_battle_param.pak` member 1, texture 0, CT32 128x2, TBW 2 at TBP 0x3D40) [CD]
- Re-read through GS memory as PSMT8 TBW 4 (GSdx blockTable32/8, columnTable32/8) row 0 = **exactly 255 - x for x = 0..255** (rows 0
  and 1 equal; two 1-step glitches at 36/37 and 210/211). The ramp is linear; the 16 colour bands of a shading CLUT are 16 equal
  steps of u. Texture 1 = CT32 16x16 (grey 808080 alpha 0).

### 96.3 Shading CLUT per group [CD on his paks]
- BT3 group header (chain walker, `bt3.h walk`): TEX0_1 at `+0x14` (register 6 at `+0x1C`), **TEX0_2 at `+0x24` (register 7 at
  `+0x2C`)**, vertex count u16 at `+0x34`. TEX0_2: TBP 0, PSM 19, CBP = 4 x slot. Shading CLUT = CTEX entry 11 image `clutFirst + slot`
  (16x16 CT32, CSM1: logical index i at position `(i & ~0x18) | (i & 8) << 1 | (i & 16) >> 1`). One slot per base material (CBP of
  TEX0_1 = CTEX image index). Goku SSJ: clutFirst 16, count 10; hair materials 13-15 slot 8 (`00456D/246E6F`), gi 0/3 slot 1
  (`2A2715/5F4F13/816317`), skin 4-7 slot 3. Vegeta SSJ: clutFirst 14, count 4. Coloured entries are logical 7..55 = the dark end.
- The 16x16 CLUTs also cover face entries (their groups carry their own TEX0_2).

### 96.4 Model header fields (decomp `include/sys/gfxm_d_c.h ObjDrawModel`) [C, CD values]
- `+0x0C flags` (`0x1000000` lit from the camera with colour flag C), `+0x4C faceTex`, `+0x4D fadeTex`, `+0x4E texFirst`, `+0x4F texCount`
  (uploaded every frame), `+0x50 clutFirst`, `+0x51 clutCount` (shading CLUTs, uploaded to clutTbp when the object has colour flag
  stage/A/0x40000/0x400000), `+0x52 fadeFirst`, `+0x53 fadeCount`, `+0x58 tbp`, `+0x5C cbp`, `+0x60 clutTbp`, `+0x64 fadeTbp`,
  `+0x68 fadeCbp`, `seamOfs` = the loose triangle section (skirts, capes; port `bt3::loose_tris`, s90): `{vtxCount, triCount, vtxOfs,
  triOfs}`, vertex 0x70 B, triangle 0x20 B `{idx[3], pad, tex0Base, tex0Shade}` (only the first triangle's TEX0 pair is used).
- Distance fade pass (`BtlObjDraw_DrawModelFade`, VU1 program 1): parts with flag bit 0, only while the view fade flag is set; Goku
  and Vegeta have fadeCount 0. Not ported.

### 96.5 Object glow (`ObjGlow_Draw` -> `GfxPost_DrawGlow(10, 0x80808080, 0x80808080)`, after the outline in `BtlObj_BeginDraw`) [C, CD]
- Every texture entry of the CTEX (64 B, entries at file `+0x20`): **`+0x2C` = material slot, `+0x2D` = glow strength (0..0x80)**
  (`BtlObjMdl_InitAlphaSlots`: also writes `slot + row` into the alpha of palette entries 24..39, the frame alpha = material id).
  Per object `alpha[slot] = model alpha + alphaAdd` (max 0x7F); colour flag B/C/black override it.
- Pass: frame alpha -> glow strength through a 256-entry CLUT (white, alpha from the table); the frame weighted by it is copied
  halved to a 256x256 page (ALPHA 0x44), halved to 128 and 64, 10 bilinear blur passes at 64x64 (50/50 with a 1-texel shift),
  up to 256 and **added to the frame (ALPHA 0x68, FIX 0x80)**. Gives BT3's brighter, yellower lit side and the soft halo.
- Values: Goku SSJ gi/hair `3C`, blue `4B`, skin `1E`, material 12 `64`; Vegeta SSJ suit `64`, hair `50`, armour `14`.
- Measured (his screenshots, same pose): BT3 gi lit `F8C020` / shadow `E89008`, port without glow `E8A020` / `C07808`; the glow
  adds about 16% of the colour on a fighter of that screen size.

### 96.6 Other BT3 references found
- Post effects list (`src/sys/gfxm_a.c`): pan blur (camera speed), depth tint, glow; `StgGlare_*` (sky glare, stage section +0x48):
  candidates for Extra 2 (sun flare, distance haze).
- `BtlObjLight_SetDir`: half vector = normalize(dir + (0, -1.6, 0)) (used by the flat shadow).

## 97. Session 92: BT3 stage post effects and TTT MAPD (BT3 decomp `z3xox/Tenkaichi3Decomp` + his `8_Planeta_Supremo.PCK2` / `27_Planeta_Supremo.PCK1`) [C] decomp, [CD] his files

### 97.1 The "depth byte" of BT3 post effects is the frame alpha [C]
- `GfxPost_CopyAlphaToDepth` (`src/sys/gfxm_b.c`, called first in `BtlObj_BeginDraw`) copies the colour buffer alpha into the spare
  top byte of the PSMZ24 depth buffer (page 0xE0, texture block 0x1C00); post passes read it as PSMT8H (TEX0 `0x25B20000`: PSM 0x1B,
  TBW 8) through 256-entry CLUTs (`GfxPost_DrawDepthClut*`). `BtlObjDraw_Draw` clears the frame alpha to 0xFF before the objects
  (`Gfx_ClearScreen(0xFFFFFF, 0xFF000000)`); fighters write their alpha ids (`BtlObjMdl_InitAlphaSlots`, 96.5).
- BT3 map vertices (BMA3, 48 B, A at +0x1C, 0..128) [CD on `8_Planeta_Supremo.PCK2`]: 31430 vertices, 25067 with A = 128, the rest
  0..115 (transparent parts). Sky = byte 0xFF, scenery ~0x80, fighters their ids [C-1: stage draw order after the clear inferred].

### 97.2 `StgDepthTint` (stage section +0x40, 2 entries: air, under water) [C]
- Entry 16 B: `s32 flags` (1 on, 2 additive, 4 byte 0xFF -> transparent), `u8 r, g, b, a`, `u8 key[3][2]` (x, z). Medium 1 when
  the camera Y (world Y points down) is above the water level (`BtlStage_GetWaterLevel`), never in split screen.
- `StgCurve_Build` (`src/battle/stg_c.c`): table = 0 up to key0.x; two segments `StgCurve_AddSegment` with `Vec3_Hermite`
  (h0 = (t-1)^2 (2t+1), h1 = t^2 (3-2t), h2 = (1-t)^2 t, h3 = (t-1) t^2), tangents only on key 1 (tanIn = norm(k2 - k0) x |k2 - k1|,
  tanOut = norm(k0 - k2) x |k0 - k1|; segment 1 uses t0 = -tanOut); one table entry per step (steps + 1 per segment, count capped
  at 255), rest = last value; z clamped 0..255, stored z/255.
- Additive CLUT colour = int(table x rgb/255 x 128 x a/255), alpha 0x80, ALPHA 0x48 (Cs x As + Cd). Blended: colour rgb x 255,
  alpha = table x 128 x a/255, ALPHA 0x44.

### 97.3 `StgGlare` (stage section +0x48) [C]
- `{s32 flags (1 on, 2 track), s32 step, u8 max, hold, min, alpha}`; defaults off, alpha 0x40, step 0x20, max 0x80, hold 0x50, min 4.
- `StgGlare_Update`: track -> project `BtlStage_GetLightVecA` (light A = a POSITION, w = 1) with the screen matrix; on screen (z > 0,
  inside the view scissor): state < 2: level += step, reaching max -> state 2; state 2: level -= step down to hold. Off screen:
  level--, state 0, floor min. No track: level = max. `StgGlare_Reset`: level = step.
- `StgGlare_Draw`: clear frame alpha, CLUT (white; alpha 0x80 for byte 0xFF, `alpha` for every other byte) by depth byte with ALPHA
  0x44, then `GfxPost_DrawGlow(10, 0x80808080, level x 0x010101)`: frame x alpha into a 256x256 page, halved to 128x128 and 64x64,
  10 passes (rounded to even) between two 64x64 pages, bilinear, every other one shifted by one texel diagonally, 50/50 with what is
  there; back up to 128 tinted with `level` and 256, added to the frame (ALPHA 0x68, FIX 0x80).

### 97.4 `StgPanBlur` (stage feature 0xD) [C]
- Per view: camera displacement d per frame (inverse view translation, y zeroed): 1 <= d < 2.5 strength +0.1, 2.5 <= d < 4 -0.15,
  d > 4 +0.1, d < 1 -0.15; clamp 0..1. Side = (cross(prev dir, cur dir)).y x 100 clamped +-1. Two layers, x offset (i + 1) x side,
  alpha 101 x strength - 32 i. CLUT grey, alpha 0x80 - byte/2 (fighter ids blur, the sky 0xFF barely).

### 97.5 TTT `MAPD` = BT3 `StgDataA` [CD on his files]
- MAPD (PCK1 member 1, LE): `+0x10` 19 pairs `{count, offset from MAPD}` with the BT3 offsets: `+0x18` light (vec4 A position,
  vec4 B direction), `+0x40` depth tints (2), `+0x48` glare (1). Planeta Supremo, BT3 PCK2 and TTT PCK1 byte-equal in these blocks
  except **flags: BT3 3, TTT 2**; TTT's original `00_map_wasteland` also has 2. Values in handoff 34.3.
- `[0x08A7E278] + 0xDF270` (64.5 "sun block") read `(0, 0, -1)` / dir `(0.192 -0.912 -0.363)` on Planeta Supremo: it is not the
  MAPD light A/B of that map [CD].

### 97.6 Other
- `GfxLens_*` (`gfxm_b.c`, `GfxLens_Start(pos, life, rgba, blend, size)`, `GfxLens_SetHold`): a BT3 lens sprite module; callers
  not checked.
- BT3 file ids (`docs/systems/files_and_assets.md`): stage model single screen `0x171 + stage` (pzs3us1.afs index id - 1), split
  screen `0x198 + stage`, stage sound bank `0x14E + stage`.

## 98. Session 93: battle camera, MAPD sun axis, sky draws, pan blur, water mesh (port logs on his machine + BT3 decomp) [CD] his logs, [C] decomp
- **GE matrices in battle (confirms 68.2):** one GE view hash (`7FBC62B5`) for every draw of a battle, eye (0 0 0): the view is the
  Y/Z flip only. Any screen projection of a world point must use the game camera `[[0x08A7E25C]+0x40]` (4x4 row vectors, world ->
  eye, `C[15] = 1`), then the GE view (flip), then the GE projection (`m[0]` 1.81, `m[5]` 3.15, `m[11]` -1) and the GE viewport
  (`0x42..0x47`, offset `0x4C/0x4D`). Eye = `-(t . row_j)`; forward = column 2 `(C[2], C[6], C[10])`.
- **MAPD light A (sun position) is stored Y up**, like the water level: world = `(x, -y, z)`. Proof: with it the sun lands in
  the upper sky of Planeta Supremo and BT3's glare cycle runs (level 23 -> 133 -> 80 with the map's step 3, max 134, hold 80).
  `(x, y, z)` put it under the ground; `(x, -y, -z)` jumped off-screen or behind the camera in the same frames.
- **Sky draws (kaioshin, port job order per frame):** 1 `0x0A875710` dome (10000-17000 units, vertex alpha 255), 2 `0x0A8BDB50`
  clouds (alpha ~53), 3 `0x0A8CDF50` far layer (6300-9000): all depth write OFF, depth test on; 4 `0x0A8D5F90` (4-6 tris,
  ~5300 units, depth write ON, depth test OFF: a far billboard, near the sun position); then the terrain `0x0A8E6390` and the rest
  with depth write. So "depth untouched" = sky in the port. Wasteland (TTT original) sky draws were not logged.
- **BT3 `StgPanBlur_UpdateView` [C]:** camera matrix inverse of `world2view2`, translation Y forced to 0; move = |prev - cur|;
  strength +0.1 (1 <= move < 2.5 or move > 4), -0.15 (2.5 <= move < 4 or move < 1), clamped 0..1 (returns 0 = no draw at 0);
  side = (cross(norm(prev), norm(cur))).y x 100 clamped -1..1; layer i (0, 1): x shift (i + 1) x side, alpha maxAlpha (101) x
  strength - 32 i; CLUT alpha 0x80 - byte/2; draws ALPHA 0x44. Port camera moves 1.4..5.4 units per frame while circling.
- **TTT water (Namek):** the surface is 24k-47k blended triangles per frame at the level (`|wd| < TOL`), all drawn before the
  fighters, **15k-38k of them with depth write**; it is an animated mesh, not a flat plane the port can identify cheaply (his
  verdict). Camera eye y about -22 above water, surface y +30 (Y down).

## 99. Session 94: AGS loading path, the game's AGS parser, battle_ui pak in memory [C] static, [CD] in game and in a sandbox emulator

- **Load path of a HUD AGS** [CD]: HUD child register `0x089D0310(mgr, obj, prio, flag)` links the child and calls its vtable
  `+0x10` (load) at `0x089D03EC` (ra `0x089D03F4`). The technique-window class load (`0x089F1E68`) calls `0x088404D8(0x08B48200,
  pak, ags_entry, rhg_entry)` -> `0x088403F0` (resource list lookup/creation; `0x0884065C(list, key)` scans up to 0x200 slots) ->
  `0x088412F4` resource ctor -> parse.
- **AGS parser** `0x0881E29C(a0 = object, a1 = AGS data)` [CD emulated]: checks magic `AGS\0` (built byte by byte, big-endian
  compare with `0x41475300`), version halfwords (`< 2`, `< 6`), then relocates every offset into pointers in place (stores into the
  data); returns 1 on success. Only leaf calls: `0x0881E27C(p, a)` = align p up to a (16), `0x0881E1C8` returns 1, `0x0881E1D0`
  returns 0, `0x0881E1D8` (per-state pass). **Clip-point loop** `0x0881E73C..0x0881E788` iterates to the count read from the
  element's clip block (`[t6+4]`); garbage there (e.g. a truncated file) never ends (s94 hang, port cause: stale cached size).
  Unicorn emulation (EBOOT at `0x08803028`, call the function with a stop ra) validates a file in seconds; every AGS of
  `13264_battle_ui_es.pak` passes or returns 0 (other versions) without looping.
- **AGS reference blocks** [CD]: tag `0x10414753` = `$AGS` (id = index of a state in the same file, e.g. 280 states 0..2 reference
  3..7 and 11), `0x10524847` = `$RHG` (id = texture of the paired RHG, -1 = no texture/text slot); next word = width | height << 16.
  State header words (of 32): 1 element count, 3 info pool, 5..11 pools, 15 total time, 18 width, 19 height, 25 name blob length,
  27 = -1.
- **Holder** `0x089D1EE8(holder, handle, first, last)` [C]: `last == -1` means `last = first` (one state), not "all"; count =
  last - first + 1, 8-byte (state id, anim) pairs from `0x089BFE3C(count*8)`.
- **battle_ui pak in guest memory** [CD]: `[[0x08A7F280]+0x10]` is the raw pak (here `0x0E000000`): big-endian entry count (295)
  and offsets; code entry N spans `offsets[N-1]..offsets[N]` (AGS 280 at `0x0E1F8BC0`, 23936 bytes).
- **Team forced sparking** [C]: the only call of `0x08996C68(fighter, on)` is at `0x089A5FE8` inside a loop over two fighter ids
  (`0x089A5F90..0x089A5FFC`, ids from `0x089A5DF4`/`0x089A5EB4`); not the double explosion input path (not decoded; the port
  sends L + down + Circle).

## 100. Session 95: technique costs, HUD packets before the fighters, outline alpha, TTT fighter camera [C] static, [CD] in game

### 100.1 Technique costs [C, values CD]
- **`0x089A42B0(fighter entry, skill 0/1)`** = skill cost in energy units x 100000: reads `lb [[0x08B61178 + 4*slot] + 0x930] + 0x94 + skill`
  (`024_skill_param.dat` byte `0x94 + skill`, 1..5 units), then game modifiers (partner ids 0x69..0x6D -> 1 unit, form flag `0x100000`
  -> -1, minimum 1). Pure (no stores; calls `0x08926E94` form index and `0x089A3CB8`, both leaves). Callers `0x08981CB0`, `0x08985184`,
  `0x08985418`, `0x08997824`. Goku Base: Kaioken 300000, "Me estoy emocionando" 200000 [CD].
- **`0x089A25D8(fighter entry, technique 2..4)`** = blast ki cost: `[[obj+0x92C] + 0x19C + 4*(t-2)]` (`023_blast_param.dat` i32 at
  `0x19C + 4*attack`, LE) with modifiers (form flag `0x200000` path through `0x089A1D70`), result capped with Allegrex `min` at 100000.
  Pure. Ki bar = 20000 (fighter `+0x1A40` ki). Goku Base Kamehameha / Ataque Kaioken 60000 [CD].
- Character object `[0x08B61178 + 4*slot]`: **`+0x92C` = pointer to the blast params** (getter `0x089A1FB8` flags at `+0xC`),
  **`+0x930` = pointer to the skill params**. Technique number: 0/1 skills, 2/3 blasts, 4 ultimate (same order as the move records
  `+0xBC`, rows `registro 0..4` in the port log).
- Affordability as the game checks it (`0x08985160`): team energy = `[[fighter+0x9D0]+0x2D8]` (= `0x08927308(team) + 0x2D8`, 49.7)
  minus the reservations (`+0x1A48..+0x1A50`, `0x08927794`) of the team, compared with the cost; skills also need `+0x1A60 + 4*skill`
  <= 0 when flag 0x10 (not used by the port).
- 242 real parameter files of his tree: ki costs 40000..100000 (ultimate 80000/100000), skill units 1..5 [CD his files].

### 100.2 HUD pieces and their draw virtuals [C, CD]
- HUD manager children (39): `+0x74..+0x80` bars, `+0x84/+0x88` rings, `+0x8C` ability icons, `+0x9C/+0xA0` senzu, `+0xA4` union.
  Draw virtual `+0x68` (function at `vt+0x6C`): bar `0x089E5674`, union `0x089F6060`, senzu `0x089E4354`, timer / survival defeated
  counter `0x089F4990`, ability icons `0x089D5F44` (all found in the walk by that word) [CD].
- Union energy digits = **AGS 144 `144_energy_units` / RHG 145** (loaded by the union counter load `0x089F5B14` at `0x089F5BDC`);
  canvas 12x12; digit object `union+0x78`, instance for value v at `[d + 4*v]` [CD].
- AGS instance draw `0x089D1B94(inst)` can be called by the port with its own fields (pos `+0/+4` ints, offsets `+8/+0xC`, colour floats
  `+0x10..+0x1C` (multiply, 0.45 = dark), scale `+0x20/+0x24`, slot `+0x34` = 0, byte `+0x4C` = 1, mask `+0x50` = 0); holder list
  `h+4` = pairs {state id, instance} of 8 bytes, count `h+0xC` [CD]. AGS raw state header `ags + 0x20 + 128*i`, width word 18,
  height word 19, readable in guest memory after loading [CD].
- Font width `0x08831F68(font, str)` is about 1.35 x the width drawn by the list's scaled text: measure drawn vertices instead [CD].
- Font shadow (58.5): one extra copy of each glyph at `+0x10/+0x14` (integers) in colour `+0x18` (`0x08832C1C..0x08832C9C`) [C].

### 100.3 Battle draw packets and a packet before the fighters [C, CD]
- `0x0885AD48`: `0x088068FC(cam)` / `0x0880740C(cam)` map, `0x089BDE94`, **`0x0880BD3C` fighters (call at `0x0885AD74`, ra
  `0x0885AD7C`)**, then `0x089BDFB4`, `0x0880BCF0`, `0x0887BAA4(1)`, `0x089BDFE4`, `0x08904EA0`, `0x089BE034` (effects and the rest).
  Every part is a packet queued in **`0x08B4E690`** (also the HUD queue), executed in insertion order: a packet queued at the entry of
  `0x0880BD3C` draws between the map and the fighters/effects [CD].
- HUD root draw `0x089D070C(root [0x08A7F768], pass)`: lazy init on `[0x08B48A08]` (`0x088402C0(0x08B48200)`, `0x08A5916C`), lock
  **`0x088403B8(0x08B48200)`**, list `0x08838054`, `sceGuDisable(0x15)`, `sceGuEnable(9)`, **`0x08A64630(1,1)` = GE `0xC7` tex wrap**,
  walk `0x089CFFFC(root, &pass)`, close, queue `0x08837F54(0x08B4E690, list, 0)`, unlock `0x088403D4(0x08B48200)`. Pass 0, or 3 in WLAN
  (`0x0885ADC0`, ra `0x0885AE74`/`0x0885AE88`). sceGuEnable/Disable always emit; the mask `[0x08B47888+0x44]` is bookkeeping [C].
- Fighter packet `0x0880BD3C` queues into `0x08B4E690` too (`[sp+0x28]`) [C].

### 100.4 Outline pass and the display alpha [CD]
- Pass A of the outline (54.1) reads the display alpha (& 0x7F) into the edge mask. **Battle HUD bars use the destination alpha as
  their fill mask** (life and ki fills vanish when alpha writes are masked; the union bar has no mask). Anything drawn before the
  outline passes that writes alpha gets a dark outline [CD].

### 100.5 TTT fighter camera [C, measured CD]
- **`0x0898F130(slot, eye*, angles*)`**: finds the fighter entry of `slot` and copies **entry `+0x460` (eye vec4) and `+0x470`
  (angles X pitch, Y yaw, Z roll)**; returns byte `+0x4C4`. Called by the per-fighter camera update `0x089AC608(k)` before
  `0x089AC4B8` (50.6). The writer of `+0x460/+0x470` was not found by immediate-offset search (no `sw`/`addiu` with 0x460 on an entry
  base; look for VFPU stores or a sub-struct base).
- Measured (s95, Goku vs X, wasteland): ground Y = 0, up = -Y; **yaw = atan2(dx, dz)** of the view direction (same as BT3); pitch
  negative = looking down. Default framing: eye straight behind the player on the player->rival line, 51.4 horizontal, 23.7 up, pitch
  -0.185, roll 0, no side offset; when touching the rival (~12 units) the camera swings ~1 rad to the side and pitch goes to ~0.
  Camera `+0x288` reads 0 in battle (not the FOV).

## 101. Session 96: fighter camera internals, projection, body position, PACKFILE index in RAM [C] static, [CD] in game

### 101.1 Fighter camera [C, CD]
- Combatant camera sub-struct at **`+0x450`** (eye `+0x460`, angles `+0x470`; countdown `+0x450+0x9C`): written by `0x08919674` (fighter
  update, once per battle tick) for the normal follow camera and the bone-aimed special camera alike. **Movement reads the entry yaw
  `+0x474`** (`0x088744B4`, stick vector rotated by it), never the camera struct: a port camera that only rewrites the struct copy keeps
  movement intact [CD].
- `0x089AC608(k)` order: `0x0898F130(slot, cam+0x260, cam+0x270)` (copy), then **`cam+0x288 = 0x0898F22C(slot)`** (special camera
  priority: 1 while combatant byte `+0xECE` or `+0x1070` is set, else 0; the loop `0x089ACDA8` shows the fighter camera with the single
  highest priority > 0, 45.3), then `0x089AC4B8(cam, 1)`.
- Marks seen [CD]: combo hits set `+0x1070` (actions 0xFA, 0xFB); Goku ultimate 0x114 sets it, 0x117 follows. Special attack 2
  (Goku 0x12E) **pre-animation uses a bone camera without any mark** (only the action tells it). Fighter cman (path 2 of the loop):
  `[0x08A7DBC8] + 0x40`: `+0xA4` fighter index (`0x0893C044`), `+0xB0` active byte (`0x0893C0E8`), both pure loads.
- `0x089ABE54(cam, eye)`: `+0x140 = +0x80 x +0x40` (`0x0880FFD0` then `0x0880FF44` copies the matrix stack top `[0x08B4E718]`),
  `+0x180 = +0xC0 x +0x40` (`0x0880FE7C`, `0x0880FDF0` from `[0x08B4E714]`). **`+0x80` = projection to screen units** ([0] 434.503,
  [5] 428.789, [10] -10.305, [11] 1.0 in battle) and **`+0xC0` = clip projection** ([0] [5] 12.911, [10] [11] -1.0) [CD]. `+0x140` is the
  CPU projection used by the target ring (`0x089F3580` -> `0x089D3800`), damage numbers and VFX type 0x0A; `+0x140/+0x180` feed culling
  (`0x089AC060`). Scaling [0] and [5] of both (before `0x089AC4B8`) widens the field of view consistently on CPU and GPU [CD].
- Battle GE projection (`sceGuSetMatrix 0x08A642A8`, type 0): m[0] 1.8104, **m[5] 3.1528** (vertical FOV ~35.2 deg); BT3 uses
  433/224 = 1.933 (54.7 deg). Screen distance in PSP pixels = m5 x 136 = 429 (matches `+0x80` [5]).

### 101.2 Fighter body position [C, CD]
- **Body node = `[entity + 0xDA0 + 0x18] + 0x40`** (world vec, entity = `0x08B61178[slot]` = `entity_of`): the point the target ring
  follows (`0x089F3580`). It includes the displacement of attack/hit animations; the logical position `entity + 0x950` does not (combo
  hits 0x89/0x8B, dash 0x5E move the body away from it) [CD]. Its height is the body centre: feet = body.y + (pos950.y - body.y) taken
  at idle (action 0xC).
- Actions seen: 0xC idle, 0x10 move (~330 units/s), 0x5E dash approach, 0x89/0x8B combo hits, 0x10C..0x14A skills/supers/ultimates
  (77.1), 0xE3 (opponent, after its 0x149).

### 101.3 PACKFILE index in RAM [C, CD partial]
- The game keeps the index **decoded**: reader `0x08830044..0x0883007C` loads the size with `lw 0x14(0x08AF3240 + (idx << 4))`
  (idx = sign-extended 16-bit), i.e. record `idx + 1` word 1 = plain size (no xor). The port's `disc_index` is the encoded file form.
- **Solved in 102.1 [CD]** (the open question below): the roster expander moves the buffer and the decoded sector is absolute.
- **Open [CD]:** reading `0x08AF3240 + (i + 1) * 16` for entries 1427 and 1430 (Goku Base colour 1) gave sector 0 / size 0 while the port
  has 129651 / 1323008: the decoded records are not where assumed (other base, other numbering, or filled lazily). Find the decoder
  (index read sites 73.3: LBN `0x0882FBE8`, sectors `0x0882FBF8`, count `0x0882FBFC`, header `0x0882FCE8`; buffer setup at `0x0882FB7C`)
  and the index the game passes for a character model before patching sizes in RAM.

## 102. Session 97: PACKFILE index decode, same-character reload, bar portrait [C] static, [CD] in game

### 102.1 PACKFILE index decode (`0x0882FB7C..0x0882FD3C`) [C, CD]
- Buffer `s6 = 0x08AF3240` (**the port's roster expander redirects it**: `RO_PF_BUF` sites `0x0882FB84 0x08830074 ...` -> `ro.pfbuf`,
  count site `0x0882FBFC` -> `pf_count`, sectors `0x0882FBF8/0x0882FC94` -> `pf_sectors`, LBN `0x0882FBE8` -> LBN + `pf_sectors`).
  The file is read raw: `sceIoRead(fd, buf, 0x70)` (umd block device: size in sectors, 0x70 = 0x38000 bytes); header word 1 must be the
  count (`0x3711` = 14097 vanilla).
- `[0x08A78ABC]` = PACKFILE LBN (from `0x08A6683C` getstat), **`[0x08A78AC0]` = LBN + index sectors (0x70)** = the data base.
- Loop `0x0882FCF8`: key = word 0 of the buffer; record i (0-based) at `buf + 0x10 + 16 i`: `+0 = (enc ^ key) + [0x08A78AC0]` (**absolute
  sector**), `+4 = enc ^ i` (size), `+8 = enc ^ 0xAAAAAAAA` (alt), `+C = enc ^ i`. Decoded in place, once at boot.
- Reader `0x08830044..0x0883007C`: `lw 0x14(buf + (idx << 4))` = record idx (0-based, `buf + 0x10 + 16 idx`) word 1 = size; idx 16-bit
  signed = the 0-based `disc_pk` index. **[CD]** writing sector/size there for a changed character pak makes the next load read the new
  size (Goku Base colour 1, s97).

### 102.2 Same-character reload in battle (action 0x113, `0x08972760`) [C, CD]
- Phase 1, `+0x400` bit 0 set and `[f+0x9A0] == 1`: `0x08935F08(f)` (copies `+0x40..+0x5C` to `+0x16C0..`) then `RequestChara
  0x08933D80([f], +0x16EC, +0x16F0, +0x16FC (byte), +0x1700, +0x1704, +0x1708)` (7 args, t0..t2).
- Counter `f+0x408`: step 0 `IsLoadedFor 0x08933E90([f])` -> anim `0x08915ACC(f, 0x172)` (f12 = 0), `SetReady 0x08933EC4([f])`;
  step 1 `0x08915DB4(f)`, `0x08915E30(f)`, `SetDone 0x08933EF4([f])`. The rush victim path (78.1) does the same with `IsLoadedFor/SetReady
  ([f+0xBC8])` and restarts its current animation: **`0x08915ACC(f, [f+0x9B0])`, f12 = 0** (`0x8977C3C`).
- **[CD] s97:** driven by the port from the clash tick `0x0893BD50` with `[f]` as player and the anim restart: the fighter reloads its
  colour pak in ~124 frames (pak already built in memory) and keeps animating; without the restart it stays in bind pose until it
  moves. Queue `[0x08A7DBC8] + 0x198`: write `+0x244` / read `+0x248` advance by one per request; state `+0x24C` stayed 0.
- `0x08915ACC(f, anim)`: `+0xE18 = 1`, `+0x14A0 = +0xDD4` (anim request on the next update).

### 102.3 Bar portrait after a pak reload [C-1, CD]
- The BT3 bar portrait is a render pair loaded from the fighter's pak in memory (`0x088404D8(0x08B48200, [[0x08B61178 + 4 slot] + 0x10],
  0x2F, 0x30)`); a reload moves the pak and frees the old copy, so the portrait shows freed memory **[CD]** until it is reloaded
  (free `[o+0x9C]` with `0x089D248C(.., 3)`, reload, attach `+0xF0`, refresh `+0xC8`).

## 103. Session 98: transformation and fusion tables, availability checks [C] static, [CD] in game

### 103.1 Where (per fighter) [C, CD]
- Params block `p = [[0x08B61178 + 4*slot] + 0x91C]` (slot = fighter entry `+0x2C`; the same `0x08B61178` array the charge list reads at
  `+0xBC`). Byte arrays, index i:
  - **Transformations i = 0..3** (command SELECT, SELECT+up, SELECT+right, SELECT+down = revert): `+0xA2+i` target **BT3 system id**
    (`0xFF` = none), `+0xA6+i` cost in **energy units** (x100000 = `0x186A0`), `+0xAA+i` kind (2 is refused as a transformation: fusion kind),
    `+0xAE+i` (copied to fighter `+0x16F8`), `+0xB2+i` (to `+0x170C`). **[CD]** Goku End base: targets 4, 5, 6 cost 1, 2, 3, slot 3 empty;
    in SS: slot 0 empty, 1 = 5, 2 = 6, slot 3 = 3 (revert to base).
  - **Fusions i = 0..2** (command L+SELECT, L+SELECT+up, L+SELECT+right): `+0xB8+i` cost (units), `+0xBB+i` **class: 1 Metamoru, 2 Potara
    [CD]** (Goku End: fusion 0 = 53 Gogeta SS class 1, fusion 1 = 52 Vegito SS class 2), `+0xBE+i` target (`0xFF`/0 none), `+0xC1+i`,
    `+0xC4 + 4i + k` (k 0..3) partner system ids (`0xFF` ends; Goku End: 34 35 36).
- The fighter's choice is written by the setups: `+0x16E8` index, `+0x16EC` target, `+0x16F0` costume, `+0x16F4` cost (energy), `+0x16F8`,
  `+0x16FC` variant byte (`+0x1A58`), `+0x1700..+0x1708` = target, `+0x170C`, `+0x1710`, `+0x1714` = -1 (these feed RequestChara, EBOOT 88.2).

### 103.2 Code [C, CD]
- **`0x089834F4(f, i, a2, a3)`**: transformation i allowed now (v0 != 0). i in 0..3; a3 != 0 also requires `f+0x1719`; refuses a flag
  `0x4000` state, a nonzero `f+0x1A5C`, target `0xFF`, kind 2, a locked target (`0x08858BAC(target)`), `+0xAE+i == 3` without
  `0x089BA688()`, then compares the team energy (`0x08927794`) with the cost. **Called every frame from the port with (f, i, 1, 0) without
  side effects [CD]** (wheel: available/blocked matched the game).
- **`0x08983E34(f, i, 1, a3, t0 = &out)`**: fusion i allowed (out = partner entry). Called the same way **[CD]** (blocked without the
  partner or energy).
- **`0x08983954(f, i)`** transformation setup (reads the table, writes 103.1 fields); **`0x08984278(f, i, partner)`** fusion setup (partner
  < 0: searched with `0x08927230(f, chara)` over the 4 partner ids; `+0x16F8 = 5`).
- Input requests: action handler sites `0x0898725C..0x089873B0` (flags `f+0xF18+i` / `+0x10BA+i`, i 0..3) call the transformation setup;
  `0x089873E4..0x089874D4` (flags `+0xF1C+i` / `+0x10BE+i`, i 0..2) the fusion setup; `0x08983E10` and `0x08984740` are the checked paths.

---

## 104. Session 99: map intro cameras, map select cursor and wrap, AGS render pose [C] static, [CD] confirmed in game

### 104.1 Battle camera intro phase = the 3 map cman in slot 0 [C], replayed in the menu [CD]
- Phase 0 of the default phase table (`0x08A7D884`: pre-init `0x08908608`, init `0x0890867C`, update `0x089087A8`, exit `0x08908980`) plays the
  map's three intro cameras one after another: sub-state jump tables `0x08A6BC80` (init) / `0x08A6BCA0` (update), per sub-state `i`
  `0x089AADC4(i, 0)` starts cma `i`, the update waits for `0x089AA7BC(0) == 0` (slot 0 not playing), then `0x089BBD0C` + `0x089BBCC0(1, 1.0f)`
  and `+4` of the phase block advances.
- **`0x089AADC4(i, a1)`**: `p = 0x089BA450(i)`; if `p`: `0x089AA460(p, 0)` (start in slot 0), `0x089AA57C(0, 0.0f)` (frame 0), `0x089AA96C(0)`;
  returns 1, else 0. **`0x089BA450(i)`** = entry `i` of the bound map pak: `[[0x08A7F280]+8+4]` = pak, entry offsets at `+0xC/+0x10` of
  the 16-byte entry rows, returns `pak + off` (aligned) or 0 when empty; entries 03..05 of a map pak are the 3 `CMAn` files (`01_stage.bma7
  02_data.mapd 03..05 intro .cma`, 76). Works outside a battle once the map is bound through `[0x08B41A08]+0xC/+0x3C` (82.1).
- **`0x089AA5D4(slot)`** advances the slot only when `[slot+0x80C]` (disabled byte) is 0, `+0x7A0` (animation) is set, `+0x7E8 & 4`, and the
  battle work words `[0x08B48A20+0x5C60/+0x5C64]` masked by `0x08A6FAB8..` (`0x100, 0, 0, 0`) equal `0x08A6FAC0..` (= pause bit 0x100 clear).
  Frame `+0x7D0` (+1.0 per call since the 60 fps `camara` layer). **`0x089AAE1C(slot)`** evaluates the camera (`0x089AA704` keyframes,
  `0x089AD480/0x089AD434` smoothing, `0x089ABEE0/0x089ABE54` matrices) and ends with `0x089AC060(slot_cam, 1)`: copies the camera record
  (`+0x140..`) into the current camera `[0x08B4E718]` region used by the scene draw. The slot's camera object = `[0x08A7E248] + 0x130*slot`.
- Each original TTT intro cma lasts 200 frames at 60 Hz (`0x089AA7BC(0)` returns 0 after 200 calls) [CD, every map tried].

### 104.2 Map select object: cursor and the step wrap [C] static, [CD] in game
- Object (`0x13C` + tails, 76): **`+0x11C` = selected index** (Random included), written at `0x08A045C8` (the input receiver stores the final
  cell) **the same frame the key is read**; `+0x120..+0x134` = the 6 visible cells (compared against `+0x11C` in `0x08A05394..0x08A053C4` to
  find the cursor's slot). The big render of a cell is drawn later (after its slide) through the holder in tail array 1
  (`obj + 0x13C + 4*(127 + cell)` with the port's tail layout, `ST_OBJ`, `ST_CELLS`).
- Step loop (`0x08A07534..0x08A07588`, inside the receiver `0x08A07284`): `s3 = s4 + dir`; `bgez s3` else `s3 = s2` (Random, `ori s2, 0xa`
  at `0x08A0752C`, port: n); **`slti $a0, $a0, 0xb` at `0x08A0753C` reads and overwrites a0** (port: `n+1`, value taken from s3); not
  fitting -> `s3 = 0`; `beq s3, s2` accepts Random without a check, else `0x08A07220(obj, s3)` (-> `0x08A07170(flag, idx)`: `idx < 10` and
  save bitmap bit, else 0; port: new maps 1) and on failure `s3 += dir` again. With the port's old handler the loop never wrapped past
  Random (hang, handoff 42.4).
- Big render slot during the page's slide: `+0xE4 = -302`, 480x272 (the state's full size), so the slot rect is not the image rect.

### 104.3 AGS: the map select big render pose [C] static, [CD] rect verified on screen
- `Shared/Menus/.../map_select/map_renders_big.ags` (16 states + new maps), state 5 = render of map 0: one textured element **without clip
  points** (flag `+0x1C` of the texture block = 0), texture 0 300x152; its `$info` row (`AGS FORMATO.md` 6/7, row = `st.p0 - 32*ng + 32*g`,
  `g` = element body `+0`): position (150, 108), centre (150, 76) in pixels of the texture, scale (1, 1), no animation -> on screen
  **(0, 32)-(300, 184)**. `rect = position - centre*scale`, size `w*scale`. Elements with clip points keep using `ags::rect`.
- Random's big render texture in his tree: `Packfile/Menus/Training/menu_training_es/06_map_select.pak/02_map_renders_big.rhg/11.png`
  (linked from Shared; the port replaces it by id through `tex_png_buscar`, handoff 42.2).

## 105. Session 100: game font, map captures, map select and char_select label textures [C] static, [CD] confirmed in game

### 105.1 The game font is the game's own [C]
- No `sceLibFont` import (imports: sceAtrac, sceAudio, sceCtrl, sceDisplay, sceGe_user, sceImpose, sceMpeg, sceNet*, scePower,
  sceSasCore, sceSuspendForUser, sceUmdUser, sceUtility, sceWlanDrv). The font pointer `[0x08A78EEC]` is written once at
  `0x0883E74C` (boot): `0x089BFDF4(4)` alloc, ctor `0x08831D0C`, which allocates `0x8920` bytes: 128 glyph slots of `0x110`
  (`+0x100` u16 0, `+0x102` u16 4, `+0x105` u8 0) plus a style block (`+0x10000 - 0x76E8` = current style, 42.2, 91). Glyphs are
  16x16 sprites drawn by `0x08832530` (vertex buffer from `0x0882F934`); one font for every text, no per-use style.
- Consequence for the port: menu names drawn as textures (character names, form labels, map names, song names) cannot be
  replaced through the text engine; the port writes text into those textures instead (handoff 43.5).
- Text by id `0x0883EE74(id, -1)` returns the UTF-16 string of the loaded txt1 tables (callable from a port hook on the game
  thread). Character names: group k = `[0x08A69720 + sysid]` (byte), text id `[0x08A70E90 + 4k]` (74.2). Confirmed: 70 names
  read in es ("Goku"...).

### 105.2 A map intro camera held at its first frame [CD]
- After `0x089BA450(i)` (cma i of the bound map), `0x089AA460(cma, 0)`, `0x089AA57C(0, 0.0f)` (f12 = frame), `0x089AA96C(0)`:
  calling only `0x089AAE1C(0)` each frame (never `0x089AA5D4`, which advances) keeps slot 0 on frame 0. 6 frames of settle are
  enough for a clean capture (42 captures of 14 maps in 5.9 s, handoff 43.1).

### 105.3 Map select textures (his tree `Packfile/Menus/Training/menu_<lang>/06_map_select.pak`) [CD]
- `02_map_renders_big.rhg/NN.png`: texture NN-1 = map NN-1 (01..10 originals, 11 Random, 12+ new maps), 300x152.
- `04_map_selector_bg.rhg/11.png` = thumbnail atlas 128x256 (cells from `map_selector_bg.ags` states 6..15, 64x44), 12+ new maps'
  own thumbnails; 01..10 are small UI pieces (16x24, 64x64, 32x64).
- `08_map_names_bg.rhg/02.png` = names atlas 256x256, rows of 22 (rows 0..9 maps, 10 Random), text right aligned ending at x 252;
  03+ = new maps' atlases (11 rows each).
- `10_time_limit_selector.rhg` (01..05: 128x64, 200x32, 16x32...), `12_music_selector.rhg`: **03.png = song names 340x160, 9 rows
  of 16, centred**, 01/02/04/05 small pieces.
- The language is in the folder (`menu_training_es/`), not in the pak name.

### 105.4 Character select labels (`04_char_select.pak/1_interface`, menu report of s100) [CD]
- AGS 025 (`40_chara_name_NN`, 273x22, one element) -> RHG 026 `char_names_<lang>.rhg`: textures 0..3 256x256, 4 = 256x128, rows
  of 22 (11 per texture), crop (0, 22k, 256, 22) drawn at (2, 1); text right aligned to x 251, cap 11, base y 16. State index =
  menu number.
- **AGS 029 -> RHG 030 (`030_char_forms_right.rhg.png`, despite the name: blue `#0D2368`, white 1 px outline, left aligned from x
  2)**, element 274x16, crop (0, 14k, 256, 14) at (6, 2). **AGS 031 -> RHG 032 (`032_char_forms_left.rhg.png`: white italic,
  black shadow (1,1), right aligned to x 253)**, element 200x14, crop (56, 14k, 256, 14) at (-56, 0). Both atlases hold the same
  texts in the same rows of 14: rows 0..2 SSJ 1..3, 3..5 empty, 6..15 (Post-Transformation .. Legendary Super Saiyan).
- An original number's form row = the rect y of its state in the original AGS 029 / 14 (port `psp_form_row`, handoff 43.7).

## 106. Session 101: BT3 post effects order and sources (decomp, read in code) [C] static, [CD] in game through the port

- **Orden de dibujo BT3** (`Battle_Draw`, `battle.c`): `StgModel_Draw` (escenario) -> `StgFx_DrawPre` (`GfxDepthFog_Draw`,
  `StgDepthTint_Draw`, `StgGlare_Update/Draw`, `StgFog_Draw` si feature 3, `StgPanBlur_Draw` si feature 0xD, `StgHaze_DrawAll` si
  feature 9) -> `BtlObjDraw_Draw` (luchadores; `BtlObj_BeginDraw` copia el alfa al byte libre de la profundidad, contorno, `ObjGlow`)
  -> `StgFx_DrawPost`. Los efectos del escenario nunca tocan a los luchadores. [C]
- **Byte de profundidad** (`GfxDepthFog_Draw` + `GfxPost_DrawDepthClut`, PSMT8H en la pagina de Z 0xE0, bloque 0x1C00):
  `255 - Z/256` acotado, 0 si `Z >= 0xFFA8` (mismo calculo que `port/src/gs/shaders/dclut.frag` del port de BT3). Cielo (Z = 0) = 255. [C]
- **Rango Z de la vista BT3** (`View`, `btl_cam.h`): zMin 1, zMax 10877000, nearZ 0.3, farZ 65536, screenDist 433;
  `Z = az/d + cz` (`Mtx_MakeViewScreen`). [C]
- **Camara de seguimiento** (`ChrCam_GetOffset`): `dist = max(10, altura/2 + 1)`, offsets preset 0 `(0, -1.2d, -2.4d)`, 1 `(0, -1.5d,
  -2.8d)`, 2 `(0, -2d, -3.3d)`. El port usa 2.68 x 10 = 26.8 unidades como referencia de escala. [C]
- **StgFog** (feature 3 = seccion `+0x50` con bit 0): `{s32 flags (bit 1 = limpiar 0xFF), u8 claves x/z x3}`; por defecto
  `0/0 222/23 255/255`; alfa = curva x 128; mezcla una copia a media resolucion (256x224) sobre el cuadro (ALPHA 0x54). [C]
- **ObjGlow** (brillo de partes): fila de 15 bytes por objeto = `model->alpha[slot] + alphaAdd` (max 0x7F); `model->alpha[slot]` sale de
  cada entrada de textura del personaje: `entrada+0x28[4]` = slot, `entrada+0x28[5]` = fuerza; el alfa de la CLUT de esa textura se
  reescribe a `slot + fila` (`BtlObjMdl_InitAlphaSlots`, `gfxm_e_b.c`). Mismo `GfxPost_DrawGlow` que el destello. [C]
- **MAPD de TTT:** las secciones del port leidas son `+0x18` luz, `+0x40` tintes, `+0x48` destello, `+0x50` desenfoque. En los mapas de
  TTT el bit 0 esta apagado en todas y la seccion `+0x50` vale `0/0 151/39 255/255` en casi todos (plantilla sin uso). [CD]

## 107. Session 102: BT3 part glow, BT3 projection and widescreen (decomp and BT3 PC port, read in code) [C] static, [CD] in game through the port

- **Brillo por partes (ObjGlow), dato real:** en la entrada de textura de 64 bytes del CTEX 11 del archivo P, `+0x2C` = slot (0..15) y
  `+0x2D` = fuerza (0..0x80; mas de 0x80 se toma 0x7F en `BtlObjMdl_InitAlphaSlots`). Medido en P originales: Paikuhan solo la textura
  15 (halo) `0x64`; Goku SSJ (`Goku_4_1p.pak`) casi todas: cuerpo `0x1E`, varias `0x3C`, pelo `0x4B`, halo `0x64`. Niveles vistos en BT3:
  `0x1E`, `0x3C`, `0x4B`, `0x64`. `alphaAdd` (`BtlObjState +0xF0`) se suma en `BtlObj_UpdateAlpha`; sus escritores no estan
  decompilados. [CD]
- **Capas de contorno de un modelo BT3 convertido:** el port da una capa por material (`outline_of`), maximo 15 (0..14). Con 16
  materiales el 14 y el 15 compartian capa; el id de la capa es el que lleva el brillo, asi que una textura sin brillo heredaba el del
  halo (boca de Paikuhan). [CD]
- **Proyeccion BT3:** `View_SetProjection` con screenDist 433 fijo, aspect 7/6 (pixel no cuadrado de 512x448 en TV 4:3), `unk258` = 1;
  nadie cambia screenDist en juego (no hay FOV dinamico en dash ni en rafagas). Vertical 2*atan(224/433) = 54.7 grados. [C]
- **Pantalla ancha del port de BT3 a PC** (`Port_WideFactor`, `plat_stub.c`; `View_SetProjection` multiplica aspectY): misma altura de
  vista y mas a los lados (16:9 = unos 85 grados horizontales); el 2D se estrecha a 3/4 (`gs_draw.c`). No hay ojo de pez ni distorsion
  de lente en BT3 ni en su port; "lens" en su codigo es el destello (`GfxLens`, discos del sol). La camara BT3 del port de TTT ya da los
  mismos angulos (54.7 vertical, m5 433/224). [C]

## 108. Session 103: escenario BT3 servido como pak de mapa de TTT (item 65) [CD] en el juego, [C] decomp

- **El motor de mapas de TTT acepta display lists de parte con vertices float** [CD]: `VTYPE 0x19F` (uv float, color 8888, posicion
  float, 24 B), con la misma cabecera de parte (ORIGIN, BASE, VADDR del bbox, VTYPE 0x180, BBOX 8, BJUMP, VTYPE, VADDR+PRIM 0x0404,
  0x13, RET, 8 esquinas). Posicion en unidades del GE = la del s16 normalizado: x/16384, y/8192, z/16384 de las unidades del mapa
  (TTT guarda x*2, y*4, z*2 en s16). UV = (u + 48) / 48, porque el dibujo del mapa usa TEXSCALE 48 y TEXOFFSET -48 y el GE los aplica
  tambien a UV float. Planeta Supremo de BT3 (825 partes, 35924 vertices, sin decimar) se ve completo y correcto.
- **Texturas del mapa con marcador** [CD]: cada entrada de textura del BMA7 puede ser un 16x16 de 8 bpp (1 bloque de VRAM, CLUT de
  4 bloques) cuyos pixeles empiezan con el marcador del port; el port dibuja la imagen de BT3 a tamano completo. La tabla de grupos
  admite 7 grupos y 9 nodos SP1 (como el mod Daima). El octree de TTT guarda en el 4o float la arista completa del cubo del nodo
  (hijos a +-arista/4), y hdr@0x60 = arista de la raiz; BMA3 la guarda una vez en hdr 0x4C.
- **Entradas del archivo de escenario de BT3 (PCK2)**, numeracion de GU (decomp - 1): 0 BMA3, 1 MAPD, 2-4 camaras, 5/6 lamina con
  scroll (nubes: texturas + parametros + malla DBES), 8 animaciones de objetos EPCK, 9/12 superficies animadas (agua, lava) con
  texturas de reflejo, 10 clima, 13 tormenta, 15 grafo de la IA, 17 particulas, 18 MEF0, 19 sprite del sol/luna, 20-22 muro limite,
  23 EVPp. La presencia de la entrada activa el efecto (`EftStage_HasKind`). TTT conserva la misma numeracion en su PCK1 de 26
  entradas, sin las de nubes, superficies, objetos animados ni sprite. [C]
- **Orden de dibujo del escenario en BT3** (`StgModel_Draw`): grupo 0 (cielo, sin escribir Z), lamina con scroll, grupo 1, grupo 2
  (con la animacion de texturas `StgMTexAnim`, un paso por llamada de dibujo), objetos animados, grupos 3/4/5 con mezcla, grupo 6
  (escombros). Detalle completo en el handoff 46.3. [C]

## 109. Session 104: paquetes de render de la batalla y capas de escenario BT3 (item 65) [CD] en el juego, [C] decomp

- **Orden del dibujo de batalla `0x0885AD48`** [C]: `0x088068FC(cam)` mapa (lista prearmada en VRAM), `0x0880740C(cam)` partes animadas del
  grupo 7, `0x089BDE94`, **`0x0880BD3C` objetos/luchadores (ra `0x0885AD7C`)**, `0x089BDFB4`, `0x0880BCF0`, `0x0887BAA4(1)`, `0x089BDFE4`,
  `0x08904EA0`, `0x089BE034`. Las partes de agua animada de TTT se dibujan antes de los luchadores.
- **Todo se dibuja en paquetes de render** (82.4): tras volver de `0x0880BD3C` el paquete de los luchadores ya esta cerrado; escribir en
  `[[0x08B478D0]+8]` sin abrir uno propio no llega al GE [CD]. Para insertar algo despues de los luchadores: `0x088403B8(0x08B48200)`,
  `list = 0x08838054()`, escribir en `[[0x08B478D0]+8]` y avanzar el puntero, `0x08838120(list)`, `0x08837F54(0x08B4E690, list, 0)`,
  restaurar la mascara `[0x08B47888+0x44]`, `0x088403D4(0x08B48200)` [CD]. El juego espera la lista en `0x08A63FF4` (sceGuSync, desde
  `0x08837CD8` del compositor): un colgado con el hilo 0 ahi = el GE no termino la lista.
- **El motor de mapas de TTT dibuja los grupos de partes en orden** 0, 1, 2, 4, 5 (los marcadores del port lo midieron) [CD].
- **La memoria del pak del mapa mas alla de lo que el motor conoce no es segura**: datos escritos ahi en cada cuadro colgaron el juego en
  mapas grandes (Namek 4,3 MB, Namek destruido 4,7 MB) [CD]. Los datos del port viven en el port; el GPU escribe solo en un bloque
  reservado con `psp_reserve` desde el hilo del juego.
- **Decomp BT3, capas del escenario** [C] (detalle y formatos en el handoff 46.5-46.7):
  - Lamina con scroll (`EftStageScroll_*`, eft_b.c): malla DBES de la entrada 6, uv por tamano mas desplazamiento por paso de 30 Hz,
    mezcla 0x44, Z GEQUAL sin escritura, dibujada entre el grupo 0 y el grupo 1.
  - Superficies (`EftSurf_*`, eft_c.c, eft_d.c): entrada 12, tabla de orden (`Ot_*`, gfx_ot.c) despues de los luchadores, capa 0 mezcla
    0x44 y capa 1 aditiva 0x48, ranura = z de pantalla >> 8 menos zBias; reflejo con paletas de normales de la entrada 9 (difusa N.L*64+32,
    especular), normal de la superficie +Y.
  - Proyeccion de BT3 (btl_cam.c ~264): `sceVu0ViewScreenMatrix(433, 1, aspecto, 2048, 2048, 1, 10877000, 0.3, 65536)`: z = cz + az/d.
  - Animacion de texturas: los timers del header del BMA3 (`+0x10/+0x14`) avanzan 0,1333 por actualizacion y disparan al pasar su periodo;
    el material del grupo 2 da un paso en su siguiente dibujo; textura = `cur & 0xFF`.
  - Objetos animados (entrada 8, `StgModel_UpdateAnims`, `Vu1Node_Animate`): frame += 2 por actualizacion, matriz T Ry Rx Rz, nodos con
    pila y mezcla de dos matrices por vertice; se dibujan despues del grupo 2 con escritura de Z y prueba de alfa >= 0x7F.

## 110. Session 105: buffer del mapa de batalla, efectos de escenario, listas de golpes por luchador [CD] en el juego, [C] estatico

### 110.1 Buffer del mapa de batalla: 4 MB fijos [CD]
- `0x0885602C`: `lui a0, 0x40` -> `sw a0, 0x34(s1)` (tamano `0x400000` en `0x08B41A44`); `0x08856038`: `lui a0, 0x40`, alineacion 0x40,
  `jal 0x089BFD60` (puerta de reserva), retorno `0x08856050`; `sw v0, 4(s1)` = buffer en `0x08B41A14` (s1 = `0x08B41A10`, recursos de
  batalla `0x08B41A08` + 8). Medido: `mapas: buffer ... registro 0x08B41A10`.
- El pak del mapa se lee entero en ese buffer sin limite: un pak de mas de 4 MB desborda; lo que queda despues de los 4 MB lo pisan otras
  reservas. Sintomas medidos con mapas BT3 de 4.37-4.6 MB: el efecto del muro limite carga basura como ATEX o el bucle de objetos lee un
  contador enorme ("colgado"). El port reserva el tamano del mapa BT3 mas grande (`hs_wrap`, `psp_map_buf_size`).
- Otra reserva fija de 4 MB en `0x089AF9E4`/`0x089AF9E8` (resultado en `+0x240`/`+0x24C` de un objeto): no investigada.

### 110.2 Cargador ATEX y juego de texturas de efecto [C, CD]
- `0x0880480C(out, base, atex)`: guarda el puntero en `*out`; si el contador `>= 0xFFFF` invierte el endian (camino big endian); fija
  `+0x10` = tabla (`base + [4]*4`) y por entrada 0x60: `+0x54` pixeles, `+0x58` paleta (`[1]` y `[0x30/4]`). Bucles acotados por el contador.
- `0x08902B64(obj, atex)`: memset de 0x208 B en `obj`, `0x0880480C`, guarda el contador en `obj + 0x200` y recorre las entradas (bucle por
  el contador: con un ATEX corrupto se vuelve casi infinito). 17 llamadores, todos inicializaciones de efectos.
- `0x08894294` (init de clase via `0x0890267C`): efecto del **muro limite**: `0x0887BC94()` = pak del mapa (`[[0x08A7F280]+0xC]`),
  `0x0887BB6C(pak, k)` = entrada `k - 1` 0-based (palabra k de la tabla, offsets big endian con `wsbw`): k 0x15 = entrada 20 (banco ATEX ->
  `0x08902B64`), 0x17 = entrada 22, 0x16 = entrada 21. Llamado durante la carga de la batalla.

### 110.3 Objetos del escenario [C]
- `0x089B9EDC(obj, i)`: con `[0x08A7E678]` (escenario) y su MAPD parseado `+0x30`, copia del registro `i` de 64 B de `[MAPD+0xC]`:
  `+0` -> `obj+8` (hp), `+4` -> `obj+0x34` (tipo), `+0xC` -> `obj+0x38` (padre). Bucle de `0x089B812C..0x089B81E4` sobre `[escenario+0x58]`
  objetos de 0x50 B.

### 110.4 Listas de golpes por luchador [C] (**corregido en 111.1: son cajas del cuerpo, no proyectiles**)
- `[entidad + 0x16A0]` apunta a una estructura con lista A (registros de 0x20 B en `+0x1A0A0`, contador `+0x1C0B0`, max 19) y lista B
  (19 registros de 0x190 B en `+0x1A300`, contador `+0x1C0B4`; mismo tamano de registro que `BtlBlastRec` de BT3). Escritura
  `0x089B2620..0x089B266C` (reinicio del contador en `0x089B24F4`); recorrido `0x0885B9E8(lista, luchador)` llamado desde `0x0885BB8C` en
  `0x0885BB30(entidad, entidad)` (prueba contra luchadores con `0x089A7070`, registros de luchador de 0x1D0 B). Falta confirmar si la
  lista B son los proyectiles con la disposicion de BT3 (pos `+0x20`, anterior `+0x30`, banderas `+0x50`, radio `+0x78`).

### 110.5 Datos del decomp de BT3 usados en s105 [C decomp]
- Objetos animados: `StgModel_DrawAnims` (stgm_a.c:63): matriz del objeto = RotZ, RotX, RotY postmultiplicadas y traslacion (vectores
  fila, rotaciones estandar); `Vu1Node_Animate` (vu1_packet.c:276): por nodo push, clave exacta o lerp (si ninguna aplica conserva el estado
  anterior del nodo), padre = actual, `TranslateLocal(pos)`, `RotateYXZ` local (Y estandar, X y Z con signo invertido), mundo = actual,
  pop popCount; programa VU1 8 (src/vu1/prog8.vsm): `p = B(v - pivotB) + w (A(v - pivotA) - B(v - pivotB))`, A = mundo, B = padre;
  estado de dibujo `StgModel_SetAnimDrawEnv`: ZBUF con escritura, ALPHA 0x44, TEST alfa GEQUAL 0x7F + Z GEQUAL, TEX1 lineal, CLAMP repeat.
- Particulas: `EftWeather_*` (eft_c.c:327-659), `EftGeyser_*` (eft_b.c:1424-1769), `EftSmoke_*` (eft_g.c:823-1086), `EftSteam_*`
  (eft_e.c:224-577), `EftWater_*` (eft_e.c:580-2977), `EftBubble_*` (eft_b.c). Tabla de orden (gfx_ot.c): slot = z>>8, capa 0 ALPHA
  0x44, capa 1 0x48 aditiva, sin escritura de Z, TEST 0x5000C. Todas se dibujan despues de los luchadores (`BtlScene_Draw` + `Ot_Draw`).
- Activacion: `EftStage_HasKind` (eft_c.c:871): 2 clima si entrada 10 (palabra 0xB del pack) + MAPD `+0x60` bit0; 4 humo / 5 vapor /
  6 geiser por listas MEF0 1/2/0 con bits 2/4/1 de MAPD `+0x70`; 7 agua si MAPD `+0x90` bit0 + entrada 17 (palabra 0x12).

## 111. Session 106: lista global de golpes, sonidos de batalla, acciones [CD] en el juego, [C] estatico

### 111.1 Lista global de golpes `[0x08A7BBE0]` [CD]
- 64 registros de 0x1A0 B, contador en `+0x6800` (BT3: `BtlBlastList`, 64 x 0x190, contador `+0x6400`). La llenan las 12 clases de
  proyectil (incluida la de rafagas de ki, `0x088C9744`) y la recorre el despachador de golpes `0x0885C968` (desde `0x0885C014`).
- Disposicion = `EftHitRec` de BT3 desplazado 0x10 desde `+0x10` (medido en el juego con una rafaga y un Kamehameha):
  `+0x00` objId (= src `+0`), `+0x04` (src `+4`), `+0x08` def `+6`, `+0x0C` nivel (def `+2`, 0x226 en el Kamehameha), **`+0x10` tipo
  (0 rafaga, 1 tecnica)**, `+0x20` origen, **`+0x30` posicion actual, `+0x40` posicion anterior**, `+0x50` velocidad/direccion,
  `+0x60` banderas (8 = sin efecto de agua), `+0x64` def flags & 2, **`+0x70` nodo (tarea)**, `+0x74` src (ranura de disparo, def en
  `+0x28`), `+0x78` atk, **`+0x80` forma** {tipo, escala `+0x84`, `+0x88` velocidad (def `+0x34`), a `+0x8C`, b `+0x90`}, `+0x100`
  src `+0xC`, `+0x190` byte.
- Forma: tipo 0 esfera (bloque de 0x20 del arena `0x0887EBB0`, radio en `+0x10`), tipo 1 caja/capsula (0x30, `0x0887EBC8`, radio en
  `+0x20`), igual que `EftHitSphere`/`EftHitBox` de BT3. Medido: radio 5.0 en las rafagas. `0x0887EBE0` / `0x0887EBF4` = SetShape 0 / 1.
- Def de la ranura = `EftShotDef` de BT3: `+0` id s16, `+2` nivel, `+5` clase (3/4 limitadas por blastWait), `+6`, `+0xD` tipo de
  proyectil (-1..10, indice de la tabla `0x08A7C044` de 12 B), `+0x34` velocidad, `+0x3C` banderas (bit 0x20 probado en `0x0887DFA4`).
- `0x0887D22C` = alta (limpia 0x1A0 B, `+0x84` = 1.0; el contador vuelve a 0 al llegar a 64), `0x0887D368` = cierre por cuadro
  (copia objId, nivel, tipo 1 si hay src, velocidad, escala `0x0887D2E0`: 0.1 rafaga / def `+0x84`). Los 12 llamadores son pares
  alta/cierre de cada clase (`0x0889CB4C`/`0x0889CCF0`, ...).
- **Nodo `+0x04` = banderas de tarea de BT3, mismos bits:** 1 golpeo a un luchador, 2 bloqueado, 4 choco con el escenario, 8 perdio
  un choque, 0x20 absorbido, 0x40 desviado, 0x80 reflejado, 0x100 forcejeo, 0x200 impacto hecho, 0x10000, 0x20000. **Nodo `+0x10`** =
  posicion del impacto. Setter `0x0887D59C(indice, bits, pos*)` (= `EftHit_SetTaskFlag`), 22 llamadores en `0x0885C5C0..0x0885E394`.
- **Correccion de 110.4:** la lista B de `[entidad+0x16A0]` no son proyectiles: `0x089B2468` (llamada desde `0x08910DA0`) la arma
  desde `entidad+0xCC0` y `0x089A69F8` escribe semiejes + 8 esquinas: cajas orientadas del cuerpo. `0x0885BC10` (desde `0x0890B18C`)
  las cruza equipo contra equipo (empuje).

### 111.2 Sonidos de batalla [CD]
- `0x0893CECC(pos a0, dueno a1, banco a2, id a3, cerca f12, lejos f13)` = `BtlCharSnd_Request`: cola de 4 entradas de 0x20 B en
  `[0x08A7DBC8] + 0x100`, contador en `+0x80` (igual que BT3). `0x0893D804(pos, banco, id)` = `RequestAt` (dueno -1). Los pedidos de
  luchador entran por `0x0893D894` (banco 0) y `0x0893DA10` (banco 2).
- Banco 0 de TTT = misma numeracion que el banco comun de batalla de BT3 (mascara 4, archivo 0x14A de `PZS3US1.AFS`) para los golpes
  (0x11, 0x12, 0x1B, 0x47, 0x4A); **las entradas de agua de BT3 (0x23 dash en superficie, 0x38 moverse sumergido, 0x39 dash
  sumergido, 0x3A/0x3B entrar/salir, 0x3C/0x3D rafaga entra/sale) estan vacias o usadas para otra cosa en TTT** (dato de la comunidad,
  confirmado por el).
- Medido: dash en tierra pide 0x1E al entrar a la accion 16; en la superficie TTT pide 0x23 por su cuenta; sumergido no pide nada
  (ni dash ni movimiento). La carga pide 0x15/0x16 tambien bajo el agua.

### 111.3 Acciones del luchador [CD]
- Accion actual = **registro del combatiente** (`[0x08A7DBC8]+4` + 0x1A90*i) `+0x984` (no la entidad: en la entidad `+0x984` es un
  flotante). **Numeracion de TTT = BT3 + 1:** 14 movimiento (BT3 0xD), 16 dash (BT3 0xF), 12 quieto (BT3 0xB inferido), 18, 21, 22 vistos.

### 111.4 Limites del escenario [C]
- BT3 `StgBounds {radio, techo, piso}` (Y hacia abajo, techo negativo) esta en el bloque de modelo del escenario; el lector BT3 del port
  lo copia tal cual al bloque del mapa TTT (magia `7E9A0B60`), cuya cabecera guarda el desplazamiento en `+0x54`. Namek Moribundo:
  techo -350.

## 112. Session 107: destruccion del escenario, salpicadura de piezas [C] estatico, [CD] en el juego

### 112.1 Objetos rotos y piezas (TTT conserva el diseno de BT3 stg_d.c + sys/rigid.c) [C], efecto a 60 fps [CD]
- Objetos en tiempo de ejecucion: arreglo `[[0x08A7E678]+0x5C]`, cuenta `+0x58`, paso 0x50 (no el registro MAPD de 0x40): `+0x00`
  estado (bit 2 = cayendo, se limpia con xori al final), `+0x24` numero de piezas, `+0x28` piezas (pieza `+0x1C` nodo, `+0x0C` radio),
  `+0x2C` fin de animacion (0x94 y luego 0x128 porque IsRigid = 1), `+0x30` cuadro (s32), `+0x34` tipo (bits del MAPD; 0x80 =
  salpicadura), `+0x40` punto del golpe.
- `StgNode_IsRigid 0x089B77BC` = `jr ra; li v0,1` (siempre 1): la ruta de animacion por claves `StgPart_Animate` (`0x089B8F90`) esta
  muerta; toda pieza es una esfera rigida.
- `BtlStage_UpdateObjs 0x089B8C20` (desde la actualizacion del escenario `0x089BAA70`): en el primer tick crea cada cuerpo
  (`StgPart_Animate(part, 0)` `0x089B845C`, `StgRigid_Create(pos, radio, user 0)` `0x089A4D30`, id en nodo `+0x4C`, `StgRigid_Launch(id,
  &obj+0x40, StgObj_GetMaterial 0x089B7BE0)` `0x089A4E4C`: tope 1200, impulso hacia arriba -10/-17/-21, giro aleatorio); polvo
  `EftGndDust_SpawnDebris 0x088E9C58` cada 4 piezas (`GetDust 0x089B7B70`); cada tick `cuadro = trunc(cuadro + 2.0)` (constante `lui a0,
  0x4000` en `0x089B8D00`) hasta 296; al final `StgRigid_Release 0x089A5190` por cuerpo. `StgPart_GetPos 0x089B78DC` = nodo `+0x30`
  (fila 3 de la matriz = posicion en el mundo).
- Reserva de cuerpos `[0x08A7E1D0]`: lista activa `+0x12004`, cuenta `+0x1200C`. Nodo: `+4` siguiente, `+8` arrastre, `+0x10` cuerpo,
  `+0xF4` user (0: sin colision con el escenario ni reposo), `+0x230` en reposo. Cuerpo (nodo+0x10): pos `+0x40`, rot `+0x50`, vel
  `+0x90`, vel angular `+0xA0`, fuerza `+0xB0`, vel angular local `+0xD0`, masa `+0x08`.
- `StgRigid_Update 0x089A521C` (unico llamador: `0x089BAA70`, una vez por tick logico; vuelve si `[0x08B48A20]+0x5C60` tiene pausa):
  BeginFrame `0x089A4840` (arrastre 0.0015, `0x3AC49BA6` en `0x089A486C`); bucle `t <= 1/6` (`lui 0x089A52B4` + `ori 0x089A52B8` =
  `0x3E2AAAAB`), `t += dt` (`0x3C889D82` en `0x089A52D4/D8`) = 10 subpasos: centros `0x089A496C`, colision `0x089A49BC` (salta con user
  0), fuerzas `0x089A4B4C` (`Rigid_AddGravity 0x089C7914`: F.y = masa * 9.8, +Y abajo; `Rigid_Damp 0x089C7958`), paso `0x089A4BA0`
  (`Rigid_Step 0x089C7EA0`, Euler semi-implicito); EndFrame `0x089A4BF0` (`ClampToStage 0x089A477C`: fuera del radio multiplica el giro
  por 0.5, `lui 0x3F00` en `0x089A47D0`).
- **A 60 Hz todo corre el doble de veces: las piezas recorren 4 veces la distancia y el objeto dura la mitad [CD].** Arreglo del port:
  capa `debris` (`fps60_layers.txt`): limite 1/12 (`3C053DAA`, 5 subpasos), cuadro +1 (`3C043F80`), giro x0.707 (`3C053F35`).

### 112.2 Salpicadura de piezas y nivel de agua [C], [CD]
- En `0x089B90BC`: si `(obj+0x34) & 0x80` y `prev.y < 0.0` y no `pos.y <= 0.0` (compara con 0 en f22, no con el nivel del agua, igual
  que BT3), `jal 0x0888C56C(&prev, 3.0)` en `0x089B90F4` = `EftWater_AddSplashAt` de BT3 (copia el Vec4 de a0). prev en sp+0x10
  (desde `0x089B8F18`), pos en sp+0 (desde `0x089B90B4`). El port envuelve `0x0888C56C` (salpicadura BT3 cuando dibuja agua BT3) [CD].
- `BtlStage_GetWaterLevel 0x089B9940`: bloque info `[[0x08A7E678]+0x30]+0x14`, banderas `+4` (bit 1 = agua), nivel f32 `+8`; cache
  byte `0x08A7E6E0`, f32 `0x08A7E6E4`.

### 112.3 Luchadores y huesos [CD]
- Tabla de combatientes `0x08A7DBC8` (paso 0x1A90): las entradas 0 y 1 dan la misma entidad (`entity_of`): la 1 es el hueco del
  companero de equipo del jugador. Los objetos 0/1 de BT3 = las dos primeras entidades distintas.
- Las posiciones de hueso de la matriz de huesos (`[[ent+0x16B0] + 4 [ent+0x16B4] + 0xC]`, 128 B por id, bind de pMdl `+0x50`
  dividido por la norma de cada fila + traslacion, = `s3d_bone_pos`) estan **en el mundo** en combate: hueso 0x03 = nodo del cuerpo
  `[ent+0xDA0+0x18]+0x40` exacto, pie 0x0B a 1.2 de `ent+0x950`, cabeza 0x30 ~12 arriba (altura 13.5).

## 113. Session 108: sonidos de combate, mapas originales, camara de batalla [CD]

### 113.1 Cola de sonidos de combate al reproducir [CD]
- `BtlCharSnd_Request` `0x0893CECC` no reproduce: escribe una entrada de 0x20 B en la cola `[0x08A7DBC8]` (puntero de escritura en
  `+0x80`): `+0x00..0x0C` posicion vec4 del mundo (Y hacia abajo), `+0x10` cerca f32, `+0x14` lejos f32, `+0x18` id, `+0x1C` dueno
  s8 (ranura de la tabla de combatientes, -1 = sonido en un punto: golpes, `RequestAt` `0x0893D804`), `+0x1D` banco u8.
- El bucle que vacia la cola empieza en `0x0893D4C8` (`s4` = entrada, paso 0x20, contador en `[sp+0x10]+0x80`), calcula volumen y
  paneo en `0x0893CFD8` y reproduce con `0x0881B13C(banco, id, vol, pan)`; retornos `0x0893D6F4` (casi todos los SFX de combate,
  433 de 512 medidos) y `0x0893D684` (bucle de carga de ki). **CORREGIDO en s160 (144.2): durante el `sceSasSetKeyOn` `s4` (r20) YA NO
  es la entrada** (`0x0881AB5C` lo guarda y lo reusa: `move s4, v0`). La entrada esta en la pila del bucle: `[sp + 8]` de su marco
  (`0x0893D4C0`), es decir `[r29 + 0x188]` en el keyOn por la cadena medida (144.2). Lo que el port leia de `s4` (filtro bajo el agua,
  `sas_src`) no toma la entrada.
- Medido: los `keyOn` hechos dentro de `0x0893CECC` son 0 de 512; los menus usan otras rutas (`0x08A8xxxx`, `0x08A0xxxx`).

### 113.2 Mapas originales en la tabla PACKFILE [CD]
- El pak del mapa original i (0 = Yermos ... 9 = Mundo Kaioshin) es la entrada `0x495 + 2 i`; su pak de SFX es `0x496 + 2 i`. Los
  nombres de archivo NO siguen el numero (City Ruins no es `03_...` en todas las tablas); usar siempre la entrada.

### 113.3 Camara de batalla [CD]
- En la marca F5 (tras los luchadores) la vista GE es una matriz fija `diag(1, -1, -1)` y la proyeccion es la del mapa; la camara va
  dentro de la matriz de mundo de cada objeto. La camara del juego `[[0x08A7E25C]+0x40]` (16 floats, filas, la lee el wrapper de
  `0x0880BB28`) esta en espacio de ojo PS2 (Y abajo, Z adelante) y en unidades del mundo = unidades BT3: mundo de un mapa BT3 =
  `K x camara` con `K = (16384, 8192, 16384)` (medido: posicion y direccion iguales a las del mapa BT3).

### 113.4 Tormenta de BT3 (decomp `eft_g.c`, para el port; no es del EBOOT)
- Clase 3 de `EftStage_HasKind`: solo depende de que la entrada base-0 13 del escenario tenga tamano (6 texturas: 0..2 rayo 128x256,
  3..5 resplandor 256x128). Sin MAPD, sin sonido, sin destello. Lluvia: 64 lineas de 20 unidades, RGBA 0x60/0x20, caen 19.6 por cuadro
  de 30 Hz en una caja de +-100 centrada 150 delante de la camara, inclinadas por el movimiento de la camara. Rayos: 4 sprites
  aditivos a ~5000 de distancia y 700 de altura, vida 16..31 cuadros con desvanecimiento. Detalle completo en el handoff (47.1).

## 114. Session 109: carga de ki en dos fases, aura de carga, reproduccion de movimientos [CD] en el juego, [C] estatico

### 114.1 Luchador y fases de la carga [CD]
- Tabla de combatientes `[[0x08A7DBC8]+4]`, paso 0x1A90, cuenta en `[[0x08A7DBC8]]`. Campos usados: `+4` equipo (1 = rival en batalla
  libre), `+0x18` indice del mando (3 = mando vacio), `+0x2C` casilla del personaje (0..7), `+0x984` accion actual (**60 = cargando ki**),
  `+0x9B0` movimiento actual, `+0x1690` bandera de CPU (u8), `+0x1A40` ki, `+0x1A44` ki maximo (100000 medido), `+0x1A54` barra naranja
  (30000 = sparking), `+0xDDB` bandera de sparking (u8).
- Medido en el juego: al llenar el ki la accion sigue en 60 y el movimiento pasa a 0x35 (bucle); con la naranja llena `+0xDDB` = 1.
- `0x08931BE4(f)` corre por luchador y por tick y lee el mando de `f+0x18` (ver 43.1): poner `+0x18 = 3` y `+0x1690 = 0` deja quieto a
  un rival de la CPU (herramienta de prueba del port, tecla End).

### 114.2 Movimientos [CD]
- Ids de la carga: `0x34` inicio de carga (archivo 052 del personaje), `0x35` bucle (053), `0x36` maximo.
- `0x089155B0(f, id, f12 mezcla)` reproduce en el acto (recarga aunque el id sea el actual); `0x08915ACC(f, id, f12)` es diferida y
  con el mismo id no reinicia.
- `0x089B0278(ent, dest, id, out)` descomprime el movimiento en **cada** reproduccion desde el puntero comprimido `ent + 0xC0 + 4 id`
  (entidad `[0x08B61178 + 4 casilla]`); cambiar ese puntero durante la llamada sirve otro tanm sin tocar el pak.
- Bloque de animacion de la entidad `+0xB60`: `+4` largo (float, cuadros), `+0x138` cuadro actual, `+0x140` velocidad. Fin de un
  movimiento de una sola pasada reproducido como bucle: `actual + 2 velocidad >= largo` (antes de volver a 0).
- Entidad `+0x950` posicion de los pies; nodo `[ent + 0xDA0 + 0x18]` `+0x40` centro del cuerpo (vec3).
- [C-1] Al iniciar la fase 2 el port llama tambien `0x0893D828(f, 0x15)` y `0x08942B5C(f, 0xD)` (sonido y efecto de la carga del propio
  juego, mismos argumentos que su ruta de carga).

### 114.3 VFX del aura de carga (`01_charge_aura.pak`) [CD]
- Nodo creado por `0x088C95BC(i)` (descriptor `0x08A7BBD8` rellenado en tiempo de ejecucion), registrado en `[[0x08A7D278] + 8 i]`
  (i = casilla); datos `[nodo + 0x38]`.
- `datos + 0x544` = escala del dueno (float), escrita una vez al iniciar (`0x088C8ECC`); el tamano de cada registro es la curva de
  tamano x esa escala, se lee cada cuadro (cambiarla agranda el aura en vivo).
- `R = [datos + 0x14]`: bloques por tipo en `R + 0xC + 16 tipo` (`+0` puntero del bloque, cuenta en `bloque + 1`, `+8` indice del primer
  registro); puntero de la forma de cada registro en `R + 0x1BC + 8 registro`.
- Formas del tipo 0x05 (emisor de particulas), leidas en vivo en cada emision: alturas `+0xE8` (9 floats base), `+0x10C` (9 aleatorio),
  `+0x154` (3) y `+0x160` (3) oscilacion; byte `+5` = 1 geometria cuadrada (escalarla en alto da rombos).

### 114.4 Aura de clase (particulas del aura cel) [CD]
- `0x088B540C(datos, i)` (color y tamano por tick): `datos + 0x60` tamano (ver 66). `0x088B446C(datos, dueno)` emite particulas; la
  subida usa `[0x08A7C794] + 0x190` (float). Dibujo `0x088B5CD0(nodo)`: pool `[[0x08A7C790]] + 0x14`, siguiente en `+0xC0`, dueno byte
  `+7`, alto `+0x18`; ancho `datos + 0x58`; dueno de los datos `datos + 0x64` (byte bajo). Esta aura no es la que se ve al cargar: la
  visible es el VFX de 114.3.

## 115. Session 110: color del aura, efectos de sparking y orden de dibujo en batalla [CD] en el juego

### 115.1 Color visible del aura [CD]
- De los colores que `0x088B50B4` copia al nodo del aura (65.3), **`+0x410` es el tono visible del aura** del personaje (el juego lo
  usa como tinte sobre una textura blanca, por eso es oscuro). `+0x3F0`/`+0x400` NO son el color del aura (gris o lila para casi todos).
- Medidos (sysid, tipo de aura, `+0x400`, `+0x410`, color que ve el jugador): Goku base 3, tipo 5, (0.57 0.35 0.66), (0.17 0.25 0.41),
  celeste blanquecino; Freezer 91, tipo 1, (0.43 0.38 0.50), (0.19 0.13 0.71), morado; Jeice 89, tipo 3, (0.58 0.42 0.44),
  (0.58 0.15 0.25), rojo; Broly 133, tipo 4, (0.50 0.50 0.50), (0.06 0.67 0.14), verde. `+0x450`/`+0x490` son variantes mas oscuras.
- Normalizar por el canal mayor da el tono puro; el port lo mezcla 30 % con blanco y aclara el centro de cada llama.

### 115.2 Huesos y entidad en batalla [CD]
- `s3d_bone_pos(e, s3d_mtx(e), id)` (select3d.inc) da posiciones de mundo tambien en batalla: hueso 0x03 = cintura (= nodo del cuerpo),
  0x2F = cabeza; distancia tipica 6.0 (Goku) a 10.0 (Broly). La posicion de la entidad `+0x950` (pies) no acompana al cuerpo en dash
  ni en vuelo: no usarla como ancla de efectos.

### 115.3 Orden de dibujo y vistas en batalla [CD]
- Un dibujo 2D con textura (0x08DFEA40 16x16) aparece en medio de la escena con unos 100 trabajos 3D despues; un pase de pantalla
  disparado "en el primer 2D tras la escena" debe esperar al ultimo trabajo 3D.
- El terreno de los mapas se dibuja con mezcla y escritura de Z (textura del mapa, modo de mezcla 7, unos 3800 triangulos por cuadro).
- Los rayos del modo sparking se dibujan con el id de contorno (stencil) del luchador; los ids de contorno pueden compartirse con el
  escenario (`ol_bg`).
- Los efectos de sparking de Broly usan una matriz de vista distinta de la del mapa (los de Ozaru no): un voto por "vista con mas
  luz de efectos" puede caer en ellos en cuadros alternos.
- El destino de la escena alterna cada cuadro entre 0x10000000 y 0x10880000 (doble bufer normal).

## 116. Session 111: cargador del aura de carga, ciclo de vida del nodo del aura, lotes de dibujo y ritmo de presentacion [CD] en el juego, [C] estatico

### 116.1 Cargador del aura (01_charge_aura) por casilla [C, CD]
- Tabla de registros por casilla: `[[0x08A7CA50]+4] + 0x30*casilla`, entradas `+8 + 4 j` (j = 0 aura, hasta 9 efectos de la casilla),
  leida por `0x088C5C7C(casilla, j)` y escrita por `0x088C5C50(casilla, j, v)`.
- **[CD] La entrada es el pool de nodos (`0x089021F4(dueno, 4, 0x560)`, bloque de 0x18 bytes), no el cargador: `[pool + 0]` = dueno =
  nodo cargador L.** Medido: la entrada (0x0B091600) leida como cargador daba `[[+0x38]] = 0`; con `L = [entrada]` se encontro S.
- Init del cargador `0x088C9474(L, {casilla, 0})`: S = alloc 0x324 en cero; `[[L+0x38]] = S`; `S+0x320 = pak = 0x0887BBB8(casilla, 2)`;
  `0x0889BB64(0, S, 0, pak, 2, 1)` parsea; `L+0x24` = pool; `0x088C5C50` guarda el pool en la tabla.
- `0x0887BBB8(c, k)`: luchador `[[0x08A7DBC8]+4] + 0x1A90 c`, e = `+0x2C`; base = `[[0x08B61178 + 4 e] + 0x50]` (05_effect_common.pak
  cargado); resultado = `base + (bswap([base + 4 k]) & ~3)`; k = 2 es `01_charge_aura.pak`, k = 1 `00_common_param.dat`.
- S guarda punteros dentro del pak (cabecera, curvas `S+0x13C`, formas `S+0x1BC`) y el parseo convierte el pak en sitio una vez
  (guarda `[hdr] < 0xFFFF`): repetirlo sobre el mismo bufer no cambia nada. El aura no resuelve texturas al parsear (`S+0x31C` = 0).
- [CD] Un segundo conjunto S2 construido igual (alloc propio, `S2+0x320 = pak2`, `0x0889BB64(0, S2, 0, pak2, 2, 1)`) con los bytes de
  otro `01_charge_aura.pak` dibuja esa aura sin pasos extra (el port lo usa para el aura de fase 2 por personaje).

### 116.2 Ciclo de vida del nodo del aura [C, CD]
- Actualizacion del cargador `0x088C958C(L)`: `0x08897458(S, [S+0x320])` (reinicia las instancias de emisores de S cada cuadro).
  Destruccion `0x088C9534(L)`: `0x088973B0(S, pak)` libera `S+0x2FC..0x308`, luego libera S.
- Creacion `0x088C95BC(&casilla)`: sale si el registro `[[0x08A7D278]+8 c]` ya existe (`0x088F0264`); `L = 0x088C5C7C(c, 0)` (pool);
  nodo = `0x0890267C(pool, 0x08A7CBD8, &c)`, registro `0x088F0220`. Descriptor `0x08A7CBD8` (no 0x08A7BBD8): update `0x088C9178`,
  init `0x088C8ECC` (datos 0x560: `+0x10` casilla, `+0x14 = [[[[nodo+0x20]]+0x38]]` = S del dueno), destruccion `0x088C9134`.
- Unico llamador de la creacion: `0x0892B004` (control del aura por cuadro, desde `0x0892EEDC`): cargando (`ctrl+0x1606`) y sin nodo
  vivo -> crea; sin cargar y vivo -> `0x088C9690`; `ctrl+0x1607` -> `0x088C963C` (bandera 8). Se crea un nodo nuevo en cada carga.
- `0x088C9690(c)`: datos `+0x540 |= 2` (desvanecer); el update cuenta `+0x54C` hasta `+0x550` (byte de cabecera `+0x20`), pone bandera 4 y
  marca el nodo con `0x089026CC`; la destruccion pone `+0x540 = 0` y borra el registro (`0x088F0248`), y el control vuelve a crear.
- **[CD] Marcar el nodo directamente con `0x089026CC` (sin desvanecer) deja sus particulas emitidas congeladas en pantalla donde
  estaban, y se acumulan en cada carga; con `0x088C9690` desaparecen bien.**

### 116.3 Lotes de dibujo de un cuadro de batalla (vistos en el port) [CD]
- Medido en el GL del port durante el sparking: lote 1 = escenario (trabajos con mezcla modo 7 del terreno, opacos con Z), lote 2 = el
  mismo numero de trabajos hacia otro destino, lote 3 = solo efectos (mezcla modos 3 y 10, sin trabajos opacos con Z), despues el
  primer 2D (HUD). Ningun trabajo del mapa despues de los efectos. Los efectos aditivos de TTT tambien escriben Z.

### 116.4 Ritmo de presentacion [CD]
- Batalla (modo `[0x08B48A28]` = 7) con el paso `0x08A78E0C` = 2: el juego pide 2 vblanks por cuadro y presenta unos 30 cuadros
  distintos por segundo (10000 a 19000 dibujos cada uno). Menus y seleccion (modo 8): 1 vblank, paso 1, unos 60 cuadros por segundo.

## 117. Session 112: bandera de destruccion del planeta, cambio de escenario en plena batalla (heredado de BT3), transicion y su paquete, datos de vertices para smooth motion [CD] en el juego, [C] estatico (subagentes), [B] decomp de BT3

### 117.1 Bandera 0x200000 de la definicion del golpe [CD]
- La definicion de la tecnica (`EftShotDef`/`EftHitDef` de BT3, 0x8C B: `+0` id s16, `+2` nivel, `+4` clase, `+5` tipo, `+0x34`
  velocidad, **`+0x3C` banderas**, `+0x84` escala) llega a la lista global de golpes `[0x08A7BBE0]` (111.1): registro `+0x74` src, def en
  `[src+0x28]`. BT3 copia `flags` sin cambios desde la tabla de tecnicas del personaje (`EftShot_BuildParam`, `EftSuperSrc.flags[n]`) [B].
- **Bit 0x200000 = destruye el planeta (BT3 `EftHit_HasDefFlag200000`) y se conserva en los archivos de TTT**: Kid Buu ultimate id 670
  banderas `0x04202009`; Freezer forma final (ids 720, 477, 413: `0x04002009`, `0x04000929`, `0x00020109`) no la tiene [CD].
- Banderas de tarea del nodo (`[registro+0x70]+4`) al conectar la Planet Burst: `0x210800`, `0x250A01`, `0x250A00`, ...: bit 1 = golpeo a
  un luchador [CD].

### 117.2 Cambio de escenario en plena batalla [C] (probado [CD] con `0x088540C4`)
- Bloque de la batalla `0x08B48A20`: `+0x1C` (`0x08B48A3C`) mapa pedido, getter `0x08858754`; `+0x2C` (`0x08B48A4C`) mapa cargado, getter
  `0x08858764`, setter `0x08858774`. Banderas de pausa de 64 bits en `+0x5C60` (mascaras en `0x08A698F8..0x08A69928`: 0x100 pausa, 0x2000
  cargando).
- Carga de la batalla: `0x0885A8DC` -> `0x08853638` (gestor `0x089AE428`, tarea de carga `0x08854C44`, bucle bloqueante `0x089C0824` con
  el tick `0x089C0730`) -> `0x089BDD88` -> `0x08804DA0` (parseo: `[0x08A7E678]` = entrada 0 del pak, modelo `0x08805290`, MAPD
  `0x089B98B0`, objetos `0x088059C4`, cuerpos rigidos `0x089A4C84`, `0x089B7288`) -> `0x0885A868`. Tarea `0x08855D4C` (estados 0-5,
  0x5A/0x5B): mapa `0x495 + 2i` en el buffer `[0x08B41A14]` (4 MB), SFX `0x496 + 2i` en `[0x08B41A1C]` (1 MB), banco `0x0881B0F0(0x20, ...)`.
- Liberacion al final: `0x0885AA74` (`0x089BDE00`, `0x089B733C`, `0x08871B70`, `0x0886117C`, `0x08853758` -> `0x089AE4F0`, `0x08854CE0`).
- **`0x088540C4(map, 0)`**: sin pausas y `map != actual` -> `+0x2C = map` y tarea `0x08853B30`: 0 pone pausas; 1 `0x08853AB8`
  (`0x08886C64` reinicia efectos, `0x089B733C`, `0x089BDCC8(1)`) y lee mapa y SFX en los mismos buffers; 2 espera, registra el banco;
  3 limpia pausas y **`0x08853AE4`** (`0x08804DA0`, `0x089105B0`, `0x08861298`, `0x08886BEC`, `0x089BDCDC`). Probado: Aldea de Namek ->
  Namek destruido sin errores y la pelea sigue; "Reintentar" (`0x08854850`) vuelve al mapa `+0x1C`.
- **`0x088541CC(map)`** (con transicion): rechaza con 0x800, 0x1000 o 0x2000 puestos, `map < 0` o `map == actual`; si acepta reserva la
  tarea `0x08853D28` (10 estados, tabla `0x08A69948`), llama `0x08858774(map)`, `0x089C07B0` y `0x089BFA48(2, 1, 1.0)`. Estados: 0 pone
  0x2000; 1 `0x08853AB8` (**BT3 cargaba aqui el paquete de transicion: TTT no**); 2 espera lecturas; 3 sin 0x100: `0x08888B50` (inicio del
  efecto); 4 pide mapa y SFX; 5 espera, banco, `0x08853B20`; 6 sin pausa y `0x08888BD8() == 0`: fundido blanco `0x089BFA48(2, 0, 1.0)`;
  7 fundido hecho (`0x089BF9CC(2)`): `0x08888C08`; 8 quita 0x2000, `0x08853AE4`, libera `[0x08B41A24]` con `0x089BFDB0`; 9 fundido de
  entrada `0x089BFA48(2, 1, 1.0)`, libera la tarea, devuelve 1. Probado con el paquete del port: aceptado, la pelea sigue.
- Disparo propio del juego (nunca ocurre en TTT [CD]): el tick de golpes `0x0887CAB8` (bandera 0x10000) y `0x089A6818` llaman `0x089B8438`
  -> `0x088541CC(0x089BA924())`; `0x089BA924` devuelve 16 o 5 segun `[[[0x08A7E678]+0x30]+0x14]+0xC` (1 o 2, tipo de BT3), si no -1.
  Comando de guion 0xD (`0x089CCEF8`) -> `0x089A689C` -> `0x088540C4`.

### 117.3 Efecto de transicion `0x08888B50` [C]
- Paquete en `[0x08B41A24]` (= `[[0x08A7F280]+8+0x14]`; bloque 0x08B41A10: `+4` mapa, `+0xC` SFX, `+0x14` transicion). **Nadie lo
  escribe en TTT**; con 0 el efecto lee la direccion 8 (cuelgue). Entradas por `0x0887BB6C` (palabra k con `wsbw`: desplazamientos big
  endian absolutos): 1 camara CMAN little endian (misma que las camaras de ataque: `0x0887EC84` -> `0x089AA460(e1, 0)`, reubica en sitio
  `0x089AA0B0` si `+4 != 0`: `+8` tabla, `+0xC` cuenta x 0x10, `+0x18`, `+0x1C`, `+0x20` version), luego `0x0887EFD8(0, 1)` (mantener);
  2 modelo **nunca leido**; 3 ATEX reubicado con `0x0880480C` (las particulas guardan las entradas 0, 1, 3, 4, 5: minimo 6).
- `0x0880480C(out, base, atex)`: palabra 0 = cuenta (>= 0xFFFF: camino big endian), palabra 1 = tabla en palabras (escrita en `+0x10`),
  entradas de 0x60: `+0` pixeles (si no es 0 -> `+0x54`), `+4`/`+0x30` paleta -> `+0x58`.
- Estado en `0x08B40834`; clase `0x08A7BEFC` (update `0x08888C1C`, init `0x08888974`, destroy `0x08888A68`, draw `0x08888AA0`); bloque de
  trabajo 0x9B70 en `[0x08A7BEE0]` (contador de cuadros en `+4` hasta 151, 350 particulas de 0x70 en `+0x240`). Calendario igual que BT3
  (anillos, destellos 7 y 30, 240 vetas, chispas, escombros, brillo) pero **los dibujos de particulas son `jr ra` vacios
  (`0x08887A30`, `0x08887A38`, `0x08887A40`) y no se dibuja nada**. Sonidos `0x0881B13C(0x10, 0x4A|0x47, 0x7B, 0, tono)`. Ocupado mientras
  `cuadro < 150` (`0x08888BD8`); `0x08888C08` pide el fin.

### 117.4 Paquete de transicion de BT3 (archivos 0x1BF Namek / 0x1C0 Tierra) [B, CD en sus dos paquetes]
- Formatos verificados (CMAn `DemoCamAnim`, cmdl con 2 grupos: planeta semiesfera radio 50 y cupula de estrellas radio 600, paquete de
  7 texturas con subida GS ya swizzleada como PSMCT32) y el calendario completo de `EftBurst`: ver handoff 51.4.

### 117.5 Datos de vertices usados por smooth motion [CD]
- Identidad estable de un vertice entre cuadros: su direccion en memoria (`read_vert`) mas la ocurrencia del dibujo (`v_addr`, `i_addr`)
  en el cuadro: 99 % de pares en batalla. Las tiras pasan por un camino rapido propio (`ge_fast2`, lambda `scr`) ademas de
  `triangle_3d_vc`.
- Los hilos invitados tienen contextos GL compartidos propios (sin VAO de la ventana): la ventana solo puede pintar desde su gancho del
  planificador.

## 118. Session 113: transition burst internals, screen fades, GE call order of a battle frame [C] static, [CD] in game

### 118.1 Transition burst (`0x08888B50` start, class `0x08A7BEFC`) is BT3 `EftBurst` with the same layouts [C, CD drawn by the port]
- Resource block `0x08B40834` = BT3 `EftBurstRes`: `+4` texture pack (relocated ATEX, its entry table at `[+4]+0x10`), `+8` camera
  (entry 1), `+0xC` model (entry 2, never read), `+0x10` start request, **`+0x14` end request** (`0x08B40848`; the draw `0x08888AA0`
  draws only while it is 0).
- Work block `[0x08A7BEE0]` (0x9B70 bytes from `0x089BFD60`, 0 when the task does not exist: destroy `0x08888A68` zeroes it) = BT3
  `EftBurstWork`: `+4` frame 0..151, `+8` fadeDist (8 + 0.4 per frame up to 50, updated by TTT), `+0x10` sway, **350 particles of 0x70
  at `+0x240`** = BT3 `EftBurstPtcl`: `+0` pos, `+0x10` vel, `+0x20` rot (x, y, z), `+0x30` rotVel, `+0x40` life (0 = free), `+0x44`
  lifeMax, `+0x48` texture = ATEX entry pointer (index = (ptr - table) / 0x60, entries 0, 1, 3, 4, 5 used), `+0x4C` scale, `+0x50`
  flags (0x08 normal blend, 0x10/0x20 scale x/y, 0x40 own colour, 0x80 rotate, 0x100 subtractive), `+0x54` update, `+0x58` draw,
  `+0x5C` colour 0xBBGGRR, `+0x60` alpha (0x80 = 1), **`+0x64` visible** (update result, stored at `0x08889148`).
- Draw callbacks are empty `jr ra`: **`0x08887A30` = Quad** (glow, init `0x088883D4`), **`0x08887A38` = QuadRot** (streak, flash,
  ring: `0x088881D4`, `0x08888290`, `0x0888833C`), **`0x08887A40` = Sprite** (spark, debris: `0x08887C28`, `0x08887E6C`). Glow init
  stores tex = `[[0x08B40834+4]+0x10] + 0x180` (entry 4).
- The port draws it (handoff 52.1); the camera TTT animates is not read, the port evaluates the CMAn itself (t = frame x 2).

### 118.2 Screen fades `0x089BFA48(slot, mode, seconds)` [C, CD slot 2]
- Slots of 0x60 at `0x08B40CE0 + 0x60 * slot` (3 slots, cleared by `0x089BF8C0`): **`+0` current colour vec4 floats (rgb 0..255,
  alpha 0..128)**, `+0x10` start, `+0x20` end, `+0x30` delta, `+0x40` timer (`0x089CFA54`), `+0x50` fraction, `+0x58` flags (1 fade out
  started, 2 fade in, 4 done, 8 hold). Colour table `0x08A7E830` (32 bytes per slot: slot 2 = white). Mode 0 = to opaque, 1 = from
  opaque. Update `0x089BF804`, done check `0x089BF9CC`. The stage change uses slot 2 (white).

### 118.3 GE call order of a battle frame (probe in s113, his PC, 4 frames, identical) [CD]
- Right after `sceDisplaySetFrameBuf`: `sceGeListEnQueue` (0 commands run) and at once **one `sceGeListUpdateStallAddr` that releases
  the whole frame list (25-30k commands)**; then ~2.5 ms of game logic; `sceGeDrawSync` (nothing left); `sceDisplayWaitVblank`.
- So the list is built during the previous frame and the GE work is ~80 % of a battle frame in the port; a GE thread could overlap
  only the 2.5-5 ms of game logic (handoff 52.4).

## 119. Sessions 120-121: heap gates, deferred free of ended objects, audio stream thread [C] static, [CD] in the port

### 119.1 Allocation and free [C]
- Allocation gate `0x089BFD60(size, align, a2, a3)` -> `0x08A50A18` -> newlib `memalign` `0x08A55710` (reent `[0x08A80964]`), then
  `memset(p, 0, size)` (`0x08A6685C`). `0x089BFDF4(size)` = align 0x40 wrapper of it (552 callers).
- Free gate `0x089BFDB0(p)` -> `0x088401F0` check (nonzero = not a heap pointer, skip) -> `0x08A50A64` -> newlib `_free_r` `0x08A552B4`.
  A double free or an overwritten chunk header makes `0x08A552B4` loop for ever [CD].
- Game heap (port): one reserve block of `[0x08A785D0]` KB (40960 in the port); newlib chunks start 8 bytes in, header
  {prev_size, size | PREV_INUSE 1}; a chunk is in use when the NEXT chunk has bit 0 set; ~30 300 chunks after boot.

### 119.2 Ended objects and their deferred free [C]
- `0x089AE1FC(id)`: `obj = [0x08B61178 + 4 id]`, validity walk `0x089ADF84`, frees `obj+0x16A4` (a 0x6000 block that only type-4
  objects get in `0x089AE0A4`), then `0x0880E1B0(obj)`.
- `0x0880E1B0(obj)`: only when `obj+4` (alive byte) != 0: `0x089AD808([[obj+0x14]+0x28])`, `0x0880E048`, `0x089B4068`, then
  `0x0880F108(obj+0x16B0 block, obj)` releases the **bone-matrix block**, `0x0880E9EC`, and `memset(obj, 0, 0x16D0)` (alive = 0, so a
  second end does nothing).
- Matrix-block pool: `0x0880EDB0(enable)` allocates two 0x25698 blocks (`[0x08AF1F70]` and `[0x08AF1F90]`) and sets 5 slots of 0x77B8
  at `0x08AF1F74 + 4 i` with in-use bytes at `+0x18 + i`. `0x0880F108`: a pointer equal to a slot clears its in-use byte; any other
  pointer goes to the **deferred-free queue**: 64 pointers at `0x08AF1F94`, countdowns at `0x08AF2094` set to 2.
- `0x0880EEB0` (callers `0x0880BD7C`, `0x0880C560`, per frame [C-1]; three times in the teardown `0x0880EF30`): for each queued
  pointer, countdown > 0 -> decrement, else `free` (call at `0x0880EEF8`) and clear the slot. So an ended object's matrix block (~30 KB,
  e.g. 30496 bytes for a 57-bone model) is still owned by the game for 2 frames after the end and freed by the game itself [CD: the
  port's free guard caught `0x0880EEF8` freeing a chunk that was already marked free].
- Bone matrices: table = `[[obj+0x16B0] + 4 [obj+0x16B4] + 0xC]`, 128 bytes per bone id, `[hdr+8]` bones (`hdr = [obj+0x14]`); bone
  records at `hdr + [hdr+0x50]`, 0xA0 each, id at `+0xA` (low byte). Writing a bone id >= bone count goes past the table.

### 119.3 Audio stream thread (thread 2) [CD]
- Loop around `0x0883C760` / `0x0883D064`; frame locals `[sp+0x5004]` mix buffer B, `[sp+0x5014]`, `[sp+0x5018]`, `[sp+0x501C]` stream
  struct; two mix buffers of 0x2000 at sp and sp+0x2000 (`memset` at `0x0883AD08` / `0x0883C790`, `__sceSasCoreWithMix` grain 0x1000,
  `sceAtracLowLevelDecode` outputs 0x1000 apart); after release it stores -1 at `+0x1C` (`0x0883D06C`); the other release site is
  `0x0883B5D0`. If its stack locals are zeroed it loops `sceAtracReleaseAtracID(0)` for ever.
- `0x08AEF194` is nop padding past the code (a port watchpoint rip mapped there = runtime code, not game code).

## 120. Session 122: bone-matrix block overrun, newlib malloc state and trim [C] static, [CD] in the port

### 120.1 Object bone-matrix block [C], overrun [CD]
- Create path `0x0880E100(type, obj, ...)`: `0x0880E0C8(obj)` = size: **0x7700 fixed** when `[[obj+0x14]+0x68]` != 0 (else 0); then
  `0x0880EFF0(size, obj)` -> `[obj+0x16B0]`; then `0x0880F0A0(block, [[[obj+0x14]+0x68]+4], 0x18, 0x400)` lays out the tables.
- `0x0880EFF0(size, obj)`: `[obj+0]` (type) == 0 -> a free pool slot (5 slots of 0x77B8, round robin from `[0x08A78A20]`, in-use bytes
  `0x08AF1F70 + 0x18 + i`), none free -> 0; type != 0 -> `0x089BFD60(size + 0x1C, 0x40, 0, 2)` (memalign 0x40 + memset).
- `0x0880F0A0(block, ...)`: `[block] = 0x1C`; four table pointers at `+0xC, +0x10, +0x14, +0x18`, each `align64(previous + 0x3B80)`
  starting at `align64(block + 0x1C)`: tables at `+0x40, +0x3BC0, +0x7740, +0xB2C0` (0x3B80 = 119 bones x 128 bytes).
- **The malloc'd block (0x771C) does not hold table 1 whole** (ends at +0x7740): bone id 118 in table 1 writes 0x24 bytes past the
  block into the next heap chunk header; ids >= 119 go further. Pool slots (0x77B8) hold ids <= 118. Original TTT models never use id
  118; BT3 models do. In the port the select 3D viewer objects (type 2) use the malloc path: a `1.0f` (0x3F800000) appeared as the next
  chunk's size word at `P + 0x773C` = last word of bone 118 in table 1 [CD]. Port fix `bone_room`: `0x0880E0C8` returns 0xBC00
  (table 1 fits ids 0-255). Tables 2-3 point past any block size; nothing seen writing them.
- Release `0x0880F108(block, obj)`: type 0 -> clears the pool slot's in-use byte (a pointer that is not a slot is dropped, leak);
  type != 0 -> first free of the 64 queue entries at `0x08AF1F94` with countdown 2 at `0x08AF2094` (queue full -> leak) (119.2).

### 120.2 newlib malloc state [C], trim [CD]
- `av_` (bins) at `0x08A809A0`: bin i header = `0x08A809A0 + 8 i`, `fd` at +8, `bk` at +12; **top = `[0x08A809A8]`** (bin 0 fd);
  bins 1..127 (bin 1 = last remainder). Trim threshold `[0x08A80DA8]` (0x20000), top pad `[0x08A80DAC]`.
- `_free_r` `0x08A552B4`: lock `0x08A55908` (`sceKernelCpuSuspendIntr`), unlock `0x08A55944`; chunk = mem - 8, size & ~1, next size &
  ~3; next == top -> merge (and backward merge if PREV_INUSE clear), `top = p`, and when the merged size >= threshold calls
  `malloc_trim` `0x08A55560(reent, top_pad)`: page 0x1000, `extra = ((top_size - pad + 0xFEF) / 0x1000 - 1) * 0x1000`, `sbrk(-extra)`
  (`0x08A56B64`), top keeps the remainder (e.g. 0x1D0028 -> 0x28) [CD]. Memory above top keeps stale data: **a heap walker must stop
  at top**, not at the arena end.
- Otherwise: backward merge via `prev_size`, forward merge when the chunk after next has PREV_INUSE clear (unlink), then head, foot
  and `frontlink` into its bin.

### 120.3 Entry reader allocation [C]
- `0x08852854(idx, buf, size)` with `buf == 0`: size from `0x08831CAC(idx)` (<= 0 -> returns 0), buffer `0x089BFD60(size, 0x40, 0, 2)`
  (loops until non-null), then a 0x10 job `0x089BFD60(0x10, 0x40, 0, 2)` with vtable words `0x08A69700`/`0x08A69710`. memalign's leading
  remainder (>= 16 bytes) is freed right before the buffer's own chunk.

## 121. Session 123: loader retry on a short read, game heap past 0x0A000000 [CD] in the port

### 121.1 Short read = endless retry [CD]
- Leaving the Character Reference, the loader job reads `disc0:/sce_lbn0x38c8_size0xC822C0` (13.1 MB) into `0x09760AC0`: `sceIoOpen`
  from `0x08830E88` (ra - 8), `sceIoRead(fd, 0x09760AC0, 0xC822C0)` from `0x08831174`, `sceIoClose` from `0x08831188`.
- When `sceIoRead` returns less than the requested size (the port's guard returned `0x89F540`), the code closes, polls
  `sceUmdGetDriveStat` (2 calls per try) and opens/reads again: 57 tries per frame, forever, no frame presented, game thread busy in HLE
  (86%). There is no error path: **any short read of a `sce_lbn` entry hangs the game.** The port must always return the full size (or
  fail the open).
- Consequence for the port: a read clamp is only valid at the real end of guest memory (16.2 reader = single full-size read).

### 121.2 Game heap past 0x0A000000 [CD]
- With the port's bigger game heap (`TTT_HEAP_KB`, partition blocks laid out from `0x08C00000` by `brk_free`), the game's own
  allocations run contiguously past `0x0A000000` up to `brk_free` (the 13.1 MB buffer above spans `0x09760AC0..0x0A3E2D80`). Guest
  pointers between `0x0A000000` and `brk_free` belong to the game heap, above it to the port heap (up to `0x10000000`).

## 122. Session 124: GE registers per primitive, sparking and attack actions [CD] in the port

### 122.1 GE registers the per-prim constants depend on [CD]
- The port's per-prim constants (vertex transform/light block, texture size, screen scale and clip box) read GE state registers only.
  Commands whose value changes never alter them: `0x01` (prim), `0x02`, `0x04` (bezier/prim kick), `0x2A`/`0x2B` (bone/world matrix
  data upload), `0x3A..0x41` (matrix select/data words: view, projection, texture matrices). A generation that moves only when
  any other register takes a new value (plus bulk register restores, the split-screen clip and the scale) reuses the constants for
  95% of the prims in a 2v2 battle with 0 differences (checked against a rebuild every 64 reuses).
- A battle frame issues ~13000-19000 `0x2B` writes (matrix data) and ~1600 port markers `0x00`; the `0xD2` target change costs the GL
  flush it triggers, not the command itself.

### 122.2 Sparking and attacks [CD]
- The sparking flag (fighter `+0xDDB`, section 114) stays set during the attack that ends it: the game clears it only after the
  technique or string. An attack start is read from the combatant record action `+0x984`.
- Actions seen while in sparking (his 2v2 runs, s124-s125): attacks **276, 277, 286 (Kamehameha), 299**; skills (L+O, L+Up+O)
  **268, 270** (= `0x10C..0x111`, the skill class of 77.1); melee strings **206, 212, 221, 230, 231, 233, 234, 242** and rush **73**;
  others **14, 15, 17, 18, 21, 22, 26, 27, 30, 55, 61, 63, 77, 94, 123, 194** (step/guard, move, dash, charge end...; not classified),
  with 12 idle, 16 move, 60 charging. **The game has only 3 attacks (his rule): attack = action `> 0x111 && <= 0x14A`** (77.1 classes);
  melee, rush and skills are not attacks (s125; the s124 "200..255 = attack" inference was wrong).

## 123. Session 128: WLAN free battle setup, stage select rows, time and senzu panels, message boxes [C] static, [CD] in the port

### 123.1 Battle config from the WLAN pages (56_38) [CD]
- Settings struct of 56_38 `S = 0x08B64078` (getter `0x08A816E8` of 56_38, a leaf returning it); same layout as the free battle
  working copy `W+0xB8` (53.2) with the stage block at `S+0x214` (`0x08B6428C`): `+0` stage (`0x24` random), `+8` **time selector
  0..4**, `+0xC` / `+0x10` **senzu count of team A / B (0..4, the value is the count)**.
- Page 1 end `0x08AB9EE4` (56_38): mode 11 (WLAN free battle): time index `= [S+0x21C] + 1`, `>= 5 -> 6`; other modes: forced 5.
  Calls `0x08857A70(a0, a1 mode, a2 stage, a3 time index, t0, t1 stage, t2, t3)`: stores `cfg+8` mode, `+0xC` stage (0x18 -> random
  `% 0x18`), **`+0x10` time index**, `+0x14`, `+0x18` byte, `+0x1C`, `+0x24`, `+0x28` (`cfg = 0x08B48A20`).
- Time table `0x08A7B840` (halfwords, index = `cfg+0x10`): `-1, 60, 120, 180, 240, 300, 999, 45`; index 0 = no limit
  (`0x08858720`), getter `0x088586FC`. **999 s = index 6 = selector 4.**
- Team setter `0x08857B18(team, members, a2, a3, t0)`: team block `0x08B48A20 + 0xC0 + team*0x1D0`: `+0` members, `+0x1B8`/`+0x1B9`
  bytes, **`+0x1BC = t0` = senzu count** (from `[S+0x220]` / `[S+0x224]`); battle reads it with `0x08858C7C(team)` into the team object
  `+0x2D4` (`0x0890F5AC`).
- Other config setters used by 56_38: `0x08857960` (`cfg+0` byte), `0x08857D70` (`+8`, `+0xE0`), `0x08857DC8`/`0x08858044`/`0x08858080`
  (`cfg+0x488` +0/+4/+8), `0x08857F9C` (`+0x5BE4` block), `0x0885800C` (`+0x488` per-team), `0x088584FC` (room player index table
  `+0x464`, 53.x / 30-33).

### 123.2 Stage select rows (main EBOOT, cursor class `0x08A06368`) [CD]
- Each row is a cursor state (`obj+0x78` current, `+0x7C` next via the leaf `0x08A064B0`, value `obj+0x8C+4*state`). Dispatcher
  `0x08A0A0A0` -> per-state handlers: **7 stage `0x08A07284`, 8 time `0x08A0758C`, 9 music `0x08A0777C` (or `0x08A079CC` when
  `obj+0x70`), 10 senzu A `0x08A07AE0`, 11 senzu B `0x08A07D18`**, others `0x08A06BB8`, `0x08A06E6C`, `0x08A09BF4`, `0x08A07F50`.
  Screen order: time (8), senzu A/B (10/11) top right; stage strip (7); music (9) bottom.
- Handlers read the pad entry `0x08B4E990 + 0x58*[obj+0x80]`: `+0x30` pressed (confirm mask `[0x08A793D4]`, back `[0x08A793D0]`),
  `+0x34` repeat: bit 1 left, bit 2 right, bit 4 down, bit 8 up. Values wrap 0..4 (time, senzu) or 0..8 (music); on change they write
  `S+0x214+8 / +0xC / +0x10`.
- **Row moves are not done by the handlers**: up/down call the page callback `[obj+0x12C]` vtable `+0xC8` (a1 0 ok, 1 back, 2 up,
  3 down); the overlay decides the next state. Stage row: bit 8 -> callback 2 (unless the entry is 7), bit 4 -> callback 3. 56_38
  sets states 7..11; **training (48_30) only ever sets 7 and 9** (its time/senzu panels are drawn but unreachable; values infinite / 0).
- Panels drawn over the stage select: time limit class `0x08A0EDAC` (vtable `0x08A74710`, piece name `limit`), senzu class `0x08A0B368`
  (vtable `0x08A74528`, piece `senzu_02`); 56_38 creates its pages at `W+0x2BC 0x089FCE20`, `+0x2C0 0x08A01050`, `+0x2C8` stage select
  `0x08A03C0C` (vtable `0x08A73A10`), `+0x2CC 0x08A0EDAC`, `+0x2D0 0x089F6494` (vtable `0x08A731F8`), `+0x2D4 0x08A0B368`, `+0x2C4
  0x089FDC74`.

### 123.3 WLAN team step and message boxes [CD]
- 56_38 page 1 screen (`[page+8]`): `+0x2F8` per-player phase (11 = team confirmed), `+0x314` frames, `+0x31C` step, `+0x320` frames
  left (45 s timer; at 0 the game keeps the room-order teams: rows 0-1 team A, 2-3 team B, and moves to the character select).
  After the confirm it waits until `+0x314 >= 0x3B`.
- Message boxes (23.2): text id of a box = `[slots+4]` of `0x08A2F7CC(box, slots, n)`; text 879 (0x36F) "Comprobando Memory Stick.
  No apagues el sistema PSP" is also opened by the savedata path at `0x08851824` (after online battles). Progress boxes carry "No
  apagues el sistema PSP" / "turn off"; error boxes do not.

## 124. Session 129: navbar and header restarts, stage select panel arrows, scene requests from Options [C] static, [CD] in the port

### 124.1 Navbar class `0x08A104B4` (widget, root holder `nav+0x80`) [CD]
- `0x08A10CFC(nav, slot, n, table)` (immediate): if `[nav+0x78]` calls the vtable start on `[nav+0x7C]`, copies the entries
  (12 bytes each, terminated by -1) to `nav+0x178`, `nav+0x108 = slot`, then **`0x089D1694(nav, 0)` = widget state 0**. State table
  `0x08A7FF48` (`0x08A80000-0xB8`): 0 `0x08A107B8` (8-byte entries `{h, h, fn}`; the other states follow in the table). State 0 waits the current root anim, re-attaches
  the root holder (`holder+8 = [nav+0x108]`, then `+0x108 = 0`), sets its AGS **state 1 (the bar's intro) at frame 0**, `holder+0x14 = 1`,
  AGS vtable `+0x40(inst, 1)`, then widget state 1.
- `0x08A10DE8(nav, slot, n, table)` (crossfade): counts current and new entries; **equal lists = returns without doing anything** (no
  re-attach either); else old list -> `nav+0x10C`, new -> `+0x178`, `+0x108 = slot`, widget state 3 (AGS state 3, `holder+0x14 = 0`).
  The game uses it inside a page; `char_ref.inc` already did.
- **[CD] Every call of `0x08A10CFC` while the menu is visible produced one fully black frame and a ~6-frame linear fade back** (port
  measurement, every multiplayer phase change and the Clasificacion tab switch). Re-attaching the root holder (`[nav+0x80]+8 = slot`)
  for equal entries and `0x08A10DE8` for different ones removed all of them.
- Header class (`0x08A2D7B4`): `0x08A2E0BC(hdr, title, slot)` stores the title at `hdr+0x1EC`, calls `0x08A2DA7C(hdr, 0, slot)` (root
  holder `[hdr+0xE4]`: `+8 = slot`, AGS state 0, vtable `+0x40`) and `0x089D1694(hdr, 0)`. Same title = re-attach only (`[hdr+0xE4]+8`).
  Not proven to blacken by itself (never called alone).

### 124.2 Stage select time / senzu panels (classes of 123.2) [CD]
- Load (`+0x14` of vtable `0x08A74710`, `0x08A0F594`): holders `+0x78` (AGS states 0..4), `+0x7C` (5..10), `+0x80` (13..14). Time panel
  state table `0x08A7FEE0`: 0 `0x08A0F340` (open, then widget state 1), 1 `0x08A0F424`, 2 `0x08A0F470` (close: AGS 3 or 4 by `+0x70`).
  Anim setter `0x08A0EFA0(panel, ags_state, flag)` (holder `+0x78`: instance of that state, frame 0, `+0x14 = flag`).
- **set_active = vtable entry `+0x88` (function at `+0x8C`): time `0x08A0F564`, senzu `0x08A0BE54`**: `+0x6C = on`, AGS state **2 when on
  (the ◀ ▶ arrows), 1 when off**; senzu also re-sets both team values with `0x08A0B6C4` (arrow side by `+0xBC`). Vtable `+0x5C`
  (`0x08A0F9B8`) draws a navbar hint only while `+0x6C`.
- Callers: **56_38 calls it when its cursor enters/leaves rows 8/10/11** (e.g. `0x08AB5E54` senzu B: `+0xBC = 1`, on; `0x08AB5E84`
  senzu off, row 8, time on at `0x08AB5EB0`); **48_30 (training) never calls it** (panels stay in state 1, no arrows).
- 56_38 page object W (panels at `W+0x2CC` time, `W+0x2D4` senzu, `W+0x2C8` stage select, `W+0x2D0` `0x089F6494`) = the cursor's page
  callback `[cursor+0x12C]` (used by the port; the log line for a mismatch never appeared). 48_30 keeps its panels at `fp+0xA0`/`+0xA8`.

### 124.3 Scene requests and fades [CD]
- **A scene request of 4 issued while Options (scene 11, bank 20 = 21_15) is active is ignored: Options rebuilds itself.** Only the
  main menu (17_11) honours 4 (also 3, 51.1), so Options -> account settings must pass through the main menu (`ac_frame`).
- Fade slot 0 alpha (`0x08B40CE0 + 0xC`) read 128 during visible account screens: the alpha alone does not tell whether the fade layer
  is drawn.
- Entering the multiplayer scene from the main menu: ~6 frames with only the clear drawn while pak 56 loads (port widget in PH_LOAD),
  then the page's own fade-in. LAN entry from the port submenu: ~9 empty frames + the original page fade (original behaviour).

## 125. Session 130: free battle 24_18 cursors, overview and labels (local select) [C] static, [CD] in the port

### 125.1 Cursor objects (class `0x08A06368`) [CD]
- One cursor per row: `W+0x70+4r` (24_18 widget W); the cursor index is the row (= fighter slot). Ctor `0x08A06390` area: `+0x78/+0x7C/+0x80`
  = -1, `+0x84` = 0, `+0x88` = -1. Leaves: `0x08A06490` set `+0x80` (pad entry), `0x08A06498` set `+0x84`, `0x08A064A0` set `+0x88`
  (fighter), `0x08A064B0` set `+0x7C` (next), `0x08A064B8(o, v, st)` set value `+0x8C+4*st` (st -1 = current), `0x08A06500(o, st)` get
  value, `0x08A06538` get `+0x80`, `0x08A06540` get `+0x88`, `0x08A065BC(o, st)` = flag `+0xEC+4*st` xor 1, **`0x08A065E0` = (`+0x80 ==
  +0x84`): every menu SFX of the handlers is gated by it** (own pad; `+0x84` is never set in offline free battle, so only pad 0 sounds).
  `[o+0x68]` = data base `W+0xB8` (rows at base+4+0x6C*r, fighters at base+0x1B4+0x18*f).
- Dispatcher `0x08A0A0A0`: applies `+0x7C` to `+0x78`, then jump table `0x08A744C8` per state: 0 `0x08A08AB4` (team screen), 1 `0x08A090E0`
  (character; `0x08A067B4` when `+0x70 == 1`), 2 `0x08A098A0`, 3 `0x08A06BB8` (colour), 4 `0x08A06E6C` (form), 5 `0x08A09BF4` (overview
  "Sala de juego"), 6 `0x08A07F50`, 7..11 stage rows (123.2). Handlers read pad entry `0x08B4E990 + 0x58*[o+0x80]` (`+0x30` pressed, `+0x34`
  repeat) and call the page callback `[o+0x12C]` vtable `+0xC8` (a1 0 ok, 1 back). Seen masks in this overlay: confirm 0x200, back
  0x100, accept/done 0x1000.
- Team screen (state 0, `0x08A08F98` area): a cursor (pad a1) takes a row whose `+0x58 == -1` and `+0x5C+4*pad != 0`: row `+0x58 = pad`.
- Overview (state 5, `0x08A09BF4`): row = value at state 5 (4 = the "¿OK?" button); the row is "owned" when `[row+0x5C+4*pad] == 1 &&
  [row+0x58] == pad` (always true for 4); confirm -> callback ok; left/right change `+0x50` (CPU level, min -1 in mode 7 else 0, wrap
  to 4) only when owned, `+0x4C` (CPU) and `+0x44` (active), not in modes 3/4.

### 125.2 Page callback `0x08A82F74` (24_18, W vtable +0xC8) [CD]
- Cursor state 1, a1 = 1 (back): if the cursor has flag 5 (opened from the overview) the cursor returns to 5, else every cursor next 0,
  pads (0 for cursor 0, -1 others), values of state 5 = 0 (team screen).
- Cursor state 5, a1 = 0 (ok): r = value at state 5; r in 0..3: hide pages `+0xAC`, `0x089FDE9C(+0xB0)`; cursor r gets value r at state 5,
  flag 5 (`0x08A065AC`), the caller's pad (`0x08A06538` -> `0x08A06490`), the caller gets pad -1, cursor r next 1 (character select of row
  r). r = 4: stage group (state 7) when every active row has a fighter (`!= 0x63`).
- The port drives this callback directly (handoff 69.1): no fake input, no ownership test, no SFX.

### 125.3 Character page label and BTL_HARD_BATTLE [CD]
- Character page `0x089F728C(page, ...)` (4 callers in the 0x089F8xxx class): label holder `[page+0x44C]` (`+0` current instance,
  `+4` table of {state, instance} 8 bytes, `+0xC` count) gets the instance whose state == `[page+0x68]` (the slot): "J1".."J4" by slot,
  so team B's first row (slot 2) reads "J3". Called again on every character change (a per-frame fix flickers; renumber the table).
- `0x089ECCF0(obj, ...)`: attaches holder `obj+0x70` to the slot named `BTL_HARD_BATTLE` (`0x08A72A78`) of holder `[obj+0x68]` (vtable
  +0x98), then the second holder `+0x74` to `0x08A72A88`. Moving the slot rect in the HUD root moves the COM VS COM marker (s130).

## 126. Session 131: battle HUD facts for the port-drawn BT3 bars [CD] in the port
- **Round timer** (draw `0x089F4990`, EBOOT 49.2/49.3): with the time limit off (training, infinite free battle) the digit object
  `timer+0x94` is **0**; only the holders `+0x74` (BTL_RESTTIME / infinity variant) and `+0x90` exist. Battle mode `[0x08B48A28]` = **7 in
  training**. Clearing the holders' visible byte `+0x15` hides the TTT infinity even when the draw itself is skipped (they are also
  drawn outside 0x089F4990). The "time table" read at `0x08A7B840 + 4 * ([0x08B48A20+0x10] & 7)` returned 3997695: that address/index pair
  is wrong for this purpose (do not use it).
- **HUD walk draw classes** (node vtable `[node+0x40]`, draw `[vt+0x6C]`) seen in a 1v1 free battle, first appearance order:
  `089D2704 089D3F60 089E2630 089F3404 089E5674`(life bar) `089D5F44`(abilities) `089F10CC 089F4990`(timer) `089ECAD8 089E4354`(senzu)
  `089F6060`(union counter) `089EBAB8`(partner command) **`089D9738`(enemy arrow, the orange triangle at the top centre)** `089F2194`(charge
  list) `089D6DE0 089E9AF0 089DB318 089EEF80 089D8B2C 08A1DCD4 08A13054 089DFBD0 089EE3FC 08A24C9C 08A3B5F4 08A18730 089D17A8 08A26400
  08A2A8F4 08A35FF0`; after the battle (menus) `08A88584 08A2E6B4 08A11EE0 08A8FD0C 08A8D68C 08A065F4 08A0E210 089F9F34 089F8800 089FB6B0
  089FF8C8 089FCC08 089FD918 08A05634 08A0F874 089F6DC0 08A0C3D4 08A02A3C`. Returning without `orig` in the `0x089CFFFC` wrapper for a node
  whose draw is `0x089D9738` removes the enemy arrow; skipping the `0x089F6060` draw removes the union counter and its gauge.
- **GE registers (as the port's GE reads them; a wrong number broke s131 entrega4-5):** `0x21` blend enable, `0x22` alpha test enable,
  `0x23` depth test enable, `0x24` stencil test enable, `0xDB` alpha test (func | ref<<8 | mask<<16), `0xDC` stencil test, `0xDD` stencil
  ops, `0xDE` depth func, **`0xDF` blend mode (src | dst<<4 | op<<8; 2 = SRC_ALPHA, 3 = ONE_MINUS_SRC_ALPHA, 10 = FIX)**, `0xE0`/`0xE1`
  fixed A/B colour, `0xE8`/`0xE9` pixel masks (RGB / alpha), `0xD4`/`0xD5` scissor (x | y<<10, inclusive), texture `0xA0` TBP0, `0xA8`
  TBW0 (addr>>24 <<16 | width), `0xB8` TSIZE0 (log2 h <<8 | log2 w), `0xC2` TMODE, `0xC3` TPF (3 = 8888), `0xC9` TFUNC (0x100 = modulate
  RGBA), `0xCB` TFLUSH, `0x12` VTYPE, `0x10` BASE, `0x01` VADDR, `0x04` PRIM (6 = sprites). Through-mode sprites written raw into the HUD
  list at `[[0x08B478D0]+8]` from inside a HUD draw wrapper draw in place and in order with the game's pieces.

## 127. Session 132: combo counters, action texts, battle_text, HUD portrait [CD] in the port unless marked

### 127.1 Combo hits and damage (what the TTT counters read)
- Fighter table `[0x08A7DBC8]` (+0 count, [+4] base, stride 0x1A90), lookup by fighter id `entry+0x2C` (all getters below walk it).
- **Hits:** `0x08998D8C(id)` returns `entry+0xB64` (hits this fighter has landed in the current combo); 0 -> fallback `0x0899851C(id)`.
  `+0xB64` is incremented by `0x08949AD4` (called from hit code `0x08939E78/8C`, `0x0896E1DC..0x0896E524`) and zeroed at `0x0896DE08`,
  `0x0896E014`, `0x0896E9EC`, `0x0896F304` [C].
- **Per-frame gates:** `0x08998928(id) == 1` and `0x08998A80(id) != 0` are true **only on the frame a hit lands** (values must be taken on
  those frames and kept); `0x0899881C(id) != 0` while the combo lasts (0 = combo over, the counter hides). Damage value `0x08998680(id)`,
  capped at 99999 by the caller [CD s132].
- Combo counter class (ctor `0x089E9E78(o, side)`, base `0x089E9294`, vtable `0x08A72710`; draw vt+0x6C `0x089E9AF0`, update
  `0x089E9898`, per-frame feed `0x089EA2F0` vt+0x88, set value vt+0x98 `0x089EA9EC` -> `[[o+0x74]+0x30]` then show vt+0x78 `0x089E9DC8`;
  hide vt+0x80 `0x089E9E44` = request state 3 via `0x089D1694`). `+0x90`: 0 = the local player's combo, 1 = the other object (never fired
  in 1v1 offline; +1 when `0x0884F328() == 3`). TTT caps hits at 99 and shows from 2. **TTT only counts the local player's combos.**
- Damage counter class (ctor `0x089EAA14`, vtable `0x08A727B0`, same draw `0x089E9AF0`, feed `0x089EAE54`, set vt+0x98 `0x089EB210`).
- HUD node animation state `+0x48`: -1 never shown, 0 opening, 1 shown, 2 hold, 3 closing; `0x089D1694(o, s)` stores the request in
  `+0x4C/+0x50` (same state again sets byte `+0x5C`) [C].

### 127.2 Action texts and battle_text
- Action texts class `0x089D6390` (vtable `0x08A71338`, draw `0x089D6DE0`, container `+0x6C`): **current text index `+0xA0`**, set by
  vt+0x90 `0x089D72A8(o, n)` (hides holder `[o+0x70+4*old]+0x15`, stores n, shows). Holders `+0x70 + 4n` = AGS 90 states (48.2: states
  3..12). Seen in a 1v1 (s132 informe9): index **0** right after "A luchar" (first hit = "¡Primer ataque!" [?]), then 3 and 7 [?]
  (not identified); each runs states 0 -> 1 (2 s) -> 2 (0.5 s) -> -1 (2 s).
- battle_text (`0x089DAC90`, vtable `0x08A71690`, draw `0x089DB318`, container `+0x80`): state 0 at phase 3 (Ready, ~2.7 s), 1 when the phase
  becomes 4 (Fight), 2 after 2 s, -1 after 0.3 s. Fields `+0x68` 482, `+0x70` 0 in every run seen.
- Victory, defeat, K.O., time up: **not** drawn by battle_text or action texts (no state change of either at the battle end) [CD]; the
  drawing class is still unknown.

### 127.3 HUD portrait texture
- The 1v1 portrait (bar holder `+0x9C`, AGS instance `[holder]`) is drawn as one 2D sprite of the 64x32 GE texture `045_hud_1` (UV 0..64 x
  0..32, mirrored UVs on the right side), colour `0xFF808080`, TFUNC `0x10100` (modulate RGBA, **colour doubling bit 16**), blend on with
  0xDF `0x32` (doubled source alpha). With generated renders on, the port serves it as a 128x64 PNG (`rov_serve` kind 3, masked by
  `games/ttt/renders/hud_1_mask.png`, a parallelogram) [CD].
- Port GE: primitive 5 (triangle fan) with the sprite vertex format works through mode for clipped quads (notices) [CD].

## 128. Session 133: battle HUD events, stat modifiers, phase manager, battle_text index, senzu draw [C] unless marked

### 128.1 Action texts (class `0x089D6390`, AGS 90 `action_text`)
- Update `0x089D68E8` (vt+0x60) picks the index itself each frame from getters of the **local** fighter (`0x0885862C`); last true wins:
  `0x08998EE8`->7, `0x08998E20`->3, `0x08998FAC`->1, `0x08999060`->2, `0x08999198`->0, `0x0899924C`-> -1 (cancels the previous ones),
  `0x08999314`->4, `0x08999454`->5, `0x089995A8`->6, `0x0899966C`->9, `0x08999730`->8. Then vt+0x90 (`0x089D72A8`) with the index [C].
- Getters = rising edge of a fighter flag byte: (cur0|cur1) & ~(prev0|prev1), arrays 0x1A2 apart (cur at A, A+0x1A2; prev A+0x344,
  A+0x4E6). `0x08998E20` reads `+0xDDB` (sparking flag, same byte as the aura). `0x08999198` is level (cur only) [C].
- Index n shows AGS 90 state n+3 (table `0x08A713D0` = 3..12). States (es, his editor): 3 ¡PRIMER ATAQUE!, 4 ¡CONTRA!, 5 ¡BLANCO FIJADO!,
  6 ¡EXPLOSIÓN!, 7 ¡COMBINACIÓN!, 8 ¡ACCIÓN DOBLE!, 9 ¡REANIMACIÓN DE UNIÓN!, 10 ¡EXPLOSIÓN DOBLE!, 11 ¡EXPLOSIÓN EN CADENA!,
  12 ¡REANIMACIÓN DE SENZU!. RHG 93 = one 128x128 CLUT8 sheet, 128x16 strips; slot 30_MODE01 at (91, 119) [CD].
- Vtable `0x08A71338`: vt+0x88 `0x089D6FC0` = show(state), vt+0x90 `0x089D72A8` = set index [C].

### 128.2 Power-up prompt ("¡Potenciación!", class `0x089D72F4`, AGS 146, vtable `0x08A71410`)
- Its update calls `0x089997F4(local fighter)` (rising edge of flag `+0xE8F`) -> `0x089D839C` -> `0x089D7B78(o, 1, 1)` puts its elements
  in state 25 (`149_buttons/02.png`); `+0x14` = shown flag. Kinds `0x089D8148` (jump table `0x08A71550`) set the prompt states [C][CD].

### 128.3 Stat modifiers (TTT ability icons, class vtable `0x08A71270`, draw `0x089D5F44`)
- Update `0x089D60E0`: for icon i 0..3, stat `{0,2,1,3}[i]`, v = `0x089128B4(fighter entry, stat, -1)`; holder `+0x70+4i`, visible byte
  `+0x15` = (v != 0), state i+3 (+4 when v < 0). Same as BT3 `BtlStat_GetMod`: stat 0 attack, 1 defence, 2 ki, 3 speed [CD s133].
- The senzu draw is NOT a child of this node (hiding its holders is safe) [CD].

### 128.4 Technique window name (class `0x089F1824`, draw `0x089F2194`)
- Draws AGS 129 (band + burst) with `jal 0x089D1B94` at `0x089F2284` (ra `0x089F228C`, s0 = window), then the name: style struct on the
  stack at sp+0x40 (+8 fill `alpha<<24 | 0x134AFF` orange or `0xFF4B13` blue for index >= 5, +0xC byte 0, +0x10/+0x14 = 1, +0x18 outline
  `0x404040`, +0x1C = 1), `0x088321EC(font, style)`, `0x08832530(font, x, y, str, ...)` at `0x089F23F4` (ra `0x089F23FC`), font end
  `0x08832500`. s0 saved at sp+0x60. Outline mode +0x1C = 2 (bar names) draws a visible outline [C][CD].
- `0x08832530` is a **probe** in recomp.txt, not a wrapper.

### 128.5 Phase manager and battle flow
- Manager `[0x08A7D880]`: +0 phase, **phase block = manager + 4 (an address, not a pointer)**: sub-state +8, timer object +0xC (its
  value 0..1 at manager +0x1C). Phase tables `0x08A7D884` (normal), `0x08A7D944`, `0x08A7DA04`, `0x08A7DAC4`: 8 phases x 0x18 (init,
  ?, update, end, +0x14 extra). Phases: 0, 1 intros, 2 team banners, 3 Ready/Fight `0x089098D0`, 4 combat, 5 finish `0x08909E9C`
  update `0x0890A044`, 6 result decision, 7 result screen [C][CD s133].
- Phase 3: sub 0 waits 0.8 s, shows Ready (container vt+0xA0 index 0), arms a 2.0 s timer, sub 1; at its end and `0x089097F8` (sound
  0x100B ready) -> vt+0x160 = Fight (voice). Value 0..1 at manager+0x1C: seconds left = 2 x (1 - v) [CD].
- Phase 5 (`0x08909E9C`) arms 3.5 s then: `0x088568AC` && `0x0885692C` -> index 5, else `0x088568AC` -> 8, else `0x088568D4` -> 3,
  `0x088568F0`/`0x0885690C` other ends. Result (`0x08906D9C`, `0x08907014`, `0x08907564`): index 1 win, 2 lose, 6 (if `0x08856870` = -1,
  draw). Measured: 8 at a K.O., 1 at a win (fase 6), 7 seen in phase 4 (meaning unknown) [CD s133]. 5 = perfect is inferred [C-1].
- Container (HUD) vtable `0x08A710F8`: vt+0xA0 `0x089D4030` -> child `+0x80` (battle_text) vt+0x90 `0x089DB550` (`+0x70` = index, hides
  its holder `+0x6C`, opens it); vt+0x158 creates child `+0x9C`, +0x160 opens it, +0x168 = is it running, +0x170 closes it [C].

### 128.6 Senzu draw (class vtable `0x08A71A00`, draw `0x089E4354`, update `0x089E4128`)
- Draw: returns at once if vt+0x40 `0x089D1648` (state +0x48 == -1); then holders `+0x7C`, `+0x80` (instance `[h]`, visible `+0x15`):
  copies holder fields into the instance (+8 slot, +0x18/+0x1C offset, +0x2C/+0x30, +0x34.., +0x20/+0x24 scale, +0x28, +0x40.. colour,
  +0x50 flags) and calls `0x089D1B94(instance)` (ra `0x089E4440` / `0x089E44EC`); then the count digits `[o+0x84]` (needs `[+0x28]`).
  Open/close vt+0x78 / +0x80 = `0x089D1694(o, 1 / 2)` [C].
- s133 measurement: in combat state 1, holders visible, slot (54, 45) 18x18 at scale 0.85, alpha 1; **no GE primitive reached the GPU
  between markers placed around the draw** (gpu.cpp `sz_dbg`, 4 frames) [CD]. Resolved in s134 (129.2): the port draws the pieces.

## 129. Session 134: instance draw, results screen, pause class, measured BT3 look [C] unless marked

### 129.1 Instance draw `0x089D1B94(inst)`
- Mask `+0x50` bit 1 (position from slot): `0x08840B04(slot [+0x34], &inst+0, &inst+4, sp, sp+4)` writes the slot position and two
  flags; if either flag is 0 the draw is skipped. Without a slot (`+0x34` = 0, mask 0) the flags stay 1 and nothing gates.
- Then: position = `+0/+4` + int offset `+8/+0xC`, z `+0x28` -> scene vt+0x90; colour `+0x10..+0x1C` -> vt+0xB0; scale `+0x20/+0x24` ->
  vt+0x88; if byte `+0x4C` != 0, second colour `+0x40..+0x48` (alpha 1) -> vt+0x108; draw = scene vt+0x20.
- AGS draws write GE words immediately into the current list (`[[0x08B478D0]+8]`); they set VTYPE (0x12) only when it changed, so a
  parser of one draw's words must not reuse a VTYPE from elsewhere [CD].
- **Child slot rects follow the parent instance** (position + offset): the senzu frame (`+0x80`) and digit slots sit inside the icon
  instance; their rects already include the icon's offset. Adding the offset again doubled it [CD].

### 129.2 Senzu (completes 128.6) [CD]
- The game's own draw of the senzu with the BT3 root emitted nothing (cause not proven). The port draws them itself: per piece copy of
  the game's fields into the instance (slot 0, position = slot rect, offset kept in `+8/+0xC`, scale, `+0x4C` = 1, mask 0), call
  `0x089D1B94`, restore 0x54 bytes. Icon `+0x7C` gets the offset (-51, -6) / (+57, -6); frame `+0x80` and digits `[o+0x84]` (instance per
  digit value `[d+4k]`, slots `[[d+0x28]+4i]`, count `+0x2C`, value `+0x30`, fixed-width byte `+0x34`) use their own rects, no offset.
  The root slot alpha stays 1 (not the cause).

### 129.3 Results screen (phase 7) class: vtable `0x08A74FF0`, draw `0x08A1DCD4` (vt+0x6C entry), load vt+0x10 `0x08A1F62C`
- Load: AGS handles at `+0x70+8k`, holders at `+0x74+8k` (each holder uses the handle just before it, `0x089D1EE8(holder, ags, first,
  last)`). k = 3 `221 results_title_bg` (handle `+0x88`, holder `+0x8C`, states 0..3); **k = 4 `223 results_text` with RHG
  `0x884F328() + 0xE0` (language) (handle `+0x90`, holder `+0x94` = the "VICTORIA/DERROTA" title, states 0..3)**; k = 5 `230 results_stats`.
  Draw: 14 holders `+0x74 + 8i` and digit objects.
- The title sprite measured on screen (17, 12)-(273, 44) (256x32, 2 prims), text left-aligned inside; AGS fade in from alpha 0.13 [CD].
- When the result screen closes, the title draws nothing for many frames while the node is still walked [CD].
- Win/lose for the local player = battle_text index of phase 6 (1 win, 2 lose, 6 draw) (128.5).

### 129.4 Pause menu class: vtable `0x08A74900`, draw `0x08A13054`, load `0x08A12D70`
- Loads 3 AGS from the table at `0x08A80038` (codes 160, 169, 173 with RHG 161, 170, 174; battle_ui `pause_bg` group); draw picks holder
  `+0x80` when `+0x68` == 2 else `+0x84` [C-1]. (Seen in the phase 7 census because the results container creates it, `0x08A12028`.)

### 129.5 Other facts
- Text measure `0x08831F68(font, str)` returns about **1.9 px per glyph more** than the drawn width of the HUD name font ("Trunks
  (Espada)" 95 vs 66, "Dodoria" 49 vs 36). Right-aligned text must use `w - 1.9 * glyphs` [CD].
- Local player's target: the view of the P1 bar (`hud_view(bar0)`, virtual +0x90 of `[bar+0xC]`) `+0x14` = target fighter id (`+0x2C`);
  it swaps on target change in 2v2 [CD].
- Bars manager `+0x74 + 4k`: 0 = P1, 1 = P1's partner, 2 = opponent 1, 3 = opponent 2 (fixed per fighter, not per target) [CD].
- BT3 (decomp/emulator, not TTT): the lost part of the top life bar shows the next bar's colour at **0.62 brightness** (GS blend of the
  masked pass, measured on his PCSX2 capture: (5,196,12) -> (2,121,8)); `HudNotice_DrawTrail` second pass of the Winner word uses
  `GsBeginAddAlpha` with `FRAME_1` mask 0xFFFFFF: it writes alpha only, nothing visible [CD].

## 130. Session 139: power-up prompt draw, partner command states, stat modifier sources [C] unless marked
- Prompt draw `0x089D8B2C(o)`: returns if vt+0x40 says hidden; holder `[o+0x70]` drawn by `jal 0x089D1B94` at `0x089D8C0C` (**ra
  `0x089D8C14`**, s0 = o), then 9 holders `[o+0x74 + 4i]`, i 0..8, at `0x089D8CC4` (**ra `0x089D8CCC`**, s0 = i, s2 = o + 4i). Each holder
  is copied field by field into its instance before the draw (49.1 layout) [C].
- `0x089D839C(o)` = power-up show: `a1 = o+0x98`; if `[o+0xAC]` == 0 it sets it to 1 and calls `0x089D7B78(o, 1, 1)`. `0x089D83D0`:
  if `[o+0xA8]` and `[o+0xA4]` != 3 -> `0x089D1694(.., 5)` [C]. `0x089D7B78(o, kind, on)`: holder `[o+0x70]` instance = the entry of its
  list (`[h+4]` pairs (key, instance), count `[h+0xC]`) whose key == kind; the 9 holders get per-element states (s2 starts at 0x19 = 25,
  slots from `0x089D7A70` names + `0x08840DC4`) [C].
- **Measured [CD s139]:** with kind 1 (power-up) holder `+0x70` (state 1) is a short flash (~3 frames, instance at 0,0 scale 1); the
  "¡Potenciación!" title is the holder of the `+0x74` loop whose instance is its state 25. Not calling `0x089D1B94` for both hides the
  whole notice; the "Shift" button icon is another holder (kept). TTT title rest box on screen (1916x1090 capture): x 0..403, y 645..688
  = centre (50.5, 166.3) in 480x272.
- **`0x089D1B94` does not emit the sprite into the GE list during the call [CD s139]:** reading the list pointer `[[0x08B478D0]+8]`
  before/after the call found no PRIM (the HUD sprites are built later from the packet buffer, 46.5); the port's GE discard markers
  around the call do not hide it. To hide an instance: skip the call.
- Partner command (vtable `0x08A72984`, strings `BTL_COMMAND`, `TEXT_COMMAND`; update `0x089EC42C` finds P1 (`0x0885862C`) and its
  partner in `[0x08A7DBC8]`): text holder `[o+0x78]` current instance = list key **0 Normal, 1 Concentración/Focus, 2 Dividido/Split**;
  key -1 (no entry) on the first frames of the battle [CD s139].
- Stat modifier getter `0x089128B4(entry, stat, -1)`: sums signed bytes of the per-stat block `entry + 0xC60 + 24*stat` (+0..+8, +0xA..)
  plus `+0xC`, reads `+0xDDB` (sparking), `+0xF7D`, life `+0x1A34` thresholds 10000 / 20000 / 25000 (fp 0x19 / 0xF / 5), then per stat
  (jump on stat 0..3) ability checks (`0x08926E94`, member table `+0x9D0`, flags 0x4000000/0x8000000, `+0x1A5D`). **No timers**: modifiers
  last while their condition holds (no "last 3 s" state like SZ buffs) [C-1]. Seen: Goku (Medio) ki -10 at low life [CD].

## 131. Session 141: bar holders and root slot, allocation failure path, opponent portrait load [C] unless marked

- Battle bar (class `0x089E5674` draw): holders `bar + 0x70 + 4k` (k 0..15). Holder `+8` = its slot. **Only the holders whose slot is
  the bar's root slot (holder 0's, `BTL_HP_MAIN_xP`) are placed from that slot; every other holder's slot is a child rect of the body
  instance and follows it** [CD]. A y offset written in holder `+0x1C` moves the whole bar when applied only to root-attached holders;
  written on every holder it is applied twice to the children (they leave the screen) [CD]. Swapping holder slot pointers only during
  the draw call moves the root pieces but not the children (children read the parent instance, not their own slot) [CD].
  Ability icon objects (`BTL_ABILITY_xP_n`, 4 holders) have their own root slots and need their own offset [CD]. Slot y of
  `BTL_HP_MAIN_3P` vs `_4P` differ by 222 (root 10) [CD].
- `0x089BFDF4(size, align)` allocator: on failure the callers reach `0x08A50A18` -> `0x08A55710` -> **`0x08A54C80`, an endless fatal loop**
  (the game thread stops producing frames; port watchdog `colgado: 8 s sin cuadros nuevos`) [CD].
- Holder setup `0x089D1EE8(holder, handle, first, last)`: allocates per AGS state; **`0x089D1FC0` is the call site of the allocation**;
  a handle whose AGS/RHG bytes are not real asks for absurd sizes (seen 441 MB, 3.8 GB) [CD]. Stack seen: `0x089D1FC0 0x08A50A34
  0x089BFE0C 0x089D23C0 0x08A54F40 0x08A55554 0x08A558B8 0x0882D68C 0x089BFE54 0x0882D360 0x0882D7B8 0x0882F520` [CD].
- Opponent portrait (port-loaded, `0x088404D8(0x08B48200, fighter pak, 0x2F, 0x30)` + `0x089D1EE8(in, h, 1, -1)` into bar `+0x9C`): in a
  second battle of the same session the fighter record `[0x08B61178 + 4*slot] + 0x10` can point at a pak whose entries are not the
  portrait data when the bar is built (the load gives garbage sizes) [CD symptom]. **Closed s142 (132.2): the pak streams in after the
  record is set; the port now loads the portrait only from phase 3 (Ready).**
- libgu packet buffers `[0x08AF3200/4]`, size `[0x08AF320C]` (0x68000), allocated by `0x0882F6F4`, freed by `0x0882F68C` (port moves them
  for split screen) [C] (already used, recorded here).

## 132. Session 142: AGS loader internals, holder counts, CPU bar load loop, rand callers [C] unless marked

### 132.1 AGS pair loader and holder
- `0x088404D8` -> `0x088403F0(mgr, pak, ags, rhg)`: offsets `wsbw([pak + 4*code]) & ~3` (BE), scans `mgr+4..` for a free slot (0x200), allocs
  0x1C (`0x089BFDF4`), ctor `0x088412F4(obj, ags_ptr, rhg_ptr)` (vtable `0x08A68F10`, serial from `[0x08A78F80]` into `obj+0`), returns
  `[obj+0]` (the serial). **No lookup/sharing; table full -> returns 0.** Load method (vtable `+0x18`, fn `0x08840F88`): AGS parse
  `0x0881E29C` (writes pointers computed from counts: a re-parse of the same data is harmless) then RHG `0x08840924([0x08A78F78], rhg)`.
- Holder `0x089D1EE8(holder, handle, first, last)`: `last == -1` -> `last = first`; count = last - first + 1 stored `+0xC`, pairs array
  `0x089BFE3C(count * 8)` at `0x089D1FB8` (ra `0x089D1FC0`), then one 0x54 instance per state (`0x089BFDF4`, ra `0x089D23C0`). Frame 0x270:
  at an allocation inside it, s0 = last, s3 = first, s2 = handle, s7 = holder, caller ra at `sp_gate + 0x274` (sp of `0x089BFD60`'s entry) [CD
  decode used by the port's impossible-request log].
- `0x089BFE3C(n)` = array alloc (gate `0x089BFD60(n, 0x40, 0, 2)`), `0x089BFDF4(n)` = object alloc (same gate).
- Holder `+0` stays 0 right after setup even when the portrait works; it is set once the bar's attach (`vtable +0xF0`, `0x089E642C`) runs [CD].

### 132.2 CPU bar class load `0x089E84DC` [C]
- `[o+0x108] = 0x08A72530` (descriptor table, 16 entries x 0x14: `+0` AGS code, `+4` RHG code, `+8` name, `+0xC` first, `+0x10` last); per
  entry: `0x089E72E0(desc, lang_add)` loads the pair (entry 11 adds `0x0884F328()` = language), then `0x089E7370(handle, desc)` makes the
  holder: last `-1` -> `0x089D1EE8(in, h, first, -1)`, else `(first, last)` from the descriptor. 1P/2P loads use the same helper (`0x089E74B4`,
  `0x089E7CDC`). The only game holder calls with non-constant first/last are these and `0x08A2E380/3B4` (`+0x160/+0x164`).
- Fighter pak of a record streams in after `[rec+0x10]` is set: loading the portrait AGS 0x2F/0x30 too early reads incomplete data
  (garbage holder counts, empty portrait). From Ready (phase 3, `[[0x08A7D880]] >= 3`) it is always complete [CD s142].

### 132.3 Rand callers (`0x089C044C`, 89 sites) by area [C]
- `0x08863xxx..0x08876xxx` effects/particles; `0x089AD558..5D8` shake (port: private MT, 33); `0x089AFD7C`; face ctrl `0x089B32F8`,
  `0x089B3380`, **blink `0x089B3440` (two draws per blink at `0x089B34D8`/`0x089B34E8`: timer 90+ and duration 3+)**, expression setter
  `0x089B3754`, `0x089B3B28/3BE0`; battle `0x08908D24`, `0x089920D4..241C`, `0x08811B1C` (net); menus `0x08A04A0C..0x08A08A74`.
- Blink runs from the per-object face update `0x089B3F38` <- object update `0x089AF124` <- battle tick `0x0885AD18`. **The port calls
  `0x089AF124` itself in its menu 3D views** (select/room/map 3D, Character Reference viewer): those draws consume the shared rand.
- `0x089C03DC` reseeds from the clock and zeroes the counter (room join, `0x08AAB8DC`); `0x089C0130(seed)` seeds.

## 133. Session 145: game room AGS, AGS resource fields, empty state lists [C] static, [CD] confirmed in game

### 133.1 char_select AGS (asset, read from his pak) [CD]
- `2_renders_ags`: `041+n` select AGS = 1 state, 1 whole-texture element (264x172, pos (0,35), scale 1). `112+n` game room AGS = 1 state,
  17 elements on texture 0 (264x172), pos (-n,-m) (Goku (-17,-57), Cui (-12,-48)), scale 1: one main strip (Goku x 29-245, y 57-107)
  plus 8 slices per side 1-2 px wide whose group colour alphas are 0.1, 0.2, 0.3, 0.4, 0.5, 0.65, 0.8, 0.9 (main 1.0) = the row's faded
  ends. Group colour index = info row word 3 (`pinfo + 32*g + 12`); colour pool (vec4 floats RGBA) at
  `al16(al16(p0 + 8*n0) + 8*n1 + 16*[h+36])`, count `[h+44]` (state header h).

### 133.2 AGS resource and failure mode [C, CD]
- `0x088403F0` allocs a 0x1C handle object (vtable `0x08A68F40` after the ctor `0x088412F4`): `+0` serial, `+4` 1, `+8` resource,
  `+0xC/+0x10/+0x14` state vector (begin, end, cap). Resource (0x20, ctor `0x08840E50`, vtable `0x08A68350`): load `0x08840F88` sets
  `+0xC` = AGS pointer only when `0x0881E29C` parses, `+8` = RHG cache value (`0x08840924`), `+0x10` RHG key, `+0x14` state count.
- **If the AGS bytes are bad (e.g. zero), the resource stays all zero, the handle's state vector stays empty, and holders built with
  `0x089D1EE8` get instances with `+0x30 = 0`: every draw of them emits nothing (black screen), with no error anywhere [CD s145].**
  The 0x54 holder fields seen: `+0x10` float step (1.0), `+0x14` restart byte, `+0x15` visible byte, `+0x28` 0xFFFF, `+0x38` handle
  serial, `+0x50` 7.
- Pak loader record (`0x089D26A0` init, `0x089D2828(L, idx)` request, 0x28 bytes): `+0` state (3 = done), `+8` size, `+0xC`/`+0x14` data
  pointer, `+0x10` PACKFILE index, `+0x24` owner widget. Seen for the CR pak: `00000003 08A70DF8 00483700 0917E940 00006718 0917E940
  00483700 00000001 0BFF00A4 08FCC4C0`.

## 134. Session 146: battle setup members, battle start model load, stencil and blending [C] unless marked

### 134.1 Battle setup members (base `0x08B48A20`) [C]
- Team `t` (0/1) stride `0x1D0`; member count = `[0x08B48A20 + t*0x1D0 + 0xC0]` (getter `0x08858974(t)`).
- Member record getter `0x08858698(t, m)` returns `0x08B48AE0 + t*0x1D0 + m*0xD8 + 8`; record `+0` chara (sysid), `+8` costume
  (menu colour), `+0xC` flag byte (picks the `0x089C6D60` path in `0x089AE388`).
- Player row (selection row, 0..3) of a member: `0x088584FC(t, m, row)` writes `[0x08B48A20 + t*8 + m*4 + 0x464]`; read it back
  there [CD s146: J1 = row 0, CPU J4 = row 3 in a 1v1].

### 134.2 Battle start member models [C, CD]
- `0x08855D4C` state machine, block at `0x08856100`: for team 0 then team 1, member 0 then 1 (if count >= 2): `v0 = 0x08858698(t, m)`,
  then `0x089AE388(slot, [v0], [v0+8], [v0+0xC]&1)`; slot = 0 literal for the first call, then `s1` (counter).
- `0x089AE388`: `andi a3`, `move s0, a1`, then `jal 0x089C6CA0` (ra `0x089AE3C8`) or `jal 0x089C6D60` (ra `0x089AE3B4`) for the model
  PACKFILE index; **`v0` still holds the member record pointer at that call** (not modified before it), `s1` is the caller's counter
  (stale for slot 0). Used by the port to serve the damaged pak of a member at battle start [CD s146: model and portrait start
  damaged].
- Combatant fields used for the costume at start: `+0x1A58` damaged byte (1 = level 2 reached, no further break, transformations keep
  it), `+0x16FC` variant byte (passed as `r7` to the change loader `0x08933D80`), `+0x2C` entity slot, `+4` team (`&1`).

### 134.3 GE stencil REPLACE and blending (port GL, not EBOOT) [CD]
- On the GE, blending uses the fragment alpha; with stencil test and zpass REPLACE the framebuffer alpha takes the stencil reference.
  TTT uses this on translucent model parts (Cui's scouter glass: func `FF0901`/`FF1801`, ops `020000`, blend `032`, texture
  function `104`, vertex alpha `0x99`, texture alpha 0x80 = 0.5 after the port's PSP halving). Writing the reference as the shader's
  output alpha made the blend use it (3.5% / 9.4%). Port fix: dual-source blending (`gpu/gpu_gl.h`).

## 135. Session 147: colour selector internals, face rand, net per-frame hooks [C] static, [CD] confirmed in game

### 135.1 Colour selector (class of 79.4) [CD]
- Refresh **`0x089FC394(obj, frame_state, loop)`**: frame holder `[obj+0x78]` gets `frame_state`; callers `0x089FC6B8` (0, 0 = open),
  `0x089FC798` (1, 1 = normal), `0x089FC7CC` (2, 0 = close). Rows k = 0..3 (holders `[obj+0x7C+4k]`) are bound to the slot
  `"30_color_%02d_on"` of the frame's current scene (`[h+8]` = slot), state `colour == k ? 4+2k : 3+2k`, `+0x14 = 0` and
  restart(0), visible `+0x15 = k < count` (count = halfword `+0xA` of the character entry). Record by vfunc `+0xA0` with
  `[obj+0x68]` = player row; `[obj+0x8C]` cached colour. Update `0x089FCA48` calls the refresh (1, 1) when the record colour changes.
- Draw **`0x089FCC08`**: skips the rows when vfunc `+0x40` (hidden) returns non-zero, or `obj+0x48`/`+0x50` are 2 (closing) or -1.
- Input **`0x08A06BB8(mgr)`**: `[mgr+0x68]` data base, `[mgr+0x80]` pad index, **`[mgr+0x88]` player row**; record =
  `[mgr+0x68] + 0x1B4 + 0x18*row` (`+4` menu number, low byte; `+0xC` colour); repeat bits of pad `+0x34`: 8 previous, 4 next
  (up/down); edges `+0x30`; cursor sound `0x0881B170(1, 3)`, confirm `(1, 6)`.
- **Net battles replay every player's pad on every machine, and this input function runs for the rival's row too** (also before
  the local selector was drawn). Port logic on it must depend only on the record and the pad.

### 135.2 Face controller rand [CD]
- `0x089C044C(n)` = `counter++` (`0x08A7E8B4`), `MT() % n`. Its only callers in `0x089B3200..0x089B4200` are the face controller:
  `0x089B32F8`, `0x089B3380`, **`0x089B34D8`/`0x089B34E8` (blink in `0x089B3440`: wait `rand(90)+90`, close `rand(3)+3` frames)**,
  `0x089B3754`, `0x089B3B28`, `0x089B3BE0`. Any object with a face (also port viewer models) consumes the shared RNG, so an object
  alive on one machine only desyncs a net battle (sync check 33.2). Port: these 7 sites use a private generator.
- `0x089AFD7C` (anim ids 0x5C0..0x5D2 pick a 1/10000 variant) is another object-update rand site, unhandled.

### 135.3 Per-frame hooks in net sessions [CD]
- In the net select (scene 8 pages) the mode word `[0x08B48A28]` is **8**; 11..13 only during the battle.
- The main loop never calls `0x0881A1A0` while a net session runs; `0x0881A140` (local pad read) runs every frame. Port: the 3D
  views and the viewer tick from `0x0881A140` when `0x0881A1A0` did not run in the last 2 vblanks.

## 136. Session 148: skin matrices, animation speed, transformations, event cameras, moon effects [C] static, [CD] confirmed in game

### 136.1 Skin matrices [C, CD]
- The bone-matrix table entry is 128 bytes per bone id: **two 4x4 matrices** (`+0x00`, `+0x40`). The emitter `0x0880DAB4` loads, per
  part-group slot, both into GE bone matrices 2i and 2i+1 (slot byte 0xFF = keep the loaded one). Groups use 2 weights per slot
  (VTYPE `0x4301`/`0xC301`).
- Builder `0x0880C9BC` (reads `obj+0x16B4`): for each bone node `[obj+0xDA0+0xC+4i]`, matrix 1 from node `+0x10..0x40`, matrix 2 from
  `+0x50..0x80`, both times the pMdl box-scale matrix (`pMdl+0x40`, per-axis scale: 1 BT3 conversions, about 9/18/3 TTT models, 512 seen
  in a mod). **Matrix rows therefore have length = that scale**; a model-space offset must use `row/|row|` directions. [CD] s148.

### 136.2 Animation speed and play [C, CD]
- `0x089B02E4` (object animation init, called from creation `0x0880E0AC`): speed `+0xB60+0x140` = `0x089ADE5C()` = global
  `[0x089AD6C0()+0xB4D44]`, written once at `0x089ADDBC` as **2.0** (frames per 30 Hz tick). `0x089B0374` blend time: `+0x148 = 1/(sec*30)`.
- `0x089B14C8(obj, anim, mode)` plays without touching the speed. Callers: `0x08855328` (loader-job object, anim 0 loop), `0x088FF994`
  (thin wrapper `0x088FF97C`), `0x08930A90` (anims >= 0x19E, data used in place from `1_p`, on slot `[0x08B61178+4*[s0+8]]`).
  Support/extra characters keep 2.0; fighters get theirs from `0x08915D08/0x08915D30`. [CD] port halves it at 60 fps.

### 136.3 Transformations [C, CD]
- Type byte = param `+0xAA+i` (BT3 `0xA0+i`); effect byte `+0xAE+i` copied to fighter `+0x16F8`; fusion class `+0xBB..0xBD` (1 Metamoru).
  Param base = `[entity+0x91C]`.
- Setup `0x08983954(cb, form)`: entity `[0x08B61178 + 4*[cb+0x2C]]`; type 0->action 0xFA, 1->0xFB, 2->0xFC, 3->0xFD, 4->0xFE; **type 2 refused at
  `0x08983A14`** (return 0). Availability `0x089834F4` (callers `0x0892FA6C`, `0x08A00D94`, `0x08A0E33C`) **refuses type 2 at `0x08983638`**.
- Action handler table base `0x08A7DC98` (4 bytes per action id): 0xFA `0x0897FDD4` (BT3 TransformA), 0xFB `0x0897DC98` (B), **0xFC
  `0x0897E024` (C, complete)**, 0xFD `0x08980510` (D, Cell), 0xFE `0x08980BE4` (E, Pilaf), 0x113 `0x08972760`.
- Event cameras: loader `0x089B44BC` stores model sub-entries 0x12-0x15 (`036..039_camera_event_N.cma`) at fighter `+0x908/+0x90C/+0x910/
  +0x914`; players `0x089AAC30` (+0x908, read at `0x089AAC48`), `0x089AAC8C` (+0x90C), `0x089AACE8` (+0x910), called from `0x08919F08`
  for flags 0xD7/0xD8/0xD9 (BT3 `ChrCam_UpdateDemo`); **+0x914 is never played**. BT3 users: TransformC/D and Metamoru 0xD7+0xD9, Potara 0xD8+0xD9.

### 136.4 Transformation effect and the moon [C, CD]
- Effect kind from `+0x16F8` at `0x0892A9CC` (jump table `0x08A6CD38`, same as BT3 `BtlChar_SpawnFxBits0`): effect 3 "Night Only" -> kind 5,
  4 "Artificial Moon" -> kind 6. Start `0x088F7140(req {obj, kind})`, task class `0x08A7D3C8` (update `0x088F6AFC`, draw `0x088F6F50`,
  nodes `0x088F56B0`, attribute test `0x089B15F0` with masks from `0x08A6B4C0`); work `+0x24` kind, `+0x550 & 0x200` sprite on.
- Kind 5 draws the stage sprite `0x088871A4` only when `[[0x08A7BDE8]+8] & 4`. Loader **`0x08886EEC`** (BT3 `EftStage_LoadSprite`, called from
  stage effect init `0x08886F78`): gate `0x089B721C`, pack `[[0x08A7F280]+0xC]`, size `0x0887BB8C(pack, 0x14)` > 0 -> bit 4, data
  `0x0887BB6C(pack, 0x14)` -> texture `0x08902C10(sf+0x10, data)`.
- Gate `0x089B721C` (BT3 `BtlStage_IsReady`): `[0x08A7E678] != 0`, `([0x08B4E680] & [0x08A6FFB0]=0x2000) == [0x08A6FFB8]=0`, same for
  `0x08B4E684`, `[[0x08A7E678]+0x34] & 1 == 0`. [CD] with a BT3 night map the loader runs, the pack has entry 20 (1408 bytes) and the bit
  stays clear (gate failing at init is the leading explanation, not confirmed).
- Emitter sets: init `0x088F6F94` loads **6** sets (ids 0x1C1, 0x1D9, 0x1FA, 0x215, 0x22B, 0x246 via `0x0889BB64(0,set,0,0,1,id)`, 0x320 bytes
  each at `[0x08A7D3E0]`); kind->set `0x088F5600` (table `0x08A6B4E8`): 0 set0, 1-4 set1, **5 and 6 NULL**, 7 set2, 8 set3, 9 set4, 10 set5.
  BT3 loads 8 (0x192, 0x1AA, 0x1C0, 0x1C1, 0x1CB, 0x1E6, 0x1FC, 0x217) and gives kind 6 its set 3 (artificial moon, BT3 id 0x1C1). TTT has
  no artificial moon particles.

## 137. Session 149: pak indices, stage sprite, transform sets, camera cuts, demo camera modes, collision BVH [C] static, [CD] confirmed in game

### 137.1 Pak index convention [C, CD]
- `0x0887BB8C(pack, k)` = `pack[k+1] - pack[k]` and `0x0887BB6C(pack, k)` = `pack + pack[k]` with `pack` = the container start: **the count
  word is index 0**, so the game's entry k is the 0-based file k-1 of the usual list (BT3 `BtlScene_GetPackEntrySize` identical). Stage
  entry 0x14 (sun/moon sprite) = file 19, water bank 0x12 = file 17. Same for `0x0889BB64` set ids: BT3 resident id 0x1C1 = file 448. [CD]

### 137.2 Stage sprite [C, CD]
- Stage effect create `0x08887014` -> init `0x08886F78` -> loader `0x08886EEC` (= BT3 `EftStage_LoadSprite`): gate `0x089B721C`, size of
  entry 0x14 > 0 -> `[[0x08A7BDE8]+8] |= 4`, texture set `0x08902C10(sf+0x10, entry)`. **At stage init the gate is false in TTT** (the
  sprite is never loaded on any map): calling the loader again in battle works. [CD]
- Draw `0x088871A4(pos)` (from transform draw `0x088F6F50` for kind 5 with work `+0x550 & 0x200`): gate + bit 4, 128-grey colour, size 16
  (`0x4180`), camera matrix `[0x08A7E25C]+0x140` copied to `[0x08B48A18]`, then `0x08881794`. [C]

### 137.3 Transformation emitter sets [C, CD]
- Manager: init `0x088F6F94` (0x12C8 work at `[0x08A7D3E0]`, 6 sets of 0x320), update `0x088F70EC` (`0x08897458(set)` x6), term
  `0x088F7080` (`0x088973B0(set)` x6, then free); descriptor `0x08A7D3B0..` (+0 update, +4 init, +8 term). `0x0889BB64(owner, set, head,
  pack, common, idx)`: `set+0x31C = owner`; head from `head`, or `0x0887BB40(idx)` (common = 1) or `0x0887BB6C(pack, idx)`; layout as BT3
  `EftEmit_LoadSet` (head 0x40: mask, nGroups, nParts; groups 0x20 {kind, nParts, nRes}; then res entries, then part entries, two per part
  except group kinds 2 and 0xE). A set built from a mod pak with `(0, S, 0, pak, 2, 1)` works for kind 6 (artificial moon). [CD]

### 137.4 Fighter camera cuts [C, CD]
- `0x0891A464(combatant, table, cut)` = BT3 `ChrCam_RequestCut`: stores table/cut at `+0x4F0/+0x4F4`, raises `+0x1078` (priority byte
  `+0x155E`). 35 callers. `0x0896F3D8(combatant, class)` = BT3 `BtlSuper_RequestCut` (class 2/3/4 -> cut 0/1/2, classes 0/1 -> 0), 7 callers
  (beam, warp beam, long beam, repeat, rush handlers). Ultimate start requests (0, 3) at `0x089721A8`; cinematic skill (1, 5) at
  `0x089823D0` (handler `0x0898228C`, actions 0x10C/0x10D). `0x08948CB8(combatant)` = current technique class (from action `+0x984`). [CD]

### 137.5 Demo camera (cman 0) play modes [C, CD]
- Demo camera n at `[0x08A7E248] + n*0x330`: `+0x7A0` anim, `+0x7E4` attached entity, `+0x7E8` flags (1 playing, 2 stop, 4 auto, **8 stop at
  end, 0x10 base matrix frozen**), `+0x80E` base captured, `+0x810` frozen base. Starters `0x089AA8A0` (flags 1), `0x089AA8E4` (5),
  `0x089AA928` (0x15); stop `0x089AA53C`; attach `0x089AA9EC(entity, n)`; set anim `0x089AA460` (fixup `0x089AA0B0`); time `0x089AA57C`.
  `0x089AB094`: with 0x10 the fighter matrix (`entity+0x950+0x70`) is copied to `+0x810` once and reused: the camera stays relative to
  the fighter's start pose. [CD]
- Fighter demo update `0x08919EB4` (BT3 `ChrCam_UpdateDemo`): flags `+0xED5|+0x1077` stop, `+0xED2|+0x1074` -> `0x089AAC30` (+0x908),
  `+0xED3|+0x1075` -> `0x089AAC8C` (+0x90C), `+0xED4|+0x1076` -> `0x089AACE8` (+0x910). [C]

### 137.6 Collision BVH and the battle resource record [C, CD]
- `0x089A6FD8(tree, a1, a2, a3)` (callers `0x0885EB28`, `0x0885EBCC`): node pool `[0x08A7E220] + 4*tree[+0xC]`, then `0x089A6F28(nodes, a1,
  idx)`: node = nodes + 32*idx, AABB test `0x089A6EE8` -> `0x089A6C04`; leaf when `+0x1C == -1` (callback `[0x08A7E234]`), else recurse on
  `+0x18` and `+0x1C`. **Garbage nodes recurse until the host stack overflows** (0xC00000FD). [CD]
- `[0x08A7E220]` is written only by `0x089B72D4(stage, nodes)` (stage init from `0x08804DA0` = StgModel_InitStage, nodes taken from the
  map buffer). Battle resource record `0x08B41A08`: `+0xC` map buffer, `+0x3C` size (the port's viewer and game room use the same record:
  they must be closed before the battle requests its scene, `0x089C34AC` scene 0). [CD]

## 138. Session 150: scenes, battle mode values, fighter table flags (Discord presence) [CD] confirmed in game
- Scene manager `[0x08A7EA50]`: `+0x10` current scene, `+0x14` page. Scenes seen: **3** title, **4** main menu, **5** Story Mode
  (menus and its battles), **6** Free Battle (select pages, COM VS COM included), **7** Battle Select (Survival page 5, Battle 100
  page 4), **10** Training, **11** Options. The port's 3D select views (character viewer `cv_*`, game room `rm_*`) run a battle
  scene inside the select, so "battle active" alone is not a battle there. [CD]
- Battle mode word `[0x08B48A28]` (= setup `0x08B48A20 + 8`): **0** Free Battle and **also Story Mode battles**, **3** Survival,
  **4** Battle 100, **7** Training, **8** menus and select (startup value), **11..13** WLAN (11 free battle, 12 survival). The
  value stays from the last battle while browsing menus. [CD]
- Combatant table `[0x08A7DBC8]` (`+0` count, `+4` base, entries `0x1A90`): **`+0xC` = active**; inactive entries keep stale
  fighters of earlier battles (a 1v1 showed 4 entries). `+4` team, `+8` member, `+0x2C` entity slot. [CD]
- Battle setup `0x08B48A20 + team*0x1D0 + member*0xD8`, `+0x13C == 2` = CPU (player 1 CPU = COM VS COM). [CD]
- The game heap (40 MB in the port, `TTT_HEAP_KB`) puts battle tables above `0x0A000000`: pointer checks must accept the whole
  guest window `0x08800000..0x10000000` (`guest_ptr`), never a narrower range. [CD]
- Map getter `0x08858764` (leaf) returns the battle map index usable with `stages::name_of` during the battle. [CD]

## 139. Session 151: battle subtitle tab, HUD container, numbering notes [C] static, [CD] confirmed in game

### 139.1 Subtitle tab and the character name [C]
- Not-centred voice subtitles (`0x0885332C`, 91.1) call the HUD container `[0x08A7B850]` (getter `0x0885AC68`) virtual `+0xE0` =
  `0x089D4244(this, text id, name id, a1 - 1 (channel side), duration)`, name id = `0x089D365C(0x0885311C(snd))` = `[0x08A70E90 + 4 *
  character index]` (per-character name text id). It forwards to the message object `[this + 0x94]`: `0x089EE94C` stores `+0x84` text,
  `+0x88` name, `+0x8C` side (refused while `+0x310` busy), then `+0x90` duration. Start `0x089EE72C` copies them to `+0x74/+0x78/+0x7C`.
- Draw: `0x089ED8A4..`: if `+0x310` set draws `+0x110` raw; else name id `+0x78` (0x43C swapped to 0x496 when the fighter of that
  character has the `0x08858698(t, m) + 0xC` flag), string `0x0883EE74(id, -1)`, drawn by `0x08832530(font, x, y, str, -1, -1)` at
  **`0x089EDA4C`** (ra `0x089EDA54`). The original HUD therefore always shows the character's name, never the player's. The port's
  centred path (BT3/SZ bars, forced in net sessions by `hud_wlan`) prints `nm_text` instead (Steam name online). [CD]
- HUD container class: ctor `0x089D3930` (vtable `0x08A710F8` at `+0x40`, `0x08A7F7C0` at `+0x44`), stored at
  `0x08A7B850` by `0x0885A958`, cleared at `0x0885AC1C`.

### 139.2 Numbering used by the port vs his tools [CD]
- `disc_pk[i]` (port virtual disc) does not match the numbers of `tools/lists/LISTA_PACKFILE.txt`: `disc_pk[57]` is
  `menu_free_battle_multiplayer_ja.pak` (list 58), `disc_pk[13263]` is `battle_ui_es.pak` (list 13264). Find paks by file name.
- His menu editor numbers pak entries from 1: editor "RHG 172" = port entry 171 (port entry 172 is the AGS 173).
- A pak built by the port from an exposed folder carries, at the start of each texture's pixel data, a 16-byte marker
  `TTTPNG\0\0` + id + ~id; the GL path uploads the registered PNG. Decoding such an RHG from the bytes shows the marker as garbage in
  the first 16 texels of row 0: read the PNG (`tex_load(id)`).

## 140. Session 155: character ID inventory [C] static (scan of the patched `EBOOT.OLD` + 11 overlays, 13884 functions)

Method: `recompiler/analyzer.py` gives function bounds; a scanner tracks `lui` per register, resolves `addiu/ori/lw/lb/lbu/sw/sb` to
absolute addresses and records `jal` targets. Lines of the global game-state pointer `[0x08A7F708]` (418 sites, used for everything)
are left out.

- **Table readers (all in the main module):** `asset_group_tab` `0x08A69720`: `0x08852B58` (group of sysid), `0x08852B6C`,
  `0x08852BA8`, `0x08852C38`. `grid_tab` `0x08A743E0`: `0x08A06B78`, `0x08A088DC` (menu number of sysid). `sysid_tab` `0x08A70588`:
  `0x089C60D0`. `sfx_tab` `0x08A7F38E`: `0x089C6D10`. Names A `0x08A70E90`: `0x089D29C4`/`0x089D365C`; names B `0x08A72100`:
  `0x089E6604` (3 reads, with `0x08858698`). `voice_line_tab` `0x08A7941C` + `voice_base_tab` `0x08A7B690`: only `0x08853154`, which
  remaps a PACKFILE voice index (`< 0x355`, `< 0x3EC` branches; base + 126 x group), not intro selection. `roster_tab` 5 and `id_tab`
  13 references = the 2.1 list.
- **Access-function callers:** `0x08A088DC` 44 calls (main, 32_20, 56_38), `0x08852B58` 22 (main, 32_20, 56_38), `RequestChara`
  `0x08933D80` 75, member record `0x08858698` 31, transformation setup `0x08983954` 9, fusion setup `0x08984278` 7, transformation
  allowed `0x089834F4` 3, fusion allowed `0x08983E34` 2, lock check `0x08858BAC` 2, model index `0x089C6CA0` 3, SFX `0x089C6D10` 1.
  Overlays 32_20 and 56_38 reach the tables only through these calls.
- **`< 161` checks (`slti/sltiu 0xA1`):** `0x08852B8C`, `0x089C6CA4`, `0x089C6D10`, `0x089C6D1C`, `0x08A06B9C`, `0x08A088DC` (inside
  the access functions), `0x08A56D7C`, `0x08A56D98` (unknown function). `< 160`: `0x08A56C80`. **`< 0xA7` (menu numbers):**
  `0x0885745C`, `0x089CEE90`, `0x089F7448`, `0x089F8604`, `0x089F8D10`, `0x089F8F64`, `0x089F9B70`, `0x089FB2B0`, `0x089FF6F4`,
  `0x08A01AE0`, `0x08A02950` (select classes sized by `patch_roster.py`, 73.2).
- **Fixed character comparisons:** none credible. Pattern `load +8 / +0x2C` then `beq/bne/xori` against an original sysid gave only
  small constants (3, 4, 5: state values) and `0x0893DB24` (4, 108, 49), which is the technique voice queue by slot (project doc
  `claude/VFX_Render_TTT.md` 1.29). Jump tables and range tests are not covered.
- **Data that stores IDs:** param block bytes `+0xA2` (4 transformation targets), `+0xBE` (3 fusion targets), `+0xC4` (fusion partners)
  (103); `021_voice_speaker.dat` (pak entry 0x16, `obj+0x93C`): 161 x 4-byte records by rival sysid (+0 intro line, 0xFF generic 0..2
  random; +1 swaps the first speaker; +2 victory line, 0xFF generic 3..5; +3 unread), readers `0x08905F78`, `0x08906614`,
  `0x08907064`, after the global pair table `[[0x08A7F280]+0x10]` (16-byte records: u16 line A, u16 sysid A, ..., +8 line B, +0xA
  sysid B) (VFX_Render 1.29); battle member record `+0` sysid (`0x08858698`: `0x08B48AE0 + t*0x1D0 + m*0xD8 + 8`); entity `+8` sysid.

## 141. Session 156: ids 161 and up, access functions, param files [C] static, [CD] confirmed in game

- **Ids 161.. already mean story-mode objects [C]:** model index `0x089C6CA0(sysid, colour)`: `sltiu a2, a0, 0xA1` at `0x089C6CA4`; below
  161 -> `0x08852B58` group, `1427 + 5k + colour` (`0x089C6CE4`, then `sll/sra 16`); else `0x089C6C88(sysid - 161)` = `lh` of the table
  `0x08A7F294` (125 halves): PACKFILE 1059.. `sm_obj_*` (1060 `sm_obj_goku_base`, 1077 `sm_obj_vegeta_scouter`, 1100 `sm_obj_saibaiman_2`,
  1139 `sm_obj_soldier_3`), 1049-1057 houses/empties, -1 holes, last 20 = 1020-1039 (`sm_map_earth_unused`, capsules). Callers
  `0x0885520C`, `0x08855440` (load queue, `+0x14` word id; `>= 0x100` uses `0x089C6D9C` table `0x08A7F4D0`), `0x089AE3C0`. The port uses
  161.. for keyed characters only outside scene 5 [CD].
- **Access functions [C]:** `0x08852B58` group of sysid (`lbu asset_group_tab[a0]`, no check); `0x08852B6C` sysid of group (loop `< 161`
  at `0x08852B8C`); `0x08852BA8`/`0x08852C38` voice index -> group via `(idx - 0x892E)/126` then `asset_group_tab` (`0x08852BFC`,
  `0x08852C64`); `0x08A06B78` sysid of menu number (search of grid_tab, limit `0x08A06B9C`); `0x08A088DC` menu number of sysid (`sltiu
  0xA1` then grid_tab); `0x089C6D10` SFX index (`< 161` else 3, `lh sfx_tab`); `0x089C6D60` model by sysid+colour without check;
  `0x0885311C` voice index -> group (`0x1159 <= idx < 0x33CD`, input sign-extended 16-bit). Only these reference the three tables
  (scan of `lui`/`addiu` pairs over EBOOT + overlays; `0x089AD898`/overlay 13933 read `0x08A7F2A0`/`0x08A7F2CF` = story table).
- **PACKFILE entry indexes are signed 16-bit** in these functions (`sll 16; sra 16` before return) [C]: every index the port serves
  must stay below 32768.
- **`0x08A56D7C`/`0x08A56D98` (and `< 160` at `0x08A56C80`) are not character code [C]:** multibyte character decoders (compare with
  `"C-SJIS"` `0x08A77258`, `"C-EUCJP"` `0x08A77260`, `"C-JIS"`); `0x089D2A20` (`addiu -0xA1`) is SJIS text code too.
- **Entity pak-entry setup `0x089B42A0(obj)`** (caller `0x0880E06C`) [C]: `t3 = obj + 0x14`, `jal 0x089B425C(pak, entry)` per entry and
  `sw` into `t3 + off`: entry 0x12 `+0x908`, 0x13 `+0x90C`, 0x14 `+0x910`, 0x15 `+0x914`, 0x18 `+0x918`, **0x19 `+0x91C` = the param block
  (his tool's `017_common_param.dat`)**, 0x1B `+0x920`, 0x1C `+0x924`, **0x16 `+0x928` (= `obj+0x93C`, the 021 intro table)**, 0x17 `+0x92C`,
  0x1F0 `+0x3C`, 0x1F1 `+0x94`. The fighter array `0x08B61178` holds `t3`; `[x+8]` = sysid [CD].
- **Transformation target loads** `lbu +0xA2+i` [C]: `0x089835F4` (allowed), `0x089839A0` (setup), `0x08983DB4`, `0x08991FC4`,
  `0x08996DF0`; the port writes the bytes per frame for keyed targets instead [CD].
- **Intro table loads `lw rt, 0x93C(obj)`** [C]: `0x089061E8`, `0x089061F0`, `0x08906778`, `0x08906790`, `0x089068CC`, `0x089068E4`,
  `0x0890719C`, `0x089071A8` (records indexed by the rival's `[obj+8]` without bounds; TTT file = 160 records, BT3 176).
- **Colour count reads** [C]: `lhu 0xA(file + 60*sysid)` at `0x08A06DA4` (s2) and `0x08A08A78` (a0, delay slot), v0 = sysid from
  `0x08A06B78` at both.
- **Scene 5 = Story Mode** (`[0x08A7EA50]+0x10`, 138) is the port's switch for the keyed-id paths [CD].
- **Select class size in code** [CD]: immediate of `0x089F7448` = `patch_roster.py` N (0xA7 before s156, 0xD7 after); menu numbers at or
  above it empty the select and freeze the input.

## 142. Session 158: life/ki table, fighter-table slots, battle phase, original bar names [C] static, [CD] confirmed in game

### 142.1 Life and ki per character id [CD]
- `0x0890FA1C` stores `[[0x08A7DBC8]+0x30]` = `file + bswap([file + 0xB0])` of a resident data file (pointer at `[a0 - 0xD80]` in
  that setup function; offsets big endian, `wsbw`). Table of **16-byte records indexed by the character id (sysid), 161 records**:
  `+0` max life, `+4` read as the second gauge maximum (ki) at `0x08927164`.
- Readers (`lw rX, 0x30(rX)` after `lw rX, -0x2438(...)` = `0x08A7DBC8`): `0x08926FDC`, `0x08927158`, `0x089278AC`, `0x08927C4C`,
  `0x0893C2BC`. `0x08926FA4(obj, ., a2)` (called from `0x08927404` inside `0x08927360(fighter, member)`) does `t0 = [a2+0]` (= member
  `+0` = chara, 134.1), `max = rec[t0].+0`, then adds **30000 / 20000 / 10000** by flag bits of `[a2+0x38]` (`0x8927010..0x8927030`) and
  stores max at gauge `+4` (fighter life block `+0x1A34` life, `+0x1A38` max).
- Ids 161.. read past the table (low life). The port gives the readers a 209-record copy (handoff 89.4).

### 142.2 Fighter table entries for the HUD [CD]
- `[[0x08A7DBC8]+4]` + `0x1A90 * i`, `n = [[0x08A7DBC8]]` (1..8). Measured in a 1 vs 1 (s158 log): 4 entries; the two absent tag
  partners keep their slots with **place `+0x2C` = 0, active `+0xC` = 0, life 0/0, CPU byte `+0x1690` = 0**, team `+4` of their team.
  Matching the local player by place alone picks an empty slot: also require `+0xC` != 0. `+0x1690` != 0 = CPU fighter.

### 142.3 Original bars: opponent name [CD]
- With the original battle bars the bar virtual `+0xF8` = `0x089E6604` draws the opponent's character name on its floating bar (slot
  `TEXT_PLAYERNAME`), skipping the local team (64.1). The port had blocked it since s58; it runs again with the original bars.

### 142.4 Battle phase [C]
- `[[0x08A7D880]]`: 0..2 map intro, fighter intros, banners; 3 Ready/Fight; 4 combat; 5 KO; 6 victory poses; 7 end menu.

### 142.5 Intro and victory voice lines [CD]
- `021_voice_speaker.dat` line L (VFX_Render_TTT 1.29) plays the character's stream voice **n = L + 6** (PACKFILE `4441 + 126*group + n`;
  0..2 generic intros, 3..5 generic victories). Checked by ear in s158 with the editor preview.

## 143. Session 159: battle arenas, task pools, objects, class 6 model chain [C] static, [CD] confirmed in game

### 143.1 Battle arenas [C], overflow [CD]
- Arena state `S = [0x08A7D4D0]` (0xDC bytes, created by `0x088FE300`): records at `S + 16*id` = {base, next, size, used}, id 0..12;
  `S+0xD0` = one heap block holding every arena; `S+0xD4` = current arena id (`0x088FE528` set, `0x088FE538` get); `S+0xD8` = enable
  mask, arena `id` enabled when bit `id+1` is set (2 or 0x3FFE).
- Sizes (`0x088FDFC8` sum, `0x088FE0F4` carve in order): id 0 0x8400, 1 0x121000, 2 0x6000, 3 0x1C00, 4..7 0x15400 each, 8 0x400,
  9..12 0x18C00 each.
- `0x088FE410(id, size)`: size rounded to 32; if the arena is enabled it returns `next` and bumps `next`/`used` **with no check
  against `size`**; else falls back to the heap `0x089BFD60`. `0x088FE49C` frees only heap blocks; `0x088FE4E8(id)` resets
  (`next = base`, `used = 0`); `0x088FE3BC` frees everything.
- [CD] A BT3 character with a large technique pak (Pilaf Machine fused, ultimate) overflows an arena: the next pool lands on live data.
  The port serves the excess from its own memory (patch `arena_room`).

### 143.2 Task pools and nodes [C]
- `0x089021F4(owner, count, stride)`: pool header 0x18 B (from the current arena via `0x088FE410`), nodes 0x40 B each, data
  `count*stride`; per node `+0x02` index (u16), `+0x20` = pool header, `+0x34` = next node, `+0x38` = node data. Node init `0x089023FC`
  (`+0x00` 0xFC, `+0x28` class descriptor).
- Class table `0x08A7C044 + 12*(class+1)` = {owner class, node class, 0}; class 6 = owner `0x08A7C560` {upd `0x088A0634`, init
  `0x088A0584`, `0x088A0614`, 0, `0x088A0654`, 0}, node `0x08A7C578` {upd `0x088A065C`, init `0x088A0160`, `0x088A0394`, `0x088A0414`,
  `0x088A052C`, `0x088A057C`}.

### 143.3 Objects and the class 6 special model [C], [CD]
- `0x089AE0A4(type, rec)` creates an object (returns id or -1); objects at `[0x08A7E278] + 0x16E0*id + 0x10`, `+0x0C` id (0 when
  free), `+0x14` pMdl. `rec` = {pak, size, index}; type 1 = special model. `0x089AE1FC(id)` destroys. Wrappers: `0x088FF8E4` create
  (called from `0x0889F8F8` for class 6, from `0x088A7D2C` for class 8), `0x088FF960` destroy (called from `0x0889FC38`).
- Class 6 owner init `0x088A0584`: data 0x328 B; `+0x324 = 0x0887BB6C(skill pak, 1)` = technique pak entry 0 (the model pak);
  `0x0887BB6C` never returns 0 for a valid pak. `0x089B425C(pak, n)` = entry n (1-based) of a BE pak, 0 when the entry is empty.
- Class 6 node model setup `0x0889F728` reads the owner through `[[node+0x20]]+0x38`: when `node+0x20` is broken the model pak is
  read as 0, the object gets pMdl 0 (invisible) and the node destroys id 1 every tick forever (hang at battle exit). [CD] s159.
- Special-case attack ids in `0x0889F728`: 0x2C1, 0x1F9, 0x1F8, 0x1F7, 0x19A, 0x166, 0x165 (scale and flag tweaks).

### 143.4 VFX special model textures [CD]
- Every TTT VFX special model ships one 256x256 CLUT8 texture (ATEX 66688 B). BT3 64x64 / 128x128 images translated at their own size
  draw striped/garbled; upscaled to 256x256 (nearest) they draw right. The port does this in `bt3::vfx_pak`.


## 144. Session 160: screen fade, sound queue at keyOn, teleport, bone matrix pairs [C] static, [CD] confirmed in game

### 144.1 Fundido de pantalla (ranuras `0x08B40CE0`) [CD]
- 3 ranuras de 0x60 B: `+0x00..0x0C` color RGBA f32 (RGB 0..255, alfa 0..128), `+0x58` flags (1 entrando, 2 saliendo, 4 terminado; 5 =
  negro completo sostenido). `0x089BFCCC` (fin de cuadro) llama `0x089BF894` por ranura; `0x089BF744` = dibujar mientras flags != 0.
- Dibujo `0x089BF5B8`: sprite 2D through (vtype `0x80011C`, 480x272), textura, z y alpha test apagados, blend `ADD` con factores
  **6 / 7 (2*As, 1-2*As)**: alfa 128 = opaco. Al salir de un combate llega a alfa 128 y se sostiene ~1 s mientras carga el menu (medido).
- Port: los efectos de pantalla (`fx_late`) se disparaban solo con el primer 2D **con textura** tras la escena; este quad no tiene
  textura y quedaba debajo de la bruma (mapa azul, luchadores negros). Corregido en `gpu_gl.h` (`scr_fade`).

### 144.2 Cola de sonidos de batalla en el keyOn [CD]
- Cadena medida del keyOn de un pedido de luchador: bucle `0x0893D4C0` (marco 0x30, entrada en `[sp+8]`) -> `0x0881B13C` (0x10) ->
  `0x0881AB5C` (reusa `s4`) -> ... -> `sceSasSetKeyOn`. En el keyOn la entrada es `[r29 + 16 + 48 + 16 + 144 + 64 + 48 + 0x10 + 8]`
  (ruta alterna `0x08A5F424` mide lo mismo). Validar: dentro de `[[0x08A7DBC8], +0x400)` y alineada a 4.
- Bancos: `0x0893DA04` pide los sonidos propios del luchador con banco >= 2; banco 0 = comun de batalla. **Sonido 35 = grito de carga
  de ki, 36 = grito de transformacion** del banco del luchador (TTT expuestos como `35_ki_charging.wav` / `36_transformation.wav`;
  personajes BT3 en ADPCM crudo sin marca wav, copiados a memoria alta `0x0E35xxxx`, no a la direccion leida del pak).

### 144.3 Teletransporte en combate `0x08954980` [C]
- Subestado 0 (desaparecer): voz con cara `0x08942B5C(f, 5)` (o `0x1D` en ciertos personajes), sonido `0x0893D828(f, 0x20)` (banco
  comun), animacion `0x08915C54`, oculta con `L+0xF84 = 1` (`oculto = E1B | FBD | DE2 | F84`). **No hay llamada a VFX en la accion**:
  las lineas negras verticales salen del modulo ShotFx (145), pedido por los bits de efecto del luchador `+0x160B..+0x160E`
  (`0x0892B4C0`). Subestado 1 = salto `0x08945CE4` al destino y vuelve a mostrar.

### 144.4 Tabla de matrices de hueso y su emision [CD]
- `[[obj+0x16B0] + 4[obj+0x16B4] + 0xC]`, 128 B por **id** de hueso: **dos matrices 4x4**. Ambas se emiten con `BONEMTXDATA`
  (`0x0880DAB4` lee `+0x01..+0x79`, 8 filas). **La segunda matriz de cada hueso es la primera de su padre** (medido en 74 huesos):
  los vertices de union mezclan entre las dos.
- Filas 3x3 = rotacion * escala uniforme del modelo (512 en los TTT medidos), determinante positivo, sin escalas propias ni espejos.
- Las matrices de este cuadro se construyen dentro de `0x0880BD3C` **antes** de `0x0880CAF4`: escribir la tabla antes de
  `0x0880BD3C` no tiene efecto; escribir al entrar a `0x0880CAF4` (como el lipsync) si.
- **Huesos de fisicas (cabello, ropa) tienen ids mayores que la cantidad de huesos** (Goku: 74 huesos, ids `0x4F..0x56`, `0x6F`
  hijos de la cabeza `0x2F`; `0x57..0x5A`, `0x4A`, `0x4B` ropa). Recorrer por los ids de los registros (`hdr+0x50`, 0xA0 c/u, id en
  `+0xA`), nunca `0..count`. Tamano de tabla 0x3B80 = **119 ids** (`0x0880F0A0`, 120.1).
- Jerarquia: la misma sangria de `+4` del registro que usa el lipsync (`lipsync.inc`).

## 145. Session 161: modulo de lineas del teletransporte (ShotFx) [C] estatico, [CD] confirmado en juego

### 145.1 Gestor y trabajo [C, CD]
- Mismo modulo que BT3 `EftShotFx` (decomp `src/battle/eft_t_c.c`, `include/battle/eft_u.h`): lineas negras verticales al desaparecer
  y aparecer. Gestor residente de batalla: descriptor **`0x08A7CE68`** (`+0` update `0x088D673C`, `+4` init `0x088D4E8C`, `+8` term
  `0x088D4FCC`, `+0xC` post `0x088D6810`, `+0x14` draw `0x088D6E8C`), listado en la tabla de gestores `0x08A7CF9C..` (pares {1, desc}).
  **`0x088D43F0` NO es su dibujo** (es el `+0x14` de la clase `0x08A7CE48`, otro efecto).
- Trabajo `[0x08B40854]` (0x60 B; 0 fuera de batalla [CD]): `+0` peticiones (**4 ranuras de 0x14**: `+0` objeto = indice de
  `0x08B61178`, `+4` cuadro A, `+8` cuadro B, `+0xC` vista/equipo (0 en menu), `+0x10` banderas), `+4` lineas (200 x 0x60 = 0x4B00),
  `+8` cuenta de lineas, `+0x10` rotacion de camara, `+0x50` texturas (0x48: entradas de 16 B, cuenta en `+0x40`), `+0x54/+0x58`
  cabeza/cola. Init: reservas con `0x088FE538`/`0x088FE410` (pool de batalla) y textura `0x08902C10(tex, 0x0887BB40(0x266))`
  (entrada comun 0x266, bytes intercambiados por `wsbw`). Init reusa punteros no nulos.
- Peticion **`0x088D4CE0(objeto, tipo)`** (ranura libre = `+0x10 == 0`, `0x088D4CA0`; devuelve 1): tipo 0 desaparecer (banderas
  0x21), 1 aparecer (0x12), 2/3 rafaga (0xA1/0x92), 5 = 0x29 con cuadro A 4. Llamadores: bits de efecto del luchador `+0x160B..+0x160E`
  (`0x0892B4C0`). Medido en combate [CD]: teletransporte de combo = 0x21 y luego 0x12, objeto = ranura de entidad, 18 y 33 lineas.

### 145.2 Actualizacion, generadores y tablas [C, CD]
- Update `0x088D673C` = peticiones `0x088D62A8` + lineas. Peticiones: salta si `[0x08B48A20+0x5C60/64] & [0x08A6B318/1C] != [0x08A6B320/24]`
  (pausa, mascara 0x100); logica de cuadros identica a BT3 `EftShotFx_UpdateReqs` (A: cuerpo cuadros 0-1, columna en 1, fin en 4; B:
  columna de aparicion en 0, cuerpo en 2-4, fin en 4). Vidas 0.1 / 0.12 / 0.1 s (x30 cuadros), a 30 Hz.
- Generadores: cuerpo `0x088D52C0` (tabla de segmentos **`0x08A6B060`**, 23 filas de 0x18 {nodo, nodo fin, paso, largo, radio, cuenta},
  para en nodo 4 = fila 20), columna de desaparicion `0x088D5760` y de aparicion `0x088D5D04` (filas **`0x08A6B288`**, 6 filas {desde,
  hasta, paso, largo, radio, cuenta}). Constantes iguales a BT3: alfa `0x60 - rand()%16` (`0x0880F688`), ancho 0.3, radio x1.5 (cuerpo) /
  x1.2 (columna), largo x2 / x10 (aparicion), crecimiento altura*0.35 con aceleracion -1/10 / -1/8; azar del VFPU `vrnd`.
- Entidad = `[0x08B61178 + 4 objeto]` (8 ranuras): altura `+0x1034`, nodos **`[ent+0xDAC+4n]+0x40`** = posicion del hueso id n en el
  mundo (nodo 3 = hueso 3 por matrices, medido en menu y en combate).

### 145.3 Dibujo [C, CD]
- `0x088D6E8C`: camara `[0x08A7E25C]` (+0x40 vista, +0x140 mundo a pantalla copiada a `[0x08B48A18]`), por linea `0x088D6C84`:
  `0x088D4B70` (jugador local por la tabla de combatientes, tolera 0), textura `0x08880FC0(tex, 1, 0)` -> `0x08807E80` (estado sceGu
  directo) y `0x088083C4` (`0x0882F934` memoria + `0x08A642D4` sceGuDrawArray): **dibuja inmediato en la lista libgu abierta**.
- Post `0x088D6810` -> `0x089029C4` -> `0x0890276C`: reserva ranuras de render en `[0x08A7D7D8]` (valido en el menu de seleccion).

### 145.4 Correrlo fuera de batalla (port, seleccion 3D) [CD]
- En el menu: paquete comun de batalla presente (`[[0x08A7F280]] = 0x08CFECC0`, el mismo de combate, 0x2B7 entradas); `[0x08A7E25C]` =
  camara del visor; objetos del visor en `0x08B61178[id]`; pausa libre; trabajo 0 y pool 0. El port arma su propio trabajo
  (`psp_reserve`, mismos tamanos), carga la textura con `0x08902C10`, y solo durante sus llamadas pone su trabajo en `[0x08B40854]` y
  sus objetos en `0x08B61178[6]/[7]` (los ids del visor crecen; con id sin entidad la peticion fallaba). Update a 30 Hz, draw dentro de
  una lista del port despues del modelo. Resultado identico al combate (confirmado por el).
- Sonido del teletransporte = sonido 0x20 del banco comun de batalla (`32_teleportation`, `Packfile/Battle_UI/sfx_battle/1_sfx.vagp/
  7_Movement_Flight_Teleportation/32_teleportation.wav` en los assets); el banco no esta cargado en menus.

## 146. Session 162: free battle select measured (item 81) [C] static, [CD] confirmed in game
- **Overlays:** one-player free battle runs in **48_30** (W vtable `0x08A905F8`, entries: +0x40 hidden test `0x089D1648`, +0x78
  show, +0x80 hide, +0xA0 record getter `0x08A8CBA8`, +0xC8 page callback `0x08A8D6CC`); local multiplayer in **24_18** (W vtable
  `0x08A83C50`). Same layout in both: cursors W+0x70..0x7C, data base W+0xB8 (`[cursor+0x68]`), rows W+0xBC+0x6C*r, records
  W+0x26C+0x18*r, pages W+0x80..0xB0, stage block W+0x2CC. `[cursor+0x12C]` = W. [CD]
- **Cursor dispatcher** `0x08A0A0A0` (class `0x08A06368`, vtable entry at `0x08A73E78`, +0x60 = update): first jump table
  `0x08A744A8` (by state, entry/exit), handlers table `0x08A744C8`: state 0 team screen (`0x08A08AB4`), **1 grid `0x08A090E0`**,
  **2 form `0x08A098A0`**, **3 colour `0x08A06BB8`**, **4 customize `0x08A06E6C`**, **5 game room `0x08A09BF4`**, 7 stage. Corrects
  125.1 (2/3/4 were swapped). Pages: +0x80 team, +0x84 grid, +0x88 character page, +0x8C box, +0x90 form, +0x94 colour, +0x98
  customize, +0x9C..+0xA8 stage, +0xAC game room. Page anim byte `[page+0x48]`: -1 hidden, 0 entering, 1 shown, 2 leaving. [CD]
- **Records** (`W+0x26C+0x18*r`): +0 cell id (99 none), +4 menu number (the form's when a form is chosen), **+8 form index**, +0xC
  colour, **+0x10 customize slot** (0 Predeterminado, 1..3 Personalizado; state 4 writes `[cursor+0x9C]` there every frame, value
  wraps < 4, up/down), +0x14 CPU-ish flag. [CD]
- **Rows per mode:** 1 vs 1 uses rows **0 and 3** (rows 1, 2 inactive); 2 vs 2 rows 0-3 (team 0 = rows 0,1; team 1 = rows 2,3).
  Single player: J1 cursor 0 picks its row; COM rows left at cell 99 get a random fighter at the game room OK (roulette ~30 frames,
  cursor state -1). `[G+0x2E8]` = 1 starts at the team screen. Back: stage 7 -> 5 (game room), game room -> 0 (team screen). [CD]
- **Select sounds (`0x0881B170(bank, id)`):** grid move = **(2,5) then (2,6)** (both, `0x08A097CC/D8`, only when the cell changed);
  grid confirm (2,7); form/colour/customize moves (1,3); confirm (1,6); back (1,0). (1,4) is the game room row move. [CD]
- **Colour count:** `0x089FC394` reads it from pak entry 37 (`037_color_count.dat`): base = `[[0x08A7F280]]`, offset =
  `wsbw([base+0x94]) & ~3`, entry = base+off+sysid*60, count = halfword +0xA. [CD]
- Pad entry `0x08B4E990+0x58*k`: +0x30 edges, +0x34 repeat; directions 1 left, 2 right, 4 down, 8 up; confirm/back masks
  `[0x08A793D4]` / `[0x08A793D0]`. Hiding a page = `0x089D161C(page)` (vtable +0x80). [CD]
- **Draw order:** the frame-end hook `0x0880BBF4` runs BEFORE the menu 2D list (anything drawn there is covered by the menu
  background); a port layer inside the menu must be emitted from a page draw, e.g. the grid page draw `0x089F9F34` (a0 = grid page). [CD]

## 147. Session 163: select pages, back rule, Start, BT3 select movies (item 81) [C] static, [CD] confirmed in game
- **Menu object vtables:** entries of 8 bytes (s16 `this` adjust at +0, function at +4); W and pages share the base layout
  (+0x40 hidden test `0x089D1648`, +0x68 **draw**, +0x80 hide, +0xC8 page callback on W). Grid page vtable `0x08A733D8` (+0x68 =
  `0x089F9F34`). Measured page vtables / draws (free battle 48_30): +0x88 `0x08A732B8`/`0x089F8800`, +0x8C `0x08A734B0`/`0x089FB6B0`,
  +0x90 `0x08A737C0`/`0x089FF8C8`, +0x94 `0x08A73598`/`0x089FCC08`, +0x98 `0x08A73658`/`0x089FD918`, +0xAC (game room)
  `0x08A73900`/`0x08A02A3C`. **`0x089F8FA0` = `jr ra; nop`** (an empty vtable function, safe target for a disabled draw). [CD]
- **Page callback `0x08A8D6CC(W', a1, cursor)`:** switch on the cursor state (`[cursor+0x78]`, jump table `0x08A90720`). State 1 with
  a1 1 (back): hides +0x88/+0x8C, then `0x08A065BC(cursor, 5)` = `[cursor+0xEC+4*5] == 1` (state 5 visited) -> game room (state 5,
  pages +0xAC/+0xB0), else every cursor to state 0 and the team page +0x80. The flag stays 1 after a return from the stage select. [CD]
- **Start (quick select)** = pad edge bit **0x1000** (`[0x08B4E990+0x58k+0x30]`, game layout; confirm/back masks unchanged):
  grid handler `0x08A090E0`: Random cell -> +0x6C 0, +0x70/+0x74 1; else `0x08A0671C` (cell open), sound (2,7), `0x08A069F0` (writes
  the record from the cursor), callback a1 5 (done). Form handler: same with the chosen form, sound (2,7). Colour handler `0x08A06BB8`:
  sound (1,6), `0x08A069F0`, callback 5 (keeps the colour). Customize: no Start (its 0x400 branch is another key). 0x400 in the grid =
  W vt+0xE0 then +0x6C 0, +0x70 1. [C]
- **BT3 duel menu archive** (`PZS3US1.AFS` entry 448, file 0x1C1): PCK2 (LE count, offsets) of 2 sections, each `u32 size, u32 packed`
  + BPE (same as `.canm`). Section 1 = 56 entries; the select's FOD movies (FOD\x11LIT) are **14** (main: plates, names, faces, map),
  **23/24** (left/right reel), **31/32** (left/right plates: custom/colour windows), 36/37 (team), = decomp `MPACK_AT(res, n+1)`.
  FOD details and the measured timelines: handoff_port 94.2. [CD]

## 148. Session 164: placing objects in the world, records, ground bone (item 81 BT3 scene) [C] static, [CD] confirmed in game
- **Object world transform** (o = `cv_objp(id)` = `[base]+0x16E0*id+0x10`, the same pointer UpdateAll `0x089AF124` passes as fp):
  position `o+0x950..0x958` (w = 1 at `+0x95C`), angles `o+0x960..0x968` (radians; pitch, yaw, roll; w = 0), copies `+0x9A0` (pos),
  `+0x9B0` (rot, pi added to yaw: the model faces -Z natively, so yaw 0 faces +Z = the camera of the viewers), world matrix 4x4 at
  `o+0x9C0`, scale `o+0xA40` (1.0). **`0x089B2740(o)`** rebuilds the matrix from them (BT3 decomp `BtlObjXf_Update`, `BobjXf`);
  init `0x089B28A0` (in the object init chain) zeroes pos/rot and sets scale 1. UpdateAll does NOT call it: write pos/rot, then call it
  once (the port calls it every frame before UpdateAll; cheap). Callers in battle: `0x0885F7D4` and others. [CD]
- **The object keeps its creation record:** `0x089AE0A4(2, rec, 1, -1)` stores `rec` at `o+0x10` and reads it later. Reusing one
  record block for a second object while the first lives corrupted the first's animations (fall file read as 17188 frames, T pose,
  models sunk). One 0x40 record per live object. [CD]
- **Bone matrices are world space:** with the object placed off the origin, `s3d_bone_pos` returns world coordinates (x offset
  included). Models carry a **ground marker bone** that stays at y 0 under the model; the select's feet search excluded it only by
  "near the origin", so off-origin models took it as the foot (floor 0.00, feet 0.00 during the whole fall). Exclude by distance to
  `o+0x950/0x958`. [CD]
- **GL target:** the first draw of a newly created object (hidden draw for its bone matrices) leaves a 256-wide render target
  (256x2048) current at the panel's end marker; a copy taken from `glr_current` there goes to the wrong target (gpu_gl.h `m3_dst`
  pins the screen target at the panel start). [CD]
- Fall file of the select (`fall_land.anm`, 19 frames, speed x1.5 of the halved base): the waist height is absolute and identical for
  every character (-11.10 at frame 0, -5.33 at the touchdown ~frame 12 of 26 at 60 Hz): small characters float, giants sink unless
  the bones are shifted. [CD]

## 149. Session 165: stage select measured (item 81 map phase) [C] static, [CD] confirmed in game
### 149.1 Stage select handlers (main EBOOT, cursor class `0x08A06368`, data `[cursor+0x68]` = W+0xB8, block +0x214) [C], writes [CD]
- **Stage 7 `0x08A07284`:** confirm with block +0 == Random (10, port n) writes **-3** and `[cursor+0x130] = 0x22` (page roulette);
  else `[cursor+0x8C+4*7] = stage`, sound (1,6), page callback `[cursor+0x12C]` vt+0xC8 a1 0, then **`0x08A070E8(cursor)`** (preload map
  `0x495+2i` and its SFX `0x496+2i` via `0x08830274(0x08B5F0C0, idx)`, skipped for Random). Back: (1,0), callback a1 1. Up (bit 8,
  unless state 7 is the top row) callback 2, down callback 3, both (1,3). Left/right: (2,6)+(2,8), step loop with
  `0x08A07220(cursor, idx)` availability (= W vt+0xC0 flag -> `0x08A07170`), writes block +0 and the cursor value. **Triangle (pad
  0x400) = Random** (-3, 0x22).
- **Music 9 `0x08A0777C`** (or `0x08A079CC` while `[cursor+0x70]` = 1): songs 0..8 at block **+4**; on change preview
  `0x0883A430([0x08A78EE8], 0, 0, (s16)(0x112E + song), 0, 0, f12 0.0)`; Triangle starts a 60-frame random song (`0x089C044C(8)`).
- **Time 8 `0x08A0758C`** block +8 (0..4), **senzu A 10 `0x08A07AE0`** +0xC, **senzu B 11 `0x08A07D18`** +0x10 (0..4); values (1,3).
- Global settings `G = 0x08B63D88` (`0x08A05FC0` leaf); battle reads `G+0xC0..` (G+0x2D4 = stage block copy).

### 149.2 Free battle overlays: who uses time/senzu [C], [CD] by the logs of s165
- **48_30 is TRAINING** (his tests: W+0xB8 mode 7, `[0x08B48A28]` 8, scene `[[0x08A7EA50]+0x10]` 10, `G+0x2E8` 1). Callback
  `0x08A8D6CC` state 7/9: a1 1 = hide +0x9C/+0xA4/+0xA0/+0xA8, cursor 5, title id 9, show +0xAC, `0x089FDE84(+0xB0)`; **a1 0** = hide
  them, cursor -1, `memcpy(G+0xC0, W+0xB8, 0x228)` **keeping G's time/senzu** (W+0x2CC +8..+0x10 swapped around the copy), hide W.
  Battle setup `0x08A818E8`: `0x08857A70(0, G+0xC0 mode, [G+0x2D8]+8 bgm, a3 time index 0 = no limit, ..., t1 stage)`; Random =
  `G+0x2D4 == n` -> `0x089C044C` draw until `0x08A07170` accepts; senzu `0x08857B18(team, members, 1, 0, t0 0)`: **training always
  no limit and 0 senzu**.
- **24_18 (local)** setup at `0x08A81B60`: time index = `[G+0x2DC] + 1`, >= 5 -> 0 (selector 4 = no limit, 0..3 = 60..240 s);
  senzu `t0 = [G+0x2E0]` / `[G+0x2E4]`. Its callback sets the stage rows 7..11 per cursor (`0x08A064B8`).

### 149.3 Pages and draw order of the map page (48_30) [CD]
- Pages: +0x9C stage select (`0x08A03C0C` object, vtable `0x08A73A10`, **draw `0x08A05634`**, **help entry +0x58 `0x08A05E5C`**),
  +0xA0 time panel (draw `0x08A0F874`), +0xA4 music bar (vtable `0x08A731F8`, draw `0x089F6DC0`), +0xA8 senzu panel (draw
  `0x08A0C3D4`), +0xB0 (vtable `0x08A73718`, draw `0x089FED38`). Grid page +0x84 help +0x58 = `0x089FA64C` (list with Start "Omitir").
- Order inside one frame: overlay head `0x08A88584` (class `0x08A90268`, "head"), **title** (class vtable `0x08A75A20`, draw
  `0x08A2E6B4`, `text_title_a`/`text_title_a_2`; instance calls at `0x08A2E7AC/868/918`), bar items (`0x08A11A84` via
  `0x08A11EE0`), menu background (`0x08A8FD0C`, "menu_01/02"), stage page, panels, +0xB0, **button bar last** (`0x08A10324`).
- Title/help text setter: `0x08A8642C(W+0x2F4, id)` -> `0x08A2E0F4(title, k, slot)`; ids 8/9 character select, **10 map select**.

### 149.4 Button bar (class ctor `0x08A0FB40`, vtable `0x08A747D0`, second vtable at +0xA0) [C], indices by his menu session
- Lists of 12-byte entries `{button, label, 1.0f}` at +0x10C/+0x178/+0x1E8 (9 each); **setter `0x08A11398(bar, n, list, flag)`**
  copies into +0x1E8; pages call it from their help entry (+0x58). Items drawn right to left from x 474.
- Stage list: count table `0x08A73AEC` (s1 0 local, 1 net), list pointers `0x08A7FE64`, list buffer `0x08B42ABC` filled once (flag
  `0x08B42AB4`): `{6,1}`, `{5,0}`, `{4,7}`; net list `{6,1}`. Colour page `{6,1},{5,0},{14,21}`.
- Buttons (AGS state): 4 triangle, 5 circle, 6 cross, 7 square, 8 d-pad, 9 d-pad left/right, 10 d-pad up/down, 11 stick, 12 select,
  13 L R, 14 start. Labels: 0 Confirm, 1 Back, 2 Cancel, 3 Next, 4 Close, 5 Data, 6 Tutorial, 7 Random, 8 Remove, 9 Custom Switch,
  16 Turn Page, 17 Details, 20 CPU, 21 Skip, **23 Time and senzu (new, his menu session; local navbar paks pending)**; 10-15, 18, 19,
  22 empty. Open point: the data says 0 = Confirm / 1 = Back while `{6,1}` shows "X Confirmar" (swap by the system confirm button?).
- Asset: navbar = entry 11 of `menu_free_battle_multiplayer_<lang>` / entry 98 of `menu_training_<lang>`, unified in Shared
  `Menus/Common/navbar/navbar.pak`.

### 149.5 Map select assets [CD]
- Thumbnails 64x44: `map_selector_bg.ags` state 6+i, texture 10 (`11.png` atlas); **state 16 (Random) is not a usable thumbnail**.
  Names: `map_select_<lang>.pak/08_map_names_bg.rhg/02.png`, rows of 22 (Random row 10), text right aligned. Big renders
  `map_renders_big.rhg/<i+1>.png` 300x152 (Random 11). Music note icon: `Menus/Common/map_select/music_selector_02.png` 24x24.

## 150. Session 166: button bar internals, stage help lists, part alpha [C] static, [CD] confirmed in game
### 150.1 Button bar (class of 149.4) [C], [CD] by s166 tests
- Setter `0x08A11398(bar, n, list, flag)`: returns at once when byte `bar+0x1E4` != 0; copies up to **8** entries `{s32 button, s32
  label, f32 1.0}` into `bar+0x1E8` and fills the rest with `{-1, -1, 1.0}`; stores `flag` into `+0x1E4`.
- Item draw `0x08A11A84`: walks entries until button == -1; the label widget is **`[bar+0xB0+4*label]`**; the icon is swapped
  **5 <-> 6** (circle/cross) when `0x0884F318()` returns 1 (system confirm-button setting); labels never swap.
- Label widgets: the ctor loop `0x08A1161C..0x08A116C4` creates **22 widgets = AGS states 0..21** (`slti 0x16`) into
  `bar+0xB0..+0x104`. **A label >= 22 reads `bar+0x10C` (the first list) as a pointer: garbage or hang.** New labels must use an
  empty state 0..21 (empty in the navbar: 10-15, 18, 19). [CD]: "Tiempo y senzu" works as state 10.
### 150.2 Stage page help lists (main EBOOT) [C], [CD]
- Stage help entry `0x08A05E5C` (vt +0x58) calls the setter with `count = [0x08A73AEC + 4*s1]` (= {3, 1}) and
  `list = [0x08A7FE64 + 4*s1]` (= {`0x08B42ABC`, `0x08B42AE0`}); s1 0 = local/offline, 1 = net.
- **The buffer `0x08B42ABC` is filled only at the entry's first call** (flag `0x08B42AB4`); before that it is zeros. It holds 3
  entries (36 B; the net list follows at `+0x24`). Local list = `{6,1},{5,0},{4,7}` (X Confirmar, O Atras, Triangle Aleatorio).
  [CD] A 4-entry list placed by the port in its own memory and pointed from both tables is drawn.
### 150.3 Overlay 24_18 (local free battle) page callback [C]
- W vtable `0x08A83C50`, callback `[vt+0xCC]` = `0x08A82F74`; for cursor states 7..11 with a1 0 it hides the pages, sets the cursor
  to -1 and requests the battle (same path the port's map phase calls). 48_30 callback `0x08A8D6CC`.
### 150.4 PMDL part alpha and object fade (body draw loop `0x0880D6B0..0x0880DC30`) [C], not tested
- Part entry (0x20 B at `hdr+0x60`) byte **`+0x02` = part opacity** (0x00..0xFF, his tools: FF = solid). The loop combines it with
  the object float **`obj+0xF8`**: material alpha from `byte * (const - obj+0xF8)`; byte 0 and one other value take their own
  branches. Inference: `obj+0xF8` is a per-object fade of the game. Not needed for item 81 (he chose opaque models).
### 150.5 BT3 map phase timings (BT3 PCK2 `00000449-000001C1`, sec1 movie 14) [CD by his tests of the port]
- Labels: `fl_map` 30-49, `fl_reel_up` 50-60, `fl_reel_down` 61-70, `fl_map_cansel` 71-89, `fl_bgm` 90-109, `fl_bgm_cansel`
  110-129, `fl_vs` 130-194. Values (frames relative to the label): character plates out in 9; name band (512x64, slides 468 px from the
  left) and reel/bar (from off-screen bottom, 15 px/frame) in at 9..18; reel arrows alpha 0 -> 0.9 in 9..18; fighters drift out 36 px
  in 18; cancel = mirror in 9 (plates back at 9..17); row change 9 frames (pitch 59 px); BGM lift 18 frames linear (reel 38, band 21
  px); arrows swap 9 + 9; `fl_vs`: out in 9, fighters back opaque to their select pose, VS logo (256x256) turns in 12 from frame 11
  (scale table 3, 2.45, 1.33, 0, -1.16, -1.88, -2, -1.59, -0.83, 0, 0.66, 1.01) rising 20 px, pulses at 23 (1, 1.08, 1.17, 1.25, 1.17,
  1.08, 1; glow 256x256 behind 0.5 -> 1.25 twice), hold, from 45 the logo grows (x +0.0489/frame, y +0.0405) and fades 0.05/frame for
  19 frames while the fighters slide 128 px out and fade. BT3 code: `timer = 60` before leaving (decomp `menu_c_e.c`).

## 151. Session 167: start places, ground probe, stage swap with live objects (item 81 map phase) [C] static, [CD] confirmed in game

- **`0x089B9B1C` = BT3 `BtlStage_GetStartPlace` [CD]** (decomp `stg_a_b.c`; `-700.0f` loaded at `0x089B9B60`). Args: `a0` player
  slot, `a1` pos (Vec4 out), `a2` rot out, `a3` alt flag, **`t0`** (5th arg) table select. With `a3 = 0`, `t0 = 1` the start index is
  the stack table `{0,1,2,3,4,4,5,5}[a0]` (player k -> start k); `t0 = 0` uses `{4,4,5,5}[a0]`. The point is dropped from y -700 onto
  the ground with the probe, `pos.y` = ground (+Y down). Caller `0x089CC90C` asks slots 0 and 1 with `t0 = 1`. Measured: TTT original
  maps 0-9 share starts (-44.4, y, 68.3) / (-58.4, y, 54.3) (yaw 0.79); y = -79.6 on Namek destroyed (6), -14.0 on Cell games (8);
  maps 11-16 differ (e.g. 13-15: (48.5, 0, -71.4) / (65.4, 0, -61.1)).
- **`0x089B9A2C` = `BtlStage_ProbeGround(zone, pos, out)` [CD]**: `a0 = -1`, `pos` = {x, -700, z, 1}; ground height at `out + 4`;
  FLT_MAX-like when nothing below. Works in the menu viewer once the stage is bound.
- **`0x089B733C` stage term [C]** zeroes `[0x08A7E678]` (`0x08A80000 - 0x1988`).
- **Stage swap with live objects [CD]** (the port's select scene, models alive): `0x089B733C`, StgFx term `0x089BDE00`, clear
  `CV_R+0xC/+0x3C`, free the old buffer, StgFx init `0x089BDD88`, set the new buffer/size, `0x08804DA0`. No scene term/init needed;
  100+ swaps without leaks or flicker (s167). Same idea as the battle's own stage change (117.2).
- Two BT3 map buffers (3.5-4.6 MB each) plus 4 fighters do not fit the game heap during the select: `File_Request` (`0x088528C8`)
  fails and the port spill serves them.
- Random character big render = `Shared/Menus/Common/char_select/renders/254_render_random.rhg.png` (entry 184 + 0x46).

## 152. Session 168: CPU level, game room level edit, which overlays own the free battle select (item 81) [C] static, [CD] confirmed in game
- **CPU level = row field `+0x50`** of each row of the select data (`W+0xB8+4+0x6C*r`, same layout in G `0x08B63D88+0xC4+0x6C*r`);
  default 2. Range: **0..4 in Free Battle (24_18), -1..4 in Training (48_30, mode 7)**. Game names (ES): -1 "De pie" (training
  default, the AI does nothing), 0 Muy debil, 1 Debil, 2 Normal, 3 Fuerte, 4 Muy fuerte. [CD]
- Battle setup of both overlays reads `+0x50` of every CPU row (`+0x4C` != 0) and maps it with **`0x089CE9D4`**: -1 -> -1, 0 -> 0,
  1 -> 6, 2 -> 13, 3 -> 21, 4 -> 29 (AI strength). Writing `+0x50` before the confirm is enough (the confirm copies W -> G). [CD]
- Game room overview (state 5) handler `0x08A09BF4`: left/right on an owned CPU row (`+0x44` active, `+0x4C` CPU) change `+0x50`
  with wrap (min -1 only when the mode word is 7; modes 3/4 skip the edit), sound `0x0881B170(1,4)`. [C]
- **Only overlays 24_18 (free battle), 48_30 (training) and 56_38 (WLAN) call the stage object ctor `0x08A03C0C` and the level
  mapper.** Offline Survival and Battle 100 (scene 7, paks `menu_survival` / `menu_battle_100` with their own `char_select`) use
  another select screen: no stage page, no game room. [C]
- Scene `[[0x08A7EA50]+0x10]` **6** = Free Battle select (one player, local, COM VS COM): one-player free battle is **24_18 without
  the port's local config**. Net selects are scene 8. [CD]
- Pad table `0x08B4E990 + k*0x58`: **`+0x14` raw edge uses PSP ctrl bits** (L trigger `0x100`, R trigger `0x200`, circle `0x2000`);
  `+0x30` menu edge (Square `0x800`, Triangle `0x400`, Start `0x1000`), `+0x34` repeat (1 left, 2 right, 4 down, 8 up). [CD]
- Stage availability per map: `0x08A07220(cursor, map)` (used by the BT3 and the Sparking map selects). Navbar of the menu paks:
  free battle `menu_free_battle_xx.pak` entry 11, multiplayer entry 11, training entry 98, survival 26, battle 100 48 (1-based,
  `tools/lists/paks/*.txt`). [CD for 11/98]

## 153. Session 170: grid page help entry, WLAN select layout, pad bits (item 81) [C] static, [CD] confirmed in game
- **Grid page help entry `0x089FA64C(page, bar)`** (main EBOOT): returns without touching the bar when `[page+0x48] == 2` (leaving),
  `[page+0x50] == 2`, or either is -1; else builds the page's help list and sets it with `0x08A11398(bar, n, list, 0)` (150). The port
  wraps it to give the Sparking map select its own list (Confirm `{6, 1, 1.0f}`, Back `{5, 0, 1.0f}`, 12-byte entries); calling it
  again when the page changes refreshes the bar at once. [CD]
- **WLAN select screen (overlay 56_38, scene 8, game mode 8)** [CD]: W vtable `0x08ABCCF8` (record getter at vt `+0xA0` -> `0x08AB4C1C`,
  page callback at vt `+0xC8` -> `0x08AB65BC`). Built in `0x08AB41C8` (cursors created at `0x08AB44C8`, class `0x08A06368`, vtable
  `0x08A73E18`). **Same layout as 24_18 (146) shifted by +0x224:** cursors `W+0x294+4r`, pages `+0x2A4` team (`0x08A745F0`), `+0x2A8`
  grid (`0x08A733D8`), `+0x2AC` character page (`0x08A732B8`), `+0x2B0` box (`0x08A734B0`), `+0x2B4` form (`0x08A737C0`), `+0x2B8` colour
  (`0x08A73598`), `+0x2BC` customize (`0x08A73658`), `+0x2C0` game room (`0x08A73900`), `+0x2C4` (`0x08A73718`), `+0x2C8` stage select
  (`0x08A73A10`), `+0x2CC` time panel (`0x08A74710`), `+0x2D0` music (`0x08A731F8`), `+0x2D4` senzu (`0x08A74528`), `+0x2D8`
  (`0x08A73878`), `+0x2DC` (`0x08A74858`). **Data base `[cursor+0x68]` = `W+0x6C`** (24_18: `W+0xB8`).
- Cursor `r` reads pad `r` (`+0x80`), identical on every machine; **`+0x84` = the local player index (host 0, client 1)**. Flow measured
  on both LAN instances, same lockstep frames: team (0) -> grid (1) -> colour (3) -> customize (4) -> game room (5) -> stage (7), the
  stage only by the host's cursor (pad 0). [CD]
- **`0x08819FA0(k)` copies the raw 32-bit buttons of `0x08AF31A0+16k+4` unmasked** into the pad table (`+0xC` held, `+0x10` previous,
  `+0x14` edge), then derives the menu words (`0x089C6FC0`, `0x089C7008`). Bits `0xFC000000` are no PSP button and read 0 for all 4
  pads during a whole WLAN select (measured): free for a port command channel if stripped before this call. [C] / [CD]

## 154. Session 171: menu pak loader, menu sound bank, select pages by role, net page callback, underwater gate (item 81) [C] static, [CD] confirmed in game
- **Menu pak loader `0x089D2828(L, idx)`** (main EBOOT): `L+0x10` = idx (s16), **`L+0x18` = `0x08831CAC(idx)`** (size from the file
  table `0x08AF3240 + idx*16 + 0x14`), buffer `0x089BFD60(size, 0x40, 0, 2)` -> `L+0xC`/`L+0x14`, `L+8` = size, then
  `0x0882FFA4(0x08B5F0C0, L, idx)` (ra `0x089D2888`). **`0x0882FFA4` allocates only when `L+0xC` is 0**, else it reads into the given
  buffer: an index changed between the two calls makes the read overrun the buffer. [CD]
- **Menu sound bank:** 24_18 setup ends at `0x08A82F10`: `0x0881B0C4(2, pak + entry0 offset, 1)` (pak = `[[W+0x60]+0x14]`, entry 0 of the
  menu pak = a bank: BE header `2, 0x40, vag/pphd offsets, end`). `0x0881B0C4(mask, pak, copy)` -> `0x0881A520(engine [0x08A78A48], mask,
  pak, copy)`: bank index = lowest set bit (`0x0881A3D4`), size `0x0881A4A0(mask, end)` (mask 1 -> 0, `0x20` 512 KB, `0x40..0x200` 1 MB,
  else the header's end), copy 1 allocates at `0x0881A5B8`. A broken header asks for any size (`0x14000000` seen). [CD]
- **Select W getters (8-byte vtable entries, fn at +4):** 24_18 `0x08A83C50`: `+0xA4` record `W+0x26C+0x18 r` (`0x08A8169C`), `+0xAC` row
  `W+0xBC+0x6C r`, `+0xB4` stage block `W+0x2CC`, `+0xBC` data base `W+0xB8`. 56_38 `0x08ABCCF8`: `+0xA4` `0x08AB4C1C` = data+0x1B4+0x18 r,
  `+0xAC` = data+4+0x6C r, `+0xB4` stage block, `+0xBC` `0x08AB4CEC` = **data base `W+0x6C`**. Same relative layout: records data+0x1B4,
  rows data+4, stage block data+0x214. [C]
- **Pages by role:** 24_18/48_30 `+0x80` team, `+0x84` grid, `+0x88` character, `+0x8C` box, `+0x90` form, `+0x94` colour, `+0x98` customize,
  `+0x9C` stage, `+0xA0` time, `+0xA4` music, `+0xA8` senzu, `+0xAC` room (`0x08A73900`), `+0xB0` (`0x08A73718`). 56_38: `+0x2A4..+0x2BC`
  the same first 7, then `+0x2C0` room, `+0x2C4` (`0x08A73718`), `+0x2C8` stage, `+0x2CC` time, `+0x2D0` music, `+0x2D4` senzu, `+0x2D8`,
  `+0x2DC`: **only cursors and pages 0-6 shift by +0x224** (56_38 builds its pages in `0x08AB41C8`, ctors at `0x08AB45CC..0x08AB4928`). [C]/[CD]
- **Net select page callback `0x08AB65BC(W', a1, cursor)`:** state = `0x08A064F0(cursor)`, < 12 -> jump table `0x08ABCE08` (handlers per
  state at `0x08AB660C, 6624, 663C, 6654, 666C, 669C, 6684, 66B4, 66FC, 6714, 66CC, 66E4`, each calls a state function with the same
  args: 0 `0x08AB4D28`, 1 `0x08AB4E60`, 2 `0x08AB5138`, 3 `0x08AB52D0`, 4 `0x08AB55A4`, 5 `0x08AB5780`, 6 `0x08AB583C`, ...). **State 4
  (customize) `0x08AB55A4`:** a1 0: if the local player index `0x088118D8(0x08811A58())` equals the cursor's row (`0x08A06538`): hides
  `+0x2C4` (`0x089FDE84`), opens the room `+0x2C0` (`0x089D15F0`), closes `+0x2BC`, `+0x2AC`, `+0x2B0` (`0x089D161C`); then if
  `0x08A06540(cursor)` == row: **byte `W+0x308+row` = 1 (row ready)** and cursor -> state 5 (`0x08A064B0(cursor, 5)`), else the row's
  own cursor gets the turn (`0x08A06490`, state 5) and this cursor -> -1. a1 1 (back) -> state 3. a1 4 -> `0x08AB56F8`. [C]
- **Underwater gate `0x0880BB28`:** reads the camera `[0x08A7E25C]` only when `[0x08A7E260]` != 0; **that pointer stays set after a
  battle** (menus that draw a map through the cman loop then see a battle camera). The port's battle-frame counter lives there. [CD]
- **Port command bits:** raw buttons bits 26..31 carried by own lockstep entries arrive in raw pad `0x08AF31A0+16k+4` at the same
  lockstep frame on every machine and are stripped before `0x08819FA0(k)`; LAN measured: identical apply frames for 60 messages. [CD]

## 155. Session 172: net select 56_38 (overlay 56_38, W vtable `0x08ABCCF8`), states, phases, timer, header

Static RE (capstone on `game/overlays/56_38.elf`) + LAN measurement with two instances (port lockstep on). Data base `W+0x6C`; row
r at `W+0x70+0x6C r`; cursor of row r `W+0x294+4r` (reads pad r).

### 155.1 Cursor helpers (EBOOT) and fields
- `0x08A064B0(cur, s)`: `[cur+0x7C] = s` (NEXT state; the dispatcher copies it to `+0x78` and runs the enter logic on its next call).
  `0x08A064F0(cur)` = `+0x78`. `0x08A06490(cur, r)`: `+0x80 = r` (row/pad being edited). `0x08A06498`: `+0x84` (local player index).
  `0x08A06538(cur)` = `+0x80`, `0x08A06540(cur)` = `+0x88` (home row). `0x08A064B8(cur, v, s)`: `[cur+0x8C+4 s] = v` (s -1 = current).
- `0x088118D8(0x08811A58())` = local player index (host 0). `0x08811A58` = `[0x08A78A28]`; `0x088118AC(x)` = room struct: byte
  **`+0x1D3` customize allowed**, byte `+0x1D1` player count.
- Generic dispatcher `0x08A0A0A0` (class `0x08A06368`): state-enter table `0x08A744A8` (states 0..7), per-frame table `0x08A744C8`:
  0 `0x08A08C6C`, 1 `0x08A090E0`, 2 `0x08A0989C`, 3 `0x08A0B0E0`, 4 `0x08A0BD6C`, **5 `0x08A09BF4` (game room)**, 6 `0x08A07F50`,
  7 `0x08A07E38`, 8 `0x08A0BF34`, 9 `0x08A0C1C0`, 10 `0x08A0C3BC`, 11 `0x08A0C5D8`. Room handler: up/down = rows (`row+0x58`), left/right
  CPU levels, confirm on entry 4 -> callback a1 0, back -> callback a1 1 (keys `[0x08A793D4]` ok, `[0x08A793D0]` back).

### 155.2 Page callback `0x08AB65BC` states (handler args W', a1 result, cursor; a1 0 ok, 1 back, 5 = quick done)
- **1 grid `0x08AB4E60`:** ok -> forms (2) or colour (3); if the row's ready byte is set -> room path; back -> if ready, room, else
  dialog `0x08A826A0(W,1,row)` with row phase 3 and cursor -1; **a1 5 -> ready byte + state 5** (same as a finished pick).
- **3 colour `0x08AB52D0`:** ok -> if room `+0x1D3` -> 4 (customize) else ready byte + 5; back -> 1 or 2 by the form count
  (`0x08A084F0(record)`); a1 5 -> as no-custom ok. Page toggles only when the local index == cursor row.
- **4 customize `0x08AB55A4`:** ok -> (local row: hide `+0x2C4`, open room `+0x2C0`, close `+0x2BC`, `+0x2AC`, `+0x2B0`) then if
  `+0x88 == +0x80`: **byte `W+0x308+row` = 1** and state 5, else hand-over (that row's cursor 5, own -1); back -> 3.
- **5 room `0x08AB5780`:** only back: `+0x8C+16 = record+0x10`, state 4, pages back. Confirm does nothing here.
- **7 stage `0x08AB5BAC`:** a1 0: if stage page `+0x2C8` method `[vt+0x40]` returns 0 -> (host: `0x089FDE90(+0x2C4)`) **every row
  phase 0x11, every cursor -1, dialogs closed** = stage done (-> battle). a1 2 -> music (9, page `+0x2D0`), a1 3 -> senzu (11, `+0x2D4`),
  a1 1 -> cursor -1 + dialog with phase 5.
- The ready byte `W+0x308+r` is read only by the state-1 handler. **Port use (s172, verified in LAN):** a command sets the row's cursor
  to 4 (`+0x78/+0x7C`), `+0x8C+16 = custom` and calls the callback with a1 0 on every machine at the same frame; the game then runs
  room -> phases -> host state 7 by itself; the host stage is confirmed the same way with `+0x8C+28 = map`.

### 155.3 Row phase machine and timer (update `0x08AB6B5C`, per frame)
- **`W+0x2F8+4r` = row phase** (1 during the character phase); per-row jump table `0x08ABCE38` (phase-2: 2..5 dialog pending result,
  6/7/8 back opens a dialog, 9..17 counted when `row+0x4C` (COM) is 0, 18 = local row sends its custom data `0x08AB6860`). When the
  count equals room `+0x1D1`, the timer stops and table `0x08ABCE80` (phase-6) moves every row to the next phase (10 checks records:
  menu 0x63 = none), ... 16 -> host cursor 7 (`row` 0) and non-host local row 8 (waiting). Measured order: rows ready -> client cursor -1
  (phase 7) -> phase 10 -> 16 -> host 7 (phase 1), client phase 8; stage confirm -> 0x11.
- `W+0x2E8+4r` = per-row dialog (`0x08A3B2C4` result). Custom data exchange: `0x08AB6860` builds the local customize sets from the
  save (`0x08A7F708`) and sends them with `0x08811490`; receive callback `0x08AB67AC` (registered with `0x088114B4`) stores them.
- **Timer `W+0x31C`** {type, counter, paused byte +8}: `0x08AB3B3C(t, type)` sets it (type 1 team 2700 frames, **2 characters
  7200**, 3 stage 2700); `0x08AB673C` counts down when not paused; `0x08AB6760` = seconds; `0x08AB6778` = expired; on expiry: type 1
  all rows phase 9 + cursors -1; type 2 phase 0xD, cursors -1, records `+0x14 = 1`; type 3 phase 0x11.
- Objects: `W+0x2D8` title header (class `0x089FFDDC`, vtable `0x08A73878`, draw `0x08A00D20`, `0x08A0066C` sets its title), `W+0x2DC`
  navbar (`0x08A104B4`, entry 0xB), **`W+0x2E0` title clock** (class `0x08A2D7B4`, vtable `0x08A75A20`, draw `0x08A2E6B4`, seconds via
  `0x08A2E1A4`); both page-derived (`+0x40` vtable, draw at `+0x6C`): the port masks them like pages.

## 156. Session 173: net exit dialog, COM rows in net, grid bar list, Survival / Battle 100 select (overlay 32_20) [C] static, [CD] confirmed in game

### 156.1 56_38: Back at the grid = exit question [C, CD]
- State-1 page callback with a1 1 (`0x08AB4F68`, grid back): `0x08A826A0(W, 1, row)` = yes/no box, AGS box id **206** (0xCE), texts
  `0x20D`/`0x20E`; ctor `0x08A3A2DC(box, row)`, cfg byte `+0x12` = row is local (shown only there); row phase `W+0x2F8+4r` = 3, cursor -1.
  There is **no "back to the team screen" from the grid in net**.
- Phase 2..5 handler `0x08AB6FD4` reads the result `0x08A3B2C4(box)`: **yes** -> phase 1; only for the LOCAL row: phase 3 closes pages
  `+0x2A8 +0x2AC +0x2B0` (phase 2 `+0x2A4`, 4 `+0x2C0`, 5 stage pages), `0x08AB3B00(timer W+0x31C, 1)` (= byte `+8` pause), **`W+0x310 = 1`**,
  `0x089D161C(W)` (close). **no** -> phase 2: cursor state 0; 3: state 1; 4: state 5; 5: stage. [C]
- `W+0x310` = exit code read through the W vtable getter `0x08AB3960` (1 = the player left, 2 = done/battle) by the scene owner; the
  other machine learns it through the session (`net: fallo de sesion`, phase 18 -> 17 -> 0). Port emulation (handoff 104.1) [CD].
- `0x08AB3B00(a0, a1)`: `sb a1, 8(a0)` (timer pause flag). [C]

### 156.2 56_38: COM rows are never chosen in net [CD]
- A COM row (`row+0x44` 1, `+0x4C` 1) keeps its cursor (`+0x80` = row) in state 1 for the whole select; the game moves to the room /
  stage when the human rows are ready and the COM fighter comes out random. Applying the game's customize confirm on that cursor
  (records + state 4 + `[vt+0xCC]` a1 0, same as a human row) makes it ready with the given fighter (handoff 104.1).
- Rows of a room without COM: `+0x44` 0 with `+0x40` team 3.

### 156.3 Grid page button bar list [C, CD]
- Grid page help entry `0x089FA64C` builds once (flags `0x08B42978..84`) lists of 12-byte entries {button, label, 1.0f}; the character
  list at **`0x08B42988`**, 4 entries: **{6,1} Confirm, {5,0} Back, {4,7} R "Aleatorio", {14,21} Start "Omitir"**; then `0x08A11398(bar,
  n, list, 0)`. Other lists: `0x08B429B8` {6,1},{4,7}; `0x08B429D0` {6,1},{5,0}; `0x08B429E8` {6,1}.

### 156.4 Survival and Battle 100 select = overlay 32_20 (scene 7) [C, CD]
- Two builders (copies of the 24_18 one): `0x08A8F1EC` and `0x08AA4774`; **W vtables `0x08AA7B40` = Survival (W data mode 3) and
  `0x08AA7140` = Battle 100 (mode 4)**; page callbacks `[vt+0xCC]` `0x08AA4300` / `0x08A90D10`. **Layout = 24_18**: cursors `W+0x70+4r`
  (class `0x08A06368`, dispatcher `0x08A0A0A0`), data `W+0xB8`, records data `+0x1B4 + 0x18 r`, pages +0x80 team, +0x84 grid, +0x88,
  +0x8C, +0x90 form, +0x94 colour, +0x98 customize, +0xAC game room, +0xB0. No stage page, no stage object.
- Rows [CD]: Survival r0 human, r1 COM partner (both team 0), r2/r3 inactive (team -1). Battle 100: same team 0, **r2/r3 active COM
  team 1 = the mission's opponents (records preset, never chosen)**.
- Cursor 0 [CD]: 0 team page -> 1 grid -> 2 form -> 3 colour -> 4 customize -> 5 game room (+0xAC). Battle 100: 0 -> -1 (battle list)
  -> 1. Room value `+0x8C+4*5`: **1 = choose the partner** (cursor 0 stays 5 with `+0x80` -1, cursor 1 gets `+0x80` 0 and runs 1..5,
  form skipped when none), **4 = start** (cursor 5 -> -1, battle).
- State-4 callback a1 0 [C]: `0x08A06500(cur,-1)` (= state value) in 0..3 -> hand the pad to that row's cursor (`0x08A064B8`,
  `0x08A065AC`, `0x08A06490`) and reopen grid pages; else check rows 0..1 (`+0x44` and record != 0x63) -> `W+0x2E0` row, missing ->
  `W+0x2F8 = 0xC`, complete -> `W+0x2F0 = 7`, `W+0x2F8 = 0xB` (start), cursor -1.
- Navbars: pak entries 26 (Survival) and 48 (Battle 100) (152).

## 157. Session 174: title voice, AT3 stream end rule [C] static, [CD] confirmed in game

### 157.1 Title voice (overlay 13_D, title object) [C, CD]
- Four per-state update copies (`0x08A82350`, `0x08A82420`, `0x08A824B4`, `0x08A82808`) run the same block: if `obj+0xD0 >= 0` and
  is-playing `0x0883A7F4(mgr, 1)` == 0 -> start `0x0883A430(mgr, 1, 1, id = obj+0xD0, 0, 0)`; then `obj+0xD0 = id < 0x4E ? id + 4 : -1`.
- **Sound ids are 0-based PACKFILE indices** (LISTA_PACKFILE names are 1-based): part 1 = 74 Goku, 75 Vegeta, 76/77 empty; part 2 =
  id + 4 (78..81). [CD] s174: `musica: reproducir canal 1 id 74` then `id 78`.
- `0x08A824B4` = title idle: pad edge `0x08B4E990+0x30 & 0x17F0F` resets the idle counter `obj+0x98`; at 0x709 frames (30 s) the attract
  demo starts (`obj+0x9C = 1`, preloads `0x8830274(..., 0x33CD + lang)` and `0x33D3`); Start (0x1000) -> page 4, `obj+0xD0 = -1`.
- Start `0x0883A234` sets the stream `+0x38 = 1` at once (is-playing reads 1 right after a start: it tests `+0x38 != 0`).

### 157.2 AT3 stream state machine (`+0x38`), slots >= 1 [C, CD]
- Jump tables: slot 0 `0x08A68D90` (handlers `0x0883ADE0`...), slots >= 1 `0x08A68DB8`: 0 `0x0883C2DC`, 1 `0x0883BB04` (open), 2
  `0x0883BE3C` (buffering), 3 `0x0883BF44` (fade in), 4 `0x0883C034` (playing), 5 `0x0883C114` (fade out), 6 `0x0883C204`, 7 `0x0883C220`
  (`+0x98 = 1`, -> 8), 8 `0x0883C234` (reader done -> 0 + callback op 3). [CD] s174 probe: 1 -> 2 -> 3 -> 4 in 12 frames.
- **State 4 -> 7 only when the reader is done (`+0x54` == 3 or 0) AND the ring holds 0 bytes (`+0x60 == 0`)**; `+0` != 0 (stop) -> 7,
  `+4` != 0 -> 5 (fade).
- Stream request at `+0x54` (= reader request: `+0x54` state, `+0x5C` ring, `+0x60` available, `+0x64` ring size, `+0x68` read offset).
- Voice consumer `0x0883B8CC` (`+0xA8 = 0x98` when category != 0; music `0x130` at `0x0883B664`): takes 152 bytes only when
  `+0x60 >= +0xA8`; **bytes after the last whole frame are never consumed**.
- Reader job `0x088313B4` reads the WHOLE entry size (index `0x08AF3254 + 16 i`), so an entry `frames x 152 + r` with r > 0 leaves r
  bytes and its stream stays in state 4 forever (is-playing stays 1). On the PSP this is normal for battle lines (r = 1, the game
  restarts the slot for the next line); **title and story battle comments have r = 0 and end on their own** (manifest s174: 75 = 2888 =
  19 x 152, 76 = 2888, 79 = 4104 = 27 x 152, 80 = 4408, Zarbon `_m_comm_1..4` r = 0). Corrects 20.1 "plus one trailing 0x00": the
  remainder is per entry and must be kept.
- [?] The port probe read 0 for `[0x08AF3254 + 16 i]` (ids 74..81) while the start check passed: read sizes with `0x08831CAC(id)`.

## 158. Session 175: automated Free Battle (port benchmark, `runtime/core/hooks/benchmark.inc`)

- [CD] From the main menu (bank 16 = 17_11, mgr `[0x08A7EA50]` actual 4), the port's `mpm_scene_prep(c, mgr, 3)` + team rows written
  in G (`0x08B63D88 + 0xC4 + 0x6C * row`: `+0x40` team, `+0x44` active, `+0x4C` CPU, `+0x50` level) + `G+0x2E8 = 0`, then
  `0x089C34AC(mgr, 3)`, opens overlay 24_18 **straight at the character select with 4 rows, without `lmp_cfg_on`** (log `menu: escena
  -> 3 (desde 0xFFFFFFF8), actual 4`); the select W uses vt `0x08A83C50`.
- [CD] Writing `+0x4C = 1` on the W copy of row 0 at the select (after the cursors are set up) makes J1 a CPU fighter in battle; the
  cursor of row 0 still drives the select (pad 0). Levels come from W `+0x50` (2 = Normal).
- [CD] Boot to main menu with pad pulses only: Start then Cross repeated every 40 frames while bank 6 (7_7) or 12 (13_D title) is
  current reaches bank 16 in 12-15 s on his PC with a save present (Continue is the title cursor default, 90).
- [CD] Battle phase byte read by the port's `bh_phase()` (manager `[0x08A7D880]`): 0-2 intros (Start skips them offline), 3 Ready, 4
  fight, 5 finish, 7 result; Start during 4 opens the pause.
- [C-1] A fixed ~105-110 ms frame of generated code happens ~53 s into this battle in every run (both COM teams at Normal, Island):
  not identified yet.

## 159. Session 178: the battle frame seen from the port's GE layer [CD] measured on his PC (benchmark: Island 2v2, Mixed BT3, SZ bars)

Addresses `0x10xxxxxx` / `0x11xxxxxx` are the port's VRAM mapping as logged by `gpu.cpp`, not PSP addresses.

- [CD] Screen targets alternate per frame between `0x10000000` and `0x10880000`, width 2048, fmt 3 (8888).
- [CD] Order of one battle frame: the 3D scene (~726 queued jobs) -> outline pass 1 -> outline pass 2 -> a 2-job draw into
  `0x11580000` width 256 fmt 2 -> ~350 jobs of 2D/HUD.
- [CD] Outline pass 1: target `0x11580000` width 2048, set first with fmt 0 and switched to fmt 3 after its ~30 jobs; it samples the
  screen as fmt 7 (CLUT32, CLUT shift 24, mask 0x7F: the alpha channel carries object ids). Pass 2 draws on the screen sampling
  `0x11580000` as fmt 6 (CLUT16, shift 5, mask 0xFF). The game switches target with `0x9C`/`0x9D` and format with `0xD2` (4 format
  changes per frame).
- [CD] 2D per frame: ~160 through-mode prims (300-390 triangles, quads as 2 triangles) and ~152 sprites; nearly every prim changes
  texture address (`0xA0`), texture enable (`0x1E`) or depth test (`0x23`) and reloads the CLUT.
- [CD] Consequence for the port: translating this list costs ~5.4 ms of work per frame on his PC (i7-13620H); the 3D prims alone
  6-7 M cycles per frame. The native renderer plan (handoff 109.6) replaces the translation, fighters first (10.1-10.3).

## 160. Session 179: the fighter model draw `0x0880CAF4` mapped for the native renderer [C] static (EBOOT.OLD), [CD] where noted

Context: handoff 110.5 (cut option A: the port calls this function into a scratch list and draws the result natively).
- [C] `0x0880CAF4(a0 = ent, a1 = list)` returns the new list end; body ends at **`jr ra` `0x0880DCA0`** (the next functions
  `0x0880DCA8`, `0x0880DD30`, `0x0880DDD0`, `0x0880DF74`, `0x0880E064`, `0x0880E0C8` are its helpers, called from inside it).
  Callers: `0x0880C08C` (battle draw `0x0880BD3C`) and `0x0880C868` (function `0x0880C520`) (65.1).
- [C] **The bone matrix table is built BEFORE the draw:** `0x0880E1B0` (table builder, 10.3) is called only from `0x089AE064` and
  `0x089AE24C` (object update path of the stage manager functions), never from `0x0880CAF4`. The draw only reads
  `[[ent + 0x16B0] + 4 * [ent + 0x16B4] + 0xC]` (stored at `sp+0x54`, 128 bytes per bone, 71.1). A native draw at the same point of
  the frame can read the same table.
- [C] Entity fields read in the prologue (`s7 = ent`): `+0x16B0`/`+0x16B4` (bone table holder and index), `+0xA60` draw flags (bit 2
  enables the tests of bits `0x20` -> `sp+0x3C`, `0x40` -> `sp+0x44`, `0x80` -> `sp+0x5C`), `+0x14` relocated pMdl (`s5 = ent+0x14`,
  `[pMdl+4] == 6` selects mode 4 else 3 at `sp+0x60`; `[ent+0] == 0` and flag bit 4 clear -> 0), `+0xB10` pointer to a flags word
  (`fp`), part table `[pMdl+0x60]` at `sp+0x68`, pMdl at `sp+0x4C`, face pick `0x089B40F4(ent)` at `sp+0x58` (71.1).
- [C] Model colour word `s1` (written later as a GE colour/material argument): default `0x80000000`-based; `[fp]` bit `0x40000` ->
  `0x804000FF`; bit `0x400000` -> `0x80FF4466`; else `0x089B2E7C(ent, sp, sp+0x10)` returns a colour as floats that is packed into
  RGBA bytes (two floats at `sp+0x20/0x24/0x28` through `0x0880C900`), or `0x089B303C(ent, sp)` (floats at `sp+0..0xC`), or with
  `[fp]` bit `0x800000` a pulse from the vcount (`0x08837A18() % 60`, sine, 160 x (1 + s) / 2 in all channels). These are the tints
  (flash, damage, special states); option A keeps them by reading the word from the scratch list instead of re-deriving them.
- [C] GE opcodes built inside the function (high byte of `lui` immediates, census of `0x0880CAF4..0x0880E1B0`; some are float
  constants, not commands): `0x01` VADDR, `0x04` PRIM, `0x08` JUMP, `0x0A` CALL, `0x0B` RET, `0x10` BASE, `0x21` alpha blend enable,
  `0x2A`/`0x2B` bone matrix number/data (10.3), `0x3C`, `0x3F`, `0x40`, `0x43`, `0x55`, `0x56`, `0x58` (material colours), `0xA0`,
  `0xA8`, `0xB0`, `0xB1`, `0xB8`, `0xC3`, `0xC4` (texture once per model, 70.1), `0xC9`, `0xCB` (texture function/flush), `0xDC`,
  `0xDD` (stencil func/op, outline layer per part, 65.1), `0xE8`, `0xE9` (masks). Exact per-path order still to dump when the parser
  is written (handoff 110.6 step 1); unknown opcodes must make the port fall back to the GE path.
- [C] Calls made from inside the draw: `0x089B40F4` (face), `0x089B2E7C`, `0x089B303C` (colours), `0x0880C900`, `0x08837A18`
  (vcount), `0x089AD83C`/`0x089AD7B8` (stage flag bits, 66.1), `0x089ADB7C`, `0x089ADC08`, `0x089C006C`, `0x089B42A0`, `0x089B4618`,
  `0x089B2890`, `0x089B1F5C`, `0x089B3FA0`, `0x089B02E4`, `0x0880E884`, `0x0880EFF0`, `0x0880F0A0`, `0x08A6685C` (x2), `0x0880480C`
  (x2, texture object path, 19).

## 161. Session 180: fighter body sublist of `0x0880CAF4` (cut point of the native fighters) [C] static (EBOOT.OLD)

- [C] **Sublist.** At `0x0880D168` the draw takes `a1 = list + 0x10` (kept at `sp+0x64`) and writes `BASE` (high bits of a1) +
  `CALL a1` at `list+0` and `list+4`; `list+8`/`list+0xC` stay as placeholders and the body starts at `list+0x10`. At the end
  (`0x0880DC34`..) it writes `RET` (`0x0B000000`), then patches `list+8` = `BASE`, `list+0xC` = `JUMP` to the word after the RET,
  writes `0x58FF....` after it, and stores the body start in **`[ent+0x16C0]`**. So the main list CALLs the body, returns, and jumps
  over it. The body has no nested CALL.
- [C] **Second user:** `0x0880E480` (shadow silhouette, called from the battle draw at `0x0880C288`, after the fighter draw at
  `0x0880C08C`) sets an ortho projection and calls `sceGuCallList` (`0x08A638D8`) with `[ent+0x16C0]` (load at `0x0880E5E4`): the
  same body is drawn again into the 64x64 shadow target. Only reader of `+0x16C0` in the EBOOT.
- [C] **Header before the CALL** (texture and colour state, once per fighter): texture words `0xA0..`, `0xE8`, `0x56`/`0x58` or
  `0xC9`/`0x55`/`0x58` by flags, stencil `0xDCFFFF01` when `sp+0x50 == 0`. No texture command inside the body.
- [C] **Parts.** Two loops: extra-face parts from `[pMdl + 0x40 + 4*face]` (when the face pick >= 0; same record layout), then the
  main parts: count `[pMdl+0x5C]`, records `[pMdl+0x60]`, stride `0x20`. Record: `+0` lh part id -> `DC` word `0xDCFF0001 | id<<8`
  (func ALWAYS, ref = id, mask 0xFF); `+2` byte alpha (`0xFF` opaque) -> `0x58`/`0x21` words; `+4` pointer to the submesh block;
  `+0xC` kind, filtered by the draw flags (`0x3C`/`0x44`/`0x5C`/face).
- [C] **Submesh block** (`t7`): `[t7+0]` count, entries at `t7 + 4 + 16*i`: `+0` hu vertex count, `+2` hu bone count, `+4` bone
  indices (bytes, `0xFF` = unused), `+8` VTYPE word written raw when it changes (`0x12...`), `+0xC` vertex data offset relative to
  `t7` -> `BASE` (when the high bits change) + `VADDR` (`0x01`).
- [C] **Per bone:** `0x2A` (bone slot, step `0x18` = two matrices per bone) + 24 `0x2B` words = two 4x3 matrices read from the bone
  table at `index * 0x80` (rows at `+0x00..+0x30` and `+0x40..+0x70`, float >> 8 via `lwr` at offset +1). `0xFF000000` is written
  between a PRIM and the next bone block.
- [C] **PRIM:** `0x04` with `(type << 16) | vertex count`, type 3 (triangles) or 4 (strips) when `[pMdl+4] == 6`.

### 161.1 Session 181: model layout verified against the body, live (port `nf_model`/`nf_check`, 17 windows, TTT + BT3 + transformation) [CD]
- [CD] Part records at `[pMdl+0x60]` (count `[pMdl+0x5C]`, stride 0x20; `+4` relocated pointer or offset to the submesh block `t7`).
  `t7`: `[t7]` = submesh count, entries at `t7 + 4 + 16 i`: `+0` hu vertex count (= the PRIM count), `+2` hu bone count (<= 4),
  `+4` 4 bone ids (0xFF unused), `+8` the VTYPE word (low 24 bits = the `0x12` argument), `+0xC` vertex offset from `t7` (= the
  PRIM's `BASE + VADDR`). Every PRIM of the body matched one submesh (0 misses, 0 format or count differences).
- [CD] Bone slots: submesh bone j fills GE bone slots `2j` and `2j+1` with the bone table rows `+0x00..+0x30` and `+0x40..+0x70` of
  `[[ent+0x16B0] + 4 [ent+0x16B4] + 0xC] + id * 0x80` (first 3 floats of each row, low 8 bits dropped): all 0 mismatches.
- [CD] Extra faces at `[ent+0x54+4i]` are pMdF with the same part layout (BT3 fighter: 4 blocks; TTT Goku End: none). Example counts:
  TTT Goku 15 parts, 202 submeshes, 4649 vertices, up to 4 bones per submesh; BT3 fighter 51-63 parts, 458-626 submeshes, 6147-7589
  vertices, 1-3 bones; strips (`[pMdl+4] == 6`).
- [CD] The game reuses one display list address for the body of another fighter in a later frame: any port registry keyed by the
  body address must keep only the newest entry.

