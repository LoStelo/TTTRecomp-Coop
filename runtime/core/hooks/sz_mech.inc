// SZ mechanics (item 88). Revenge Counter: R3 / Z (game Select, pressed word +0x778 bit 13) while staggered by a melee combo
// (actions 0xCE..0xD4, handler 0x089587C8), facing the attacker (0x0891B084), 2 team energy units: raises the game's counter
// pulse flag (+0x100B, BT3 0x7B) before the forced-action check 0x0894A614 -> action 0x3E (anim 0xEC, then evasion attack
// 0x0898784C). During 0x3E the repel pulse (+0xFE7, BT3 0x59, read by 0x0891BD20) bounces every hit. TTT_SZ_REVENGE, always on online
static const uint32_t RV_COST = 200000u;
static void sp_input(uint32_t cb, uint32_t k);
static bool sp_st[4], sp_lock[4];
static int sp_cpu[4], sp_n[4];
static uint32_t sp_eact[4];
static int rv_out[4], rv_in[4], rv_combo[4], rv_logs = 0;
static bool rv_want[4], rv_live[4], rv_press[4], rv_swal[4];
static uint32_t rv_base = 0;

static bool rv_on() {
    static int on = 1, n = 0;
    if ((n++ & 63) == 0) { const char* e = getenv("TTT_SZ_REVENGE"); on = e && *e ? atoi(e) : 1; }
    uint32_t md = psp_l32(0x08B48A28u);
    return on || (md >= 11 && md <= 13);
}
static bool rv_stagger(uint32_t a) { return a >= 0xCEu && a <= 0xD4u; }
static bool rv_melee(uint32_t a) { return a >= 0x49u && a <= 0xBBu; }

static uint32_t rv_enemy(uint32_t cb, float* dist) {
    uint32_t t = psp_l32(0x08A7DBC8u), b = guest_ptr(t) ? psp_l32(t + 4) : 0, em = entity_of(cb), best = 0;
    int n = guest_ptr(t) ? (int)psp_l32(t) : 0;
    if (!guest_ptr(b) || !em || n <= 0 || n > 8) return 0;
    uint32_t team = psp_l32(cb + 4);
    for (int i = 0; i < n; i++) {
        uint32_t o = b + i * 0x1A90u, eo;
        if (o == cb || !psp_l32(o + 0xC) || psp_l32(o + 4) == team || !(eo = entity_of(o))) continue;
        float dx = lf(eo + 0x950) - lf(em + 0x950), dy = lf(eo + 0x954) - lf(em + 0x954), dz = lf(eo + 0x958) - lf(em + 0x958);
        float d = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (!best || d < *dist) { best = o; *dist = d; }
    }
    return best;
}

// CPU: one deterministic roll per combo (Strong 15 %, Very strong 30 %, Maestro 50 %), reaction after 14 / 10 / 6 ticks of 30 Hz
static int rv_cpu_level(int k) {
    uint32_t w = psp_l32(0x08A7B878u);
    if (!guest_ptr(w)) return 0;
    if (ai_master[k]) return 3;
    int lv = (int)psp_l32(w + k * 0x5B0u + 0xE0u);
    return lv >= 29 ? 2 : lv >= 21 ? 1 : 0;
}
static bool rv_roll(uint32_t cb, int k, int lvl, int n) {
    static const int pct[4] = {0, 15, 30, 50};
    uint32_t h = (uint32_t)k * 0x9E3779B1u ^ (uint32_t)n * 0x85EBCA6Bu ^ psp_l32(cb + 0x1A34) * 0xC2B2AE35u;
    h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12;
    return (int)(h % 100u) < pct[lvl];
}

// input thread: the local fighter is staggered by a combo (the wheel then lets Transform through as the game's Select)
int psp_input_revenge(bool edge) {
    uint32_t t = psp_l32(0x08A7DBC8u), b = guest_ptr(t) ? psp_l32(t + 4) : 0;
    int n = guest_ptr(t) ? (int)psp_l32(t) : 0;
    if (!guest_ptr(b) || n <= 0 || n > 8 || !rv_on()) return 0;
    uint32_t me = 0;
    for (int i = 0; i < n && !me; i++) if ((int)psp_l32(b + i * 0x1A90u + 0x2C) == local_slot_cache) me = b + i * 0x1A90u;
    if (!me || psp_l8(me + 0x1690)) for (int i = 0; i < n; i++) { uint32_t o = b + i * 0x1A90u; if (psp_l32(o + 0xC) && !psp_l8(o + 0x1690)) { me = o; break; } }
    int r = me && rv_stagger(psp_l32(me + 0x984)) ? 1 : 0;
    static int lg = 0;
    if (edge && lg < 30) { lg++; printf("revenge: tecla de transformar, luchador local %d (ranura %d, cache %d) accion 0x%X -> %s\n", me ? (int)psp_l32(me) : -1, me ? (int)psp_l32(me + 0x2C) : -1, local_slot_cache, me ? psp_l32(me + 0x984) : 0, r ? "contraataque" : "rueda"); }
    return r;
}

