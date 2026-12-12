# 可复现结构审计进度

> 此文件由 `python3 tools/audit_structure.py --markdown-output DECOMP_PROGRESS.md` 生成。
> `--output` 只写 JSON，且会拒绝 Markdown 路径，避免误覆盖本报告。
> US 统计参照：Git `731ad5bfd6e6f265508d0efcca0ba42f9dcf5881`；仅使用该提交的真实文件，不混入工作区或未登记的 US 编译产物。
> US 二进制辅助证据缺失时输出 unavailable/null，而非真实零值；源码归属候选不依赖这些未登记的符号或链接产物。

## 当前快照

- 严格 C：10864/15977 (68.00%，保守可证下界)；naked 汇编地址：4960；strict/naked 交集：0。
- 源码函数体库存：非 naked 10869、naked 4960；地址已绑定 15824、未解析 5；指标证据状态：conservative_verified_lower_bound。
- inline 源码定义：5；对象证实无独立入口 5；其他未解析 0。这些是源码库存单位，不是 ROM 分母。
- 旧名称 fan-out 指标已失效；修正绑定导致计数下降属于测量纠错，不是反编译退步。排除 naked 前自然交集：旧 80、新 0。
- 模块归位：10257/10864 (94.41%)；路径对齐：10109/10864 (93.05%)；US 标准名仍为 funcmap 候选，并非语义复核结论。
- JP 路径独有 C 清单：43；无 US 标准函数 owner 的语义缺口模块：104（两种口径，不沿用旧固定数）；同一源同名多地址未解析定义：0。
- 过渡文件：tail=1、rest=0、mid=0、stub=0、address=0。
- incbin：1140 引用、1138 条唯一路径、原始二进制 78、非原始 1062、缺失资源 0；可见 baserom 范围 1 条/0x3F7C8 字节，未限定范围 0 条。
- 资源采集口径：物理源码引用（含全部源码分支），非默认构建发射量；未解决/条件诊断 0 条。INCGFX 单列 7631 次、6971 个源资产，生成上下文诊断 7631 条，不计入 incbin 分母。
- 资产命名：66 条 graphics/sound 引用中，精确 US 路径 66、唯一 basename 候选 0、歧义 0。
- 地图脚本：468/469 (99.79%) 个首 owner 有 scripts.inc；非 owner scripts.inc：0；结构完整地图：518（直接物理文件满足者 468；合法共享 scripts/events owner 50/11；其中首 owner 469）；map.json 总数：518。
- 地图静态语义复核：recorded；当前证据有效 518/518。仅计显式登记且源码/原生证据仍有效的地图，不代表运行时玩法验证。
- 有效复核证据版本（同一地图仅计一次）：direct_map_v2=7、direct_map_v3=1、direct_map_v4=460、shared_map_v1=50。v4 包含按实际地址核对的类型化脚本、事件入口与共享调用闭包；版本统计不代表玩法完成度。
- 三流地图会合：scripts 流 468、events 流 518、共有 468、地图头 518；事件指针状态 direct=507、shared=11；地图内裸 baserom 范围（脚本/事件/资源）=0/0/0。
- script_data 顶层边界：JP linker 明确 owner 8/US 8；待补 JP owner 0；可见 event_scripts 原始 baserom 范围 0。US 只定义 owner 顺序，JP 范围必须由 JP map/ROM 锚点确认。

## 自然段与文件归属

- 链接脚本具名选择器（包含本地 include）：.text=1454、.rodata=1237、.bss=190；源码采集状态：available。具名形式包含可能合法的平台／编译器特殊段，不能全部计作临时段。
- 实际 JP ELF/map 输入证据：map_ELF_extents_consistent。
- 正长度链接输入段：4079；实际具名输入：.text=1452、.rodata=1388、.bss=190。
- 当前对象内没有具名输入段的对象数：670/854（只观察发射形式，不代表语义归属或高级化完成）。
- 同一当前对象分散在 rodata 中的连续区间示例：`src/graphics.o`=38、`src/strings.o`=30、`src/easy_chat.o`=7、`src/menu_specialized.o`=6、`src/battle_factory_screen.o`=5。这些是待审查布局，不据此自动指定目标文件。
- 真实主题归属与细粒度资源边界完成率：unavailable；本统计不作语义验收。普通段、ROM 字节匹配、C 还原率及归属复核须分别验证。

## 指标定义

| 指标 | 口径 |
| --- | --- |
| 严格 C 转换率 | 默认分支及由明确 Makefile 规则证实的附加编译分支中，非 `naked` C 函数体经 JP ELF 符号与 JP linker 输入对象范围验证 owner 的唯一 funcmap 地址 / funcmap 唯一地址；源码名与显式 `asm`/`__asm__` 链接名分开保留，显式链接名必须有 ELF/object STT_FUNC 证据。同名 static 按 source owner 和地址保留，不建立名称→地址覆盖表。缺证保留 unresolved，因此仅为保守可证下界；没有 ELF 证据时百分比 unavailable，不报 0% 退步。 |
| C 多对象编译 | 同一 C 源码的额外宏编译只接受无条件 Makefile 规则、唯一首 C 输入、字面量整数宏和明确 CPP/CC/AS 配方；每个附加地址仍须通过真实 ET_REL STT_FUNC、输入段、offset/段大小和最终链接 owner 核验。相同定义不按编译次数重复计数；不支持的规则不猜测，不能把所有未选中分支直接并入 C 进度。JSON 保留规则、宏、真实源码 owner、输入对象与 Makefile 哈希；规则或对象晚于 ELF 则不绑定。 |
| 模块归位率 | 已证实 JP owner 的严格 C 地址中，funcmap US 标准名候选在 US 源树有定义的地址 / 严格 C 地址；不代表该候选已逐函数语义复核。 |
| 路径对齐率 | 上述地址中 JP 相对 `src/` 路径也属于 US owner 的地址 / 严格 C 地址。 |
| 过渡文件 | 文件名包含 tail、rest、mid、stub 或地址式片段；分类可重叠。 |
| incbin | 物理源码内 `.incbin`、`INCBIN_U8/U16/U32` 的文件实参引用数，含已证明的直接参数转发模板；宏定义本身不计引用，多文件实参逐个计数，重复路径另算唯一路径。源码分支均可见，条件/作用域/动态或未支持展开显式诊断，不宣称默认构建发射量。INCGFX 的源/生成路径元信息单列，不加入该分母。裸 `.bin/.gba`、asset 根目录外的压缩流及匿名命名压缩资产沿用原 raw 分类；显式 baserom 范围仍另列字节，不是总 ROM 转换率。 |
| 资产命名 | 被引用的 `graphics/`、`sound/` 路径与 US 同名文件比较；仅生成候选，不自动改名。 |
| 地图脚本 owner | `scripts.inc` 与 map-table 实际首 owner 名的交集 / 去重首 owner；共享表只属于首次出现地图。 |
| 地图结构完整 | 同一地图具 `map.json`，且其 scripts/events 为本地图的物理文件与上层 include，或为 map.json 明示、header 精确指向且在 JP `data/` 有真实标签定义的共享 owner；只说明结构已拆分。 |
| 地图静态语义复核 | 只接受 .tmp/agent-work/audit/map_semantic_reviews.json 中显式复核决定；校验地图源码、生成规则、宏/常量、布局资源、共享调用和 JP ELF/map/ROM 区间。缺证或失效不计当前有效数；无登记仍为 not_recorded。只覆盖条目声明的静态字段/控制流范围，不代表运行时玩法或共享系统全生命周期已验证。 |
| 三流地图会合 | 以 `data/event_scripts.s`、`data/map_events.s`（旧树回退 `data/data_b2d_mid26.s`）和 `data/maps.s` 的同图记录连接 scripts、events、地图头/布局/tileset。别名和 baserom 范围均为待办，不构成完成。 |
| script_data 顶层分区 | US linker 提供 8 个对象的目标 owner 顺序；JP linker map 提供实际范围和锚点。只在 JP 起止标签、末尾位置与 ROM 比对均成立时，才允许拆出一个 owner。 |
| JP 路径独有 C 清单 | JP src/**/*.c 路径与 US 的差集；包含零函数的文本/数据包装文件。独立于无 US 标准函数 owner 的语义缺口模块清单。 |
| 无 US 函数 owner 语义缺口清单 | 已证实 JP 地址绑定、非裸汇编、但无 US 标准 C owner 的函数模块；旧 jp_only_c_manifest 字段和 --manifest 保留此兼容口径，不是完整路径独有模块清单。 |

## 复现与输入

```sh
python3 tools/audit_structure.py
python3 tools/audit_structure.py --json --output build/audit-structure.json \
    --manifest build/jp-only-c-manifest.json
python3 tools/audit_structure.py --transition-manifest build/transition-file-manifest.json
python3 tools/audit_structure.py --jp-path-manifest build/jp-exclusive-c-paths.json
python3 tools/audit_structure.py --map-convergence-manifest build/map-convergence-manifest.json
python3 tools/audit_structure.py --script-data-manifest build/script-data-manifest.json
python3 tools/audit_structure.py --markdown-output DECOMP_PROGRESS.md
# 固定 US 提交重放（默认 HEAD 会在 JSON 中记录解析后的完整 commit/tree）
python3 tools/audit_structure.py --us-ref 731ad5bfd6e6f265508d0efcca0ba42f9dcf5881 --markdown-output DECOMP_PROGRESS.md
# 比较另一份 US 工程时显式指定其根目录
python3 tools/audit_structure.py --us-root /path/to/pokeemerald --markdown-output DECOMP_PROGRESS.md
```

源码库存、funcmap 和 incbin 清单不需要构建。函数地址指标读取匹配的 `pokeemerald_jp.elf` 与 `pokeemerald_jp.map`；输入 section 补证还读取对应 JP 对象的 STT_FUNC，libc 宏名称展开读取真实 include 链。JSON 记录这些输入 SHA-256、未解析原因和旧/新绑定诊断；缺失证据不按名字猜测。采样这些生成文件时须持有共享构建锁，避免 make clean 窗口。完整报告仍需要匹配的 `baserom_jp.gba` 来解析地图 owner。US 默认从指定 Git 提交的真实 blob 读取，不读取该目录的移植 WIP 或未跟踪生成物；资产命名候选只比较该提交实际包含的路径，缺少生成输出不等于 JP 命名错误。未登记的 US `.sym/.map` 不混入快照；缺少辅助证据明确标记 unavailable/null。只有显式 `--us-worktree` 才使用未验证的活目录。

涉及源码或链接输入的变更须执行：

```sh
flock /tmp/pokeemerald-jp-build.lock bash -lc 'make clean && make -j16 && make compare'
```

只有末行 `pokeemerald_jp.gba: OK` 才可提交。

## 本阶段的链接清理与临时数据片段

本阶段清除了 ld_script_jp.txt 的 692 条具名赋值，以及其两个 sym include 中的 11 条自赋值／兼容别名；三个文件均无“名字 = 另一个名字”赋值。累计核验并恢复了 145 个代码单元的正常编译链和普通 .text 输出（含本来已有普通 .text、仍完成数据／状态归属复核的单元），已恢复单元不再依赖旧逐函数结束对齐过滤；其余待归位单元的过渡处理仍需后续清理。具名源码选择器仍有 .text 1454、.rodata 1237、.bss 190；这些计数含待核验的平台特殊段，不能直接等同于已确认的临时段数量。
main_menu 已按 JP ROM 顺序移动两处既有函数定义，将 82 个逐函数代码段及一个专用只读段恢复为普通 .text/.rodata，同时去掉 -ffunction-sections 与逐函数结束对齐过滤。代码范围 0x0802F314–0x080324EC，只读数据范围 0x082D2588–0x082D2A58；图形/调色板可编辑来源及依赖生成链保留。三个私有状态归回本文件的 ewram_data/.bss，替代 sym 中的人工预留；真实类型和后继 int 对齐解释空隙，未添加填充字段。所有兼容赋值仍为零。此前已存在的 Task_MainMenuCheckSaveFile 固定寄存器/内联汇编保持原样，其语义还原与匹配依据仍待后续专门处理，不能因布局通过就宣称已清理该问题。SRC 和审计子工作树继续暂停。

battle_controllers 已按 JP ROM 顺序恢复三个此前追加的消息封装函数，68 个宏展开函数体未改变；代码范围为 0x080324EC–0x08034370，普通 .text 长度 7812 字节。五个状态使用与 US 一致的 ewram_data 声明，自然覆盖 0x020229BC–0x02022AC4，类型所需的对齐取代人工 .+=1 补位；删除全部 5 个状态子 section 和 68 个函数子 section，构建使用普通编译配方和头文件依赖扫描。本单元没有独立 .rodata；函数内字面量池与跳表保留在其真实代码跨度内。兼容赋值仍为零，本批新增 C 实现为零。

decompress / digit_obj_util / battle_bg 已按连续 JP 代码顺序一并核验，47 个既有函数的逻辑和原生入口不变，删除三个单元仍在使用的逐函数结束对齐过滤。解压缓冲区恢复为公开的 16 KiB ewram_data，保留 JP 解压包装函数差异；数字对象的指针恢复为私有 ewram_data，三个计数恢复为所属函数内静态 int，替代 4 项 sym 预留，同时由对象自身对齐取代 main_menu 后的显式对齐。16 字节数字图块尺寸表、748 字节战斗背景窗口／环境表均保留 C 表达，合并为普通 .rodata；资源数据的既有外部 owner 和可编辑源未改变。本批删除 3 个 rodata、1 个 RAM 子 section，人工 RAM 预留剩 397 项，兼容赋值仍为零，未新增 C 函数实现。

battle_main / battle_util 已恢复完整的自然输出顺序：代码分别为 0x080365B4–0x0803DCF8、0x0803DCF8–0x08045C3C，只读数据分别为 0x082EBAC8–0x082EC664、0x082EC664–0x082EC694。删除 155 个逐函数、9 个只读数据、118 个 RAM 具名选择器及逐函数结束对齐过滤。109 个 EWRAM 状态和 9 个共享状态的原地址、大小均经 JP ELF/ROM 复核；后者保留编译器真实 COMMON ABI 的 4/16 字节对齐，普通 common_data 对象自然形成 128 字节，解释了 RTC 后原先未识别的 8 字节对齐空隙，未添加填充字段。

本批同时纠正了真实函数边界：0x0803BAB8 的前缀与 0x0803BAE0 的续段合并为完整 3908 字节 HandleTurnActionSelectionState；续段不再计独立函数。恢复 RunTurnActionsFunctions、RunBattleScriptCommands、HandleAction_TryFinish、BattleScriptPop 与 HandleAction_RunBattleScript 的实际标签、归属和调用链，并核对固定 SHA-1 US ROM 与源代码。153 个独立函数体在绑定改名后完全一致，另一个函数仅连接原始裸汇编片段，C 实现总数未增加。funcmap 分母从 15994 改为 15993、裸汇编地址数从 4962 改为 4961，属于边界纠错。US funcmap 的 0x0803FB24 也经唯一原生掩码匹配纠正为 BattleScriptPop；未借此宣称完成全部 US 二进制符号审计。

battle_script_commands 已恢复完整的 JP 源码及自然输出顺序：285 个函数连续覆盖 0x08045C3C–0x08056B38，24 个只读对象连续归入普通 .rodata，范围 0x082EC694–0x082ECE99。删除 285 个逐函数、24 个只读数据具名选择器，取消 -ffunction-sections 和逐函数结束对齐过滤；保留完整的宏作用域、BUGFIX 两种源码分支、命令表、可编辑升级图形资源、Palace 表及 JP 未使用的“ターン”文本。该单元没有自身 RAM 状态；所有外部状态、函数和数据引用不变。285 个函数的真实预处理体完全一致，19 个 ELF 函数尺寸仅剔除原来被误计入的 2 字节自然对齐，实际 ROM 字节和所有分配段头完全不变。没有新增 C 实现。

与固定 US 源码的同文件命名对照中，283/285 个当前 JP 函数名有同名项；atk7C_trymirrormove 和 Cmd_jumpifattackandspecialattackcannotfall 保留既有定义，尚未在本批独立确认其最终语义名。该数字仅表示同文件名字存在性，不作为函数语义完成率。最终约 99% 的 US 链接结构/风格相似度仍是目标，不是当前已经测得的全工程完成率。

紧随 battle_script_commands 的六个连续单元已整体复核：battle_util2、battle_controller_player、battle_gfx_sfx_util、battle_controller_opponent、battle_ai_switch_items、battle_controller_link_opponent，代码连续覆盖 0x08056B38–0x08067658，共 370 个既有函数。保留实际源码顺序，删除六单元逐函数结束对齐过滤；四个临时只读表段恢复普通 .rodata，共 808 字节、13 个原生对象，分别维持各自在 JP ROM 中的独立数据位置，不把 text 顺序强加给 rodata。六个完整预处理单元仅数据段属性不同；实际代码、数据和分配段头逐字节一致，43 个函数尺寸元数据仅去掉误计入的 2 字节自然对齐，未新增 C 实现。

这些单元没有自己的静态 RAM 存储。PlayerHandleHealthBarUpdate 的 gUnknown_203CA3C 经 JP 两处指针/读写语境、US 同函数及现有 battle_dome.h 的 u32 声明确认为 gPlayerPartyLostHP 对应状态；其初始化及实际存储归属在 Battle Dome，仍需随该 owner 的状态区迁移，不能归入 Player 控制器或假称已经清理。七个血条/调色板资源在 JP 和 US 均由 graphics.c 定义，继续保留其可编辑来源和正确的集中归属。Player/Opponent/Link 控制器的 JP 特有命令槽位与原始回调保持原样。

pokemon 的完整代码/数据/RAM 单元已按 JP 原生次序复核：代码 0x08067658–0x0806EFB8；普通 .rodata 为 0x082ED220–0x082FA8CC，共 54,956 字节（54,946 字节既有数据及 10 字节真实内部对齐），516 个只读对象原地址/大小不变。恢复 battle_moves 与 data/pokemon 私有数据头的自然 include 顺序，移除十个私有头和主文件中用于排序的段属性；23 个数据具名选择器合为普通 .rodata，163 个源码函数的预处理体不变，没有把数据重新降为原始字节。

七个已高级化状态恢复普通 EWRAM_DATA 声明，按原顺序自然生成 1,236 字节（含 1 字节内部对齐），范围 0x0202418C–0x02024660；删除七个 .bss.* 选择器及原手工 1 字节洞，保留双方各六只的 Pokemon 队伍数组、Sprite 模板、管理器指针及尺寸断言。移除本单元逐函数结束对齐过滤；四个函数尺寸元数据仅去掉误计入的自然对齐。GetMonData2 是 GetMonData3 裸汇编体导出的真实同入口 ABI 符号，头文件仅有声明并以参数个数选择调用；本批保留原约束，不计新增独立实现。

紧随 Pokemon 的 trig/random/util 三个连续数学与通用工具单元已复核，代码范围 0x0806EFB8–0x0806F4B0，19 个源码函数体完全保持。两张正弦表和 util 的位表、Sprite 模板、尺寸表、CRC 表及 0x800 字节空白图形自然输出到普通 .rodata，移除三个具名数据选择器；三个仅本文件使用的 util 数据恢复与 US 相同的 static 归属。空白图形仍从 graphics/interface/blank.png 通过正常图形工具生成。

random 的四个已类型化状态恢复 US 同类的 EWRAM_DATA / COMMON_DATA：EWRAM 0x02024660–0x02024668（5 字节状态、3 字节真实内部对齐），COMMON 0x03005AE0–0x03005AE8（8 字节）；删除四个 .bss.* 选择器及手工 3 字节洞，既有读写语义、调用次数状态、种子和原地址不变。四个状态及其行为均与固定 US 源码一致，不计作新增 JP 专有语义。移除三单元的逐函数结束对齐过滤；四个尺寸元数据仅剔除真实尾部对齐，不增加任何 C 实现。

daycare / egg_hatch 的连续代码 0x0806F4B0–0x08071D14 已恢复自然数据/状态归属，92 个函数体仅随已验证的真实符号绑定改名，未新增 C 实现。JP 的六条寄养文本物理夹在寄养结构表之间，且调用语境均属于寄养菜单/兼容性；已原样从 strings.c 迁入 daycare.c，保留原有公共语义标签和 JP 换行、EOS。US 仍集中定义这六条文本；此处按 JP 实际连续数据与调用 owner 组织，不以 US 地址反推边界。gDaycareText_LevelSymbol[4] 改用实际 F9 05 的 _("{LV_2}")，保留 FF 后的零字节。八个旧数据选择器合为三个普通对象输入，36 个只读对象的原地址与大小不变。

JP 孵蛋图形资源区为 0x082FC102–0x082FC9A2，起点仅半字对齐；后方结构表从 0x082FC9A4 开始，要求字对齐。合并探针证明同一普通 .rodata 对象要求 4 字节起点，不能覆盖 0x...C102；因此用正式命名的 src/egg_hatch_graphics.c 和私有头提供普通 2 字节对齐资源对象，后接 egg_hatch.o 的普通 4 字节对齐结构对象，保留真实 2 字节间隙。PNG/调色板和普通生成依赖均保留，没有子段排序、对象重排或链接补丁。此证据证明需要独立对齐边界，不宣称已恢复原始历史 C 文件名；新增文件没有函数，不计 C 高级化。

五个 BuildEggMoveset 缓冲区由 JP 50/4/4/10/4 个 u16 的循环/跨度、实际引用和 US 算法类型确认，恢复 EWRAM_DATA 私有数组，范围 0x02024668–0x020246F8，共 144 字节。孵蛋指针恢复为 0x03000DE0–0x03000DE4 的真实私有 sEggHatchData；原 8 字节 raw 预留中余下 0x03000DE4–0x03000DE8 没有独立访问证据，仍在 sym_iwram_jp.txt 明确保留为未识别字节，不假设为对齐或并入指针。六个具名 raw RAM 预留因此退役为 148 字节有类型状态，但这不代表所有剩余 RAM 已复核。

0x0806F4B0 的实际 GetMonData 调用契约对应 GetMonNickname2，0x0806F4D0 的 GetBoxMonData 契约对应 GetBoxMonNickname；已修正原先误导的短标签、指针返回/参数原型、全部两文件调用、JP funcmap owner 与配置入口。没有兼容别名。剩余具名 raw RAM 预留为 391，另有上述 4 字节明确未识别范围；六个函数尺寸元数据仅剔除真实尾部对齐。

battle_interface 的完整 47 函数单元已按 JP 源码自然顺序恢复，代码 0x08071D14–0x08074C24，普通只读数据 0x082FCB30–0x082FCE0C（732 字节）。移除 47 个逐函数和三个数据具名选择器、-ffunction-sections 及逐函数尺寸后的对齐过滤；保留原宏作用域、NONMATCHING 两种实现、图形 PNG 和通常的预处理依赖。所有 47 个函数的入口、尺寸和游戏字节完全不变，不新增 C 实现。

