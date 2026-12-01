#pragma once
// Supports tab of the mod creator: extra characters written as Packfile/Extra_Characters/0x<id>_<name> (folder or pak), the id the
// blast param calls (BT3 ids 0x100..0x12B, new ones from 0x12C); the disc serves them by id
enum { IDU_NEW = 3600, IDU_DEL, IDU_LIST, IDU_ID_L, IDU_ID, IDU_NAME_L, IDU_NAME, IDU_FILES, IDU_INFO, IDU_SUM, IDU_LAST };
struct SpItem { int id = 0; std::string name, src; bool pak = false; };
static std::vector<SpItem> sp_items;
static std::vector<int> sp_slots;   // ids of the ID list, in order
static std::map<int, std::string> sp_callers, sp_others;   // id -> characters of the installed mods that call it; id -> another mod's support
static int sp_cur = -1;
static bool sp_filling = false, sp_scanned = false;
static const int SP_BT3_FIRST = 0x100, SP_BT3_END = 0x12C;

static const wchar_t* sp_game_name(int id) {
    switch (id) {
        case 0x100: return L"Gold dragon"; case 0x103: return L"Ghost Gotenks"; case 0x104: return L"Ghost Buu"; case 0x107: return L"Rock 1";
        case 0x108: return L"Rock 2"; case 0x109: return L"Trunk"; case 0x10B: return L"Goku"; case 0x110: return L"Android 16";
        case 0x111: return L"Big hand"; case 0x112: return L"Chocolate"; case 0x119: return L"Cell 1"; case 0x11A: return L"Cell 2"; case 0x11C: return L"Cell 3";
    }
    return nullptr;
}
static std::wstring sp_hex(int id) { wchar_t b[16]; swprintf(b, 16, L"0x%X", id); return b; }
static std::wstring sp_label(int id) {
    std::wstring t = sp_hex(id) + L"  ";
    const wchar_t* g = sp_game_name(id);
    auto c = sp_callers.find(id);
    if (g) t += std::wstring(g) + L" (game)";
    if (c != sp_callers.end()) t += (g ? L", called by " : L"Called by ") + mw_w(c->second);
    if (!g && c == sp_callers.end()) t += id < SP_BT3_END ? L"BT3" : L"New";
    return t;
}
static std::string sp_clean(const std::string& s) {
    std::string o;
    for (char ch : s) { unsigned char u = (unsigned char)ch; o += isalnum(u) || ch == '-' ? ch : '_'; }
    while (!o.empty() && o.back() == '_') o.pop_back();
    size_t i = 0; while (i < o.size() && o[i] == '_') i++;
    return o.substr(i);
}
// characters of the installed mods whose blast param calls an extra character id (color_1, one or two folder levels)
static void sp_scan() {
    sp_scanned = true;
    sp_callers.clear(); sp_others.clear();
    std::error_code ec;
    auto blast = [&](const std::filesystem::path& ch, const std::string& who) {
        std::vector<uint8_t> d;
        if (!cm_read((ch / "color_1" / "1_p" / "023_blast_param.dat").u8string(), d) || d.size() < 0x214) return false;
        for (int t = 0; t < 6; t++) {
            int k = (int)(int16_t)(d[0x208 + 2 * t] | d[0x209 + 2 * t] << 8);
            if (k < 0x100) continue;
            std::string& s = sp_callers[k];
            if ((", " + s + ",").find(", " + who + ",") == std::string::npos) s += (s.empty() ? "" : ", ") + who;
        }
        return true;
    };
    for (auto& m : std::filesystem::directory_iterator(std::filesystem::u8path(mods_root_global), ec)) {
        if (!m.is_directory(ec)) continue;
        std::string mod = m.path().filename().u8string();
        for (auto& c : std::filesystem::directory_iterator(m.path() / "Packfile" / "Characters", ec)) {
            if (!c.is_directory(ec)) continue;
            std::string who = c.path().filename().u8string();
            for (auto& ch : who) if (ch == '_') ch = ' ';
            if (blast(c.path(), who)) continue;
            for (auto& f : std::filesystem::directory_iterator(c.path(), ec)) if (f.is_directory(ec)) blast(f.path(), who);
        }
        if (mod == re_mod_src) continue;
        for (auto& e : std::filesystem::directory_iterator(m.path() / "Packfile" / "Extra_Characters", ec)) {
            std::string n = e.path().filename().u8string();
            int id = 0;
            if (n.size() > 2 && n[0] == '0' && (n[1] == 'x' || n[1] == 'X') && sscanf(n.c_str() + 2, "%x", &id) == 1 && id >= 0x100) sp_others[id] = mod;
        }
    }
}
static int sp_new_id() {
    std::set<int> used;
    for (auto& s : sp_items) used.insert(s.id);
    for (auto& o : sp_others) used.insert(o.first);
    int id = SP_BT3_END;
    while (used.count(id)) id++;
    return id;
}
static void sp_fill_ids() {
    HWND cb = GetDlgItem(cm, IDU_ID);
    SendMessageW(cb, CB_RESETCONTENT, 0, 0);
    sp_slots.clear();
    std::set<int> ids;
    for (int id = SP_BT3_FIRST; id < SP_BT3_END; id++) ids.insert(id);
    for (auto& s : sp_items) ids.insert(s.id);
    for (int id : ids) { sp_slots.push_back(id); SendMessageW(cb, CB_ADDSTRING, 0, (LPARAM)sp_label(id).c_str()); }
    int nw = sp_new_id();
    sp_slots.push_back(-nw);
    SendMessageW(cb, CB_ADDSTRING, 0, (LPARAM)(L"New id (" + sp_hex(nw) + L")").c_str());
}
static void sp_show(int id, bool on) { if (HWND c = GetDlgItem(cm, id)) ShowWindow(c, on && cm_tab == 3 ? SW_SHOW : SW_HIDE); }
static void sp_rebuild() {
    sp_filling = true;
    HWND lb = GetDlgItem(cm, IDU_LIST);
    SendMessageW(lb, LB_RESETCONTENT, 0, 0);
    for (auto& s : sp_items) SendMessageW(lb, LB_ADDSTRING, 0, (LPARAM)(sp_hex(s.id) + L"   " + mw_w(s.name) + (s.src.empty() ? L"   (no files)" : L"")).c_str());
    if (sp_cur >= (int)sp_items.size()) sp_cur = (int)sp_items.size() - 1;
    SendMessageW(lb, LB_SETCURSEL, sp_cur, 0);
    bool on = sp_cur >= 0;
    for (int id = IDU_ID_L; id <= IDU_INFO; id++) sp_show(id, on);
    sp_show(IDU_DEL, on);
    EnableWindow(GetDlgItem(cm, IDU_DEL), on);
    sp_fill_ids();
    if (on) {
        const SpItem& s = sp_items[sp_cur];
        for (size_t i = 0; i < sp_slots.size(); i++) if (sp_slots[i] == s.id) SendMessageW(GetDlgItem(cm, IDU_ID), CB_SETCURSEL, i, 0);
        SetWindowTextW(GetDlgItem(cm, IDU_NAME), mw_w(s.name).c_str());
        std::wstring info = s.src.empty() ? L"Files: none yet. Click Files or drop a folder or .pak" : L"Files: " + mw_w(s.src);
        auto o = sp_others.find(s.id);
        if (o != sp_others.end()) info += L"\r\nThe mod " + mw_w(o->second) + L" also has this id: the one with higher priority wins";
        SetWindowTextW(GetDlgItem(cm, IDU_INFO), info.c_str());
    }
    SetWindowTextW(GetDlgItem(cm, IDU_SUM), sp_items.empty() ? L"No supports in this mod" : (std::to_wstring(sp_items.size()) + (sp_items.size() == 1 ? L" support" : L" supports")).c_str());
    sp_filling = false;
    InvalidateRect(cm, nullptr, TRUE);
}
static std::string sp_base_name(const std::string& p, bool pak) {
    std::string n = std::filesystem::u8path(p).filename().u8string();
    if (pak && n.size() > 4) n.resize(n.size() - 4);
    if (n.size() > 2 && n[0] == '0' && (n[1] == 'x' || n[1] == 'X')) { size_t u = n.find('_'); n = u == std::string::npos ? "" : n.substr(u + 1); }
    size_t i = 0; while (i < n.size() && isdigit((unsigned char)n[i])) i++;
    if (i && i < n.size() && n[i] == '_') n = n.substr(i + 1);
    if (!n.compare(0, 8, "ex_char_")) n = n.substr(8);
    return sp_clean(n);
}
static bool sp_set_files(const std::string& p) {
    std::error_code ec;
    bool dir = std::filesystem::is_directory(std::filesystem::u8path(p), ec);
    std::string low = p; for (auto& ch : low) ch = (char)tolower((unsigned char)ch);
    bool pak = !dir && low.size() > 4 && !low.compare(low.size() - 4, 4, ".pak");
    if (!dir && !pak) { cm_notify(L"A support is a TTT extra character folder or a .pak"); return false; }
    if (sp_cur < 0) { SpItem s; s.id = sp_new_id(); for (int id = SP_BT3_FIRST; id < SP_BT3_END; id++) { bool used = false; for (auto& x : sp_items) used |= x.id == id; if (!used && sp_callers.count(id)) { s.id = id; break; } } sp_items.push_back(s); sp_cur = (int)sp_items.size() - 1; }
    SpItem& s = sp_items[sp_cur];
    s.src = p; s.pak = pak;
    if (s.name.empty()) s.name = sp_base_name(p, pak);
    if (s.name.empty()) s.name = "support";
    cm_notify(L"");
    return true;
}
static void sp_drop_files(HDROP hd) {
    UINT n = DragQueryFileW(hd, 0xFFFFFFFF, nullptr, 0);
    for (UINT i = 0; i < n; i++) {
        wchar_t f[4096];
        if (!DragQueryFileW(hd, i, f, 4096)) continue;
        if (i) sp_cur = -1;   // several dropped at once: one new support each
        sp_set_files(mw_u8(f));
    }
    sp_rebuild();
}
static void sp_command(int id, int code) {
    if (sp_filling) return;
    if (id == IDU_NEW) {
        if (!sp_scanned) sp_scan();
        SpItem s; s.id = sp_new_id();
        for (int k = SP_BT3_FIRST; k < SP_BT3_END; k++) { bool used = false; for (auto& x : sp_items) used |= x.id == k; if (!used && sp_callers.count(k) && !sp_game_name(k)) { s.id = k; break; } }
        sp_items.push_back(s); sp_cur = (int)sp_items.size() - 1;
        sp_rebuild();
        return;
    }
    if (id == IDU_DEL && sp_cur >= 0) { sp_items.erase(sp_items.begin() + sp_cur); if (sp_cur >= (int)sp_items.size()) sp_cur--; sp_rebuild(); return; }
    if (id == IDU_LIST && code == LBN_SELCHANGE) { sp_cur = (int)SendMessageW(GetDlgItem(cm, IDU_LIST), LB_GETCURSEL, 0, 0); sp_rebuild(); return; }
    if (sp_cur < 0) return;
    SpItem& s = sp_items[sp_cur];
    if (id == IDU_ID && code == CBN_SELCHANGE) {
        int k = (int)SendMessageW(GetDlgItem(cm, IDU_ID), CB_GETCURSEL, 0, 0);
        if (k < 0 || k >= (int)sp_slots.size()) return;
        int v = sp_slots[k] < 0 ? -sp_slots[k] : sp_slots[k];
        for (size_t i = 0; i < sp_items.size(); i++) if ((int)i != sp_cur && sp_items[i].id == v) { cm_notify(L"This mod already has a support with the id " + sp_hex(v)); sp_rebuild(); return; }
        s.id = v;
        sp_rebuild();
        return;
    }
    if (id == IDU_NAME && code == EN_CHANGE) {
        wchar_t t[128] = L""; GetWindowTextW(GetDlgItem(cm, IDU_NAME), t, 128);
        s.name = mw_u8(t);
        sp_filling = true;
        SendMessageW(GetDlgItem(cm, IDU_LIST), LB_DELETESTRING, sp_cur, 0);
        SendMessageW(GetDlgItem(cm, IDU_LIST), LB_INSERTSTRING, sp_cur, (LPARAM)(sp_hex(s.id) + L"   " + mw_w(s.name) + (s.src.empty() ? L"   (no files)" : L"")).c_str());
        SendMessageW(GetDlgItem(cm, IDU_LIST), LB_SETCURSEL, sp_cur, 0);
        sp_filling = false;
        InvalidateRect(cm, nullptr, TRUE);
        return;
    }
    if (id == IDU_FILES) {
        int k = re_menu_pick({L"Folder...", L".pak file..."});
        std::string p;
        if (k == 0) p = re_open_folder(L"Extra character folder");
        if (k == 1) { auto f = re_open_files(L"Extra character pak", L"Pak (*.pak)\0*.pak\0", false); if (!f.empty()) p = f[0]; }
        if (!p.empty() && sp_set_files(p)) sp_rebuild();
    }
}
static void sp_controls() {   // called by the mod creator while it builds page 3 (absolute positions)
    theme_primary.insert(cm_ctl(L"BUTTON", L"+ New support", BS_OWNERDRAW | WS_TABSTOP, 184, 16, 140, 30, IDU_NEW, theme_f_bold));
    cm_ctl(L"BUTTON", L"Remove", BS_OWNERDRAW | WS_TABSTOP, 330, 16, 96, 30, IDU_DEL);
    HWND lb = cm_ctl(L"LISTBOX", L"", LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | WS_VSCROLL | WS_TABSTOP, 188, 68, 604, 584, IDU_LIST);
    theme_control(lb);
    cm_ctl(L"STATIC", L"ID", 0, 884, 120, 80, 18, IDU_ID_L);
    theme_control(cm_ctl(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL, 960, 116, 304, 400, IDU_ID), L"DarkMode_CFD");
    cm_ctl(L"STATIC", L"Name", 0, 884, 156, 80, 18, IDU_NAME_L);
    cm_ctl(L"EDIT", L"", ES_AUTOHSCROLL | WS_TABSTOP, 964, 152, 296, 24, IDU_NAME);
    cm_ctl(L"BUTTON", L"Files", BS_OWNERDRAW | WS_TABSTOP, 960, 190, 120, 28, IDU_FILES);
    cm_ctl(L"STATIC", L"", 0, 884, 232, 380, 96, IDU_INFO);
    cm_ctl(L"STATIC", L"", SS_ENDELLIPSIS, 184, 662, 612, 18, IDU_SUM);
}
static void sp_reset() { sp_items.clear(); sp_cur = -1; sp_scanned = false; }
static bool sp_has_content() { return !sp_items.empty(); }
static bool sp_validate(std::wstring& err) {
    std::set<int> seen;
    for (size_t i = 0; i < sp_items.size(); i++) {
        const SpItem& s = sp_items[i];
        if (s.src.empty()) { sp_cur = (int)i; err = L"Choose the files of the support " + sp_hex(s.id); return false; }
        if (!seen.insert(s.id).second) { sp_cur = (int)i; err = L"Two supports use the id " + sp_hex(s.id); return false; }
    }
    return true;
}
static bool sp_export(const ReAdd& add, int& files, std::wstring& err) {
    for (auto& s : sp_items) {
        char b[16]; snprintf(b, sizeof b, "0x%X_", s.id);
        std::string nm = sp_clean(s.name), dst = "Packfile/Extra_Characters/" + std::string(b) + (nm.empty() ? "support" : nm);
        bool ok = s.pak ? re_add_file(add, dst + ".pak", s.src, files) : re_add_dir(add, dst, s.src, files);
        if (!ok) { err = L"Cannot read the files of the support " + sp_hex(s.id); return false; }
    }
    return true;
}
// an installed mod's supports: its Extra_Characters entries named 0x<id>_...; the rest stays in the contents
static std::vector<std::string> sp_load_mod(const std::string& root, const std::string& mod) {
    sp_reset();
    std::vector<std::string> taken;
    std::error_code ec;
    for (auto& e : std::filesystem::directory_iterator(std::filesystem::u8path(root + "/" + mod + "/Packfile/Extra_Characters"), ec)) {
        std::string n = e.path().filename().u8string(), low = n;
        for (auto& ch : low) ch = (char)tolower((unsigned char)ch);
        int id = 0;
        bool dir = e.is_directory(ec), pak = !dir && low.size() > 4 && !low.compare(low.size() - 4, 4, ".pak");
        if (low.size() < 3 || low.compare(0, 2, "0x") || sscanf(low.c_str() + 2, "%x", &id) != 1 || id < 0x100 || (!dir && !pak)) continue;
        SpItem s; s.id = id; s.src = e.path().u8string(); s.pak = pak; s.name = sp_base_name(s.src, pak);
        sp_items.push_back(s);
        taken.push_back("Extra_Characters/" + n);
    }
    std::sort(sp_items.begin(), sp_items.end(), [](const SpItem& a, const SpItem& b) { return a.id < b.id; });
    sp_cur = sp_items.empty() ? -1 : 0;
    return taken;
}
static void sp_paint(HDC dc) {
    SetBkMode(dc, TRANSPARENT);
    theme_frame_e(dc, 183, 63, 614, 594);
    RECT t = {E(884), E(54), E(1264), E(76)}, u = {E(884), E(74), E(1264), E(94)};
    if (sp_cur < 0) { rv_text(dc, sp_items.empty() ? L"Add a support: + New support, or drop folders or .pak files" : L"Select a support", t, THEME_TEXT2, theme_f_normal); }
    else {
        const SpItem& s = sp_items[sp_cur];
        rv_text(dc, sp_hex(s.id) + L"  " + mw_w(s.name), t, THEME_TEXT, theme_f_bold);
        const wchar_t* g = sp_game_name(s.id);
        rv_text(dc, g ? L"Replaces the game's " + std::wstring(g) : s.id < SP_BT3_END ? std::wstring(L"BT3 id") : std::wstring(L"New id: set it in the blast param of the attack"), u, THEME_TEXT2, theme_f_normal);
    }
    HPEN line = CreatePen(PS_SOLID, 1, THEME_BORDER);
    HGDIOBJ op = SelectObject(dc, line);
    MoveToEx(dc, E(884), E(104), nullptr); LineTo(dc, E(1264), E(104));
    SelectObject(dc, op); DeleteObject(line);
}