// action update 0x0894DA3C, before the handlers read the input: a human Select (Transform) pressed while staggered, or just after,
// is the Revenge Counter's; it is taken out of the held/pressed/released and command words until released, so it never transforms
static void rv_reset() {
    uint32_t t = psp_l32(0x08A7DBC8u), b = guest_ptr(t) ? psp_l32(t + 4) : 0;
    if (b == rv_base) return;
    rv_base = b;
    for (int i = 0; i < 4; i++) { rv_out[i] = 999; rv_in[i] = rv_combo[i] = 0; rv_want[i] = rv_live[i] = rv_press[i] = rv_swal[i] = false; sp_st[i] = sp_lock[i] = false; sp_cpu[i] = sp_n[i] = 0; sp_eact[i] = 0; }
}

static void rv_update(Ctx& c, void (*orig)(Ctx&)) {
    uint32_t cb = c.r[4], k = psp_l32(cb);
    rv_reset();
    if (k < 4 && rv_base) sp_input(cb, k);
    if (k < 4 && rv_base && !psp_l8(cb + 0x1690) && rv_on()) {
        int tm = battle60() ? 2 : 1;
        if (!rv_swal[k] && (psp_l32(cb + 0x778) & 0x2000u) && (rv_stagger(psp_l32(cb + 0x984)) || rv_out[k] < 12 * tm)) rv_press[k] = rv_swal[k] = true;
        if (rv_swal[k]) {
            uint32_t any = 0;
            static const uint32_t W[6] = {0x770, 0x778, 0x77C, 0x780, 0x788, 0x78C};
            for (uint32_t o : W) { uint32_t w = psp_l32(cb + o); any |= w; psp_s32(cb + o, w & ~0x2000u); }
            if (!(any & 0x2000u)) rv_swal[k] = false;
        }
    }
    orig(c);
}

static void rv_forced(Ctx& c, void (*orig)(Ctx&)) {
    uint32_t cb = c.r[4], k = psp_l32(cb), act = psp_l32(cb + 0x984);
    if (k >= 4 || !rv_on()) { orig(c); return; }
    if (rv_live[k]) {
        if (act == 0x3Eu) psp_s8(cb + 0xFE7, 1);
        else { rv_live[k] = false; psp_s8(cb + 0xFE7, 0); }
    }
    int tm = battle60() ? 2 : 1;
    bool cpu = psp_l8(cb + 0x1690) != 0, stag = rv_stagger(act), press = false;
    if (!stag) { if (rv_out[k] < 999) rv_out[k]++; }
    else {
        if (rv_out[k] >= 20 * tm) {
            rv_combo[k]++; rv_in[k] = 0;
            int lv = cpu ? rv_cpu_level((int)k) : 0;
            rv_want[k] = lv > 0 && rv_roll(cb, (int)k, lv, rv_combo[k]);
            if (rv_want[k] && rv_logs < 40) { rv_logs++; printf("revenge: cpu lado %u nivel %d decide contraatacar (combo %d)\n", k, lv, rv_combo[k]); }
        }
        rv_out[k] = 0; rv_in[k]++;
    }
    if (cpu) {
        static const int delay[4] = {0, 14, 10, 6};
        press = stag && rv_want[k] && rv_in[k] >= delay[rv_cpu_level((int)k)] * tm;
    } else { press = rv_press[k]; rv_press[k] = false; }
    if (!press) { orig(c); return; }
    float dist = 0;
    uint32_t atk = rv_enemy(cb, &dist), aact = atk ? psp_l32(atk + 0x984) : 0, tmp = psp_l32(cb + 0x9D0);
    uint32_t en = guest_ptr(tmp) ? psp_l32(tmp + 0x2D8) : 0;
    bool behind = atk && kai_guest(c, 0x0891B084u, atk, cb) != 0;
    const char* why = !stag ? "no esta recibiendo un combo" : !atk ? "sin atacante" : !rv_melee(aact) ? "el atacante no golpea cuerpo a cuerpo"
                    : behind ? "golpe por la espalda" : en < RV_COST ? "energia insuficiente" : nullptr;
    if (why) {
        if ((stag || !cpu) && rv_logs < 40) { rv_logs++; printf("revenge: lado %u %s, rechazado: %s (accion 0x%X, atacante 0x%X, distancia %.2f, energia %u)\n", k, cpu ? "cpu" : "jugador", why, act, aact, dist, en); }
        if (cpu) rv_want[k] = false;
        orig(c);
        return;
    }
    uint8_t old = psp_l8(cb + 0x100B);
    psp_s8(cb + 0x100B, 1);
    orig(c);
    psp_s8(cb + 0x100B, old);
    uint32_t req = psp_l32(cb + 0x988);
    if (req == 0x3Eu) {
        psp_s32(tmp + 0x2D8, en - RV_COST);
        psp_s32(cb + 0x1744, 3); psp_s32(cb + 0x1748, 0);
        rv_live[k] = true;
    }
    rv_want[k] = false;
    if (rv_logs < 40) { rv_logs++; printf("revenge: lado %u %s, %s (accion 0x%X, atacante 0x%X, distancia %.2f, energia %u -> %u, pedido 0x%X, bloqueo %u)\n", k, cpu ? "cpu" : "jugador",
                                           req == 0x3Eu ? "contraataque" : "no lo tomo el juego", act, aact, dist, en, guest_ptr(tmp) ? psp_l32(tmp + 0x2D8) : 0, req, psp_l8(cb + 0x9AC)); }
}