用于拼接的 80 字节 StatusSummaryTextData / gStatusSummaryTextData 聚合体和 sStatusIconColors 的“gStatusSummaryTextData + 0x46”汇编符号视图已删除，改为自然发射的三个真正定长文本数组和一个 u16 颜色表。三个数组为 30/20/20 字节，用无 EOS 的 __("{COLOR WHITE}{HIGHLIGHT ...}") 表达，剩余原始零值仍是 JP 空格模板；颜色表为 10 字节。四个对象的原地址偏移 0/30/50/70 和字节完全一致，31 个实际只读对象已复核。旧“每个 C 符号都需四字节对齐”的规避方式不再成立，不保留假聚合或新的别名替代。该单元没有自身静态 RAM 字节，前述 0x03000DE4–0x03000DE8 的未识别范围保持原状，不据此指派归属。

battle_anim_smokescreen 和 pokeball 两个完整动画代码单元现均采用普通 .text / .rodata：40 个函数，代码分别为 0x08074C24–0x08074DF0（460 字节）和 0x08074DF0–0x08076570（6016 字节）；31 个表、动画序列、OAM 和模板的实际只读范围分别为 0x082ECF8C–0x082ED050（196 字节）、0x082FCE0C–0x082FD0B4（680 字节）。移除两个数据具名选择器、pokeball 的 aligned(1) 和逐函数末尾对齐过滤；采用常规预处理/汇编规则，仅保留单元末尾正常对齐。自然类型对齐已精确重现原数据，不依靠额外填充或输出修补。

固定 US 同模块可定位全部 40 个函数名与 31 个对象名；其中性格目标表及敌方影子模板确实由 US 的 battle_anim_smokescreen.c 定义，故保留这一实际归属而非凭名字迁移。两单元没有自身静态 RAM，使用 sprite/task 的共享状态。图形资产仍归 US 对应的 graphics.c / src/data/graphics/pokeballs.h 公共资源单元，其不连续物理位置不冒充动画单元的连续只读段，也未新增过渡图形文件。六个旧函数尺寸曾把两字节真实函数间对齐计入 .size，现仅修正元数据；入口、指令、所有 ROM 字节及可加载 ELF 段完全不变。整批冷构建 compare、359 项回归和 518 张既有地图审阅有效性检查均通过；不新增 C 实现。

load_save 的完整 21 函数单元（0x08076570–0x08076B78，1544 字节）及九个存档状态对象已恢复普通段输出。五个 EWRAM 对象自然组成 0x020246F8–0x02031E28（55088 字节），四个 IWRAM 状态/指针自然组成 0x03005AE8–0x03005AF8（16 字节）。声明采用固定 US 同文件的 EWRAM_DATA / COMMON_DATA，替换九个 .bss.变量名、逐变量链接选择器及多余的 aligned(4)/used；保留现有正确的三个 ASLR 容器类型和所有字段尺寸，没有新增填充结构或新还原函数。九个真实对象的地址、尺寸及绑定属性均保持不变，两个普通段的自然对齐均为四字节。

load_save 同时接入普通预处理/汇编规则，去掉逐函数末尾对齐过滤。两个旧 .size 把函数间两字节实际对齐计入函数尺寸，现仅修正符号元数据；21 个预处理后的函数体、全部指令/入口、可加载 ELF 段及完整 ROM 字节完全一致。旧“只有 JP 对金钱和代币重加密”的注释已按固定 US 源码纠正，函数行为未改。无自身只读资源遗漏；完整冷构建 compare、359 项回归和 518 张地图既有审阅有效性检查均通过。结构性变更不计作新增 C 高级化。

Makefile 的普通 C 编译/依赖扫描已改为共享的 %.o / %.d 规则，C 与 src 目录汇编均按通配发现。删除原有 260 组重复配方、普通单元逐文件白名单、121 条重复默认 CFLAGS 和 10 条把预处理器塞进 CC1 的绕行定义；219 条手写缓存生成配方交给 INCGFX/SCANINC 的实际依赖图。Makefile 从 8037 行缩减为 5701 行。356 个 C 对象清单与改造前一致，新增/嵌套 C 文件无需登记即可发现和编译，实际头文件变化可触发重建，JP 占位符经过正常转码。历史 SDK 编译器/ABI 选项、五个现有多对象源码变体和真实生成依赖保留。

普通源码单元只使用共享预处理、编译、单元尾对齐和汇编链。尚未完成的函数子段仍需一处只检查实际 .text.* 指令段的零填充兼容；没有按对象名字列出例外，也没有增加子段或重排输出。GNU as 2.42 的 -no-pad-sections 探针未能替代这项兼容，不能误称已删除全部汇编后处理；它将在剩余函数子段/编译选项恢复自然输出时删除。完整冷构建 compare 通过。审计工具更新后仅通过正常 Make 重新链接已验证对象并再次 compare，满足正式产物晚于审阅输入的约束，未重复冷构建。

三处 Pokenav 内部 bx r1 标签的 C 内联 .set 已删除，并从 funcmap 移除三个假独立函数条目。它们原先继承父函数的 20 字节尺寸，错误跨入后续函数；全仓无跨对象符号引用，原始内部辅助跳转保留在真实父函数范围。真实原生函数记录现为 15939（另删除 ScrCmd_callnative 的一个无引用尾部假入口，实际函数代码不变）；899 个普通函数的符号尺寸仅去除两字节已验证的原始零对齐，实际入口、指令、全部已分配段和类型对象的地址/尺寸/绑定保持不变。严格地址口径为 10864/15990 = 67.94%，分母变化来自清理三个假条目，不属于新增 C 高级化。已完成的主题归属审阅仍为 97 个代码单元，不能把构建验证的 354 个对象冒充全部语义归属完成。

审计器现仅解析唯一无条件的字面 C_SUBDIR、共享配方和固定源码模式，并仅枚举显式 CPPFLAGS 守卫目标；未知、条件、冲突和越界绑定仍拒绝，不执行 Make 或猜测同名源码。五个真实编译变体的源码/对象/宏参数保持一致。Makefile 审阅证据递归收集 define 宏及其 CPP/PREPROC/CC/AS 依赖，针对这些能力新增九项正反回归。完整 368 项回归、518 张地图的 79 批既有审阅检查均通过；仅迁移一条已不存在的 Makefile 规则选择器，原剧情语义结论不变。

Makefile 的普通 C 编译/依赖扫描已改为共享的 %.o / %.d 规则，C 与 src 目录汇编均按通配发现。删除原有 260 组重复配方、普通单元逐文件白名单、121 条重复默认 CFLAGS 和 10 条把预处理器塞进 CC1 的绕行定义；219 条手写缓存生成配方交给 INCGFX/SCANINC 的实际依赖图。Makefile 从 8037 行缩减为 5701 行。356 个 C 对象清单与改造前一致，新增/嵌套 C 文件无需登记即可发现和编译，实际头文件变化可触发重建，JP 占位符经过正常转码。历史 SDK 编译器/ABI 选项、五个现有多对象源码变体和真实生成依赖保留。

普通源码单元只使用共享预处理、编译、单元尾对齐和汇编链。尚未完成的函数子段仍需一处只检查实际 .text.* 指令段的零填充兼容；没有按对象名字列出例外，也没有增加子段或重排输出。GNU as 2.42 的 -no-pad-sections 探针未能替代这项兼容，不能误称已删除全部汇编后处理；它将在剩余函数子段/编译选项恢复自然输出时删除。完整冷构建 compare 通过。审计工具更新后仅通过正常 Make 重新链接已验证对象并再次 compare，满足正式产物晚于审阅输入的约束，未重复冷构建。

审计器现仅解析唯一无条件的字面 C_SUBDIR、共享配方和固定源码模式，并仅枚举显式 CPPFLAGS 守卫目标；未知、条件、冲突和越界绑定仍拒绝，不执行 Make 或猜测同名源码。五个真实编译变体的源码/对象/宏参数保持一致。Makefile 审阅证据递归收集 define 宏及其 CPP/PREPROC/CC/AS 依赖，针对这些能力新增九项正反回归。完整 368 项回归、518 张地图的 79 批既有审阅检查均通过；仅迁移一条已不存在的 Makefile 规则选择器，原剧情语义结论不变。

trade 的完整编译单元已按 JP 实际连续边界恢复：134 个函数位于 0x08076B78–0x0807F170（34296 字节）；普通只读数据为 0x082FD0B4–0x0830D354（66208 字节）。原先分布在 trade.o / graphics.o / strings.o 的 153 个具名只读输入，现由 src/data/trade.h 的正常声明按该区间顺序自然发射为 trade.o(.rodata)，保留 PNG、调色板、tilemap 与正常 INCGFX/INCBIN 生成链。移除 TRADE_DATA/STRINGS_TRADE_MESSAGES 和 aligned(1)，未增加新子段、临时文件片段或输出重排。共享 trade/egg_hatch 的 GBA 图形和全部公共消息仍保留真实符号、尺寸和引用；JP 在这一主题数据区内交错存放它们，不能强行套用 US graphics/strings 的独立物理位置。空调色板 sEmptyPal[16] 亦有固定 US 定义，并保持其与 GBA 图形的原始邻接，原有 0x1420 字节 DMA 读取内容完全不变。

140 字节 sTradeDebugTextPool 人工聚合已拆为 11 个真实的 JP 诊断字符串，逐项结束符和总长度均经原生字节核验。扫描到的唯一落入该区间的数值来自 sWallpaperIcon_Koffing 的 GBA LZ77 压缩载荷，既无 ABS32 重定位，也不是文本指针；未把图块数据当作待改引用。其余 154 个原有只读对象地址/尺寸保持不变，现为 165 个真实只读对象。

六个交易 EWRAM 原始预留现由真实类型定义为 sMenuTextTileBuffer、13 项 sMenuTextTileBuffers、gTradeMail[6]、gSelectedTradeMonPositions[2]、sTradeMenu 和 sTradeAnim。完整单元为 0x02031E28–0x02031F44（284 字节），实际对象合计 282 字节；0x02031F3A–0x02031F3C 是下一指针的真实四字节 ABI 对齐。旧 gUnknown_2031F40 及其引用改为私有 sTradeAnim，无兼容别名。保留 Mail/所选宝可梦的公共接口，其余状态按真实模块私有化。命名原始 RAM 预留由 391 降至 385。

全部 134 个交易函数和全 ROM 15940 个真实原生函数的入口、尺寸、指令字节保持完全相同，没有函数尺寸修正或新增 C 实现；sub_080790C8 的既有裸汇编例外保留。Makefile 继续使用现有通用 %.o/%.d，无新逐文件白名单。整批锁内冷构建 compare、368 项回归和 518 张地图的既有审阅有效性检查均通过。

berry_blender 的下一完整代码单元位于 0x0807F170–0x08083B6C（18940 字节），81 个函数的入口、尺寸、字节均保持原样，其中既有 80 个裸汇编继续明确保留，不计为新增 C 实现。原 143 个具名只读输入已按 JP 两个独立物理区间恢复为两个普通输入：0x0830D354–0x0830FC68 的 140 项局部表、文本和小图块由 src/data/berry_blender.h 正常声明，发射为 berry_blender.o(.rodata)，共 10516 字节；0x08D9154C–0x08D92AB4 的三项压缩背景资源由 src/berry_blender_graphics.c 发射为普通 .rodata，共 5480 字节。后者是依据连续资源区间建立的正常图形单元，不宣称恢复了原始 JP 文件名；不能为凑同一个 US 文件而把两段资源强行接入一个带子 section 的对象。所有 143 个类型对象的名称、实际地址和尺寸逐项一致，公共图形及两个记录文本接口保持原样。

已移除所有 BB_DATA 与 aligned(1)，源文件按真实物理顺序包含数据头；PNG、调色板、tilemap、压缩来源以及 INCGFX/INCBIN 链完整保留。sEmpty_Pal、sEmpty0、sEmpty2 与未使用的图块槽均有 US 对应，JP 槽内非零前缀保留，不是本批新增的凑位填充。Makefile 没有增加任何逐文件规则或编译白名单；新图形单元由现有 C 通配符发现，普通 %.o/%.d 在冷构建中生成了对象、私有头和资源依赖。

九个裸 RAM 预留恢复为真实声明：0x02031F44–0x02031F74 的 sBerryBlender、两个有符号五风味调试数组及 RPM 因子共 48 字节；0x03000DE8–0x03000E08 的两个 s16[6] 风味数组和两个调试阶段量由普通 .bss 产生 32 字节，其中 0x03000DF4–0x03000DF8 是第二个数组自然八字节对齐；gInGameOpponentsNo 在 0x03005AF8 为真实一字节 COMMON 数据，其后 0x03005AF9–0x03005AFC 为下一指针自然对齐。九个对象合计 77 字节，私有状态和公共 u8 接口按实际调用恢复，不造兼容别名。BerryBlender 堆对象只声明指针的真实不完整类型，未猜测或伪造其字段。前置未知 IWRAM 字 0x03000DE4–0x03000DE8 仍保留为待确认项；与 contest 共享的调试字节已在随后 new_game 批次核验，并恢复为 gEnableContestDebugging。

清除了 13 处被误标成六个无关 SPECIAL_* 名称的原生数值操作数；以实际 JP ELF 数值替换，原始运算和字节未变。输入对象和 map 的真实重定位核验覆盖指向本批数据／状态的 279 处引用，均与 ROM 数值相符；36 个无重定位的相似数值已按真实 LZ77 图块载荷或 createsprite 参数逐项排除。全工程 136988 个实际 ROM ABS32 指针核验零差异；减少的 13 项正是上述错误 Special 名称造成的无意义重定位，不能误报为真实引用丢失。

完整锁内冷构建得到 pokeemerald_jp.gba: OK，15940 个原生函数和全部已分配段头／字节保持一致；368 项回归无失败、错误或跳过，518 张地图、79 批既有审阅均有效。剩余源码具名选择器为 .text 2458、.rodata 1544、.bss 341；ld/sym 名字到名字兼容赋值仍为零，裸 RAM 预留为 376。本批不改变严格 C 下界 10864/15990 = 67.94%，SRC 和审计工作树继续暂停。

紧随 Berry Blender 的 play_time（0x08083B6C–0x08083C54，232 字节）和 new_game（0x08083C54–0x08083FA8，852 字节）已按实际顺序整批复核，共 18 个既有 C 函数；全 ROM 15940 个原生函数的入口、尺寸、字节及所有已分配段头／字节均不变。new_game 的 32 字节 sContestWinnerPicDummy（0x0830FC68–0x0830FC88）恢复普通 .rodata，移除 NEW_GAME_CONTEST_WINNER_DATA 及对应具名选择器。名字初始化使用 US 同类的空文本表达，经整个结构核验，仍为原始 FF 终止和其余零填充。

三个裸 RAM 预留已恢复真实定义：sPlayTimeCounterState 是 play_time 私有 u8，位于 0x03000E08；其后 0x03000E09–0x03000E0C 是下一指针输入的自然四字节对齐。gDifferentSaveFile 和 gEnableContestDebugging 是 new_game 的两个公共 bool8，位于 0x02031F74/75。后者经 JP 字节读取、L 键控制混合机完美对手、两条华丽大赛调试显示流程及 US 同类代码共同确认；berry_blender.c 和 contest.c 的三处旧 gUnknown_2031F75 引用同步改为真实名字，并显式包含已存在的 new_game.h，无别名。

0x02031F76–0x02031F78 是下一 Overworld 状态单元的实际四字节边界。该边界在 new_game 阶段曾暂用 ALIGN(4) 保留；现在已由 Overworld 普通 ewram_data 输入自身的四字节对齐自然提供，临时表达及其说明均已删除。gUnusedPokedexU8 的真正 COMMON 提供者仍是 pokedex；本批只移除 new_game 中被正常头文件覆盖的冗余声明，没有挪用其原始 RAM 槽。

两单元及共享引用整批的一次锁内冷构建得到 pokeemerald_jp.gba: OK；14 处入向数据／状态指针均由实际输入对象重定位核验，无未解释的相似数值。全工程 136988 个 ROM ABS32 指针零差异。368 项回归全部通过，518 张地图的 79 批既有审阅均有效；仅为 Lilycove 批补齐新引用的 include/new_game.h，头文件与固定 US 参考逐字节相同，检查器和剧情结论不变。未修改 Makefile，仍为通用 %.o/%.d 与通配符源码发现。剩余具名选择器 .text 2458、.rodata 1544、.bss 341，ld/sym 名字到名字兼容赋值零，裸 RAM 预留 373；自然代码单元归属审阅累计 78，本批无新增 C 实现。SRC、审计保持暂停。

Overworld 完整单元的自然布局现已复核：代码 0x08083FA8–0x080876A8（14080 字节），223 个既有函数，其中 157 个裸汇编原样保留；只读数据 0x0830FC88–0x0830FD54（204 字节）由八项实际类型对象按原顺序自然生成一个普通 .rodata。23 项状态分别归入 ewram_data（0x02031F78–0x02031FB8，64 字节）、普通 .bss（0x03000E0C–0x03000E1A，14 字节）和 common_data（0x03005AFC–0x03005B19，29 字节）。全部 31 个类型对象的名称、地址、尺寸、绑定逐项保持不变，完整原生函数记录及所有已分配段头／字节一致，没有新增类型对象、C 函数或临时源文件。

OVERWORLD_DUMMY_WARP_DATA、OVERWORLD_MOVEMENT_TABLES、23 项逐状态段／used／排序对齐属性及全部 25 个具名选择器已删除，改为普通 RO 与三个状态输入。恢复 US 同类的 EWRAM_DATA、COMMON_DATA 和正常私有 BSS 声明，保留此前已经高级化的结构、数组和函数指针表。上一批 new_game-to-Overworld 的显式 ALIGN(4) 已由该单元的普通输入自然替代。七条匿名 RAM 加数改由对象和有证据的单元对齐表达，不造填充成员。

COMMON 字节的 ABI 单独取证：同一实际 agbcc、正常构建规则下，普通未初始化 u8/u16 全局量都产生四字节 COMMON 分配及四字节对齐。因此 gFieldLinkPlayerCount 保留真实的 ALIGNED(4)，类型仍是 u8；不能把两个原 COMMON 槽机械压成相邻字节，或改成更宽类型来凑位置。相同探针以当前完整类型证明：下一 FieldCameraOffset 静态结构要求八字节 BSS 对齐，下一 BackupMapLayout 的原 COMMON 要求十六字节对齐。这两条边界在 Overworld 阶段曾显式保留；随后 Fieldmap／相机整批恢复了相应普通输入自身的 ABI 对齐，旧 ALIGN(8)/ALIGN(16) 表达及说明现已删除。前置未知 IWRAM 四字节仍未擅自认领。

七处函数内跳表的固定 ROM 数值已改为原位置的真实内部标签，新增七条正常对象重定位；表仍保留在原函数的 .text 中。十处被误写成无关 Special 名称的音乐常量改为真实 MUS_UNDERWATER / MUS_ENCOUNTER_MAGMA / MUS_SURF / MUS_DESERT / MUS_ABNORMAL_WEATHER，通过普通两级 C 字符串化宏将现有常量展开到保留的内联汇编，不导出 .set 或新链接符号；另一个显示寄存器数值恢复为原始 0x101。共清除 11 处错误 Special 引用，常量值和游戏字节未变。

一次锁内冷构建得到 pokeemerald_jp.gba: OK；15940 个真实函数入口、尺寸与字节全部一致。本范围 228 处数据／状态指针及七处内部跳表引用均经输入对象和原版 ROM 核验，六个相似数值已确认为 LZ77 图块载荷。全工程 136984 个实际 ROM ABS32 指针零差异；数量变化为移除 11 条无意义常量重定位并补齐七条真实表指针。368 项回归、518 张地图的 79 批既有审阅全部通过，检查器无修改。Makefile 保持通用规则，无逐文件编译登记。剩余具名选择器 .text 2458、.rodata 1544、.bss 341；ld/sym 名字到名字赋值零，裸 RAM 预留仍为 373。自然代码单元归属审阅累计 79，严格 C 下界 10864/15990 = 67.94% 不变，SRC／审计仍暂停。

紧随 Overworld 的地图网格、图块行为与相机整批已恢复自然布局：fieldmap 代码 0x080876A8–0x08088750（4264 字节）、metatile_behavior 代码 0x08088750–0x080894BC（3436 字节）、field_camera 代码 0x080894BC–0x08089D64（2216 字节），共 227 个既有 C 函数，无新增高级化。Metatile Behavior 的 144 个函数按实际 JP ROM 函数入口顺序重排源码，每个函数体逐字节保留，包括 UNUSED 和既有注释；删除仅为该单元设置的 -ffunction-sections 配方覆盖，改用现有通用 Makefile。144 项逐函数选择器归为一个普通 .text，未排序编译输出或添加编译白名单。

Fieldmap 的 ConnectionFlags 常量和 Metatile Behavior 的 240 字节属性数组分别恢复普通 .rodata；15 项地图／相机状态归入正常 EWRAM、BSS 和 COMMON 输入。全部 17 个既有类型对象的名字、地址、尺寸和绑定完全不变，仍保留可读数组、结构与表。sBackupMapData 保留 US 同类 ALIGNED(4)，既有四字节 sFiller 有 JP 与 US 定义依据，并非本批新增填充。gBackupMapLayout、gFieldCamera 保留经过实际旧 agbcc COMMON 探针确认的十六字节分配对齐，两个相机 u16 偏移保留原 COMMON 的四字节分配对齐；类型未加宽，未造填充成员。相机私有 BSS 自然提供八字节对齐，移除上一批的两个临时对齐表达及 Fieldmap-to-Camera 的匿名四字节加数。此时指向未处理 sSpinStartFacingDir、Script 状态、gSelectedObjectEvent 的外围预留仍可见；随后玩家移动整批已用真实 EWRAM 输入对齐吸收第一项三字节边界，Script／gSelectedObjectEvent 两项仍保留。

普通函数边界修正了 13 条 Metatile Behavior 的尺寸元数据：旧具名段在 .Lfe 前插入零对齐，曾把两字节零值算进函数尺寸；现在由普通编译输出保留自然函数大小。所有函数入口、实际指令及全部已分配段字节不变，旧末尾两字节均为原有零对齐且无实际 ABS32 入向指针。15940 条真实函数记录数量不变，此修正不计新增 C 或还原倒退。

一次锁内完整冷构建得到 pokeemerald_jp.gba: OK。17 个类型对象、144 个源码函数体、全部已分配段头／字节和动态引用核验通过；248 处本批数据／状态指针正常重定位，全工程 136984 个 ROM ABS32 指针零差异。宽范围扫描的 84 项相似数值逐项分为 31 项 JP/C 文本、34 项 LZ77 图形、四项 u16 地图块、八项声音载荷、三项无指针 SpeciesInfo 字段、三项事件／AI 命令字段交界，以及一项独立 Berry Glitch Fix multiboot GBA 镜像内容；最后一项按真实发送器的独立镜像边界保留，不当作主游戏缓冲区引用。三个被误注为 JP-only 的相机操作在固定 US 源码中行为完全相同，已删除错误注释，代码逻辑不变。

