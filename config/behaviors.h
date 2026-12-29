#define QUICK_TT 220

// settings ported from QMK
#define QMK_TT 145
#define QMK_SFT_TT 105

// ported from urob's ZMK config
#define TT_UROB 280
#define QTT_UROB 175
#define REQ_P_IDLE_UROB 150

// others
/* originally 100 and then up to 110. But this is a tap-preferred behavior.
So, when both the lower-cased `j` and the other letter register, it's probably because the tap term hasn't elapsed.
Dialing it down a bit more to see if reducing the tap term gets us where we want to be.
*/
#define TT_HRM_SHIFT 95 // 85
#define TT_FAST_THUMB 145

/ {
    behaviors {
        #ifndef STM
        skq: sticky_key_quick_release {
          compatible = "zmk,behavior-sticky-key";
          #binding-cells = <1>;
          bindings = <&kp>;
          release-after-ms = <1000>;
          quick-release;
        };
        #endif
        /* TAP HOLDS BEGIN */
       // in use
        lt: layer_tap { // this overrides the built-in layer-tap configuration https://zmk.dev/docs/keymaps/behaviors/hold-tap#custom-hold-tap-examples
            compatible = "zmk,behavior-hold-tap";
            #binding-cells = <2>;
            flavor = "balanced";
            tapping-term-ms = <TT_UROB>;
            quick-tap-ms = <QTT_UROB>;
            bindings = <&mo>, <&kp>;
        };
        ltf: layer_tap_fast_tt {
            compatible = "zmk,behavior-hold-tap";
            #binding-cells = <2>;
            flavor = "balanced";
            tapping-term-ms = <TT_FAST_THUMB>;
            quick-tap-ms = <QTT_UROB>;
            bindings = <&mo>, <&kp>;
        };
        htl: hold_tap_left_hand {
            compatible = "zmk,behavior-hold-tap";
            #binding-cells = <2>;
            flavor = "balanced";
            tapping-term-ms = <TT_UROB>;
            quick-tap-ms = <QTT_UROB>;
            bindings = <&kp>, <&kp>;
            hold-trigger-key-positions = <KEYS_R THUMBS>;
        };
        htr: hold_tap_right_hand {
            compatible = "zmk,behavior-hold-tap";
            #binding-cells = <2>;
            flavor = "balanced";
            tapping-term-ms = <TT_UROB>;
            quick-tap-ms = <QTT_UROB>;
            bindings = <&kp>, <&kp>;
            hold-trigger-key-positions = <KEYS_L THUMBS>;
        };
        hrml: home_row_mods_left_hand { // based on urob's settings
            compatible = "zmk,behavior-hold-tap";
            #binding-cells = <2>;
            flavor = "balanced";
            tapping-term-ms = <TT_UROB>;
            quick-tap-ms = <QTT_UROB>;
            bindings = <&kp>, <&kp>;
            hold-trigger-key-positions = <KEYS_R THUMBS>;
            hold-trigger-on-release; // recommended for use with HRM https://zmk.dev/docs/keymaps/behaviors/hold-tap#positional-hold-tap-and-hold-trigger-key-positions
        };
        shift_hrml: shift_home_row_mod_left_hand { // based on urob's settings
            compatible = "zmk,behavior-hold-tap";
            #binding-cells = <2>;
            flavor = "tap-preferred";
            tapping-term-ms = <TT_HRM_SHIFT>;
            quick-tap-ms = <QTT_UROB>;
            bindings = <&kp>, <&kp>;
            hold-trigger-key-positions = <KEYS_R THUMBS>;
            hold-trigger-on-release; // recommended for use with HRM https://zmk.dev/docs/keymaps/behaviors/hold-tap#positional-hold-tap-and-hold-trigger-key-positions
        };
        gui_hrml: gui_home_row_mod_left_hand { // based on urob's settings
            compatible = "zmk,behavior-hold-tap";
            #binding-cells = <2>;
            flavor = "balanced";
            tapping-term-ms = <TT_UROB>;
            quick-tap-ms = <QTT_UROB>;
            bindings = <&kp>, <&kp>;
            hold-trigger-key-positions = <GUI_KEYS_R THUMBS>;
            hold-trigger-on-release; // recommended for use with HRM https://zmk.dev/docs/keymaps/behaviors/hold-tap#positional-hold-tap-and-hold-trigger-key-positions
        };
        hrmr: home_row_mods_right_hand { // based on urob's settings
            compatible = "zmk,behavior-hold-tap";
            #binding-cells = <2>;
            flavor = "balanced";
            tapping-term-ms = <TT_UROB>;
            quick-tap-ms = <QTT_UROB>;
            bindings = <&kp>, <&kp>;
            hold-trigger-key-positions = <KEYS_L THUMBS>;
            hold-trigger-on-release; // recommended for use with HRM https://zmk.dev/docs/keymaps/behaviors/hold-tap#positional-hold-tap-and-hold-trigger-key-positions
        };
        shift_hrmr: shift_home_row_mod_right_hand { // based on urob's settings
            compatible = "zmk,behavior-hold-tap";
            #binding-cells = <2>;
            flavor = "tap-preferred";
            tapping-term-ms = <TT_HRM_SHIFT>;
            quick-tap-ms = <QTT_UROB>;
            bindings = <&kp>, <&kp>;
            hold-trigger-key-positions = <KEYS_L THUMBS>;
            hold-trigger-on-release; // recommended for use with HRM https://zmk.dev/docs/keymaps/behaviors/hold-tap#positional-hold-tap-and-hold-trigger-key-positions
        };
        /* TAP HOLDS END */

        /* MOD-MORPHS BEGIN */
        /*
          TODO update this allow for Ctrl+Alt+Z to send Ctrl+Z as I did with QMK. This will help with suspending Claude Code with Ctrl+Z
          https://v0-3-branch.zmk.dev/docs/keymaps/behaviors/mod-morph#trigger-conditions-with-multiple-modifiers

          At the same time, clean up any mod-morphs that are not being used or have unnecessary comments.

          TODO Take a look at these ones that don't work:  cma_lbkt: comma_to_left_bracket
            If I can't get it working, take it to the ZMK server
            How do the ones on the NUM layer work?  I don't see any mods on them.
        */

        /*
        COPY-PASTE FROM THE ZMK DOCS
        moved from A to E to avoid homerow mods
        */
        morph_FG: morph_FG {
            // instead of sending `g`, `G` when Shift and Ctrl are held
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp F>, <&kp G>;
            mods = <(MOD_LCTL|MOD_RCTL)>;
        };
        morph_EFG: morph_EFG {
            // sends `e` unmodified and `f` with shift
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp E>, <&morph_FG>;
            mods = <(MOD_LSFT|MOD_RSFT)>;
        };
        // COPY-PASTE END

        // troubleshooting begin
        cma_lbkt: cma_lbkt {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp LPAR>, <&kp LBKT>;
//             mods = <(MOD_LALT|MOD_RALT|MOD_LGUI|MOD_RGUI|MOD_LSFT|MOD_RSFT)>;
            mods = <(MOD_LALT|MOD_RALT|MOD_LGUI|MOD_RGUI)>;
        };
        cma_lprn: cma_lprn { // this one goes in the keymap
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp COMMA>, <&cma_lbkt>;
//             mods = <(MOD_LCTL)>;
            mods = <(MOD_LSFT|MOD_RSFT)>;
        };
        dot_rbkt: dot_rbkt {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp RPAR>, <&kp RBKT>;
//             mods = <(MOD_LALT|MOD_RALT|MOD_LGUI|MOD_RGUI|MOD_LSFT|MOD_RSFT)>;
            mods = <(MOD_LALT|MOD_RALT|MOD_LGUI|MOD_RGUI)>;
        };
        dot_rprn: dot_rprn { // this one goes in the keymap
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp DOT>, <&dot_rbkt>;
//             mods = <(MOD_LCTL)>;
            mods = <(MOD_LSFT|MOD_RSFT)>;
        };
        // troubleshooting end

        z_esc: z_to_esc {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <Z_HYPR>, <&kp ESC>;
            mods = <(MOD_RCTL)>;
        };
        sls_ent: slash_to_enter {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <SLS_HYPR>, <&kp RETURN>;
            mods = <(MOD_LCTL)>;
        };
        lbkt_par: left_bracket_to_paren {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp LBKT>, <&kp B>;
            mods = <(MOD_LCTL|MOD_RCTL)>;
        };
        rbkt_par: right_bracket_to_paren {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp RBKT>, <&kp RPAR>;
            mods = <(MOD_LCTL|MOD_RCTL)>;
        };
        qot_smi: quote_to_semicolon {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&hrmr RCTRL SQT>, <&kp SEMI>;
            mods = <(MOD_LCTL|MOD_RCTL)>;
        };

        /** NUMPAD MORPHS BEGIN **/
        grv_slsh: grave_to_slash {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp GRAVE>, <&kp FSLH>;
            mods = <(MOD_LCTL)>;
        };
        mins_space: minus_to_space {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp MINUS>, <&kp SPACE>;
            mods = <(MOD_LCTL)>;
        };
        semi_quot: semicolon_to_quote {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp SEMI>, <&kp SQT>;
            mods = <(MOD_LCTL)>;
        };
        three_dot: three_to_dot {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp N3>, <&kp DOT>;
            mods = <(MOD_LCTL)>;
        };
        two_comma: two_to_comma {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp N2>, <&kp COMMA>;
            mods = <(MOD_LCTL)>;
        };
        zero_space: zero_to_space {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp N0>, <&kp SPACE>;
            mods = <(MOD_LCTL)>;
        };
        bslsh_enter: bslsh_to_enter {
            compatible = "zmk,behavior-mod-morph";
            #binding-cells = <0>;
            bindings = <&kp BSLH>, <&kp RETURN>;
            mods = <(MOD_LCTL)>;
        };
        /** NUMPAD MORPHS END **/
        /* MOD-MORPHS END */

        leader: leader {
            compatible = "zmk,behavior-leader-key";
            #binding-cells = <0>;

            // vim
            vim_write_ls       { sequence = <V W>; bindings = <&vim_w>; };
            vim_write_quit_ls  { sequence = <V Q>; bindings = <&vim_wq>; };
            vim_yank           { sequence = <V C>; bindings = <&vim_y>; };

            // parens
            parens_ls               { sequence = <P A>; bindings = <&pair LPAR RPAR>; };
            parens_ins_ls           { sequence = <P I>; bindings = <&pair_insert LPAR RPAR>; };
            /* ZMK 0.4 memory savings */
            parens_semi_ls          { sequence = <P S A>; bindings = <&pair_w_semi LPAR RPAR>; };
            parens_semi_ins_ls      { sequence = <P S I>; bindings = <&pair_insert_w_semi LPAR RPAR>; };
            /**/

            // brackets
            bracket_ls              { sequence = <B A>; bindings = <&pair LBKT RBKT>; };
            bracket_ins_ls          { sequence = <B I>; bindings = <&pair_insert LBKT RBKT>; };
            /* ZMK 0.4 memory savings */
            bracket_semi_ls         { sequence = <B S A>; bindings = <&pair_w_semi LBKT RBKT>; };
            bracket_semi_ins_ls     { sequence = <B S I>; bindings = <&pair_insert_w_semi LBKT RBKT>; };
            /**/

            // curly braces
            curly_brace_ls          { sequence = <C A>; bindings = <&pair LBRC RBRC>; };
            curly_brace_ins_ls      { sequence = <C I>; bindings = <&pair_insert LBRC RBRC>; };
            /* ZMK 0.4 memory savings */
            curly_brace_semi_ls     { sequence = <C S A>; bindings = <&pair_w_semi LBRC RBRC>; };
            curly_brace_semi_ins_ls { sequence = <C S I>; bindings = <&pair_insert_w_semi LBRC RBRC>; };
            /**/

            // back-tick/grave
            grave_ins_ls            { sequence = <G I>; bindings = <&pair_insert GRAVE GRAVE>; };
            code_fence_ls           { sequence = <C F>; bindings = <&code_fence>; };

            // quotes
            quote_ins_ls            { sequence = <Q I>;   bindings = <&pair_insert SQT SQT>; };
            dquote_ins_ls           { sequence = <D I>; bindings = <&pair_insert DQT DQT>; };

            // HTML tags
            /* ZMK 0.4 memory savings */
            tag_open_in_ls          { sequence = <T O>; bindings = <&tag_open_insert>; };
            tag_close_in_ls         { sequence = <T C>; bindings = <&tag_close_insert>; };
            tag_void_in_ls          { sequence = <T V>; bindings = <&tag_void_insert>; };
            /**/

            // others
            /* ZMK 0.4 memory savings */
            updir_ls                { sequence = <U D>; bindings = <&up_dir>; };
            /**/
            js_log_ls               { sequence = <L O G>; bindings = <&js_log>; };
            js_af_ls                { sequence = <A F>; bindings = <&js_arr_fun>; };
            caps_lock_ls            { sequence = <C L>; bindings = <&macos_caps>; };
            new_browser_window_ls   { sequence = <N>; bindings = <&new_browser_window>; };
        };

        combos {
            compatible = "zmk,combos";
            /*
            #ifndef STM
           combo_sticky_shift {
               timeout-ms = <50>;
               key-positions = <STICKY_SHIFT_COMBO_POS>;
               bindings = <&skq  LSHIFT>;
               layers = <0>;
           };
            #endif
            */
            combo_fun_layer {
                timeout-ms = <50>;
                key-positions = <FUN_LAYER_COMBO_POS>;
                bindings = <&mo 4>;
                layers = <0>;
            };
            combo_sym_layer {
                timeout-ms = <50>;
                key-positions = <MED_LAYER_COMBO_POS>;
                bindings = <&mo 1>;
                layers = <0>;
            };
        };
    };

    macros {
        up_dir: up_dir {
            #binding-cells = <0>;
            compatible = "zmk,behavior-macro";
            bindings = <&kp DOT &kp DOT &kp FSLH>;
        };
        code_fence: code_fence {
            #binding-cells = <0>;
            compatible = "zmk,behavior-macro";
            bindings = <&kp GRAVE &kp GRAVE &kp GRAVE &kp RETURN &kp RETURN &kp GRAVE &kp GRAVE &kp GRAVE &kp UP &kp UP>; // TODO UP UP or UP LEFT?
        };
        vim_w: vim_write {
            compatible = "zmk,behavior-macro";
            #binding-cells = <0>;
            bindings = <&kp ESC &kp COLON &kp W &kp ENTER>;
        };
        vim_wq: vim_write_and_quit {
            compatible = "zmk,behavior-macro";
            #binding-cells = <0>;
            bindings = <&kp ESC &kp COLON &kp W &kp Q &kp ENTER>;
        };
        vim_y: vim_yank {
            compatible = "zmk,behavior-macro";
            #binding-cells = <0>;
            bindings = <&kp DQT &kp KP_PLUS &kp Y>;
        };
        pair: pair {
            compatible = "zmk,behavior-macro-two-param";
            #binding-cells = <2>;
            bindings = <&macro_param_1to1>,
                       <&kp MACRO_PLACEHOLDER>,
                       <&macro_param_2to1>,
                       <&kp MACRO_PLACEHOLDER>;
        };
        pair_insert: pair_insert {
            compatible = "zmk,behavior-macro-two-param";
            #binding-cells = <2>;
            bindings = <&macro_param_1to1>,
                       <&kp MACRO_PLACEHOLDER>,
                       <&macro_param_2to1>,
                       <&kp MACRO_PLACEHOLDER>,
                       <&kp LEFT>;
        };
        /* ZMK 0.4 memory savings */
        pair_w_semi: pair_w_semi {
            compatible = "zmk,behavior-macro-two-param";
            #binding-cells = <2>;
            bindings = <&macro_param_1to1>,
                       <&kp MACRO_PLACEHOLDER>,
                       <&macro_param_2to1>,
                       <&kp MACRO_PLACEHOLDER>,
                       <&kp SEMI>;
        };
        pair_insert_w_semi: pair_insert_w_semi {
            compatible = "zmk,behavior-macro-two-param";
            #binding-cells = <2>;
            bindings = <&macro_param_1to1>,
                       <&kp MACRO_PLACEHOLDER>,
                       <&macro_param_2to1>,
                       <&kp MACRO_PLACEHOLDER>,
                       <&kp SEMI>,
                       <&kp LEFT>,
                       <&kp LEFT>;
        };
        /**/
        js_log: javascript_console_log {
            compatible = "zmk,behavior-macro";
            #binding-cells = <0>;
            bindings = < &kp C &kp O &kp N &kp S &kp O &kp L &kp E &kp DOT
                         &kp L &kp O &kp G &kp LPAR &kp SQT &kp SQT &kp RPAR &kp SEMI
                         &kp LEFT &kp LEFT &kp LEFT>;
        };
        js_arr_fun: javascript_arrow_function {
            compatible = "zmk,behavior-macro";
            #binding-cells = <0>;
            bindings = <&kp EQUAL &kp GT &kp SPC &kp LBRC  &kp RBRC
                        &kp LEFT>;
        };
        /* ZMK 0.4 memory savings */
        tag_open_insert:  html_tag_open_insert {
            compatible = "zmk,behavior-macro";
            #binding-cells = <0>;
            bindings = <&kp LT &kp GT &kp LEFT>;
        };
        tag_close_insert: html_tag_close_insert {
            compatible = "zmk,behavior-macro";
            #binding-cells = <0>;
            bindings = <&kp LT &kp FSLH &kp GT &kp LEFT>;
        };
        tag_void_insert: html_tag_void_insert {
            compatible = "zmk,behavior-macro";
            #binding-cells = <0>;
            bindings = <&kp LT &kp SPACE &kp FSLH &kp GT &kp LEFT &kp LEFT &kp LEFT>;
        };
        /**/
        new_browser_window: new_browser_window {
            compatible = "zmk,behavior-macro";
            #binding-cells = <0>;
            wait-ms = <400>;
            bindings = <&kp LG(N)>,
                       <&macro_wait_time 40>,
                       <&kp LG(T) &kp LG(LBRC) &kp LG(W)>;
        };
        macos_caps: macos_caps_lock {
            compatible = "zmk,behavior-macro";
            #binding-cells = <0>;
            tap-ms = <200>; // macOS requires that capslock be held briefly in order to activate
            bindings = <&kp CAPS>;
        };
    };
};