// Super Perception: Guard + Ki blast held (mapped bits 0 and 2; Triangle also bits 23 and 28) opens the stance: guard pose, ki drains
// 1 bar per 2 s, needs 1 team energy unit. Every tick the defence timers 0x08947A14 run, the stance keeps the game's own Z-counter
// window +0xDB8 open (value 4, perfect timing); the dodge check 0x0891D130(atk, def) then dodges the first hit of a melee attack (and
// counters it when the attack allows, game's 20000 ki). A dodge costs 1 unit and ends the stance. Not from behind. TTT_SZ_PERCEPTION
static const uint32_t SP_COST = 100000u, SP_TRI = 0x10800004u;
static int sp_logs = 0;

static bool sp_on() {
    static int on = 1, n = 0;
    if ((n++ & 63) == 0) { const char* e = getenv("TTT_SZ_PERCEPTION"); on = e && *e ? atoi(e) : 1; }
    uint32_t md = psp_l32(0x08B48A28u);
    return on || (md >= 11 && md <= 13);
}
static uint32_t sp_energy(uint32_t cb) { uint32_t t = psp_l32(cb + 0x9D0); return guest_ptr(t) ? psp_l32(t + 0x2D8) : 0; }

// from rv_update (action update, before the handlers read the input)
static void sp_input(uint32_t cb, uint32_t k) {
    if (!sp_on()) { sp_st[k] = false; return; }
    bool cpu = psp_l8(cb + 0x1690) != 0, want;
    if (cpu) {
        float d = 0;
        uint32_t e = rv_enemy(cb, &d), ea = e ? psp_l32(e + 0x984) : 0;
        if (sp_cpu[k] > 0) sp_cpu[k]--;
        if (e && rv_melee(ea) && !rv_melee(sp_eact[k]) && !sp_st[k]) {
            int lv = rv_cpu_level((int)k);
            sp_n[k]++;
            if (lv > 0 && rv_roll(cb, (int)k, lv, sp_n[k] + 7919)) {
                sp_cpu[k] = 20 * (battle60() ? 2 : 1);
                if (sp_logs < 40) { sp_logs++; printf("percepcion: cpu lado %u nivel %d entra en postura (ataque 0x%X, distancia %.2f)\n", k, lv, ea, d); }
            }
        }
        sp_eact[k] = ea;
        want = sp_cpu[k] > 0;
    } else {
        uint32_t h = psp_l32(cb + 0x770);
        want = (h & 1u) && (h & 4u);
        if (!(h & 1u)) sp_lock[k] = false;
    }
    if (sp_st[k] && !want) { sp_st[k] = false; if (sp_logs < 40) { sp_logs++; printf("percepcion: lado %u sale de la postura\n", k); } }
    if (!sp_st[k] && want && !sp_lock[k] && !rv_stagger(psp_l32(cb + 0x984))) {
        uint32_t en = sp_energy(cb), ki = psp_l32(cb + 0x1A40);
        if (en >= SP_COST && (int32_t)ki > 0) { sp_st[k] = true; if (sp_logs < 40) { sp_logs++; printf("percepcion: lado %u %s entra en postura (energia %u, ki %d)\n", k, cpu ? "cpu" : "jugador", en, (int)ki); } }
        else { sp_lock[k] = true; if (sp_logs < 40) { sp_logs++; printf("percepcion: lado %u sin recursos (energia %u, ki %d)\n", k, en, (int)ki); } }
    }
    if (sp_st[k] && !cpu) {
        static const uint32_t W[6] = {0x770, 0x778, 0x77C, 0x780, 0x788, 0x78C};
        for (uint32_t o : W) psp_s32(cb + o, psp_l32(cb + o) & ~SP_TRI);
    }
}