368 项回归、518 张地图／79 批既有审阅全部通过，检查器没有修改。整批删除 144 个具名代码、两个具名只读、15 个具名 BSS 选择器，共 161 项；剩余 .text 2458、.rodata 1544、.bss 341。自然代码单元归属审阅累计 82，ld/sym 名字到名字兼容赋值零，裸 RAM 预留仍为 373；严格 C 下界 10864/15990 = 67.94% 不变。SRC／审计继续暂停。


门动画单元 field_door 的 158 个既有类型对象恢复为普通 .rodata（0x0845F40C–0x0846F81C，66576 字节），删除 FIELD_DOOR_DATA 具名 section 与额外一字节对齐属性。23 个既有 C 函数、全部对象的名字／地址／尺寸／绑定及全部已分配 ELF 段字节完全不变；代码范围为 0x08089D64–0x0808A2FC（1432 字节），无新增高级化。53 项 INCGFX 可编辑图形与原始宽高参数保持不变，原有空调色板和 sFiller1／sFiller2 均有固定 US 同名同尺寸声明及实际 JP 零字节依据，并非新增填充。

Makefile 删除手工列出 53 项门动画缓存依赖的专用规则。通用 %.o／%.d 和扫描器保持不变；独立空缓存试验重建全部 53 项资源，生成 .d 覆盖全部路径，包含 Battle Tower Multi Corridor 的 -mwidth 2 -mheight 4。一次正式锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK；158 个对象和全工程 15940 条函数记录均与原始布局一致，368 项回归、518 张地图／79 批既有审阅通过。自然代码单元归属审阅累计 83，剩余具名选择器 .text 2458、.rodata 1543、.bss 341；ld/sym 名字兼容赋值零，裸 RAM 预留 373，严格 C 下界仍 10864/15990 = 67.94%。SRC／审计保持暂停。