static void sp_timers(Ctx& c, void (*orig)(Ctx&)) {
    uint32_t cb = c.r[4], k = psp_l32(cb);
    orig(c);
    if (k >= 4 || !sp_st[k]) return;
    int32_t ki = (int32_t)psp_l32(cb + 0x1A40) - 20000 / (2 * (battle60() ? 60 : 30));
    if (ki <= 0) { ki = 0; sp_st[k] = false; sp_lock[k] = true; if (sp_logs < 40) { sp_logs++; printf("percepcion: lado %u sin ki, postura terminada\n", k); } }
    psp_s32(cb + 0x1A40, (uint32_t)ki);
    if (sp_st[k]) { psp_s32(cb + 0xDB8, 4); psp_s32(cb + 0xDC4, 5); }
}

static void sp_dodge(Ctx& c, void (*orig)(Ctx&)) {
    uint32_t atk = c.r[4], def = c.r[5], k = psp_l32(def);
    bool st = k < 4 && sp_st[k];
    uint32_t keep = psp_l32(def + 0xDB8);
    bool behind = st && kai_guest(c, 0x0891B084u, atk, def) != 0;
    if (behind) psp_s32(def + 0xDB8, (uint32_t)-30);
    orig(c);
    if (behind) psp_s32(def + 0xDB8, keep);
    if (!st || behind || c.r[2] != 1u) return;
    uint32_t t = psp_l32(def + 0x9D0), en = sp_energy(def);
    if (guest_ptr(t)) psp_s32(t + 0x2D8, en >= SP_COST ? en - SP_COST : 0);
    sp_st[k] = false; sp_lock[k] = true; sp_cpu[k] = 0;
    if (sp_logs < 40) { sp_logs++; printf("percepcion: lado %u esquiva (ataque 0x%X, %s, energia %u -> %u)\n", k, psp_l32(atk + 0x984), psp_l8(def + 0x100C) ? "con contragolpe" : "esquiva", en, sp_energy(def)); }
}