Makefile 的 data 汇编对象清单已改为 US 同类的 wildcard + patsubst：data/*.s 自动生成对象，ld 继续规定实际 ROM 排列顺序。C 源码保留目录自动发现，移除空 UNPORTED_SRCS 与已过时的手工添加说明；普通汇编亦按目录发现。实际展开结果与修改前完全相同：全工程 857 个对象，其中 357 个 C 对象、16 个 data 汇编对象。五项真实多输出源码变体仍显式保留，不伪装成独立 .c 文件。

依据实际生成的 .d 与通用 %.o 规则，整批移除 88 条重复依赖规则，减少 132 次具体 C 对象列举；三组跨行多目标规则的每个对象均核验头文件依赖覆盖，未只删末行。另移除完全相同的一条 Title Screen CFLAGS 重复定义。生成头文件的构建先后关系、实际 SDK 编译选项与仍需归位的逐函数 section 配置保留；未把它们隐藏进新列表。一次锁内完整 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK，全部函数、类型对象及已分配 ELF 头和字节不变；368 项回归通过，518 张地图／79 批审阅有效。一个旧 tilesets.o 手工依赖审阅选择器按真实 .d 覆盖迁移到现有通用 compile_c／scan_c，检查器与地图语义不变。

此批仅完善构建发现与依赖，不计新增反编译或新的代码单元归属；自然代码单元审阅 83，严格 C 下界 10864/15990 = 67.94%，剩余具名选择器 .text 2458、.rodata 1543、.bss 341，裸 RAM 预留 373，ld/sym 名字兼容赋值零。SRC／审计保持暂停。


玩家移动单元 field_player_avatar 的完整代码 0x0808A2FC–0x0808CD60（10852 字节）恢复为一个普通 .text。165 个既有 C 函数体逐字节保留，仅按 JP 实际入口顺序合并源文件原有的两种条件编译分支；删除 FIELD_PLAYER_AVATAR_TAIL、同源 tail 的对象／扫描配方、主对象的 -ffunction-sections 和两个源码排序属性。90 个代码输入归为一个，移除 89 个具名代码选择器。11 个源码函数的地址式导出绑定恢复为已逐项核对的 US 语义名称，实际调用者、JP funcmap 与 disassembly cfg 同步，不保留旧名别名。其他尚未归位单元的外部接口声明仍需随对应真实 owner 后续复核。

全部 28 个既有类型只读对象保留名字、地址、尺寸与绑定；24 个表及四条钓鱼文本按 JP 顺序排布于本文件，包含两字节的原有局部点号常量，完整普通 .rodata 为 0x0846F81C–0x0846FA18（508 字节）。四条 JP 文本从 strings.c 归回调用单元，终止符、换行／控制符与字节不变；三组私有数据 section、两组 strings 钓鱼 section 共五项具名只读选择器删除。旧 agbcc 对“固定长度 extern 数组后接推断边界定义再读取”的组合会触发 VOIDmode 布局错误，已用独立最小实例及 GDB 调用栈证实；清除拆分单元的冗余 extern 后正常编译，无编译器补丁、特殊配方、数组加宽或强行子 section。

RAM 按 US 同类归属恢复三项真实 EWRAM 定义：sSpinStartFacingDir 为一字节，gObjectEvents 为 16 个 36 字节对象，gPlayerAvatar 为完整 36 字节结构；普通 EWRAM 输入 0x02036FEC–0x02037254 共 616 字节，含编译器真实三字节数组对齐。旧 gUnknown_2037244／gUnknown_203724C 是该头像结构偏移 20／28 的两个既有八字节历史数组，所有跟踪源码均无独立引用；实际 agbcc offsetof／sizeof 探针证实后移除其假独立占位，合计撤销五个 raw RAM 标签。上一相机输入之后的显式三字节加数也由正常输入对齐取代，无新填充字段、类型加宽或人工间隔。

一次锁内完整 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部已分配 ELF 段头／字节与函数入口不变；15 个具名转普通函数的尺寸现在排除旧后处理计入的两字节末尾零对齐，原代码未动，实际输入对象重定位无任何目标落入这些尾部。577 处本单元真实入向只读／RAM 引用及全工程 136984 个实际 ROM ABS32 字均零差异。GetPlayerFacingDirection 的既有 Special 审阅转用正常对象；回归仍拒绝旧 tail／伪造变体及缺失的变体证据；原有的对象函数、偏移、段范围及新鲜度检查现扩展到普通对象，保留全部条件与缺函数／错偏移负例，不降低审阅门槛。新增检查还发现源码目录两个旧 GCC 汇编输出被误命名为 easy_chat.o／berry_crush.o；确认未跟踪、未使用且未参与正常链接后，按 SHA-256 清单归档到本批 .tmp 目录，保留内容。审计工具更新后通过正常 Makefile 重新链接现有对象并 compare，再次 OK，未修改时间戳伪造新鲜度，未重复冷构建。368 项回归、518 张地图／79 批审阅通过；代码单元审阅累计 84，物理输入 5341，具名选择器 .text 2369、.rodata 1538、.bss 341，raw RAM 368；新恢复三项带尺寸对象后总数 24484，真实函数 15940，严格 C 下界 10864/15990 = 67.94% 不变。SRC／审计继续暂停。



对象移动整批 event_object_movement 已完成自然归属恢复。普通 .text 为 0x0808CD60–0x08097AB0（44368 字节），845 个既有函数及其代码、函数内字面量和跳表不动，8 个原有裸汇编保留；整段实现源码仅将三项已核实状态的地址名换为真实语义名。原有 12 个私有数据头沿用 US 同类路径，内部顺序已逐项与 JP 输入对象核验；主文件的常量与 includes 按实际 JP 只读顺序排布。全部只读内容汇成一个普通 .rodata：0x0846FA18–0x084E6CE0（488136 字节），43 项输入归为一项，移除 41 个具名只读选择器及其全部排序注解，不新增 section 或编译后重排。

1,608 个原类型对象中，1,598 个真实图形、调色板、动画、结构、指针表、动作常量和 JP 断言字符串完全保持名字、地址、尺寸及绑定；图形的 INCGFX 可编辑来源和生成参数保留。10 个旧人工零填充对象共 21 字节均无实际入向重定位，在普通元素／指针类型对齐恢复后由编译器自然产生相同空隙，已删除虚构对象，不另建填充成员。两份临时 C 数据源已全部迁空删除，Makefile 的普通目录发现自动减少两个对象，无新枚举规则；移动类型／动作表的排序宏展开为通常的可读 C 数组定义，保持符号、函数目标和常量含义。

按实际引用及固定 US 同类状态，将 gUnknown_2037254／56／58 恢复为本文件私有的 sCurrentReflectionType（u8）、sCurrentSpecialObjectPaletteTag（u16）、sLockedAnimObjectEvents（原有锁定结构指针）。正常 EWRAM 输入为 0x02037254–0x0203725C，共 8 字节，包含原有类型对齐；删除三项 raw RAM 标签，无类型加宽或结构字段扩充。其他尚未复核单元的接口／命名仍显式待后续，不据本批宣称全工程语义归位。

一次锁内完整 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部已分配 ELF 头及字节、15,940 条函数记录、845 个本单元既有函数保持一致；4,329 处实际只读／RAM 引用及全工程 136,984 个实际 ROM ABS32 字零差异。两个旧数据片段的 150 项本地来源声明按实际主对象归属迁移，32 个对象的类型与字节证明保留，地图故事决定及检查器不变；368 项回归和 518 张地图／79 批审阅通过。自然代码单元审阅累计 85；物理输入 5300，带尺寸对象 24477（删除 10 个虚构填充、恢复三项真实状态），raw RAM 365，临时 event_object_movement C 数据片段 0。具名选择器余 .text 2369、.rodata 1497、.bss 341，ld/sym 名字兼容赋值零，严格 C 下界仍 10864/15990 = 67.94%。SRC／审计保持暂停。

原先两个 event_object_movement 临时 C 数据文件已在本批并回主文件并删除：0x084E5F20–0x084E5FF4（212 字节）与 0x084E6BBC–0x084E6CB6（250 字节）的全部 32 个类型对象保留原名字、地址、尺寸和绑定，仍为可编辑 C 数组、指针表及字符串。二者从未被认定为 JP 原始独立编译单元，现不再作为临时 C 文件存在；0x084E6CB6–0x084E6CB8 的真实两字节间隔由随后正常指针表对齐提供，原 ld 显式对齐已删除。没有新增 C 函数实现。旧源码名库存变化不是 ROM 还原率，仍以严格地址口径分类统计。



消息框运行时连续三个单元 field_message_box、event_object_lock、text_window 已按地址顺序完整复核：代码合计 0x08097AB0–0x08098640（2960 字节），42 个既有函数的全部实现、函数内数据、入口及尺寸保持不变，不计新增 C。对象锁定单元原已使用正常 .text、没有私有只读／RAM 输入，本批仍检查其完整 14 个函数和引用，并按 US 的真实局部用途将三个任务回调恢复 static；不因文件存在而跳过。

文本窗口的 44 项旧输入合为一个普通 .rodata，严格覆盖 0x084E6CE0–0x084E8900（7200 字节）。20 组窗口图块／调色板、五组文本调色板、消息框图块／调色板及窗口指针表按实际 JP 顺序排在 text_window.c。消息框资源原在 graphics.c，与该单元交错；现归回真实窗口主题并删除旧排序宏及失效的代码生成说明。US 的同名资源仍在公共 graphics.c，这是实际 JP 数据交错与 US 重建组织的差异，不能为复制文件名继续保留具名拼接。全部 44 个类型对象的名字、地址、尺寸均保持，sWindowFrames 同步恢复 US 式私有表，删除无必要的 extern 兼容声明。47 处 INCGFX 表达保留可编辑来源，正式构建的 .d 自动覆盖全部 46 个不同资源输出，Makefile 无新增对象清单或专用配方。整批删除 44 项具名只读选择器与全部额外一字节对齐属性。

sFieldMessageBoxMode 按 US 定义恢复为本文件 static EWRAM_DATA u8，在 0x0203725C 保留一字节真实状态；移除链接脚本四字节预留。0x0203725D–0x02037260 的三字节由随后现有 scrcmd 对象的四字节对齐自然提供，没有扩大类型、新增填充字段或手写间隔。所有既有调用和状态操作不变。

一次锁内完整 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK；全部已分配 ELF 段头及字节、15940 条函数记录相同。62 处真实只读／RAM 入向引用的源／目标与原版逐项相同，全工程 136984 个 ROM ABS32 字零差异。368 项回归通过，518 张地图／79 批原有审阅保持 current；仅按完整 native 证明更新本地来源证据，不改检查器或故事决定。自然代码单元审阅累计 88，物理输入 5258，带尺寸对象 24478，raw RAM 364；剩余具名选择器 .text 2369、.rodata 1453、.bss 341，ld/sym 名字兼容赋值零。严格 C 下界仍 10864/15990 = 67.94%，临时 C 数据片段零，SRC／审计继续暂停。下一单元从 0x08098640 的 script.c 开始，不跳过尚未归位的脚本状态。



脚本运行时两个连续单元 script／scrcmd 已恢复完整普通状态与数据输出。代码范围分别为 0x08098640–0x08098C54（1556 字节）、0x08098C54–0x0809B7B4（11104 字节），合计 268 个实际既有函数，所有函数体、入口、尺寸与内嵌数据不变，无新增 C。sub_08098CE0 只是 ScrCmd_callnative 内部 +0xC 的 return-FALSE 尾部；它由 C 内联 .set 继承整个父函数尺寸，并非独立函数。全仓除自身定义无符号引用，实际对象重定位无入向，ROM 中 Thumb／非 Thumb 地址的任意对齐四字节扫描亦均无匹配，故删除该假标签；funcmap 本来无此行，严格地址分母不变，原生函数符号记录减少一条不计功能或还原倒退。

四个 Script 私有状态按固定 US 声明恢复无初始化的普通 BSS：状态字节、两个各 116 字节的 ScriptContext，以及锁定字节。完整普通输入为 0x03000E38–0x03000F2D，245 字节，编译器实际提供八字节段对齐及内部七／四字节类型间隔；删除旧相机 BSS 后四字节加数和两个内部加数。scrcmd 的七个 EWRAM 状态恢复正常 EWRAM_DATA，范围 0x02037260–0x02037272，共 18 字节；盲文窗口状态恢复一字节普通 BSS，位于 0x03000F30。全部 12 个原类型 RAM 对象保持名字、地址、尺寸与绑定，不扩大类型，不增加结构成员。

gRamScriptRetAddr 和 gNullScriptPtr 在固定 US 中本就由 scrcmd.c 定义，本批保持此归属；后者必须与 script.c 分属编译单元，以免优化器看到空值改变原代码。空指针、条件矩阵、字符串变量指针表共三项数据按 JP 顺序形成普通 .rodata 0x084E8900–0x084E8924（36 字节），指针表前两字节自然对齐。删除三个只读与十二个 RAM 具名选择器及其排序属性，不添加 Makefile 配方或对象清单。

原有外侧边界仍明确保留：Script BSS 后 0x03000F2D–0x03000F30、scrcmd BSS 后 0x03000F31–0x03000F34 各三字节，以及下个未处理 EWRAM owner 前 0x02037272–0x02037274 两字节。目前尚无充分证据把它们认定为具体对象或自然对齐；已注释并保留原范围，未用虚构填充对象或强行 ALIGN 隐藏。上述为 Script 批次当时的未完成项；随后玩家交互／事件状态整批已用实际 US／JP 生成器、JP 输入布局和引用证据核实并收口。

一次锁内完整 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部已分配 ELF 段头／字节、15939 条实际函数记录及全部带尺寸对象保持；64 处真实 RAM／只读入向引用与原版源／目标逐项相同，全工程 136984 个实际 ROM ABS32 字零差异。368 项回归和 518 张地图／79 批既有审阅通过，检查器与故事决定不改。自然代码单元归属审阅累计 90，物理输入 5247，带尺寸对象 24478，raw RAM 364；剩余具名选择器 .text 2369、.rodata 1450、.bss 329，ld/sym 名字兼容赋值零。严格 C 下界 10864/15990 = 67.94% 不变，临时 C 数据片段零；SRC／审计保持暂停。下个连续代码 owner 为 field_control_avatar.c，从 0x0809B7B4 起继续。



玩家交互／事件状态连续两个单元 field_control_avatar、event_data 已完成自然状态归属恢复。代码分别为 0x0809B7B4–0x0809CBD8（5156 字节）、0x0809CBD8–0x0809D094（1212 字节），共 66 个既有 C 函数体逐字节保留，所有实际函数入口、尺寸、机器码与函数内字面量池保持不变；两单元没有独立只读输入，不将代码内数据机械挪往 .rodata。本批没有新增 C 高级化。

玩家交互的 sWildEncounterImmunitySteps（u8）、sPrevMetatileBehavior（u16）按 US 声明恢复 EWRAM_DATA，形成 0x02037274–0x02037278 的四字节普通输入，字段之间一字节由真实 u16 对齐产生。event_data 的 18 个 u16 特殊变量及 16 字节标志数组恢复一个普通 EWRAM_DATA 输入，范围 0x02037278–0x020372AC，共 52 字节。原有 21 个类型对象的名字、地址、尺寸、绑定全部不变；共删除 21 项具名 BSS 选择器及其源码排序属性，不引入特殊编译配方。

gSelectedObjectEvent 在固定 US 中实际归属于 field_control_avatar.c，本批恢复相同 COMMON_DATA u8 定义，保留真实地址 0x03005B50。原链接脚本四字节预留撤销；该对象真实尺寸为一字节，后续三字节是 COMMON 分配边界，不扩大成 u32，不加填充成员，不另建假对象。

RAM 边界规则取得了可复现的独立证据：JP 的 tools/ramscrgen/main.cpp 与固定 US 版本逐字节一致；实际运行现有生成器，包含 script／scrcmd／tileset_anims 时均输出输入前 ALIGN(4)，COMMON 另按尺寸采用 4／8／16 字节粒度。当前 79 个普通 JP RAM 输入全部实际位于四字节边界，候选全部已分配段头／字节和状态地址相同；五处待确认边界没有实际入向重定位。按该正常构建规则，将原 BSS 两处三字节、scrcmd 到玩家交互 EWRAM 的两字节、相机 COMMON 到所选对象的两字节及所选对象后的分配尾部恢复为通常的四字节对齐，删除匿名长度加数。RAM 指针按完整地址核验，不套用 Thumb 位清除。全 ROM 原始四字节扫描命中的 15 处相同数值，均逐项定位到宝可梦／训练家 LZ77 图像载荷；原始 PNG 来源、正常生成资产、完整压缩流解析及 ROM span 一致，没有把压缩数据误当作 RAM 指针。该规则有 US 生成链及实际 JP 布局／引用依据，并非为通过比对任意指定 ALIGN；0x03000DE4–0x03000DE8 那个尚未识别的四字节 BSS 范围仍保留，不能据此归为对齐。

一次锁内完整 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部已分配 ELF 段头／字节、15939 条实际函数记录、21 个原类型状态均相同；新恢复一项真实 COMMON 类型对象后带尺寸对象总数为 24479。968 处实际 RAM 入向引用的源／目标逐项相同，全工程 136984 个实际 ROM ABS32 字零差异；368 项回归、518 张地图／79 批既有审阅通过，检查器与故事决定保持不变。自然代码单元归属审阅累计 92，物理输入 5229，raw RAM 363；剩余具名选择器 .text 2369、.rodata 1450、.bss 308，ld/sym 名字兼容赋值零。严格 C 下界仍 10864/15990 = 67.94%，无临时 C 数据片段。SRC／审计保持暂停，随后从 0x0809D094 的 coord_event_weather 单元继续。



场地天气／步进任务／时钟三个连续单元 coord_event_weather、field_tasks、clock 已完成本批自然归属复核。代码严格覆盖 0x0809D094–0x0809E1C0（4396 字节），14／28／6 共 48 个既有函数体逐字节未改，全部实际函数入口、尺寸、机器码及内嵌数据不变，无新增 C。clock 原已是正常代码、无独立数据或状态，本批仍完整检查六个函数和 RTC／每日／每分钟调用关系，没有因其文件存在而跳过。

天气的 13 项坐标事件／函数指针对照形成普通 .rodata 0x084E8924–0x084E898C（104 字节）；field_tasks 的回调表、三组桥图块偏移、道馆冰块变量表与泥坡图块表形成普通 .rodata 0x084E898C–0x084E8A48（188 字节）。七个类型对象的名称、地址、尺寸、绑定与全部数组内容保持不变；struct CoordEventWeather 和 PacifidlogMetatileOffsets 使用真实类型布局，没有增加填充成员。删除 COORD_EVENT_WEATHER_DATA／FIELD_TASKS_DATA 排序宏、全部七个具名只读选择器，不改资源格式或按地址重排编译输出。

coord_event_weather 改为包含现有 field_weather.h，撤销其手写 SetWeather(u8) 声明；当前 JP 实际定义和公共头均为 SetWeather(u32)，现有天气常量调用的机器码保持一致。clock 改用 field_specials.h 提供的 InPokemonCenter 声明，撤销局部重复声明，与 US 同类接口组织一致。正常 .d 文件自动覆盖两个新增公共头依赖，无 Makefile 对象枚举或专用配方。邻接 COMMON 0x03005B54–0x03005B58 的十处实际引用均来自 start_menu.c，故不迁入本批；留给正确的后续 owner 复核。

一次锁内完整 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部已分配 ELF 头及字节、15939 条函数记录、全部带尺寸对象一致；48 个源码函数体及七个表均核验，九处实际只读入向引用、全工程 136984 个 ROM ABS32 字零差异。368 项回归和 518 张地图／79 批既有审阅通过，检查器及故事决定未修改。自然代码单元归属审阅累计 95；物理输入 5224，带尺寸对象 24479，raw RAM 363，剩余具名选择器 .text 2369、.rodata 1443、.bss 308，ld/sym 名字兼容赋值零，严格 C 下界仍 10864/15990 = 67.94%。无临时 C 数据片段；SRC／审计继续暂停。下一地址单元是 0x0809E1C0 起的 reset_rtc_screen。



RTC 设置／开始菜单两个完整单元 reset_rtc_screen、start_menu 已恢复自然数据与状态归属。代码为 0x0809E1C0–0x0809ECF4、0x0809ECF4–0x080A021C，共 99 个既有函数；仅九个已逐项核对 JP 调用序列／US 合约的函数名及 RAM 符号操作数改变，原有指令、控制流、入口和尺寸完全保留。菜单原有 78 个 naked 声明与 ABI 均保留，不计新增 C；battle_pyramid.c、cable_club.c 的必要引用同步采用真实语义名称，不设置旧名别名。

两个普通 .rodata 输入严格覆盖 0x084E8A48–0x084E8B58（272 字节）、0x084E8B58–0x084E8CD0（376 字节）。全部 50 个原类型对象的名称、地址、尺寸和绑定相同，27 条现有 JP 文本从 strings.c 归回 UI 单元，保留原控制符、终止／填充字节和公共声明。固定 US 仍将这些文字定义在 strings.c；JP 实际文字夹在同单元的结构表中，按当前自然编译单元目标集中在 UI 文件，而非继续跨对象逐段拼接。JP 窗口尺寸、输入表字段、三个可编辑箭头图形／调色板及正常依赖链不变。删除全部 11 个具名只读选择器及排序宏，并由真实指针表对齐取代原 ld 的中间 ALIGN。

十项菜单 EWRAM 状态恢复为普通 0x020372AC–0x020372C3（23 字节），COMMON gMenuCallback 恢复为 0x03005B54 四字节函数指针。旧 12 个 raw RAM 标签撤销，恢复 11 个真实类型对象；原 gUnknown_20372BA 是 sInitStartMenuData[2] 的第二个元素，使用数组 +1 的真实地址表达，不造独立变量或兼容别名。指针前及下一单元前各一字节由真实类型／正常 RAM 输入四字节对齐产生，无填充字段。0x020372C4–0x020373B4 由实际 tileset_anims 引用，保留给后续正确 owner。

一次锁内完整 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK；最终 diff 检查清除两文件末尾多余空行后，通过正常增量重编译／链接再次 compare OK，并刷新最终源码报告与回归，未伪造时间戳或重复冷构建。全部已分配 ELF 头／字节一致，15939 条函数记录仅上述九个名字改变；99 个源码函数体按已核实符号替换后逐项相同。111 处只读／RAM 入向引用、全工程 136984 个 ROM ABS32 字零差异；368 项回归、518 张地图／79 批原有审阅通过，检查器与故事决定不变。

自然代码单元归属审阅累计 97；物理输入 5217，带尺寸对象 24490（新增 11 项真实 RAM 类型），raw RAM 351。剩余具名选择器 .text 2369、.rodata 1432、.bss 308，ld/sym 名字兼容赋值零，严格 C 下界仍 10864/15990 = 67.94%，无临时 C 数据片段。SRC／审计继续暂停。下一连续单元从 0x080A021C 的 tileset_anims 开始。

地图语义复核记录属于可选的本地审计证据，已移至被忽略的 .tmp/agent-work/audit/map_semantic_reviews.json，不再作为受跟踪工程文件或游戏构建输入。缺少本地记录时报告 not_recorded；本快照的 518/518 当前复核数依赖本地已有证据，不声称仅凭 Git checkout 就拥有这些人工决定。

Makefile 的 data 汇编编译与依赖扫描现统一为普通 data/%.o、data/%.d 规则，与固定 US 参考的处理链一致：preproc → cpp → preproc → as。删除 20 条逐对象编译配方（其中 4 条对应已经不存在的 data_b2c_mid 源码）及九组重复扫描／include 声明。保留已有 wildcard + patsubst 源码发现；16 个实际 data 源码不再需要逐一添加编译配方。全部 JSON 派生地图元数据、事件及公共常量在扫描前正常生成，防止缺失嵌套文件被扫描器跳过；地图聚合的真实生成先后关系保留。

另依据实际 .d 删除六条冗余 C 对象依赖声明，并在通用 C 编译规则及既有多输出源码规则上统一声明真实 preproc 工具依赖。没有改变 CFLAGS、现有四项多输出源码绑定、资源转换配方或链接顺序；尚存逐函数 section 选项及 C_INPUT_ALIGNMENT 仍是后续原生单元归位时必须删除的过渡机制，不视作本批完成。

实际展开的对象集合及完整链接参数顺序均保持一致：全工程 854 个对象，C 354 个，data 16 个。16 个 data 对象的已分配段、重定位和符号逐项一致；正常生成的 16 份 .d 合计覆盖 4164 项依赖。独立临时夹具使用真实主 Makefile 规则验证新增／改名源码自动纳入、旧对象排除，以及嵌套 .include 和 .incbin 实际编辑后重新编译；无手工更新时间戳。一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK；全部已分配 ELF 头及字节、15939 条函数记录和类型对象清单不变。368 项回归无失败／错误／跳过，518 张地图／79 批既有审阅有效，未修改检查器或故事决定，原有 LF 保留。

本批仅整理构建规则，不计新增反编译或新增自然代码单元：严格 C 10864/15990 = 67.94%，自然单元审阅 97；剩余具名选择器 .text 2369、.rodata 1432、.bss 308，裸 RAM 预留 351，物理输入 5217、带尺寸对象 24490。ld/sym 名字兼容赋值零；script_data owners 8/8，顶层 EventScript raw 零。SRC／审计保持暂停。

图块动画／调色两个完整相邻单元 tileset_anims、palette 已按实际 JP 归属收口：代码分别为 0x080A021C–0x080A11BC（4000 字节）和 0x080A11BC–0x080A269C（5344 字节），共 124 个既有 C 函数。函数体仅将 DMA 队列裸名称换成真实私有名，全部入口、尺寸、指令与控制流保留；按固定 US 定义恢复 55 个辅助函数的 static 可见性，先核对所有其他实际构建对象不存在这些符号的未定义引用，公共图块初始化回调保持导出。不计新增 ASM→C。

图块动画原有 .rodata 0x084E8CD0–0x084FCF98（82632 字节、183 个类型对象）已是普通段，本批只复核、不重复计作移除 section。现有图块／调色板数据、US 同样保留的未用资源数组及生成顺序原样保留；127 项 INCGFX 与 16 个既有组合资源输入均由正常 .d 跟踪。palette 的两个原有只读对象位于 0x084FCF98–0x084FCFC8（48 字节），现自然生成普通 .rodata，移除 PALETTE_STATIC_DATA 与对应链接选择器。

图块 DMA 队列恢复为私有 EWRAM_DATA struct TilesetAnimDmaTransfer sTilesetDMA3TransferBuffer[20]，自然占用 0x020372C4–0x020373B4（240 字节），删除裸 gUnknown_20372C4。现有七个 IWRAM 状态 0x03000F34–0x03000F48（20 字节）保持地址、类型及自然对齐。palette 的六个既有 RAM 对象恢复普通 EWRAM_DATA，按原声明顺序自然占用 0x020373B4–0x02038088（3284 字节，含一个原有私有字）。中间 0x02037C80–0x02037C84 不是对齐：固定 US 的相同位置明确声明 static EWRAM_DATA u32 sFiller = 0，JP 既有四字节预留及零入向引用均相符，现恢复独立原始状态字；没有增加结构填充字段。移除六个 .bss.* 选择器及一个无名四字节预留，两个完整 EWRAM 输入替代原先分散拼接。JP LoadCompressedPalette 原有 LZDecompressVram 路径保留，未照搬 US 的 Wram 差异。

一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK；全部已分配 ELF 头和字节、15939 条函数记录及全部旧类型对象不变，仅增加两个真实 RAM 类型对象。124 个函数体、185 个原有只读对象、1021 处本批入向引用均复核；全工程 136984 个实际 ROM ABS32 字零差异。368 项回归无失败／错误／跳过，518 张地图／79 批既有审阅有效；检查器、地图故事结论、Makefile 通用规则未改，原有 LF 保持。

自然代码单元归属审阅累计 99，严格 C 仍为 10864/15990 = 67.94%。剩余具名选择器 .text 2369、.rodata 1431、.bss 302；裸 RAM 预留 350，物理输入 5213，带尺寸对象 24492；ld/sym 名字兼容赋值零。下一原生代码单元从 sound 的 0x080A269C 开始；SRC／审计保持暂停。

音频运行时 sound 完整单元已按 JP 原生布局归位：代码 0x080A269C–0x080A31FC（2912 字节，47 个既有 C 函数）；短乐曲表 sFanfares 位于 0x084FCFC8–0x084FD010（72 字节、18 项），自然生成普通 .rodata。删除 SOUND_FANFARE_DATA 排序宏及其链接选择器，所有曲号、帧时长、数组顺序和原字节保留。

五个音乐状态恢复为普通 .bss 0x03000F48–0x03000F50（8 字节）；叫声播放器指针及压低背景音乐计数器恢复普通 EWRAM_DATA 0x02038088–0x0203808D（5 字节），末尾使用实际下一输入所需的普通四字节边界。gDisableMusic 按固定 US 的声明恢复独立 COMMON_DATA，真实范围 0x03005B58–0x03005B59（1 字节），不强行混入前方 BSS。移除八个逐变量 .bss.* 选择器及 EWRAM 尾部三字节手工预留；八个既有 RAM 对象名称、地址和尺寸均不变。COMMON 之后至 gTasks 的 0x03005B59–0x03005B60（7 字节）仍显式保留：下一个旧 task 对象当前只给四字节对齐，不能据此谎称全七字节均为对齐；随 task 的真实 COMMON 归属进一步核验。

RestoreBGMVolumeAfterPokemonCry 恢复为 US 同类的私有辅助函数，先确认其他实际输入无未定义引用。完整命名复核还发现三个包装 API 的循环错配；实际 JP m4a 指令（临时淡出写 fadeOV=0x101、淡入写 2 并清暂停位、淡出调用 MPlayFadeOut）与原 funcmap 的正确语义列相互印证，故修正为：0x080A2AB0 FadeOutBGMTemporarily、0x080A2AF0 FadeInBGM、0x080A2B08 FadeOutBGM。公共头文件、所有必要 C/裸汇编调用者和 JP cfg 同步更新，实际调用边及机器码不变，不保留别名，删除误称“JP 互换 helper”的旧注释。

同一 47 个实际入口的 funcmap/cfg 逐项对照当前 C 定义和固定 US 源码，修复总计 14 条 funcmap 旧行（三条 API 循环名、另十一条 sound.s 占位／错误候选），包括误配为 DoDoorWarp 的 CreateFanfareTask 与误配为 DoSpinExitWarp 的 RestoreBGMVolumeAfterPokemonCry；不改 US funcmap，不按 US 地址／表索引猜名。47 个对应 US 函数均存在；去除注释和排版后 45 个函数体一致，其余为 PlayFanfare 的 18 常量与 ARRAY_COUNT 表达差别、JP PlayCryInternal 的四个 128 项银行选择流程，二者均按原 JP 内容保留。不计新增高级化。

一次锁内 make clean && make -j16 && make compare 已通过 pokeemerald_jp.gba: OK；随后因新证据修正上述 API 名称，正常增量重编译／重链接 compare 再次 OK，未重复冷构建或修改输出。最终只读元数据修复后仅刷新审计，不无故重编译。所有已分配 ELF 头及字节、15939 条函数记录（仅三个已证实名称变化）、全部既有类型对象保持一致；47 个函数体在纯符号替换下相同，87 处实际入向引用和全工程 136984 个实际 ROM ABS32 字零差异。368 项回归无失败／错误／跳过，518 张地图／79 批既有审阅有效；没有检查器、地图故事逻辑或 Makefile 修改，原有 LF 保持。

自然代码单元归属审阅累计 100，严格 C 仍为 10864/15990 = 67.94%，standalone JP asm 67。剩余具名选择器 .text 2369、.rodata 1430、.bss 294；裸 RAM 预留 350，物理输入 5208，带尺寸对象 24492；ld/sym 名字兼容赋值零。下一原生代码单元为 battle_anim，从 0x080A31FC 起；SRC／审计保持暂停。

战斗动画解释器 battle_anim 完整单元 0x080A31FC–0x080A5534（9016 字节）已恢复自然状态与数据归属。五个连续只读输入合并为该对象的普通 .rodata：0x084FD010–0x084FE664，5716 字节、76 个既有类型对象，包括 OAM、图像表、调色板表、背景表和 48 项命令表；删除五个排序宏及五个具名链接选择器。私有 data/battle_anim.h 和所有图形符号引用保持原顺序、值与生成链，没有改成原始 bin 或输出排序。

23 个既有状态按原 JP 声明顺序自然生成 EWRAM_DATA：0x02038090–0x020380E1（81 字节），取代 23 个逐变量 .bss.* 选择器。Friendship 后的一字节由真实 u16 对齐自然提供；末尾使用普通四字节边界，保留下一独立 sAnimTaskAffineAnim owner，未借用其内容。全部旧对象的名称、地址、尺寸和绑定均保持。没有新增填充字段、寄存器约束、used 强制保留、逐文件编译配方或新的子 section。

命令与辅助函数恢复固定 US 的 Cmd_*／Task_* 等真实语义名，并结合完整 JP 指令、实际全仓引用及 US 实现核验；不是单凭表序号。两处错置的等待命令分别以 gAnimVisualTaskCount 和 sAnimBackgroundFadeState 读取确认，两个空命令恢复 Cmd_nop／Cmd_nop2，真正停止 SE1／SE2 的末项恢复 Cmd_stopsound。48 项命令与 US 同一公开接口逐项对应；63 个同类私有函数在确认无其他实际输入未定义引用后恢复 static。所有裸汇编主体保持指令与寄存器流程，没有转成伪 C。

另修复两处独立证据充分的错误函数边界。第一处：原 ScriptCmd_hang1 0x080A35AC 及原 RunAnimScriptCommand 0x080A35C0 实为同一个 do/while 解释器的前后半；后者是 _call_via_r0 返回后的继续点，没有独立入栈，却依赖前半的栈帧弹栈。现合为真实 RunAnimScriptCommand 0x080A35AC–0x080A35EC（64 字节），保留所有原指令。第二处：funcmap 误把 BattleMainCB1 内部 0x08039B40 再列作解释器候选；实际 BattleMainCB1 为 0x08039B34–0x08039B84（80 字节），当前 C 函数体与固定 US 完全一致。只校正其映射及 cfg，不改 battle_main.c。两个伪入口在原 ROM 均无偶／奇指针字、实际重定位指针或任何可执行段中的直接 ARM／Thumb BL 目标；真实源码与完整栈流程相互印证。US funcmap 未改，不留别名。

本单元现为 78 个真实函数，保留 76 个既有 naked 实现和两个既有 C 空命令；77 个独立函数体在纯符号改名下相同，另一个完整解释器只合并旧误切片。原生函数符号总数 15939→15938，funcmap 地址分母 15990→15988，均为边界纠错，不是新增反编译或 ASM/C 转换。严格 C 地址分子仍为 10864，比例 10864/15988 = 67.95% 的变化仅来自分母校正；旧源码定义比例仍不可作为 ROM 完成度。

一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。所有已分配 ELF 头和游戏字节、全部旧类型对象保持；函数记录仅有已核验的名称与合并边界差别。1980 处本批实际调用／数据引用的源目标对及全工程 136984 个实际 ROM ABS32 字全部一致。正常 .d 跟踪私有表头及 graphics 声明，编辑资源来源不变。368 项回归无失败／错误／跳过，518 张地图／79 批既有审阅有效，检查器与故事结论未改，Makefile 未改，原有 LF 保持。

自然代码单元归属审阅累计 101；剩余具名选择器 .text 2369、.rodata 1425、.bss 271，裸 RAM 预留 350，物理输入 5182，带尺寸对象 24492，standalone JP asm 67；ld/sym 名字兼容赋值零。下一代码单元为 battle_anim_mons，从 0x080A5534 起；SRC／审计保持暂停。

### battle_anim_mons 自然顺序及 Makefile 自动发现

battle_anim_mons 的 128 个既有 C 函数按实际 JP ROM 地址重排源码定义，自然生成普通 .text 0x080A5534–0x080A8818（13028 字节），删除 128 个逐函数选择器和本文件 -ffunction-sections 特例。六个既有只读对象共 120 字节，按原 JP 声明顺序输出普通 .rodata 0x084FE664–0x084FE6DC，删除专用排序宏及其选择器。128 个预处理后函数体在必要语义改名下逐项相同，局部宏定义／取消定义的作用域保留；没有按编译输出排序、链接后改字节或退回原始资源。

修复了两处已被旧注释明确保留的错误接口名：0x080A67B4 实际初始化普通线性位移，应为 StartAnimLinearTranslation；0x080A6988 初始化 fast 线性位移，应为 InitAndRunAnimFastLinearTranslation。结合 JP 实际调用、回调及固定 US 实现核验后，同步修改声明和所有调用，目标地址不变。SetGreyscaleOrOriginalPalette 统一为 US 的 SetGrayscaleOrOriginalPalette；funcmap/cfg 按真实定义更新，不留兼容别名。调用文件 battle_anim_dark.c 原有混合 CRLF/LF 逐行保留，diff 仅三行实际改名。

sAnimTaskAffineAnim 恢复为本文件私有 EWRAM_DATA 指针，真实大小 4 字节，位于 0x020380E4–0x020380E8；原预留 16 字节的剩余 12 字节 0x020380E8–0x020380F4 仍未识别，明确留在上层 sym，未伪称为对齐或新增结构填充。后继独立 gWeather 的地址不变。所有旧类型对象的名称、地址、大小及绑定保持，仅新增这一真实 4 字节指针对象。

40 个函数的 ELF size 记录比旧值少 2 字节：逐项证实末个真实指令为返回／尾分支，被排除的是旧逐函数对齐钩子计入 .size 的 0000。全部原始指令、字面量和这两字节仍留在同一 ROM 位置；这是尺寸元数据纠正，不是功能或代码字节变化。实际函数入口总数仍为 15938，严格 C 地址仍为 10864/15988 = 67.95%，本批新增 C 实现为零。

Makefile 的 C、普通汇编、data、歌曲均由源码 wildcard/patsubst 收集；479 首歌曲不再依赖 sound/song_order.mk 的手写清单，删除该文件并同步 split_jp_songs.py 的生成／审计接口。ROM 歌曲排列由原有 song_order.ld 明确控制。普通汇编改为通用 %.o 规则，GNU as 的 --MD 自动记录真实 include/incbin 依赖，新增和改名源码无需另列对象。排除仅供 include 的 *.inc.c。删除自动 .d 已完整覆盖的 165 项地图布局及 14 项 C 前置依赖；保留实际生成器顺序和四个现存多输出源变体。其余模块尚需的子 section 编译选项／过渡对齐处理仍明确待清理，不能因此声称 Makefile 全面终态完成。

三类真实汇编探针通过：新增／改名自动发现、旧对象排除、嵌套 include 和 incbin 编辑触发增量重编译；实际构建对象集合仍为 854。一次锁内冷构建 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK；恢复行尾及函数间空行后仅补做对应增量比对，仍 OK。所有已分配 ELF 头和游戏字节一致，268 处本批入向引用地址对保持，全工程 136984 个实际 ROM ABS32 字零差异。368 项回归通过，518 张地图／79 批既有审阅有效，无检查器或剧情结论放宽。

自然代码单元归属审阅累计 102；剩余具名选择器 .text 2241、.rodata 1424、.bss 271，裸 RAM 预留 349，物理输入 5056，带尺寸对象 24493，standalone JP asm 67；ld/sym 名字兼容赋值仍为零。下一代码单元为 task，从 0x080A8818 起，须连同既有 COMMON 边界证据复核；SRC／审计保持暂停。

### task／战斗画面恢复／状态动画连续单元

按实际 ROM 顺序完整复核 task（14 个既有 C 函数，0x080A8818–0x080A8BBC）、reshow_battle_screen（7 个既有 C 函数，0x080A8BBC–0x080A9538）及 battle_anim_status_effects（12 个既有 C 函数，0x080A9538–0x080A9CD4）。33 个函数保持既有普通 .text 及原生顺序；修改单元的 26 个函数体逐字相同，画面恢复源文件保持不动。未因三个文件已有 C 或普通 .text 而跳过数据／状态／语义复核。

gTasks 恢复 US 同样的 COMMON_DATA struct Task gTasks[NUM_TASKS] = {0}，删除逐变量 .bss.gTasks 属性、used 和链接选择器。Task 头文件与固定 US 完全相同：16 项、每项 40 字节，640 字节自然 common_data 保持 0x03005B60–0x03005DE0。实编译对齐仅 4 字节，故前一 sound 状态末尾至任务数组的 7 字节不能全部解释为自然对齐；上层 sym 中原有 0x03005B59–0x03005B60 仍完整保留可见，未添加假的 aligned、填充字段或借用相邻状态。

状态动画的 27 个既有只读对象按 JP 源码声明顺序输出普通 .rodata 0x08517528–0x085176D4（428 字节），移除统一排序属性宏和具名链接选择器。精灵模板、帧／仿射动画、子精灵表及 JP 未用任务溢出文本的字节、大小、顺序和绑定保持；不改为原始 bin，不新增专用构建规则。12 个状态动画、14 个任务函数与固定 US 同名函数体在剔除排版／注释后相同。画面恢复的唯一文本差异是既有外部调用名 SetCB2ToReshowScreenAfterMenu 与 US 的 ActionSelectionCreateCursorAt；当前两个符号在 battle_controller_player 各有定义，不能机械互换。该依赖保留为目标文件整体语义复核待办，未宣称已消除。

清理 funcmap/cfg 的一个真实伪入口：sub_080A9C8C 是完整 Task_DoStatusAnimation 0x080A9C7C–0x080A9CD4 中的 ldrb，依赖前一条 ldr、函数开头栈帧和 r4 中的 taskId；并非函数入口。原 ROM 偶／奇指针字、全部输入重定位目标、所有可执行段 ARM／Thumb BL 目标均无该地址，且完整 C 函数与 US 一致。因此仅移除元数据中的错误切分，并校正三个 task.s 临时名及 cfg 的同址真实名称。原生函数记录仍 15938，严格 C 分子仍 10864，funcmap 地址分母 15988→15987，10864/15987 = 67.96% 的变化只来自测量纠错，本批新增 C 为零。

一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK；全部已分配 ELF 头和游戏字节、全部旧类型对象及 15938 项函数记录保持。2501 处本批入向引用地址对相同，全工程 136984 个实际 ROM ABS32 字零差异。368 项回归通过，518 张地图／79 批既有审阅有效；未改检查器／剧情结论，Makefile 通用规则直接适用，行尾保持。

自然代码单元归属审阅累计 105；剩余具名选择器 .text 2241、.rodata 1423、.bss 270，裸 RAM 预留 349，物理输入 5056，带尺寸对象 24493，standalone JP asm 67；ld/sym 名字兼容赋值仍为零。下一代码单元为 title_screen，从 0x080A9CD4 开始，须完整处理函数顺序及所有数据／资源／状态；SRC／审计保持暂停。

### title_screen 完整自然单元与资源归属

完整复核标题画面的 20 个实际函数，代码范围 0x080A9CD4–0x080AA8A0（3020 字节）。将此前追加到源文件末尾的 Task_TitleScreenPhase2 裸汇编移回阶段一与阶段三之间，保留原始指令、寄存器和字面量池；其他 19 个 C 函数的预处理语义不变。本文件完整输出普通 .text，删除 20 个逐函数选择器及 Makefile 的 -ffunction-sections 特例。第二阶段只被本文件引用，恢复 US 同样的私有回调声明；其指向阶段三的原始 0x080AA651 字改用真实 Task_TitleScreenPhase3 标签，同一 ROM 字节未改变。删除已失效的 asm/title_screen_phase2.s 路径说明；未新增 C 实现，也未新建汇编碎片文件。

JP 连续标题只读范围 0x085176D4–0x0851ADE8（14100 字节）原由 graphics.c 的三个子 section 和 title_screen.c 的两个子 section 交错拼接。本批将 13 项资源声明按实际 ROM 顺序归到私有 src/data/graphics/title_screen.h，由 title_screen.c 在常规表数据前包含，随后自然输出 30 个既有表对象，共 43 个对象、一个普通 .rodata；删除全部五个排序宏／具名选择器及 aligned(1) 特例。所有旧对象的名称、地址、大小、绑定和字节保持，无新增填充或输出排序。US 的公共标题资源仍位于 graphics.c，而 JP 的物理顺序交错；这里以一个实际主题编译单元和私有资源头表达 JP 边界，未伪称两版文件位置相同。PNG、PAL、tilemap 及原有生成参数全部保留，没有退化为原始字节数组。

标题单元无自有可分配 RAM 状态；其运行状态仍在 gTasks、gSprites 和已存在的共享背景／调色板数据中，不挪用相邻 owner。保留所有 JP 区域差异：版本横幅位置／尺寸、初始 BG2 X=-16、阶段三重置 X、背景及精灵调色板加载方式和第二阶段的原始寄存器流程。特别核实 gTitleScreenBgPalettes 的资源只有 0xC0 字节，但原 JP 指令确实复制 0x120 字节，后续 0x60 字节来自相邻 logo 数据；源码注释纠正为实际行为，未改成 US 的 15 个背景调色板或单独版本调色板。CB2_GoToBerryFixScreen 的旧 berry_fix_bg_hide 调用名仍待所属 berry_fix_program 单元核验，保持同一实际目标，不造别名。六处 cfg 陈旧名称按真实函数入口修正。

四个函数的 ELF size 比旧值少 2 字节：逐项核实末指令均为返回，旧过滤器计入 .size 的 0000 对齐改为函数间自然对齐。所有原始字节留在原地址；20 个入口及全工程 15938 项原生函数记录保持，仅这四项元数据尺寸变化。严格 C 仍为 10864/15987 = 67.96%，naked 地址仍 4960，本批新增 C 为零。

一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK；全部已分配 ELF 头和游戏字节、全部旧类型对象相同。74 处原有入向引用地址对保持，另将一个已有原始阶段三指针变成实际可审计的重定位；全工程现有 136985 个实际 ROM ABS32 字零差异。正常 .d 覆盖资源头、14 项生成资源和 13 个独立可编辑来源，不新增逐文件配方。368 项回归通过，518 张地图／79 批既有审阅有效；未改检查器或剧情结论，原有 LF 保持。

自然代码单元归属审阅累计 106；剩余具名选择器 .text 2221、.rodata 1418、.bss 270，裸 RAM 预留 349，物理输入 5033，带尺寸对象 24493，standalone JP asm 67；ld/sym 名字兼容赋值仍为零。下一代码单元为 field_weather，从 0x080AA8A0 开始，须连同其实际数据／天气状态／资源范围完整核验；SRC／审计保持暂停。

### field_weather／field_weather_effect 完整天气单元

按 JP ROM 顺序完整核验两个天气单元的 154 个既有 C 函数：field_weather 的 48 个覆盖 0x080AA8A0–0x080ABD34（5268 字节），field_weather_effect 的 106 个覆盖 0x080ABD34–0x080AE8F8（11204 字节）。两者原本已是普通 .text，本批没有跳过其数据、RAM、声明和引用审计，也未因恢复名称而计为新增 C。

移除 47 个 asm("旧链接名") 声明绑定，真实定义、头文件、天气回调表、overworld 汇编操作数及 funcmap/cfg 使用唯一语义名。雨／雷暴、水平／斜向雾以及 Sunny／Shade／Drought 的历史错位名称按实际函数体、回调状态及 US 契约对应，所有调用和数据指针仍落在原 JP 地址。69 个与 US 同样的私有辅助函数在遍历 854 个实际输入对象、确认无外部未定义符号引用后恢复 static。头文件仅移除无定义／调用的 GetSav1Weather 旧声明，现与固定 US 的 field_weather.h 完全一致。

所有 154 个原函数体保持。用真实 C 预处理器展开局部字段宏并规范数字表示后，153 个与 US 同名函数体一致；唯一差异 CreateFogHorizontalSprites 是 JP 复制已有只读 SpriteSheet、US 局部初始化同样 data/size/tag 三字段，已逐字段证实语义一致，保留 JP 指令。全工程 15938 个原生函数的入口、尺寸和代码字节在必要改名下均不变，没有 function size 修正或代码还原新增。

RO 恢复为两个自然单元：field_weather 为 0x0851ADE8–0x08526F2C（49476 字节、6 个对象），field_weather_effect 为 0x08526F2C–0x0852AB00（15316 字节、71 个对象）。源码将 gWeatherPtr 定义移至干旱查色表之后，将两项天气循环数组移至静态精灵表之后，实际声明顺序直接生成对应 ROM 顺序；删除全部六个排序宏和链接选择器。77 个旧类型对象的名称、地址、大小、绑定和字节保持。六项干旱颜色表和所有天气 PNG/PAL 继续走既有生成／依赖链，不退回未结构化 bin。

恢复完整 EWRAM_DATA Weather 结构 0x020380F4–0x02038844（1872 字节）及私有字段调色板 0x02038844–0x02038864（32 字节）；旧 0x200/0x260/0x2F0 三段人工预留正好对应 Weather 的 sprites、darkenedContrastColorMaps 和其余字段。真实编译 sizeof／字段偏移探针与 US 相同的结构声明互相验证，移除两个内部 gUnknown 标签，不造别名。异常天气 u8/u16 状态在 0x02038864/0x02038866 以自然类型对齐取代原预留。私有调色板类型指针恢复普通 .bss 0x03000F50–0x03000F54（4 字节）；原八字节槽的剩余 0x03000F54–0x03000F58 尚未识别，仍明确留在 sym，不能吞入指针或谎称对齐。先前的 0x020380E8–0x020380F4 未识别范围和后续 sActiveList owner 保持。

另清理 funcmap/cfg 中的 None_Main @0x080AAB4C 伪入口：该处实际是 Task_WeatherMain 0x080AAAAC–0x080AAB68 的退栈起点，恢复本函数保存的 r8/r9；完整 C 流程与 US 相同。原 ROM 偶／奇指针字、实际输入重定位和所有可执行段 ARM／Thumb BL 均不指向该点，实际空 None_Main 位于 0x080AAB88。只删错误元数据，funcmap 分母 15987→15986；严格 C 仍 10864，10864/15986 = 67.96%，不能称为新增反编译。

一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK；全部已分配 ELF 头、游戏字节和旧类型对象相同，仅新增五个有实际类型／布局证据的 RAM 对象。427 处本批入向引用地址对保持，全工程 136985 个实际 ROM ABS32 字零差异。正常 .d 跟踪主控 7 个、特效 9 个独立资源来源及真实头文件，Makefile 通用规则不变。368 项回归通过，518 张地图／79 批既有审阅有效；未改检查器或剧情结论，行尾保持。

自然代码单元归属审阅累计 108；剩余具名选择器 .text 2221、.rodata 1412、.bss 270，裸 RAM 预留 342，物理输入 5032，带尺寸对象 24498，standalone JP asm 67，naked 地址 4960；ld/sym 名字兼容赋值仍为零。下一代码单元为 field_screen_effect，从 0x080AE8F8 开始，仍须完整核验其函数、数据、资源和状态；SRC／审计保持暂停。

## 场景切换与战斗开始的自然归属（2026-12-03）

完整复核 field_screen_effect 的 77 个既有 C 函数和 battle_setup 的 98 个既有 C 函数，代码分别为 0x080AE8F8–0x080AFEEC（5620 字节）和 0x080AFEEC–0x080B1C58（7532 字节）。前者原有普通 .text 也重新核验；后者按实际 JP 入口顺序重排源码，移除 98 个逐函数选择器及本文件 -ffunction-sections。四个既有 inline 辅助定义没有独立 ROM 入口；179 个定义的预处理函数体在五项已核实改名后保持原逻辑，其中 178 个与 US 一致。剩余 Task_ExitNonAnimDoor 仍指向已证实的行走辅助 sub_08092CF8；当前同名 GetWalkNormalMovementAction 实际是另一种移动辅助，不能只为拼写对齐而重定向，完整命名／ABI 族留待所属 owner 收口。

两单元普通 .rodata 分别覆盖 0x0852AB00–0x0852AB24（36 字节、3 对象）和 0x0852AB24–0x0852B230（1804 字节、14 对象）：闪光半径／扫描线参数、五种战斗过渡表、七套训练家参数、重赛表及徽章标志保持真实顺序和字节，删除全部四项专用只读选择器。battle_setup 的 16 个有类型状态按 US 的 EWRAM_DATA 声明自然覆盖 0x02038868–0x0203889A（50 字节，含类型所需内部对齐），替代 16 个 .bss 选择器；13 个状态和两张闪光私有表经全部实际对象外部引用核验后恢复 static。0x0203889A–0x0203889C 的原边界尚未由后继 trainer_see 解释，仍明确保留，未添加填充字段或把未知字节并入状态。

纠正四处语义倒置：GetTrainerAFlag/GetTrainerBFlag 依实际读取的 opponent A/B 改名；SetTrainerFlag/ClearTrainerFlag 依实际 FlagSet/FlagClear 改名，同步脚本命令调用端。另将真实 0x080FB730 的毒伤任务查询恢复为 US 的 FldEffPoison_IsActive 和 bool32 公共声明，移除过时的末尾 bool8 声明。原 funcmap/cfg 把 0x080FA4A0 错标成毒伤查询；该实际入口是 IsComputerScreenCloseEffectActive，已用对应 JP/US 函数体及 ELF 边界核验后分别纠正两个入口。123 行 funcmap/cfg 修正追随真实定义，不按 US 地址或索引推名。

一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部已分配 ELF 头、游戏字节和既有类型对象保持，只有 15 项有依据的私有绑定变化；15938 个既有函数符号在五项改名后保持入口。20 项函数 size 元数据去除了已验证返回／尾跳转后的两字节零对齐，实际 ROM 字节未移除。483 处核心入向地址关系及一处毒伤查询引用保持；全工程 136985 个实际 ROM ABS32 字零差异。368 项回归通过，518 张地图／79 批既有审阅有效，未改检查器或剧情结论，原行尾保持。

本批未新增 C 实现：严格 C 仍为 10864/15986 = 67.96%，旧源码函数名库存为 10829/10896 = 99.39%，后者不代表 ROM 完成度。自然代码单元归属审阅累计 110；剩余具名源码选择器 .text 2123、.rodata 1408、.bss 254，物理输入 4918，裸 RAM 预留 342，带尺寸对象 24498；ld/sym 名字兼容赋值仍为零。下一连续代码 owner 为 cable_club，起点 0x080B1C58，随后 trainer_see 起点 0x080B3340；两者在下一阶段复核。

## 联机与训练家视线的自然归属（2026-12-03）

按实际 JP ROM 顺序完整复核 cable_club 的 60 个既有 C 函数（0x080B1C58–0x080B3340，5864 字节）和 trainer_see 的 36 个既有 C 函数（0x080B3340–0x080B4010，3280 字节）。纠正上一阶段将 0x080B1C58 误写为 trainer_see 起点的说明；实际先是 cable_club。前者原本已有普通 .text，仍完整审查；后者移除全部 36 个逐函数选择器和专用 -ffunction-sections，保留原生入口与代码顺序。

两个普通 .rodata 单元连续覆盖 0x0852B230–0x0852B258（40 字节）和 0x0852B258–0x0852B490（568 字节），合计 17 个类型化对象。联机人数文本、窗口模板和四行颜色名依 JP 的实际读取关系归回 cable_club；四个旧全局颜色字符串合为真实 const u8 sTrainerCardColorNames[][5]，删除无人引用的旧 extern。GetLinkTrainerCardColor 改用 sTrainerCardColorNames[numStars - 1]，清除跨 WindowTemplate 对象加 3 的地址构造，全部原指令和表字节相同。US 同名表为共享字符串指针表，JP 为内联定长名字，保留此真实类型差异。训练家图标的三个 INCGFX_U32 资源调用与 US 对应实现相同，图形、帧表、动画和精灵模板仍按原顺序发射，没有推广新的资产流程。

trainer_see 的五个 IWRAM 状态恢复与 US 相同的 COMMON_DATA 声明，一个 EWRAM 索引恢复 EWRAM_DATA。接入未改动的 US ramscrgen：sym_common.txt 按单元声明 .include，Makefile 等待 C 对象后生成 build/pokeemerald-jp/sym_common.ld，再由 IWRAM 布局包含；生成物随 make clean 清理并重新生成。US 工具按对象实际大小采用 4/8/16 字节对齐，准确复现五个对象的 0x03005DE0–0x03005E0D 地址。它解释并替代了这组原来的 16 字节手填间隔（含到下一对象的对齐）；EWRAM 单元四字节对齐同时解释原 0x0203889A–0x0203889C 和索引后的三字节间隔。六个状态的地址、类型和尺寸保持，无新填充变量、假别名或逐符号链接选择器。前方 task 的 0x03005B59–0x03005B60 边界仍未纳入本批，继续显式保留。

96 个既有函数中 95 个预处理函数体完全未变；唯一源码表达式改动是上述合法颜色数组读取，完整 ROM 字节相同。89 个预处理函数体与 US 同名函数一致，其余保留已确认的 JP 联机人数显示坐标、无线玩家名处理、联机关闭流程、等价条件括号以及三个尚待所属移动模块统一的真实辅助调用。现有 GetWalkNormalMovementAction 等名称与实际辅助族的错位不在本批机械改名或改目标。84 行 funcmap/cfg 元数据改为实际 JP 函数入口上的真实名称，不使用 US 地址推断。

一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部已分配 ELF 头、游戏字节、15938 项函数入口及六个 RAM 对象保持；11 个 trainer_see 函数的 ELF size 少 2 字节，仅去除了已核验的末尾零对齐元数据，原始字节仍在原址。所有既有类型对象保持，只有四个旧颜色对象合并为一张 20 字节真实矩阵。218 条相关入向地址关系保持；全工程 136961 个实际 ROM ABS32 字零差异。368 项回归通过，518 张地图／79 批既有审阅有效，未改审计器或地图语义结论，原行尾保持。

本批新增 C 实现为零：严格 C 仍为 10864/15986 = 67.96%，naked 地址 4960；旧源码库存 10829/10896 = 99.39% 不代表 ROM 完成度。自然代码单元归属审阅累计 112；剩余具名源码选择器 .text 2087、.rodata 1401、.bss 248，物理输入 4873，裸 RAM 预留 342，带尺寸对象 24495；ld/sym 名字兼容赋值仍为零。下一连续代码 owner 为 wild_encounter，从 0x080B4010 开始，仍须完整核验数据、状态、资源和调用，不能因已有 C 文件跳过。

## 野生遭遇完整数据单元的自然归属（2026-12-03）

完整核验 wild_encounter 的 34 个既有 C 函数及其调用、数据和状态。代码连续覆盖 0x080B4010–0x080B5270（4704 字节），原有普通 .text 保持；同一配置下 34 个预处理函数体与固定 US 参照一致，改动前后全部函数体相同，本批没有新增 C 实现或改变遭遇逻辑。公共 wild_encounter.h、可编辑 wild_encounters.json 和去掉临时 section 后的 JSON 模板均与固定 US 对应文件一致。

三个专用只读段合为自然 .rodata，按原 JP 顺序连续覆盖 0x0852B490–0x0852E73A（12970 字节、445 个类型对象）：世界地图遭遇数据 12072 字节／419 对象，Battle Pyramid 与 Battle Pike 数据 876 字节／24 对象，Feebas 记录与 Route119 水域分段表 22 字节／2 对象。JSON 保留世界 124 项、Pyramid 7 项、Pike 4 项，所有种类、等级、频率、map id、指针和哨兵不变；没有把未识别字节归入主题。末尾到后继单元的两字节正常对齐保持。

移除三个数据宏和两个状态专用属性。sWildEncountersDisabled 与 sFeebasRngValue 恢复 US 的 EWRAM_DATA 声明，自然生成 0x020388A0–0x020388A8 的八字节单元，真实 u32 对齐解释原三字节手填间隔；两个私有对象的地址、类型和尺寸完全相同。ld 只收集 wild_encounter.o(.rodata)，sym 只收集其 ewram_data，不保留逐状态选择器或新增填充对象。

修改真正的 wild_encounters.json.txt 生成源并由正常 jsonproc 重新生成受跟踪头文件，443 条声明仅去除 section 标记，全部初始化字段保持。原有 Makefile 的 JSON、模板、两个生成头、C 对象和依赖扫描链不需要新增例外；make clean 清理头文件后，完整构建已从 JSON 重建为同样输出，不依赖手工头文件。四行 funcmap/cfg 的历史 owner 或名称按实际 JP 函数修正，未改地址。

候选完成后的锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部已分配 ELF 头、游戏字节、15938 项函数的入口／尺寸／代码和全部旧类型对象均相同；644 条相关入向／出向地址关系保持，全工程 136961 个实际 ROM ABS32 字零差异。368 项回归通过，518 张地图／79 批既有审阅继续有效；未修改审计器或地图语义决定，原 LF 行尾保持。

严格 C 仍为 10864/15986 = 67.96%，naked 地址 4960，standalone JP asm 67；旧源码库存 10829/10896 = 99.39% 不代表 ROM 完成度。自然代码单元归属审阅累计 113；剩余具名源码选择器 .text 2087、.rodata 1398、.bss 246，物理输入 4870，裸 RAM 预留 342，带尺寸对象 24495；ld/sym 名字兼容赋值仍为零。下一连续代码 owner 为 field_effect，起点 0x080B5270，继续核对完整函数、数据、状态及资源生成链。

## 场景特效资源与接口的自然归属（2026-12-03）

完整核验 field_effect 的 225 个既有 C 函数，代码覆盖 0x080B5270–0x080B9710（17568 字节），普通 .text 保持。按实际 JP 源码、对象和 US 同名功能核验后，13 个内部旧导出恢复唯一语义名，删除相应 asm 绑定；170 个经全部实际对象确认无外部未定义引用、且 US 同样私有的辅助函数恢复 static，移除 112 条重复声明。没有新增 C 实现、裸汇编或逐文件编译选项。

四个专用只读段恢复为 field_effect.o(.rodata)，按 JP 顺序连续覆盖 0x0852E73C–0x085372B0（35700 字节、87 对象）：人物／治疗图形 29632 字节，场景招式光带／聚光与岩石碎片资源 5024 字节，命令分发表 32 字节，OAM、帧表、动画、精灵模板与运行时回调表 1012 字节。全部 22 项 INCGFX/INCBIN 调用与固定 US 对应实现一致，18 个独立 PNG、调色板和 tilemap 来源保留，正常 .d 与通用 Makefile 链覆盖全部依赖，未新增资源配方或回退字节数组。

gFieldEffectArguments[8] 按真实 s32 类型恢复所属文件的 EWRAM_DATA，地址 0x020388A8–0x020388C8；sActiveList[32] 恢复 US 的本文件私有数组，普通 .bss 覆盖 0x03000F58–0x03000F78。两者替代原始 sym 预留，新增且仅新增两个有类型 RAM 对象。编译器自然生成的 .bss 八字节对齐，准确解释此前 field_weather 后 0x03000F54–0x03000F58 的四字节空隙；删除旧“未识别”预留，没有引入填充变量或人为对齐属性。

熔岩道馆的 StartLavaridgeGym* 与 DoLavaridgeGym* 原来互换名称，却被注释为 JP 特例。现根据真实上升／落下状态机、US 同名函数和 metatile 条件，整链统一 field_effect、field_screen_effect 与 field_control_avatar 的四个入口及必要调用；实际 JP 入口和每条调用目标不变。相关三个编译单元的 225+77+41 个预处理函数体，除已证实的名称替换外全部保持。另移除八个外部移动／相机接口的本文件 asm 别名，改为直接使用当前真实导出；这些目标在所属移动模块的命名／ABI 全族审阅仍待完成，不机械改指向当前错误的 US 拼写导出。

纠正七个伪函数入口：0x080B52A0、0x080B5960、0x080B5AAC、0x080B6B0C、0x080B7F8C、0x080B8260、0x080B9370 均位于实际完整函数中的调用返回续点或依赖既有帧的尾声。完整函数 C/ELF/反汇编、全 ROM 偶／奇指针扫描、全部执行段 ARM/Thumb BL 扫描及对象重定位均无外部入口证据；保留原指令，只删除 funcmap/cfg 错误记录。另有 236 行真实函数名称／owner 元数据按实际入口修正。

一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部已分配 ELF 头、完整游戏字节和 15938 项函数入口／尺寸／机器码保持，仅有上述 17 项有依据的名称和 170 项私有绑定改变；87 个既有数据对象保持。2089 条相关引用关系全部闭合，其中 2050 条保留链接重定位；另 39 条同对象私有调用由汇编器直接编码，已逐条从实际 ET_REL 和 ROM 解码 Thumb BL，证明源／目标随同一 .text 自然移动。全工程 136961 个 ROM ABS32 字零差异。368 项回归通过，518 张地图／79 批既有审阅有效；审计器和语义决定未改，原行尾保持。

明确保留未解决项：CreateMonSprite_PicBox @0x080B56DC 的旧调色板 const volatile 声明／asm 表绑定未清除。五个普通 const/记录指针候选函数长度均为 98 字节，但仍有 4–24 个字节位置不同，已停止该函数试验并保留原高级化实现；未引入寄存器、额外填充、编译器补丁或新 volatile 规避。该点只证明原实现保持与字节一致，不计为源码语义修复完成；后续需从 agbcc 数据流和真实声明契约独立取证。

本批新增 C 为零。七项伪入口删除使 funcmap 分母 15986→15979，严格 C 仍是 10864 个地址，现为 10864/15979 = 67.99%；这是计量纠错，不是新增反编译。naked 地址 4960，standalone JP asm 67，旧源码库存仍 10829/10896 = 99.39%。自然代码单元归属审阅累计 114；剩余具名源码选择器 .text 2087、.rodata 1394、.bss 246，物理输入 4869，裸 RAM 预留 340，带尺寸对象 24497；ld/sym 名字兼容赋值仍为零。下一连续代码 owner 为 scanline_effect，起点 0x080B9710。

## 扫描线与选项菜单的连续单元归属（2026-12-03）

按实际 JP ROM 顺序完整核验相邻的 scanline_effect 与 option_menu：九个扫描线 C 函数覆盖 0x080B9710–0x080B9C08（1272 字节），24 个菜单 C 函数覆盖 0x080B9C08–0x080BAA0C（3588 字节）。两者已是普通 .text 也未跳过；全部 33 个预处理函数体保持，只将菜单的旧原始状态标识替换为真实 sArrowPressed。扫描线九个函数与固定 US 对照一致；菜单保留 JP 字体高度、固定坐标、配色和框架编号格式，不搬用 US 英文布局。

扫描线三个状态恢复 US 的 EWRAM_DATA 声明，保留 DMA 所需 ALIGNED(4)：3840 字节双缓冲在 0x020388C8–0x020397C8，28 字节 ScanlineEffect 在 0x020397C8–0x020397E4，停止标志在 0x020397E4。0x020397E8 原始四字节槽的实际消费者是菜单单字节 sArrowPressed，现恢复为 US 同样的本文件私有 bool8；全部实际对象确认无外部原始符号引用。两个单元边界使用 US ramscrgen 每单元四字节对齐的真实规则，替代两个手填三字节区间，保留下一未审阅 Pokedex 状态从 0x020397EC 起的范围，不把 bool 伪装成四字节对象。

选项菜单普通 .rodata 连续覆盖 0x085372B0–0x0853741E（366 字节、28 个实际对象）。按 JP 本地数据顺序将 22 个菜单文本从分散的 strings.c 选择器迁回主题文件，保留原全局标签和公共声明；所有字节、COLOR/SHADOW/EMOJI 控制符及 EOS 经真实对象和 ROM 核验保持。两项图形／调色板调用与 US 一致，仍由正常 INCGFX 和依赖链生成。四张私有指针／窗口／背景／色板表恢复 static，删除两个人工补位数组共五字节；编译器自然的表对齐产生相同原址空隙，没有补充字段或另造子 section。移除没有运行时调用的 ScanlineEffect_SetParams_Prototype 头文件遮蔽及多余重复 include。

本批发现并明确保留原版 JP 框架编号的边界缺陷。gText_FrameTypeNumber 是六字节样式前缀加 EOS；1–20 号框架均需两个字符位置和 EOS，共输出九字节。真实 ROM 的 FrameType_DrawChoices @0x080BA634 仅 sub sp,8，结束符写 sp+8，覆盖保存的传入 r8 最低字节；扩大为九字节会把两条栈指令改为分配／释放十二字节，改变原版行为并破坏匹配。因此保留原有八字节高级化实现并加 BUG 注释，不把本次结构整理当作行为修复，不使用额外填充、寄存器或汇编规避。

删除 30 个只读、三个 RAM 具名选择器，恢复两个 ewram_data 单元及一个普通 rodata owner；29 行 funcmap/cfg 名称或 owner 追随真实 JP 入口修正，没有删除真实函数或计作新增 C。一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部已分配 ELF 头、游戏字节和 15938 项函数入口／尺寸／代码保持；全部旧对象除四项私有绑定及两个人工补位移除外保持，仅新增真实单字节箭头状态。532 条相关引用关系保持，五个 RAM 基址的 179 处 ROM 指针命中均有对象重定位覆盖；全工程 136961 个实际 ROM ABS32 字零差异。368 项回归通过，518 张地图／79 批既有审阅有效；没有审计器或语义决定更改，原行尾保持。

本批新增 C 为零：严格 C 仍为 10864/15979 = 67.99%，naked 地址 4960，standalone JP asm 67，旧源码库存 10829/10896 = 99.39% 不代表 ROM 完成度。自然代码单元归属审阅累计 116；剩余具名源码选择器 .text 2087、.rodata 1364、.bss 243，物理输入 4839，裸 RAM 预留 339，带尺寸对象 24496；ld/sym 名字兼容赋值仍为零。下一连续代码 owner 为 pokedex，起点 0x080BAA0C。

## Pokedex 全编译单元的自然归属（2026-12-03）

完整审阅当前 Pokedex 的 132 个真实函数，代码覆盖 0x080BAA0C–0x080C1CBC，共 29360 字节；没有因为已经是普通 .text 而跳过。保留现有两项非 naked 定义及 130 项裸汇编，不新增 C 实现。VBlankCB_Pokedex、CB2_OpenPokedex、CB2_Pokedex 三个入口由实际 JP 的 OAM/调色板 VBlank、四态初始化及逐帧任务流程对照 US 确认；直接更新实际定义、所有本文件调用及 start_menu 的外部指针，不保留旧入口别名。funcmap 的 108 行只修正到实际原生绑定，其中三项已独立核验语义，其余 US 名称仍只是待复核候选，不能按 139 个 US 函数与 132 个 JP 函数的顺序直接套用。

只读数据按真实 JP 顺序恢复为一个普通 pokedex.o(.rodata)，覆盖 0x08537420–0x0854441C，53244 字节、499 个真实对象。19 个图形／调色板／tilemap 的正常 INCGFX 调用从 graphics.c 迁入主题单元，与捕获球合计 20 个表达式均与固定 US 的对应资源调用一致；保留可编辑源及正常生成链，不新增资源数组或重排产物。US 的资源集中在 graphics.c，JP 此区间实际把资源、排序表、OAM、动画、图鉴条目、脚印指针及检索菜单数据交错存放；迁移遵循这一本地连续归属，不冒称 US 原物理文件顺序。

四个私有数据头取消用于拼接的 POKEDEX_* 段属性，排序表、条目、脚印表和搜索参数按文件内自然顺序包含。删除捕获球后两字节人工补位数组；真实空描述使用与 US 同类的 ALIGNED(4) 边界，自然产生相同空隙。387 条 JP 描述及 387 条定长分类／条目记录均重新用实际 codec 和 preproc 逐项回编码，保留六字节无 EOS 分类字段、零填充、描述指针、体型及 JP 数值。文本／条目生成器同步发射普通声明，不再生成旧子段；实际正常命令 tools/generate_pokedex_data.py --check 通过，生成文件不是手工特例。日文假名检索范围及已高级化的窗口／菜单表保持。

四个原始 EWRAM 预留恢复为所属文件的私有真实声明：sPokedexView 指针 0x020397EC、sLastSelectedPokemon u16 @0x020397F0、sPokeBallRotation u8 @0x020397F2、sPokedexListItem 指针 @0x020397F4；普通 ewram_data 共十二字节，原来旋转值后的一字节由指针对齐自然解释。两种 pointee 保留真实结构标签而不虚构尚未高级化的堆对象字段。gUnusedPokedexU8 与 gPokedexVBlankCB 恢复 US 同类 COMMON_DATA，在 0x03005E10–0x03005E18 由 agbcc 的一字节 COMMON 槽四字节分配和函数指针四字节自然形成八字节输入。全部实际对象确认旧私有原始符号没有外部使用；新游戏对 gUnusedPokedexU8 的公共引用保持。六个裸预留标签退役，不删除或吞并后继 Trainer Card 状态。

一次锁内冷构建 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。完整 ROM、所有已分配 ELF 头／游戏字节、15938 项函数入口／尺寸／代码在三项真实改名归一后完全保持；原有带尺寸对象仅删除人工补位，新增六个真实 RAM 对象。2642 条相关入向／出向重定位关系保持，其中资源来源对象的迁移被明确追踪；153 个实际 RAM 基址指针逐字核验。另一个 gUnusedPokedexU8 数值匹配位于 gItemIcon_Repel 的 LZ77 载荷，经合法解压确认跨越两个图块字面值和一条回溯令牌，不是地址，未改动该无关资源。全工程 ABS32 实际 ROM 字核验无差异。

所有原行尾保持 LF。默认 Git diff 对重复裸汇编行与前置数据迁移出现大范围错配，逐函数 CPP 证明及 --minimal/--histogram 对照已保存；不是 CRLF 转换或整文件重写逻辑。已有函数和资源语义未新增；剩余原始函数名、PokedexView 堆对象字段及无引用空描述的最终私有命名仍需按后续独立证据完善，不能把本批普通段归位计作图鉴系统完整反编译。

368 项适用回归全部通过，518 张地图／79 批既有静态审阅继续有效；仅在原生 ROM、CPP 与全部引用均核实后刷新 182 项既有整文件依赖指纹，没有修改审计规则、降低门槛或增加语义决定。严格 C 为 10864/15979 = 67.99%，naked 地址 4960，standalone JP asm 67，旧源码库存 10829/10896 = 99.39% 不代表 ROM 完成度。本批新增 C 为零，自然编译单元归属审阅累计 117；剩余具名源码选择器 .text 2087、.rodata 1349、.bss 243，物理输入 4827，裸 RAM 预留 333，带尺寸对象 24501；ld/sym 兼容赋值保持零。下一连续代码 owner 为 trainer_card @0x080C1CBC。

## Trainer Card 与 Frontier Pass 连续编译单元归属（2026-12-03）

按 JP 原生代码顺序完整核验相邻的 trainer_card 与 frontier_pass：前者 77 个既有裸汇编函数覆盖 0x080C1CBC–0x080C49CC（11536 字节）；后者 40 个函数覆盖 0x080C49CC–0x080C682C（7776 字节），其中 38 个仍为裸汇编、两项非 naked 定义保持。117 个函数在已证实的符号改名、以及空头像回调的真实参数声明修正外，全部预处理函数体保持；没有因普通 .text 或现有 C 数据而跳过，也没有新增 C 实现。

两套系统的只读数据分别恢复一个普通对象输入：trainer_card.o(.rodata) 为 0x0854441C–0x085467E4，9160 字节、60 个原有对象；frontier_pass.o(.rodata) 为 0x085467E4–0x0854B1E4，18944 字节、52 个原有对象。20 个具名只读输入及其源码段属性退役，资源、调色板、窗口／背景模板、动画、翻转函数表、提示文本指针与地标按各自 JP 原始连续次序归入主题文件。Trainer Card 的 12 个公开资源、Frontier Pass 的 11 个公开资源从 graphics.c 迁回；两文件共 55 项正常资源表达式（52 个 INCGFX 与三个 INCBIN），全部与固定 US 的相应真实表达式一致。保留 PNG、调色板、二进制 tilemap 的可编辑来源及正常生成链，不增加提取物、临时分片或汇编输出重排。

JP 的 sTrainerCardFonts 两字节表位于坐标表前；若将后继 sTrainerPicOffset 原有四字节对齐一并删除，它和随后的设施类表会各提前一字节，导致三个实际字面量指针及数据改变。本批保留这一项既有对齐，改用正常 ALIGNED(4) 表达并附 JP 说明；其他冗余 aligned(1/4)/used 属性删除，后继设施表不再显式对齐。没有添加尾元素、填充字段、补位数组、另一个子 section 或伪造编译单元。此处只证明 JP 的实际位置及对齐约束，不宣称恢复了原始历史声明；JP 字体、三个不可见时间颜色、窗口宽度和坐标与 US 不同的原内容均保持。

EWRAM 0x020397F8–0x0203998C 现由 gTrainerCards[4] 与私有 TrainerCardData 指针 sData 自然产生，共 404 字节。真实 agbcc 独立 ABI 探针确认每张卡 100 字节、四张 400 字节，linkBattleWins/linkBattleLosses/playerName 字段偏移分别为 0x14/0x16/0x30；旧 gUnknown_203980C/gUnknown_203980E/gUnknown_2039828 恰在第一张卡内部，且无对象／源码引用，不能继续假作独立状态。保留现有 TrainerCard 结构、四张卡的协议尺寸及全部公开引用，没有为匹配添加字段。

紧随的 0x0203998C–0x020399A0 恢复私有 sPassData/sPassGfx/sMapData 三个指针及真实八字节 FrontierPassSaved（callback、cursorX、cursorY），共二十字节；原 JP 的取用偏移 0/4/6 与清零八字节指令均对应这些字段，与 US 同类结构一致。六个真正的 RAM 对象因此替代九个裸预留标签，不虚构各堆对象尚未高级化的内部字段；后继 Pokemon Storage 状态从 0x020399A0 起保持。

六个翻转状态回调根据 JP 实际清屏／扫描线、向下／向上形变、卡面重画、切面与结束行为，对照 US 恢复 Task_BeginCardFlip、Task_AnimateCardFlipDown、Task_DrawFlippedCardSide、Task_SetCardFlipped、Task_AnimateCardFlipUp、Task_EndCardFlip。保留它们既有正确的 bool8(struct Task *) 契约；经全部 854 对象确认没有外部使用后恢复私有绑定。Frontier Pass 的空头像回调与 US SpriteCB_PlayerHead 实际为空的实现一致，恢复对应名字、正确 sprite 参数及私有归属，删除不必要的函数指针强制转换和“JP 独有 dummy”误注。funcmap 58 行与 CFG 三行对齐真实原生定义；后者包括此前把玩家卡／联机卡生成入口写反的两项和头像回调名称。其余 US 名称候选仍未独立复核，不按函数顺序自动套用。

JP 原版从 gFrontierPassBg_Pal 的八个槽复制十三个槽，额外读取 160 字节；实际覆盖后继 Cursor、MapCursor、银／金奖章四张色板和 sMaleHead_Pal。US 也有十三槽读取，但 US 后继对象次序不同，不能直接复制“读到背景图块”的英文注释。本批记录 JP 实际覆盖范围，保留原始 LoadPalette 的 0x1A0 字节请求与全体对象字节，不扩大数组掩盖越界，不修改原版行为。

一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。完整 ROM、全部已分配 ELF 头／游戏字节及 15938 项函数入口／尺寸／代码在七项真实改名归一后保持；同时核对七项恢复私有的绑定，其他函数绑定不变。112 个原有只读对象的原址／尺寸／字节保持，仅新增上述六个真实 RAM 对象。1374 条相关入向／出向关系及 173 个实际 RAM／数组字段指针字均验证，全工程 ABS32 实际 ROM 字无差异；所有原行尾保持。

完整 368 项回归通过，518 张地图／79 批既有静态审阅继续有效；在 CPP、原生布局与引用闭包均通过后，仅刷新 172 个既有整文件依赖指纹，没有更改审计工具、规则或语义决定。严格 C 仍为 10864/15979 = 67.99%，naked 地址 4960，standalone JP asm 67；旧源码库存 10829/10896 = 99.39% 不代表 ROM 完成度，本批新增 C 为零。自然编译单元归属审阅累计 119；具名源码选择器 .text 2087、.rodata 1329、.bss 243，物理输入 4811，裸 RAM 预留 324，带尺寸对象 24507；ld/sym 名字兼容赋值保持零。当前普通输入说明的是布局改善，不表示其余原始函数名及所有堆字段已完成语义还原。下一连续代码单元为 pokemon_storage_system @0x080C682C；另有此前 Pokedex 的一项 CFG 名称漏同步，单独列为元数据复核后续项，不混作本批已完成。


## 已整理代码区间的 CFG 名称闭合（2026-12-03）

只读审计 0x080003A4–0x080C682C 的已有命名 CFG 入口，区分当前 ELF 标签、实际源文件归属与 US 同名定义。499 个唯一原生名称差异不是自动改名清单：只有在 JP 和固定 US 同一文件中存在实际定义、完整返回类型／参数和默认 JP 配置下预处理函数体 token 一致的条目，才允许同步；字符串、字符常量、数字、类型、运算符全部保留比较，不按掩码、地址或语义候选顺序套名。另用前一 Pokedex 整批证据及实际初始化调用链关闭 0x080BAC70 的 CB2_OpenPokedex 漏同步。

最终更新 375 个 CFG 名称，其中 374 个通过上述同文件 C 契约／函数体核验，一个为已独立确认的 Pokedex 初始化入口。九个原可匹配的条目因会新增 CFG 全局重名而暂缓；总计 124 个唯一原生名称差异仍待复核，另一个多真实名字入口及七个无精确函数符号的内部位置保持，不自动覆盖、删除或伪造兼容别名。该批是已有源码、原生入口与 CFG 的一致性修正，不计作 375 个新函数语义还原。

所有 CFG 地址、ARM/Thumb 模式、入口顺序、未选择条目和原行尾保持，没有新增名称冲突。CFG 不是当前构建和结构报告的输入；锁内 make compare 得到 pokeemerald_jp.gba: OK，已有 ELF、map 与 ROM 的 SHA-256 全部不变，故没有重复冷构建或重跑无关代码回归。之前 368 项回归与 518 图／79 批审阅所用编译源码及资源均未改变。

所有高级化与结构计数保持：严格 C 10864/15979 = 67.99%，naked 地址 4960、standalone JP asm 67；旧源码库存 10829/10896 = 99.39% 不代表 ROM 完成度。自然归属单元 119，具名选择器 .text 2087、.rodata 1329、.bss 243，裸 RAM 预留 324，物理输入 4811，带尺寸对象 24507，ld/sym 兼容赋值零。后续按实际地址顺序继续 Pokemon Storage；其余 CFG 差异保留待审，不能宣称整张 CFG 已完全语义统一。

## 宝可梦存储系统：完整编译单元与自然段恢复（2026-12-03）

本批覆盖整个 src/pokemon_storage_system.c：379 个实际函数，JP [0x080C682C,0x080D2564)，48,440 字节；其中既有 C 377 个、naked 2 个，全部保留，不计新增 C。按实际地址把 sub_080D19EC 放回 CheckFreePokemonStorageSpace 前面；移除该对象的 -ffunction-sections 及 379 个逐函数选择器，改为一个普通 .text 输入。必要前置声明取自既有完整定义，没有改函数契约。

只读数据严格覆盖 [0x0854B1E4,0x085567A4)，46,528 字节、225 个有尺寸对象。29 个旧只读输入（28 个具名选择器及一个普通输入）收敛为一个普通 .rodata。12 个原 graphics 公共图形／壁纸资源按 JP 实际连续主题归属迁入存储系统及 src/data/wallpapers.h，保留 US 原公共符号与全部 182 个对应 INCGFX／INCBIN 表达式、可编辑来源和正常生成链。US 此部分公共定义位于 graphics.c；本批按已核验 JP 连续主题归属恢复自然编译单元，不宣称原 JP 历史声明文件与 US 完全相同，也不把这个归属恢复计为高级化。

函数局部的 MonPlaceChange 分派表、inputFuncs 和九个光标常量仍保留局部作用域；按真实编译输出在源文件中安排只读声明，保留创建光标函数生成的 40 字节自动结构初始化常量。不把它们硬搬为原始字节、不改名新建子 section，也不运行输出排序。实际对象自然生成 .text 48,440、.rodata 46,528、ewram_data 144 和普通 .bss 392 字节。

21 个 EWRAM 状态按真实顺序与类型覆盖 [0x020399A0,0x02039A30)，一个 IWRAM 图标缓冲区覆盖 [0x03000F78,0x03001100)；删除 22 个具名 BSS 选择器及 EWRAM 链接脚本中的四处手工空隙，实际类型自然产生 3/1/1/2 字节对齐，没有添加填充字段或对象。22 个既有 RAM 对象的名称、地址、大小、绑定均不变。IWRAM 98 个 u32 的容量与 US 相同，既有 0x200 加载长度也保留，本批不作运行逻辑修补。

同步校正 252 条 funcmap 的 JP 实际原生绑定，第三列 US 名继续只是候选。删除 funcmap 和 CFG 中误列的 0x080CD538：它是 DoMonPlaceChange 调用返回后的 u8 归一化及同一栈帧退出续段，原生无独立 FUNC，所有对象重定位及整 ROM 对齐／未对齐指针候选均无独立入口引用。58 个函数的 .size 在普通段中不再包含末尾两字节零对齐；全 ROM 及原始跨度不变，不能误报为删去指令或新增 C。

已在隔离候选中证明全部 379 个完整函数体经去除局部 section 属性后 token 相同，保留类型、字符串、数值和操作符；所有函数入口／绑定与全部既有有尺寸对象不变。一次锁内 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK；完整 ROM、已分配 ELF 段头及全部游戏字节与基线相同。2,976 条相关引用、568 处 RAM 基址指针和全局 136,961 个 ABS32 ROM 字全部通过。正常 .d 直接包含 wallpapers.h 及真实存储图形依赖。LF 保持；Git 默认 Myers 对大量重复函数上下文的放大 diff 已与完整函数 token 和原生证据复核，未通过更改 Git 配置掩盖差异。

保留的两条 naked 为 sub_080C7470 和 sub_080D0EA4；其高级化、其余地址函数名的 US 语义恢复及堆内字段语义仍是后续工作，不能因自然段完成就宣称整个存储系统反编译完成。

完整 368 项回归通过，518 张地图／79 批既有静态审阅有效；在完整函数、原生布局、资源与引用证据通过后，仅刷新 174 个既有整文件依赖指纹，没有改变审计工具、门槛或语义决定。严格 C 10864/15978 = 67.99%，naked 地址 4960，standalone JP asm 67；分母减少一项来自删除已证实的内部续段，不是新增反编译。旧库存 10829/10896 = 99.39% 不代表 ROM 完成度。自然编译单元审阅累计 120；源码具名选择器 .text 1708、.rodata 1301、.bss 221，实际物理输入 4385，裸 RAM 预留 324，带尺寸对象 24507；ld/sym 名字兼容赋值保持零。普通输入对象 650/854 只说明输出段形式，不代表语义归属或高级化全部完成。下一连续代码单元为 pokemon_icon @0x080D2564；完整目标保持活动，SRC 与审计旧会话不恢复。

## 图标与连续地图交互单元：自然段及 RAM 归属（2026-12-03）

按 JP 实际地址完整核查五个连续单元，未跳过已有 C、普通 .text 或中间的邮件模块：pokemon_icon [0x080D2564,0x080D2B88) 23 个函数，script_movement [0x080D2B88,0x080D2FB8) 19 个，fldeff_cut [0x080D2FB8,0x080D3C0C) 17 个，mail_data [0x080D3C0C,0x080D4058) 12 个，map_name_popup [0x080D4058,0x080D452C) 7 个，共 78 个既有 C、8,136 字节。五个完整 .text 原本已普通输出，本批保留并复核所有函数、内嵌常量和真实引用；邮件没有必要的源代码修改，不制造单独提交或形式 diff。新增 C 为零。

三个连续只读主题按真实顺序恢复：pokemon_icon [0x085567A4,0x08557164) 2,496 字节／15 个对象，fldeff_cut [0x08557164,0x085571E0) 124 字节／7 个对象，map_name_popup [0x085571E0,0x0855A094) 11,956 字节／14 个对象。移除五个具名 RO 选择器与五套包装宏，恢复三个普通 .rodata。将图标三个调色板构成的既有公共数组从相邻 graphics owner 迁回图标主题，保留公共名字、JP 三个调色板数量及所有 22 个 US 对应 INCGFX 表达式／可编辑来源。没有移动位于其他物理 owner 的居合斩公用效果图片。保留 JP 地图主题表顺序、字体与八条金字塔日文字符串及原有 EOS／对齐。

还原七个真实私有 RAM 对象：script_movement 的 16 项脚本指针表在 0x02039A30、64 字节；居合斩分配得到的精灵 ID 缓冲指针在 0x02039A70、4 字节；地图名任务 ID 在 0x02039A74、真实 u8 一字节；居合斩三个 u8 状态在 0x03001100/1101/1102，bool8 sHyperCutTiles[25] 在 0x03001108。实际原生 .bss 为 33 字节、对齐 8，自然产生第三个字节与数组之间的五字节空隙。两处普通单元末端按固定 US tools/ramscrgen/main.cpp 的每 include ALIGN(4) 规则补齐三字节边界；保留下一背包口袋表 0x02039A78 与下一 script_menu 状态 0x03001124，不增加 padding 字段／数组，不把未知后继内容吸入本单元。

脚本移动仍有旧解冻接口 UnfreezeEventObject。经实际完整函数体、参数契约和 US UnfreezeObjectEvent 一致性核验，将实际定义、全部普通调用、item_use 的内嵌汇编 BL、CFG 与 funcmap 同步为唯一 UnfreezeObjectEvent；现有公共头原本已声明这个 US 名。没有建立新别名、包装入口或改变调用地址。同批同步紧邻公共调用者 UnfreezeObjectEvents @0x08096EEC 的旧 CFG 拼写 UnfreezeEventObjects；实际函数名、void(void) 契约及完整函数体均与 US 一致，仅 CFG 名称更正，已验证 ELF／map／ROM 哈希未变。这关闭了一条此前单独记录的 CFG 名称差异，未改编译输入。另三个依赖 C 单元全部 957 个函数体与主单元 78 个函数体在这一唯一符号重绑定后 token 一致；保留类型、字符串／汇编、数值和操作符。20 条 funcmap 的 JP 原生绑定同步；其余 US 候选不宣称完成语义复核。

954 条入向／出向重定位完整保持，包含 src/item.o 的 gBagPockets 基址减 8 派生锚点：常量数值恰等于 0x02039A70，但真实表达式是 gBagPockets[ItemId_GetPocket(itemId)-1]，机器码先加 pocketId×8 后读取，不是居合斩状态的直接跨模块访问。源代码、US 对照与原生指令已独立取证；保留该重定位和后继口袋表，不因数值相等就误改 owner。

对整 ROM 扫描七个 RAM 起点，25 处实际 ABS32 字全部通过。另 134 个数值相同的窗口经逐项格式核验分类：79 处有效 LZ10 图形流字节（76 个独立实际资产，完整有界解压、回溯范围和输出长度成立，并有真实源声明）；52 处按 asm/macros/map.inc 结构核对的事件字段／记录交界（包括 ROM 脚本指针高字节与下一事件坐标交错的窗口，逐项保留 JSON 与生成行／字段位置）；两处实际 u8／s16 数值表已从源码初始化值逐字节回编码；一处跨 setescapewarp 坐标立即数与 return 指令。没有将非对齐命中直接忽略，没有修改这些既有资源。它们是非指针字节窗口，而不是七个新状态的隐藏地址依赖。

整批只有一次锁内 make clean && make -j16 && make compare，结果 pokeemerald_jp.gba: OK。整 ROM、已分配 ELF 段头／字节、全部 15,938 个函数的入口／尺寸／字节和绑定（仅证明过的一项 US 名重绑定）及全部既有有尺寸对象保持；新增七个有原生大小和私有绑定的真实 RAM 对象。正常生成链和完整函数体复核均通过，全部原始文件保留 LF。

图标 PaletteTable 仍按 JP 原版及 US 同一源码保留六项，其中只有三个真实色板，后三项两边均已注明无效且未使用。原生指针逐项核验后，JP 的后三项落在紧随其后的 gMonIconTable 字节中；没有扩展色板数组，也没有把这种既有表示作为新安全 C 或任意地址偏移的模板。该既有无效／未使用关系仍需在将来的动态边界审查中单独说明，不能宣称已获得安全新增色板的能力。

完整 368 项回归通过，518 张地图／79 批既有静态审阅有效；在完整源码、原生布局、引用和所有数值候选分类证据通过后，仅刷新 308 个既有整文件依赖指纹，没有改变审计工具、门槛或语义决定。严格 C 10864/15978 = 67.99%，naked 地址 4960，standalone JP asm 67；旧库存 10829/10896 = 99.39% 不代表 ROM 完成度，本批新增 C 为零。自然编译单元审阅累计 125；具名源码选择器 .text 1708、.rodata 1296、.bss 221，实际物理输入 4387，裸 RAM 预留 317，带尺寸对象 24514；ld/sym 名字兼容赋值保持零。普通输入对象 653/854 只说明段输出形式，不代替全工程归属或语义完成率。下一连续代码单元为 item_menu_icons @0x080D452C，完整目标继续活动；不恢复旧 SRC／审计会话或工作树。

## 道具菜单、精灵运动与道具数据的连续自然归属批次（2026-12-03）

按 JP 真实代码顺序完整核验 item_menu_icons（0x080D452C–0x080D4A30，21 个已有 C 函数）、battle_anim_mon_movement（0x080D4A30–0x080D5DD8，34 个）和 item（0x080D5DD8–0x080D6E94，50 个）。三单元共 105 个原生入口、10,600 字节代码；已经普通输出的 .text 与 item .rodata 同样检查，没有因文件存在或已写成 C 而跳过。本批没有新增 C 还原。

将两组强制 RO 宏与链接选择器移除，恢复两个对象的普通 .rodata；现有自然源序列保持 JP 原布局。三段数据分别为菜单图标 0x0855A094–0x0855A958（2,244 字节、46 个对象）、运动模板 0x0855A958–0x0855A9D0（120 字节、5 个对象）、道具表和描述 0x0855A9D0–0x085609D0（24,576 字节、311 个对象）。已高级化的结构、动画表及源资源保留，没有退回 bin、加入排序、拆分尾段或新子 section。

将 0x02039A78–0x02039AA0 的实际五项 BagPocket 数组恢复为 src/item.c 中的 EWRAM_DATA gBagPockets[POCKETS_COUNT]。真实 agbcc ABI 探针验证记录大小 8、capacity 偏移 4、总长 40；移除旧 gUnknown_2039A78 预留及 C 宏替身，同步三个 item_menu 汇编文字池引用。正常 RAM 输入自然产生原有地址和长度，后继 Contest 状态不移动。既有 CountTotalItemQuantityInBag 的 gBagPockets-8 数组索引基址保持；它数值上等于前一 Cut 状态地址，不能误判为直接读取 Cut 状态。

14 个道具访问 API 的完整参数、返回类型和函数体已分别与实际 US 定义核验，将 ItemId_Get* 统一为 GetItem*。同批修改公开头文件、全部 C/内嵌汇编调用、JP funcmap 与 CFG，不留兼容别名。16 个依赖源码只发生已证实的符号替换；全批共 2,141 个完整预处理函数体保持每个有效 token。两个已有原生导出不是独立 C 定义：GetMonData2 位于 GetMonData3 内部，TryPutTrendWatcherOnAir 是 tv.c 的已有汇编别名；均按真实源码 owner 核对全体函数体和原生入口，后者不在本批内，不能误报为已清除。

377 项 gItems 记录均按实际 40 字节 ABI 检查，名称字段宽 9，EOS 与其后的原始填充保留；描述指针均指向真实 RO 文本对象且以 EOS 结束。src/data/items.h 与 item_descriptions.h 未改写。四项本地资源表达式与 US 实际源码一致，旋转球与樱子果素材及正常生成链保留；远处共享背包图形不擅自迁入。本批不声称已完善 item_menu 的共享堆视图或后续 Pyramid 的暂存状态命名。

JP funcmap 的 17 条绑定改为当前真实入口名；0x080D4F10 经完整原生函数、反汇编、所有对象重定位及未对齐 ROM 指针窗口核验，是 AnimTask_ShakeAndSinkMon 内的返回段，不是独立函数，删除其错误清单项。不存在相应 CFG 入口；真实函数和游戏字节不变，严格 C 分母变化属于测量纠错。

唯一一次加锁 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。全部 15,938 个原生函数的地址、尺寸、字节和绑定在 14 项真实更名后保持；所有已分配 ELF 段头与字节、旧带尺寸对象保持，只增加一个真实全局 40 字节 RAM 对象。2,202 条相关重定位关系、136,961 个全局 ROM ABS32 字和 14 个 BagPocket 实际指针均通过，没有未分类数值 RAM 候选。所有源文件保持原有 LF。

完整 368 项回归通过，518 张地图／79 批既有静态审阅有效。仅在完整源码、原生布局和引用验证通过后刷新 356 个既有整文件依赖指纹，没有改变审计工具、门槛或语义决定。严格 C 10864/15977 = 68.00%，naked 地址 4960，standalone JP asm 67；旧库存 10829/10896 = 99.39% 不代表 ROM 完成度。本批新增 C 为零，分母纠错不计作函数还原成果。自然编译单元审阅累计 128；具名源码选择器 .text 1708、.rodata 1294、.bss 221，实际物理输入 4388，裸 RAM 预留 316，带尺寸对象 24515；ld/sym 名字兼容赋值保持零。普通输入对象 655/854 只说明段输出形式。下一连续代码单元是 contest @0x080D6E94，已保存完整单元初始清单：200 个原生函数、195 个已有 naked 定义、九项 RO 子段及 21 项 RAM 子段均须核验，不能只清理 ld 外观。完整目标继续活动，不恢复旧 SRC／审计会话或工作树。

## 华丽大赛完整单元的自然数据与 RAM 归属（2026-12-03）

连续处理 src/contest.c 的全部 200 个真实原生函数，范围 0x080D6E94–0x080DEFF0（33,116 字节）；其中 5 个已有普通 C、195 个已有 naked 汇编，定义区域原文及全部预处理函数体均保持不变。已有普通 .text 也经过核验，不将该批计为新增 C。

该单元原先把对手数据和文本表头文件放在顶部，依靠九个 RO 子段在 ld 中强行恢复顺序。本批将私有数据头移到实际源码序列：图形 → contest_text_tables.h → 界面 → contest_opponents.h → 闪烁效果 → 兴奋度表，与 US 同类组织和 JP 实际物理次序相符。移除九套 section 宏和九个选择器后，仅使用 src/contest.o(.rodata)，自然输出完整 0x085609D0–0x08562989（8,121 字节、50 个带尺寸对象）。两份已经高级化的数据头、默认获胜者、96 条对手记录及 JP 字符串、布局和填充保留，未退回 bin 或改写成强制拼接。

21 个 RAM 声明均逐项与实际 US 同名定义核验：20 个 EWRAM_DATA（含私有 sContestBgCopyFlags）自然覆盖 0x02039AA0–0x02039BFE；gContestRngValue 使用 COMMON_DATA，仍为 0x03005E18–0x03005E1C。去掉每变量 .bss.*、aligned/used 排序属性和逐项链接选择器。指针对齐及 ContestWinner 的真实四字节对齐自然解释原来的两字节、三字节内部空隙；单元尾部按 US ramscrgen 规则 ALIGN(4)，解释另两字节边界。没有人为填充字段或数组，后续 shop 的首对象地址保持。所有 21 个 RAM 对象的名称、地址、尺寸和绑定均未改变。

唯一直接资源表达式 sText_Pal 的 INCGFX 调用与实际 US 源码相同，正常图形源和构建链保留；原本由远处共享资源 owner 提供的图像不强行搬入。146 条 funcmap 第二列从过期文件名、地址后缀或候选语义名改为当前实际原生导出，第三列 US 名称仅保留为候选，未按索引或地址猜测命名。当前所有真实函数与引用保持，原有未还原函数名也不伪装为已完成语义命名。

唯一一次加锁 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。完整 ROM、全部已分配 ELF 段头与字节、15,938 个原生函数的地址/尺寸/字节/绑定和全部既有带尺寸对象一致，没有新增或删除真实对象。2,565 条相关引用、136,961 个全局 ROM ABS32 字和 715 个实际 Contest RAM 指针通过；数值扫描无未分类候选。源文件原有 LF 保持。

完整 368 项回归通过，518 张地图／79 批既有静态审阅有效。在完整源码、原生布局和引用验证通过后，仅刷新 79 个既有整文件依赖指纹，没有改变审计工具、门槛或语义决定。严格 C 10864/15977 = 68.00%，naked 地址 4960，standalone JP asm 67；旧库存 10829/10896 = 99.39% 不代表 ROM 完成度。本批新增 C 为零。自然编译单元审阅累计 129；具名源码选择器 .text 1708、.rodata 1285、.bss 200，实际物理输入 4361，裸 RAM 预留 316，带尺寸对象 24515；ld/sym 名字兼容赋值保持零。普通输入对象 656/854 只说明段输出形式。后续按真实代码顺序从 shop @0x080DEFF0、fldeff_escalator @0x080E0834 继续，已保存 CodeGraph 与完整原生输入清单；不因已有 C 或普通 .text 跳过审阅。完整目标继续活动，不恢复旧 SRC／审计会话或工作树。

## 商店、扶梯、树果与脚本菜单连续自然归属批次（2026-12-03）

完整核验相邻四单元：shop 0x080DEFF0–0x080E0834（57 个已有 naked 函数）、fldeff_escalator 0x080E0834–0x080E0B04（6 个已有 C；末函数结束于 0x080E0B02，其后两字节为该普通 text 输入的原有对齐）、berry 0x080E0B04–0x080E12C8（33 个已有 C）、script_menu 0x080E12C8–0x080E2244（28 个已有 C）。共 124 个原生函数、12,884 字节普通 text，所有原始函数体与预处理函数体逐项一致；ScriptMenu_HidePokemonPic 的函数指针返回声明也单独准确解析，没有跳过入口。本批没有新增 C 还原。

移除七套只读 section 宏与选择器，按各文件原有自然源序列输出普通 .rodata：shop 0x0856298C–0x08562A3E（178 字节、10 个对象）、扶梯 0x08562A3E–0x08562A68（42 字节、7 张元图块表）、berry 0x08562A68–0x085636B8（3,152 字节、89 个对象）、script_menu 0x085636B8–0x08564698（4,064 字节、111 个对象）。保持已经高级化的 JP 树果名称、说明、结构表、多项选择菜单和文本指针。历史树果导入注释不表示正常构建会重新生成该 C 源码。

商店六个实际状态恢复为 static EWRAM_DATA／EWRAM_DATA，自然输出 44 字节于 0x02039C00–0x02039C2C，保留全部记录和指针；sItemNames 的零指针初始化用 US 原有的 {0}。gMartPurchaseHistory 的真实数组布局自然解释旧三字节占位，不新增对齐字段。扶梯任务 ID 按实际 US 声明恢复为私有 EWRAM_DATA u8，于 0x02039C2C 占一字节；删除原四字节 raw 预留，正常单元尾 ALIGN(4) 接到 0x02039C30。七张扶梯表恢复为 US 的 static const，完整重定位审计证实没有外部对象依赖其全局导出。

script_menu 的 sProcessInputDelay 为私有 EWRAM 单字节，尾部使用正常单元 ALIGN(4)；sLilycoveSSTidalSelections[7] 恢复为 US 的普通未初始化私有数组，实际普通 .bss 长 7、对齐 4，地址仍为 0x03001124。其后 0x0300112B–0x03001130 的五字节旧预留保持可见，尚未核实下一个真实 owner，不能伪装成数组字段、自然尾填充或已完成归属。JP 菜单显式字距/行距接口和既有行为均保留。

27 条 funcmap 绑定改为实际原生导出，US 语义候选没有按地址直接晋升为确认命名。唯一一次加锁 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。完整 ROM、已分配 ELF 段头和字节、15,938 个原生函数的入口/尺寸/字节/绑定一致；原有对象仅七张扶梯表按确认的 US 私有范围改为 local，地址/尺寸/内容不变，并增加一个真实私有任务字节。1,495 条相关引用、136,961 个全局 ROM ABS32 字和 61 个实际 RAM 指针通过。唯一额外 RAM 数值窗口位于轮盘 sWheelIcons_Gfx 的 LZ10 流，逐字节分类为像素、标志数据，完整有界解压到 3,072 字节通过，不作为指针误报或擅自丢弃。全部源文件保持原有 LF。

完整 368 项回归通过，518 张地图／79 批既有静态审阅有效。在完整源码、原生布局和引用验证通过后，仅刷新 197 个既有整文件依赖指纹，没有改变审计工具、门槛或语义决定。严格 C 10864/15977 = 68.00%，naked 地址 4960，standalone JP asm 67；旧库存 10829/10896 = 99.39% 不代表 ROM 完成度。本批新增 C 为零。自然编译单元审阅累计 133；具名源码选择器 .text 1708、.rodata 1278、.bss 192，实际物理输入 4354，裸 RAM 预留 315，带尺寸对象 24516；ld/sym 名字兼容赋值保持零。普通输入对象 660/854 只说明段输出形式。后续按代码地址顺序从 naming_screen @0x080E2244、money @0x080E4908、contest_effect @0x080E4BF0 继续；已保存 CodeGraph 和完整原生清单。紧随上述 IWRAM 空隙的 gUnknown_3001130 当前引用来自 record_mixing，须在真实 RAM owner 阶段进一步取证，不能误归 naming_screen。完整目标继续活动，不恢复旧 SRC／审计会话或工作树。

## 命名界面、金钱与华丽大赛效果的自然编译单元布局（2026-12-03）

按 JP 连续代码顺序完整核验 naming_screen（0x080E2244–0x080E4908，120 个原生函数）、money（0x080E4908–0x080E4BF0，15 个）和 contest_effect（0x080E4BF0–0x080E63C4，51 个）。共 186 个完整函数、16,768 字节代码；所有原始函数体和预处理函数体逐项保持。现有 118 个 naked 函数保留，本批没有新增 C 高级化。

命名界面 0x08564698–0x08565F90 的 110 个对象原先分散于 naming_screen、graphics、strings、text_input_strings 四个对象，靠 28 个 RO 选择器交错拼接。逐对象取证后，将其完整已有定义按 JP 物理顺序迁至私有 src/data/naming_screen.h，由 naming_screen.c 正常包含，形成普通 .rodata 的 6,392 字节单一输入。所有公共符号、声明类型、初始化值、JP 文本控制字节、图片/调色板/tilemap 源及原有 INCGFX 表达式保留。全 ROM 不限对齐地扫描整个目标区间，139 个真实指针均来自 naming_screen；另外七个数字窗口逐项证明为五项有界 LZ10 资产流和两段压缩叫声样本，不存在未分类数值窗口。这是有 JP 边界和实际使用依据的主题归属重建，不声称已获得任天堂原始源码文件名，也不使用 US 地址划界。US 继续提供命名、接口、声明与构建风格参照；归并不以 US 文件名代替 JP 的实际范围证据。

**保留的未完成项**：原有 sNamingScreenSpritePadding[32]（0x08565078–0x08565098）和 sUnusedNamingScreenMenuData[52]（0x085654F0–0x08565524）均为既存零数据，未证实原始用途。本批原样迁移并在新数据头标注未知，没有新增 padding 对象、字段、强制对齐或压缩后补正，也不将其解释为已完成资源语义还原。text_input_strings.c 仍有 Easy Chat 的四行键盘文本，实际核验后留在原 owner，不能因迁出命名界面行就删除整个文件。

money 的 60 字节、6 个 RO 对象恢复普通 .rodata。命名界面指针按 US 原声明恢复 EWRAM_DATA，仍在 0x02039C34；金钱窗口 ID、标签精灵 ID 按 US 原声明恢复两个真实私有 EWRAM 字节，仍在 0x02039C38/39，替代两个 raw 预留，以正常单元 ALIGN(4) 接到后继 0x02039C3C。没有为了布局添加字段或数组。

contest_effect 的 51 个完整函数定义在源码中按 JP 实际顺序排布，移除专用 -ffunction-sections 编译参数和全部 51 个逐函数链接选择器，正常使用 src/contest_effect.o(.text)。其 3,288 字节、4 个 RO 对象也恢复普通 .rodata。没有对编译输出排序、链接后补丁或增加临时拆分文件。九个 FUNC 尺寸记录比旧分段方式少两字节：每项末尾 Thumb 分支及完整 ROM 均核验，减少的只是旧 .size 所包含的零对齐字节；实际字节、所有函数入口和绑定不变。97 条 funcmap 绑定仅校正到现有真实导出，不把 US 候选名称当作已证实语义名。

唯一一次正常加锁 make clean && make -j16 && make compare 得到 pokeemerald_jp.gba: OK。完整已分配 ELF 段头与字节、原有带尺寸对象保持，只增加两个真实金钱状态字节。1,068 条相关引用中，1,045 条仍有 ET_REL 重定位，23 条因同对象普通代码段而由汇编器直接解析。对后者，以保存的修改前源码和原编译参数重建基线对象，先证实与修改前全部原生函数、尺寸、绑定、对象、段头及 ROM 完全一致，再读取原 R_ARM_THM_PC22 符号和隐式加数；与当前对象及实际 ROM 的 Thumb BL 逐条解码结果一致，没有把旧清单未解码的目标 0 当作通过。另有 67 个 RAM 指针和 136,961 个全局 ROM ABS32 字通过。

整个命名区间的七个额外数值窗口已经独立分类：五项图形经有界 LZ10 解压、原始资产定义和编码对象边界确认；两项叫声经实际 incbin 文件/ROM 全段、WaveData 头和有界差分解码确认，并与项目 aif2pcm 实际样本负载交叉核对。既有工具导出 AIFF 的 COMM 帧数比实际负载多一帧，该工具元数据差异单独记录，没有改动音频或工具，也没有把容器声明错误当作解码通过依据。

源文件保持原有 LF。地图证据只在完整源码、原生输出、重定位和分支验证通过后更新：刷新 231 个既有整文件指纹，并为原先依赖四个旧 owner 文件的 79 批增加新数据头的明确依赖，从而保持转移后覆盖并使后续头文件变化能触发失效；没有新增语义决定或降低审阅门槛。

完整 368 项回归通过，518 张地图／79 批既有静态审阅有效。严格 C 10864/15977 = 68.00%，naked 地址 4960，standalone JP asm 67；旧库存 10829/10896 = 99.39% 不代表 ROM 完成度。本批新增 C 为零，自然代码单元审阅累计 136；具名源码选择器 .text 1657、.rodata 1248、.bss 191，实际物理输入 4278，裸 RAM 预留 313，带尺寸对象 24518；ld/sym 名字兼容赋值保持零。普通输入对象 663/854 只说明段输出形式，未确认零数据用途和整个项目的细粒度语义归属仍不能据此视为完成。后续按代码地址顺序从 record_mixing @0x080E63C4（42 函数，至 0x080E82DC）继续，结合真实对象和引用追查之前保留的 IWRAM 空隙。完整目标继续活动，不恢复旧 SRC／审计会话或工作树。

## Record Mixing 完整代码、只读数据与 RAM 自然归属（2026-12-03）

完整复核 src/record_mixing.c 的 42 个函数，实际代码半开范围 [0x080E63C4,0x080E82DC)，共 7,960 字节；原有 40 个 naked 与 2 个 C 函数的原始／预处理后完整函数体，仅发生 17 个已证实状态名替换，没有新增 C 还原。funcmap 的 18 个绑定按实际原生导出纠正，不以 US 索引猜配函数。

将原先位于 strings 的两项 JP 记录混合提示文本，与原有五张 u8 排列表按 ROM 原序集中到 Record Mixing 的普通 .rodata：[0x08566CA4,0x08566D05) 共 97 字节、7 个真实对象。删除两项具名只读选择器及其 section 宏，不改变 JP 文本、控制码和结束符。全 ROM 按所有字节偏移扫描该范围的指针候选，7 个真实指针均来自 Record Mixing，无未分类数值窗口或其他对象的指针使用。

17 个原始 RAM 预留替换为本文件真实私有声明：IWRAM 普通 .bss [0x03001130,0x03001174) 共 68 字节，EWRAM [0x02039C3C,0x02039CBC) 共 128 字节。所有 17 项名称和声明类型逐一对照固定 US 源码，并按 JP 指令的字节／字访问、保存块实际偏移和伙伴数组最多 3 项的循环核验；实际 agbcc 和 JP 头文件编译证实托管屋邮件结构为 120 字节，成员偏移 112/116，Hall 指针数组为 3×4 字节。版本化 union PlayerRecord 只作真实不完整类型前置声明，未伪造包结构或以填充字段制造匹配，仍由既有汇编处理实际版本布局。

本次实际普通 .bss 的原生对齐为 8：紧邻 Script Menu 的 7 字节对象结束于 0x0300112B，下一单元自动对齐至 0x03001130，据此移除此前保留的显式 5 字节间隙。Ready 字节后 3 字节、随机和字节后 7 字节均来自真实声明自然输出；没有新增对齐属性、占位对象或强行拼接子 section。删除 17 个旧地址名预留并同步引用，保留 Sound Check 及其他尚未证实区域。

先完成私有整版、源码／预处理体、ABI、引用及自然段门禁，再执行一次锁内 make clean && make -j16 && make compare，得到 pokeemerald_jp.gba: OK。正常冷构建的完整 ROM、所有分配段头与字节、15,938 个原生函数入口／大小／代码／绑定均保持原样；原有带尺寸对象未变，仅新增上述 17 项真实 RAM 对象。408 项范围内引用保持闭合，全局 136,961 个 ROM ABS32 指针字实值验证通过，61 个实际 RAM 基址指针保持不变。

对全 ROM 搜索 RAM 基址数值形成的其余 42 个窗口逐项正向分类：41 项是可有界解压的 LZ10 图像流，其中一项属于 16 资产拼接中的精确单一压缩组件；另 1 项为 Contest Hall 的 setvar 参数与 return 跨字段字节。它们都不是 RAM 指针，无未分类项；未修改这些外部图像、脚本或工具。

静态地图审阅先核对 150 项旧完整文件依赖与已保存基线，再依据完整源码／原生字节／引用证据更新散列，并为迁移的两项 strings 定义显式补齐 67 批 Record Mixing 完整源文件依赖；已有该依赖的批次不重复增加。没有改变语义决定或将指纹刷新冒充新审阅。

完整 368 项回归通过，518 张地图／79 批既有静态审阅有效。严格 C 10864/15977 = 68.00%，naked 地址 4960，standalone JP asm 67；旧库存 10829/10896 = 99.39% 不代表 ROM 完成度。本批新增 C 为零，自然代码单元审阅累计 137；具名源码选择器 .text 1657、.rodata 1246、.bss 191，实际物理输入 4279，裸 RAM 预留 296，带尺寸对象 24535；ld/sym 名字兼容赋值保持零。普通输入对象 664/854 只说明段输出形式，不能据此认定整个项目语义归属已完成。后续按代码地址顺序从 Sound Check @0x080E82DC 继续，按真实对象／ABI／引用确认其代码和数据，保留无证据的其他间隙及已登记例外。完整目标继续活动，不恢复旧 SRC／审计会话或工作树。

## JP Sound Check 完整代码、数据与状态归属（2026-12-03）

完整复核 JP 独有的 src/sound_check.c，代码半开范围 [0x080E82DC,0x080E977C)，27 个现有 naked 函数、5,280 字节。固定 US 版本中没有同名模块，不能伪称复制了 US 实现；本批保留全部 JP 功能与原始／预处理后完整函数体，没有新增 C 还原。funcmap 中 18 项过时绑定按实际 JP 原生导出纠正，不按 US 索引命名。

移除私有数据头 src/data/sound_check.h 的具名 section 和强制 aligned(1)，使窗口模板、JP 文本、参数范围、十进制基数、声像值及 SE／音乐名称表按原 ROM 顺序自然发射。原只读范围 [0x08566D08,0x08568A78) 共 7,536 字节保持不变，511 个真实带尺寸对象的地址、大小、绑定和字节全部保留。原 sNamePadding 的 1 字节零占位位于 0x085682F7，无指针或重定位指向；移除后，下一个真实指针表的正常 4 字节对齐自动产生相同字节，没有新增填充或对齐属性。

7 个原始 RAM 预留改为真实私有对象：音频更新、当前叫声播放、上一帧叫声状态三个 bool8；被驱动器／立体声界面复用的 s32[9] 参数数组；反转和立体声两个 bool8；以及实际 SetPokemonCryTone 返回、随后交给 IsPokemonCryPlaying 的 struct MusicPlayerInfo 指针。EWRAM 正常输入为 42 字节 [0x02039CBC,0x02039CE6)，内部 1 字节是数组的自然对齐，单元末尾按其正常 4 字节对齐至 0x02039CE8；COMMON 区真实指针为 [0x03005E1C,0x03005E20)。显式零初始化使当前 agbcc 正常发射 common_data；运行时清零／初始化、分配段及所有原地址保持一致。TV、Mauville Old Man、Region Map 和 Secret Base 的邻近状态均未混入。

保留原先驱动器仅有 8 对 min/max，而界面显示／光标有 9 个参数的既有边界行为；未虚构第九行范围表，未混入越界修复。版本独有的控制常量、日文字符串和原始音效顺序都保留；本批不能据此声称该调试模块已经完成 C 高级化或所有历史问题均已修复。

完成私有原生函数、数据对象、源码／预处理体和引用验证后，仅执行一次锁内 make clean && make -j16 && make compare，得到 pokeemerald_jp.gba: OK。完整 ROM、分配段头和字节，以及全部 15,938 个原生函数入口／大小／代码／绑定保持一致；839 项相关引用、31 个实际 RAM 基址指针和全局 136,961 个 ROM ABS32 字均通过核验。全 ROM 按所有字节偏移扫描完整 Sound Check 只读范围，516 个真实指针均来自本模块；额外数值窗口连同 RAM 扫描共 8 项，已正向证实为 5 个有界 LZ10 图像流、3 个叫声压缩流，独立 PCM 解码与当前工具 SSND 完全一致，没有未分类项，没有改动外部图像、音频或工具。

核对 77 项静态地图审阅完整文件依赖与保存的旧基线，再按上述完整源码／原生字节／引用证据更新散列；没有改变语义决定或通过单纯刷新指纹制造审阅通过。

完整 368 项回归通过，518 张地图／79 批既有静态审阅有效。严格 C 10864/15977 = 68.00%，naked 地址 4960，standalone JP asm 67；旧库存 10829/10896 = 99.39% 不代表 ROM 完成度。本批新增 C 为零，自然代码单元审阅累计 138；具名源码选择器 .text 1657、.rodata 1245、.bss 191，实际物理输入 4281，裸 RAM 预留 289，带尺寸对象 24541；ld/sym 名字兼容赋值保持零。普通输入对象 665/854 只说明段输出形式，不能据此认定整个项目语义归属已完成。按用户“提交完当前内容就暂停”要求，本批提交后停止主线，SRC／审计保持暂停或归档；恢复后才从下一代码单元 Secret Base @0x080E977C 继续，当前不展开。

## Secret Base 完整单元、自然布局与真实接口（2026-12-03）

完整复核 src/secret_base.c 的 99 个函数，实际代码半开范围 [0x080E977C,0x080ECA80)，13,060 字节；原有 18 个 C 和 81 个 naked 函数体保持不变，没有新增 C 还原。并核对关联 src/region_map.c 的全部 62 个原始／预处理后实现体：唯一必要调用名称更新，实际目标与全部机器码均不变。

恢复 3 项与固定 US 源码名称和存储契约一致的真实私有状态：sCurSecretBaseId 为 u8，sInFriendSecretBase 为 bool8，sRegistryMenu 为登记菜单结构指针。普通 EWRAM 输入 [0x02039CE8,0x02039CF0) 共 8 字节，内部 2 字节由指针对齐自然产生；删除三个原始预留和旧地址名引用，不混入相邻 Sound Check 或 TV 状态。

登记菜单不能直接照搬 US 的完整结构：JP 分配 0x108／264 字节，条目区 stride=8、文本区偏移=0x58、名称槽 stride=16；据此恢复真实 struct SecretBaseRegistryMenu 的 items[11] 与 names[11][16]，并通过实际 agbcc／JP 头文件编译得到 sizeof=264、item size=8、names offset=88、name slot=16。US 的同类名称槽是 32 字节，这一地区差异显式保留，没有伪造填充字段。

删除私有只读 section 与 aligned 属性，200 字节范围 [0x08568A78,0x08568B40) 自然生成普通 .rodata。7 项真实对象的顺序、大小、地址、绑定和字节都保持原样；原 sSecretBaseRegistryPadding[2] 无指针／重定位使用，移除后，下一个窗口模板的正常对齐产生相同两个零字节。JP 的登记窗口宽度、文本行距及高级化的表格、常量均保留。

按 US 的完整函数契约和 JP 实际数据流，纠正五个真实入口的名称：取基地名称的内部双参数函数 GetSecretBaseName、读取 VAR_CURRENT_SECRET_BASE 的公开单参数 GetSecretBaseMapName、真正只在光标变化时播放音效的 RegistryMenu_OnCursorMove、DeleteRegistry_Yes，以及 GoToSecretBasePCRegisterMenu。同步 Region Map 调用，修正 9 项明确的参数签名并去除五处回调强制类型转换；公开头文件已有单参数声明现在对应真正的单参数入口。没有新增链接别名或以别名掩盖旧名称。

核对当前 826 个有可解码重定位记录的对象入向引用后，恢复 40 个实际 US 对应内部函数的 static 绑定；额外扫描整个 ROM 的所有字节偏移，18 个指向这些入口的真实函数指针均来自 Secret Base，无未分类窗口或块外指针；另遍历 15923 个真实 Thumb 函数的所有半字偏移，指向这 40 个入口的 BL 均来自本单元，无块外直接分支。funcmap 的 26 项、CFG 的 3 项命名按真实原生入口修正；其余尚未独立语义确认的 10 个 sub_08 名称继续显式保留，不以结构整理冒充全部命名或 C 高级化完成。

先完成私有整版、实际结构 ABI、161 个完整原始／预处理实现体、所有对象布局和引用门禁，然后仅执行一次锁内 make clean && make -j16 && make compare，得到 pokeemerald_jp.gba: OK。完整 ROM、分配段头与字节、15,938 个原生函数的入口／大小／代码均保持不变；函数符号仅发生上述 5 项已证实更名及 40 项私有绑定，其他函数不变。原有真实对象未变，移除一个显式对齐占位、增加三个真实 RAM 对象。

1,081 项相关引用保持闭合：1,027 项仍为 ET_REL 重定位，另外 54 次因恢复同对象私有函数而被汇编器直接解析；逐次读取保存的原始 JP 对象的符号、段及隐含 BL addend，推导原目标，再与当前对象和 ROM 的实际 Thumb 指令核对，而非仅按邻接猜测。26 个真实 RAM 基址指针、12 个完整只读范围指针和全局 136,961 个 ROM ABS32 字均核验，没有未分类数值窗口。

静态地图审阅先核对 84 项完整文件依赖与保存的旧基线，再按全部源码／原生字节／引用证据更新散列；没有改变既有语义决定，也未通过放宽检查或单纯刷新指纹制造通过。

完整 368 项回归通过，518 张地图／79 批既有静态审阅有效。严格 C 10864/15977 = 68.00%，naked 地址 4960，standalone JP asm 67；旧库存 10829/10896 = 99.39% 不代表 ROM 完成度。本批新增 C 为零，自然代码单元审阅累计 139；具名源码选择器 .text 1657、.rodata 1244、.bss 191，实际物理输入 4282，裸 RAM 预留 286，带尺寸对象 24543；ld/sym 名字兼容赋值保持零。普通输入对象 666/854 只说明段输出形式，不能据此认定整个项目语义归属已完成。用户已确认旧 SRC／审计会话不存在，源码还原、审计、验证与集成统一由本会话处理，不再建立或恢复旧工作线。主目标保持活动，后续按代码地址从 TV @0x080ECA80 继续；继续保留已登记的真实未完成事项和五次停止的调色板实验，不擅自重试或造出类型、填充、寄存器技巧。

## TV 完整代码、普通段与正常 COMMON 生成链（2026-12-03）

完整复核 src/tv.c 的 203 个真实函数入口，代码半开范围 [0x080ECA80,0x080F5FBC)，38,204 字节。包含全部 193 个 naked 实现、10 个原有 C 实现，以及两个单行空 C 函数；不因为已有文件或已有 C 就跳过。按原 ROM 次序重排完整函数实现，203 项逐函数 .text 选择器归并为一个普通 .text，并移除 TV 的 -ffunction-sections 专用编译覆盖，使用共享正常 C 规则。所有实现体的原始与预处理文本仅发生经证实的状态名／入口名替换，未新增 C 还原。

把 sub_080EE780 的真正定义恢复为 TryPutTrendWatcherOnAir(const u16 *words)，去掉同一入口内的 .globl/.set 兼容别名。既有公开声明和 Dewford 的两处调用已使用该真实名字，无需再保留两个函数符号。移除的旧 TryPutTrendWatcherOnAir 零尺寸符号只是同入口别名，不是删除游戏函数；原生函数符号记录 15938→15937，实际非空函数数保持 15936，严格地址分母不变。

41 项只读对象按原序自然生成 .rodata，[0x08568B40,0x0856915C) 共 1,564 字节，移除 TV_DATA 具名 section 与 aligned(1)。对象顺序、尺寸、绑定、内容与地址均保持。两项看似拼写错误的表名在固定 US 中本来就同样拼写，因此没有擅自改名。data/text/tv 内按报道划分的文件、文本内容／控制符、外部资产及其构建链均未改变。

恢复与 US 相同的 14 项真实状态及数组：普通 BSS 三个字节状态 [0x03001174,0x03001177)，EWRAM 七项 [0x02039CF0,0x02039D00)，COMMON 四项的真实存储及 ABI 对齐覆盖 [0x03005E20,0x03005EA0)。临时怪物结构的实际 agbcc／JP 头文件尺寸为 8、species/move 偏移 2/4，10 项数组为 80 字节，装饰数组为 16 字节；这由真实类型自然生成，不添加填充字段。两项 ALIGNED(4) 声明直接对应 US 原有同名声明，没有推广新的强制对齐。

COMMON 使用工程已有且未修改的 ramscrgen：sym_tv_common.txt 只声明正常 .include tv.o，生成器从实际 ELF 声明读取尺寸并按既有 4/8/16 ABI 对齐生成符号存储。当前 COMMON 与已还原普通输入穿插，故在 TV 实际物理位置 include 正常生成的 sym_tv_common.ld；它不是手写地址、别名或排序子 section。Makefile 按 sym*common.txt 通配发现、用统一规则生成各 COMMON ld 文件并纳入正常 ELF 依赖。完整 make clean 后两个 COMMON 文件均成功重建。另以临时 C 数组 8→9 项重新编译验证：生成器自动读到 16→18 字节，后续两项 COMMON 状态自然移动 16 字节，不依赖写死的边界。探针没有修改主线来源或正常产物。后续若统一整个 COMMON 聚合入口，可将同类正常清单合并，不应把当前生成片段当成四个裸地址预留。

先完成独立候选整版、203 个实现体、全部真实数据与 RAM 地址／类型／ABI／引用门禁，再执行一次锁内 make clean && make -j16 && make compare，得到 pokeemerald_jp.gba: OK。完整 ROM、所有分配段头与字节，以及所有实际函数入口和机器码都保持原样。三个 C 函数的 FUNC 尺寸标记各减少 2 字节，仅排除了原有尾部零对齐；已单独确认末条 Thumb 返回、原尾部两个零字节及 ROM 原样保留，不是减少了游戏指令。原有真实对象未变，仅新增 14 个真实状态对象。

3,523 项相关引用保持闭合：3,522 项仍为 ET_REL 重定位，1 项变为汇编器解析的直接调用，已用保存的原始 JP 对象符号、实际隐含 addend、当前对象与 ROM Thumb 指令独立核验。全局 136,903 个 ROM ABS32 字、328 个真实 RAM 基址指针与 55 个完整只读范围指针均通过。RO 中一个外部使用来自 Field Specials，目标正是原有公开 gTVStringVarPtrs 表，保持原公开绑定；其余都来自 TV。全 ROM 的另外 10 个相同 RAM 数值窗口均由具体资源来源和有界 LZ10 解码证实是图像流字节，没有未分类项，也未修改那些图像或工具。

同步按原生导出校正 funcmap 的 107 项、CFG 的 2 项绑定；未按 US 索引或地址机械命名其他未知实现。普通段与类型归属改善不代表 193 个 naked 已转为 C，也不代表其余私有作用域、地址名和完整语义全部收口。静态地图审阅先核对 107 项完整文件依赖与旧基线，再按完整源码／原生字节／引用证据更新散列，并为 77 批显式补齐新 COMMON 生成输入依赖；没有改变语义决定。

完整 368 项回归通过，518 张地图／79 批既有静态审阅有效。严格 C 10864/15977 = 68.00%，naked 地址 4960，standalone JP asm 67；旧库存 10829/10896 = 99.39% 不代表 ROM 完成度。本批新增 C 为零，自然代码单元审阅累计 140；具名源码选择器 .text 1454、.rodata 1243、.bss 191，实际物理输入 4082，原始 RAM 预留 272，带尺寸对象 24557；ld/sym 名字兼容赋值保持零。普通输入对象 667/854 只说明段输出形式，不等于全工程语义归属已完成。按用户“提交完这个就暂停”要求，TV 整批提交后主线暂停；所有工作由本会话统一管理，没有启动旧 SRC／审计会话或子工作树。恢复前不展开下一模块。

## 华丽大赛结果画面和联机流程（2026-12-12）

按 JP ROM 顺序复核 src/contest_util.c 的 102 个函数及内嵌数据。代码覆盖 [0x080F5FBC, 0x080F9830)，共 14,452 字节。保留原有 100 个裸汇编实现和 2 个 C 实现。结合调用、常量、状态读写和 US 同用途函数，恢复 71 个地址名，其中 JP 的 GetResultsTextWindowX 单独计算文字框位置。JP 的 DrawResultsTextWindow 只绘制图形，AddContestTextPrinter 只接收窗口和字符串两个参数。保留八个参赛者名字窗口。修正 funcmap 中的 26 行和 CFG 的 94 个入口。

从 graphics.c 归回 11 张已结构化的标题图块表。US 在 graphics.c 集中定义这些表，JP 的 280 字节紧接纸屑精灵调色板，随后是背景模板。28 个只读对象按此顺序自然输出为 contest_util.o(.rodata)，覆盖 [0x0856915C, 0x085694D0)，共 884 字节。移除三个只读子段和一个 BSS 子段。sContestResults 使用正常 ewram_data，指针仍在 0x02039D00。实际编译核验结果结构 32 字节、内部状态 24 字节、单个参赛者记录 20 字节。JP 正在使用偏移 8 和 28 的文字图块缓冲区。

LoadLinkContestPlayerPalettes 用编号 3、4、5、14 查找地图对象。表改为 sContestantLocalIds，直接使用与 ContestHall/map.json 对应的四个 LOCALID 常量。绘制文字框时用于倒序填充 8 个字节的末偏移 0x107 曾错误引用 SPECIAL_AccessHallOfFamePC，已消除该依赖。三个图形和调色板输入由 scaninc 从 INCGFX 自动生成依赖，删除重复的源目录生成规则。

完整冷构建与原 ROM 逐字节一致。全部函数的入口、大小、机器码及所有已分配 ELF 段的布局和字节保持一致。68 个函数恢复私有作用域。原 924 条相关重定位中保留 878 条，另有 45 次内部调用由汇编器直接解析，均从原对象加数和实际 Thumb 分支验证目标。余下 1 条是上述错误的 Special 引用。复核 47 个私有函数指针、49 个状态指针和 30 个只读数据指针，另一个数值相同的四字节序列经独立解码确认为毽子草叫声采样。全局 ROM 中核验的 ABS32 字数从 136,903 变为 136,902。

make clean、make -j16 和 make compare 均成功，最终为 pokeemerald_jp.gba: OK。构建日志仍有既存的 mapjson 隐式编译报错。工具目录中的正式 C++ 构建成功，518 张地图事件实际重新生成。368 项项目回归与 6 项华丽大赛专项测试通过。复核 161 条受影响的完整文件依赖，并为 75 批补入图块表的新来源。518 张地图的 79 批既有静态审阅保持有效。

严格 C 地址 10,864/15,977，进度 68.00%，裸汇编地址 4,960，独立汇编函数 67。本批新增 C 实现为零。累计复核 141 个代码单元，普通段对象 668/854，链接输入 4,080 个。仍有 .text 1,454、.rodata 1,240、.bss 190 条具名选择器。ld 与 sym 中的名字兼容赋值保持为零。

## 地图生成与依赖扫描（2026-12-12）

按 US 构建顺序先由 make_tools.mk 编译宿主工具，再由 generated 生成 JSON 派生文件，最后运行 scaninc。清理和工具目标跳过依赖扫描。主 Makefile 禁用内建后缀规则，消除使用 GBA 编译选项重复编译 mapjson 时出现的 iostream 错误。map_data_rules.mk 从 map.json 发现 518 张地图，每图用一次 mapjson map 生成事件、地图头和连接表。分组顺序仍取自 map_groups.json。保留独立事件检查接口，布局生成器只在相邻布局之间输出空行。

隔离构建在工具和 1569 个生成文件均缺失时重建成功，所有输出与原文件逐字节相同。逐一移除单图的三种输出后，每次仅重建该图一次。工具编译失败或 JSON 无效时，在扫描前报错。锁内正常冷构建通过，518 次地图生成全部先于依赖扫描，ROM、ELF 和链接映射与原结果逐字节一致。369 项工程回归和 127 项地图专项检查分别通过，两组含重叠用例。518 张地图的 79 批静态审阅仍有效。

本批只改构建链及其检查。严格 C 10864/15977 = 68.00%，裸汇编地址 4960，独立 JP 汇编 67，已审阅自然代码单元 141。具名选择器仍为 .text 1454、.rodata 1240、.bss 190。

## 华丽大赛与队伍脚本的文件边界（2026-12-12）

按 JP 链接顺序复核 [0x080F9830, 0x080FA43C) 的 43 个已有 C 函数。将前 10 个华丽大赛函数归回 contest_util.c，script_pokemon_util.c 从 0x080F9A10 的 HealPlayerParty 开始。保留紧接的 field_poison，校正函数映射、配置和实际调用。将尺寸记录使用的两字节日文小数点归回 pokemon_size_record.c。尺寸表、小数点和七个礼物缎带编号按 [0x085694D0, 0x08569559) 的实际顺序自然输出，随后由下一对象的四字节对齐留出三个零字节。删除三个只读子段选择器及其显式对齐。

锁内完整冷构建得到 pokeemerald_jp.gba: OK。全部已分配段字节与函数地址、大小及机器码不变。215 处相关重定位中有 214 处保留，一处内部调用由汇编器直接解析，目标已核对。重新核对三批地图依赖中八个 Special 的 18 处源码归属。518 张地图的 79 批静态审阅仍有效。369 项项目回归和 47 项专项检查分别通过，部分用例重叠。

本批新增 C 实现为零。严格 C 10864/15977 = 68.00%，裸汇编地址 4960，独立 JP 汇编 67。累计复核 145 个代码单元，链接输入从 4080 减至 4079。具名选择器余 .text 1454、.rodata 1237、.bss 190。