// ki blasts in the stance: the game's perfect deflect window +0xDC4 (guard flag + window, 5 ticks when its input is timed) stays open,
// so TryDeflect 0x08925D30(entity slot, hit) knocks the blast back (absorbing characters: TryAbsorb 0x08921BAC). 1 unit, stance ends.
// Order in 0x0885CB60: TryDodge 0x0892557C, TryDeflect, TryReflect 0x089218A8, TryAbsorb; in the stance TryDodge runs with the
// Z-counter window shut so the blast reaches the deflect; deflect and absorb also need the guard-ready pulse +0xFCF (BT3 0x41, set by
// the game only in the guard recoil animations), raised for that call
static uint32_t sp_cb_slot(uint32_t slot) {
    uint32_t t = psp_l32(0x08A7DBC8u), b = guest_ptr(t) ? psp_l32(t + 4) : 0;
    int n = guest_ptr(t) ? (int)psp_l32(t) : 0;
    for (int i = 0; guest_ptr(b) && i < n && i < 8; i++) if (psp_l32(b + i * 0x1A90u + 0xC) && psp_l32(b + i * 0x1A90u + 0x2C) == slot) return b + i * 0x1A90u;
    return 0;
}
static int sp_blogs = 0;
// SZ smash reflect (TTT_SZ_SMASH, always on online): during the charged smash (actions 0x4D..0x5D: charge, full charge, from a dash)
// TryReflect 0x089218A8 runs with the reflect pulse +0xFE0 (flag 0x76, BT3 0x52) raised, so a ki blast from the front goes back
static bool sm_on() {
    static int on = 1, n = 0;
    if ((n++ & 63) == 0) { const char* e = getenv("TTT_SZ_SMASH"); on = e && *e ? atoi(e) : 1; }
    uint32_t md = psp_l32(0x08B48A28u);
    return on || (md >= 11 && md <= 13);
}
static int sm_logs = 0;
static void sm_reflect(Ctx& c, void (*orig)(Ctx&), uint32_t cb, uint32_t hit) {
    uint32_t k = psp_l32(cb), act = psp_l32(cb + 0x984);
    uint8_t keep = psp_l8(cb + 0xFE0);
    psp_s8(cb + 0xFE0, 1);
    orig(c);
    psp_s8(cb + 0xFE0, keep);
    if (sm_logs < 30) {
        sm_logs++;
        uint32_t a = guest_ptr(hit) ? psp_l32(hit + 0x78) : 0;
        printf("golpetazo: rafaga contra lado %u, reflejo -> %u (accion 0x%X, anim 0x%X, tipo %d, vida %d, flag f1 %u, aturdido %d)\n", k, c.r[2], act, psp_l32(cb + 0x9B0),
               guest_ptr(a) ? (int)(int16_t)psp_l16(a + 0x1A) : -1, (int)psp_l32(cb + 0x1A34), (uint32_t)(psp_l8(cb + 0xEB9) | psp_l8(cb + 0x105B)), (int)psp_l32(cb + 0xCEC));
    }
}
static void sp_blast(Ctx& c, void (*orig)(Ctx&), uint32_t dir) {
    uint32_t cb = sp_cb_slot(c.r[4]), hit = c.r[5];
    uint32_t k = cb ? psp_l32(cb) : 9;
    bool st = k < 4 && sp_st[k];
    if (!st && dir == 0x089218A8u && cb) {
        uint32_t act = psp_l32(cb + 0x984);
        if (act >= 0x4Du && act <= 0x5Du && sm_on()) { sm_reflect(c, orig, cb, hit); return; }
    }
    if (!st) { orig(c); return; }
    uint32_t keep = psp_l32(cb + 0xDB8), info = 0, kind = 0;
    if (dir == 0x0892557Cu) psp_s32(cb + 0xDB8, (uint32_t)-30);
    uint8_t gk = psp_l8(cb + 0xFCF);
    bool ready = dir == 0x08925D30u || dir == 0x08921BACu;
    if (ready) psp_s8(cb + 0xFCF, 1);
    if (dir == 0x08925D30u && guest_ptr(hit)) { info = kai_guest(c, 0x089A0EC0u, hit); uint32_t a = psp_l32(hit + 0x78); kind = guest_ptr(a) ? (uint32_t)(int32_t)(int16_t)psp_l16(a + 0x1A) : 0xFFFF; }
    orig(c);
    if (dir == 0x0892557Cu) psp_s32(cb + 0xDB8, keep);
    if (ready) psp_s8(cb + 0xFCF, gk);
    const char* nm = dir == 0x0892557Cu ? "esquiva" : dir == 0x08925D30u ? "desvio" : dir == 0x089218A8u ? "reflejo" : "absorcion";
    if (sp_blogs < 40) { sp_blogs++; printf("percepcion: rafaga contra lado %u, %s -> %u (+0x10 %u, +0x64 %u, tipo %d, marcas %X, guardia %u, ventana %d)\n", k, nm, c.r[2],
                                             guest_ptr(hit) ? psp_l32(hit + 0x10) : 0, guest_ptr(hit) ? psp_l32(hit + 0x64) : 0, (int)kind, info,
                                             (uint32_t)(psp_l8(cb + 0xE2D) | psp_l8(cb + 0xFCF)), (int)psp_l32(cb + 0xDC4)); }
    if (c.r[2] == 0 || dir == 0x0892557Cu) return;
    uint32_t tm = psp_l32(cb + 0x9D0), en = sp_energy(cb);
    if (guest_ptr(tm)) psp_s32(tm + 0x2D8, en >= SP_COST ? en - SP_COST : 0);
    sp_st[k] = false; sp_lock[k] = true; sp_cpu[k] = 0;
    if (sp_logs < 40) { sp_logs++; printf("percepcion: lado %u %s una rafaga (energia %u -> %u)\n", k, dir == 0x08921BACu ? "absorbe" : "devuelve", en, sp_energy(cb)); }
}
