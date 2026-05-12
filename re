
<!DOCTYPE html>
<html lang="ko">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>대학 공간 통계 분석</title>
<style>
*{box-sizing:border-box;margin:0;padding:0;}
body{font-family:-apple-system,'Malgun Gothic',sans-serif;background:#f4f6f9;color:#1a2b42;font-size:13px;}
/* Header */
.hdr{background:#0f2645;padding:0 24px;display:flex;align-items:center;justify-content:space-between;height:52px;}
.hdr-title{color:#fff;font-size:15px;font-weight:600;letter-spacing:-.2px;}
.hdr-sub{color:rgba(255,255,255,.5);font-size:11px;margin-top:2px;}
.hdr-right{display:flex;align-items:center;gap:10px;}
.hdr-badge{background:rgba(255,255,255,.12);color:rgba(255,255,255,.8);font-size:10.5px;padding:4px 10px;border-radius:20px;}
/* Role tabs */
.rtabs{display:flex;background:#162f55;border-bottom:1px solid rgba(255,255,255,.08);}
.rtab{flex:1;padding:13px 10px;border:none;background:transparent;color:rgba(255,255,255,.45);font-size:12.5px;font-weight:500;cursor:pointer;transition:all .2s;border-bottom:2px solid transparent;letter-spacing:-.1px;}
.rtab.on{color:#fff;border-bottom:2px solid #60a5fa;background:rgba(255,255,255,.05);}
.rtab:hover:not(.on){color:rgba(255,255,255,.75);}
/* Period filter */
.period-bar{background:#fff;border-bottom:1px solid #e2e8f0;padding:10px 24px;display:flex;align-items:center;gap:16px;flex-wrap:wrap;}
.period-label{font-size:11px;color:#64748b;font-weight:500;}
.period-btns{display:flex;gap:3px;background:#f1f5f9;border-radius:8px;padding:3px;}
.pbtn{padding:4px 12px;border:none;background:transparent;color:#64748b;font-size:11.5px;border-radius:6px;cursor:pointer;font-weight:500;}
.pbtn.on{background:#fff;color:#1e3a5f;box-shadow:0 1px 3px rgba(0,0,0,.1);}
.period-select{display:flex;gap:4px;align-items:center;}
.period-select select{font-size:11.5px;padding:4px 8px;border:1px solid #e2e8f0;border-radius:6px;background:#fff;color:#334155;}
.period-compare{display:flex;align-items:center;gap:5px;font-size:11px;color:#64748b;margin-left:auto;}
.toggle{width:32px;height:18px;background:#e2e8f0;border-radius:9px;cursor:pointer;position:relative;transition:background .2s;}
.toggle.on{background:#1e3a5f;}
.toggle::after{content:'';position:absolute;top:2px;left:2px;width:14px;height:14px;border-radius:50%;background:#fff;transition:transform .2s;}
.toggle.on::after{transform:translateX(14px);}
/* Sub nav */
.snav{background:#fff;border-bottom:1px solid #e2e8f0;padding:0 24px;display:flex;gap:0;}
.stab{padding:11px 16px;border:none;border-bottom:2px solid transparent;background:transparent;color:#64748b;font-size:12px;font-weight:500;cursor:pointer;transition:all .15s;margin-bottom:-1px;}
.stab.on{color:#1e3a5f;border-bottom-color:#1e3a5f;}
.stab:hover:not(.on){color:#334155;}
/* Views */
.view,.pane{display:none;}
.view.on,.pane.on{display:block;}
/* Content */
.content{padding:20px 24px;max-width:1100px;}
.row2{display:grid;grid-template-columns:1fr 1fr;gap:14px;margin-bottom:14px;}
.row3{display:grid;grid-template-columns:1fr 1fr 1fr;gap:14px;margin-bottom:14px;}
.row13{display:grid;grid-template-columns:1fr 2fr;gap:14px;margin-bottom:14px;}
.row31{display:grid;grid-template-columns:2fr 1fr;gap:14px;margin-bottom:14px;}
/* Cards */
.card{background:#fff;border:1px solid #e2e8f0;border-radius:12px;padding:16px;}
.card-sm{background:#fff;border:1px solid #e2e8f0;border-radius:10px;padding:14px;}
/* KPI */
.kpi-row{display:grid;grid-template-columns:repeat(auto-fit,minmax(130px,1fr));gap:10px;margin-bottom:14px;}
.kpi{background:#fff;border:1px solid #e2e8f0;border-radius:10px;padding:14px 16px;}
.kpi-l{font-size:10px;color:#94a3b8;margin-bottom:6px;letter-spacing:.3px;text-transform:uppercase;}
.kpi-v{font-size:22px;font-weight:700;color:#1a2b42;line-height:1;}
.kpi-d{font-size:10.5px;margin-top:5px;display:flex;align-items:center;gap:3px;}
.up{color:#10b981;}.dn{color:#ef4444;}.wa{color:#f59e0b;}.nt{color:#94a3b8;}
.kpi-spark{height:32px;margin-top:6px;}
/* Chart wrappers */
.ct{font-size:11.5px;font-weight:600;color:#475569;margin-bottom:4px;}
.ct-sub{font-size:10px;color:#94a3b8;margin-bottom:12px;}
.ch{position:relative;}
/* Legend */
.leg{display:flex;flex-wrap:wrap;gap:10px;margin-bottom:10px;}
.lei{display:flex;align-items:center;gap:4px;font-size:10.5px;color:#64748b;}
.lsq{width:9px;height:9px;border-radius:2px;flex-shrink:0;}
/* Table */
table{width:100%;border-collapse:collapse;font-size:11.5px;}
th{text-align:left;padding:7px 10px;color:#94a3b8;font-weight:600;font-size:10px;text-transform:uppercase;background:#f8fafc;border-bottom:1px solid #e2e8f0;}
td{padding:8px 10px;border-bottom:1px solid #f1f5f9;color:#334155;}
tr:last-child td{border-bottom:none;}
/* Badge */
.bdg{display:inline-block;font-size:9.5px;padding:2px 7px;border-radius:20px;font-weight:600;}
.b-ok{background:#d1fae5;color:#065f46;}.b-wt{background:#fef3c7;color:#92400e;}.b-er{background:#fee2e2;color:#991b1b;}.b-if{background:#dbeafe;color:#1e40af;}
/* Progress */
.pbar{height:5px;background:#f1f5f9;border-radius:3px;overflow:hidden;margin-top:3px;}
.pbfil{height:100%;border-radius:3px;}
/* Heatmap */
.hmap{display:grid;gap:2px;}
.hmap-cell{border-radius:3px;display:flex;align-items:center;justify-content:center;font-size:9px;transition:transform .1s;}
.hmap-cell:hover{transform:scale(1.15);z-index:1;}
.hmap-header{font-size:10px;color:#94a3b8;text-align:center;padding:2px;}
.hmap-hour{font-size:9.5px;color:#94a3b8;display:flex;align-items:center;padding-right:4px;}
/* Stat row */
.stat-row{display:flex;justify-content:space-between;align-items:center;padding:8px 0;border-bottom:1px solid #f1f5f9;}
.stat-row:last-child{border-bottom:none;}
.stat-name{font-size:12px;color:#334155;}
.stat-val{font-size:12px;font-weight:600;color:#1a2b42;}
/* Section title */
.sec-title{font-size:13px;font-weight:700;color:#1a2b42;margin-bottom:12px;display:flex;align-items:center;gap:6px;}
.sec-dot{width:4px;height:16px;background:#1e3a5f;border-radius:2px;}
/* Tab period display */
.period-display{font-size:10px;color:#94a3b8;font-weight:500;margin-left:auto;padding-right:2px;}
/* Insight box */
.insight{background:#eff6ff;border:1px solid #bfdbfe;border-radius:8px;padding:12px 14px;margin-bottom:14px;}
.insight-title{font-size:11px;font-weight:700;color:#1e40af;margin-bottom:4px;}
.insight-text{font-size:11.5px;color:#1e3a5f;line-height:1.5;}
/* Compare toggle */
.cmp-axis{display:flex;gap:6px;flex-wrap:wrap;margin-bottom:12px;}
.cmp-btn{padding:4px 12px;border:1px solid #e2e8f0;background:#fff;color:#64748b;border-radius:20px;font-size:11px;cursor:pointer;}
.cmp-btn.on{background:#1e3a5f;color:#fff;border-color:#1e3a5f;}
/* Rank */
.rank-item{display:flex;align-items:center;gap:10px;padding:8px 0;border-bottom:1px solid #f1f5f9;}
.rank-item:last-child{border-bottom:none;}
.rank-num{width:20px;height:20px;border-radius:50%;display:flex;align-items:center;justify-content:center;font-size:10px;font-weight:700;flex-shrink:0;}
.rank-1{background:#fef3c7;color:#92400e;}
.rank-2{background:#f1f5f9;color:#475569;}
.rank-3{background:#fef3c7;color:#92400e;opacity:.6;}
.rank-n{background:#f8fafc;color:#94a3b8;}
.rank-name{flex:1;font-size:12px;color:#334155;}
.rank-bar-wrap{width:100px;}
</style>
</head>
<body>

<div class="hdr">
  <div>
    <div class="hdr-title">공간 통계 분석 시스템</div>
    <div class="hdr-sub">University Space Analytics</div>
  </div>
  <div class="hdr-right">
    <span class="hdr-badge">2025년 5월 기준</span>
    <span class="hdr-badge">데이터 기준일: 2025.05.10</span>
  </div>
</div>

<div class="rtabs">
  <button class="rtab on" onclick="sr(0)">공간 전체 관리자</button>
  <button class="rtab" onclick="sr(1)">대관 관리자</button>
  <button class="rtab" onclick="sr(2)">일반 공간 관리자</button>
</div>

<div class="period-bar">
  <span class="period-label">분석 기간</span>
  <div class="period-btns">
    <button class="pbtn" onclick="setPeriod('week',this)">주간</button>
    <button class="pbtn on" onclick="setPeriod('month',this)">월간</button>
    <button class="pbtn" onclick="setPeriod('quarter',this)">분기</button>
    <button class="pbtn" onclick="setPeriod('year',this)">연간</button>
  </div>
  <div class="period-select">
    <select id="sel-year"><option>2025년</option><option>2024년</option></select>
    <select id="sel-month"><option>1월</option><option>2월</option><option>3월</option><option>4월</option><option selected>5월</option></select>
  </div>
  <div class="period-compare">
    <span>전기간 비교</span>
    <div class="toggle" id="cmp-toggle" onclick="this.classList.toggle('on')"></div>
  </div>
</div>

<!-- ======== ROLE 0: 공간 전체 관리자 ======== -->
<div class="view on" id="v0">
  <div class="snav" id="sn0">
    <button class="stab on" onclick="st(0,0)">개요</button>
    <button class="stab" onclick="st(0,1)">추이 분석</button>
    <button class="stab" onclick="st(0,2)">공간별 분석</button>
    <button class="stab" onclick="st(0,3)">대관 분석</button>
    <button class="stab" onclick="st(0,4)">비교 분석</button>
  </div>

  <!-- 0-0 개요 -->
  <div class="pane on" id="p00">
  <div class="content">
    <div class="kpi-row">
      <div class="kpi"><div class="kpi-l">전체 공간 수</div><div class="kpi-v">18</div><div class="kpi-d nt">개 공간 운영</div></div>
      <div class="kpi"><div class="kpi-l">이달 총 이용</div><div class="kpi-v">342</div><div class="kpi-d up">▲ 12.3% 전월 대비</div></div>
      <div class="kpi"><div class="kpi-l">평균 가동률</div><div class="kpi-v">67.3%</div><div class="kpi-d up">▲ 3.1%p</div></div>
      <div class="kpi"><div class="kpi-l">내부 이용</div><div class="kpi-v">264</div><div class="kpi-d up">▲ 10.0%</div></div>
      <div class="kpi"><div class="kpi-l">외부 대관</div><div class="kpi-v">78</div><div class="kpi-d up">▲ 18.2%</div></div>
      <div class="kpi"><div class="kpi-l">대관 수익</div><div class="kpi-v" style="font-size:16px;">₩12.9M</div><div class="kpi-d up">▲ 8.7%</div></div>
    </div>
    <div class="insight">
      <div class="insight-title">이달 인사이트</div>
      <div class="insight-text">소회의실 A·B의 가동률이 90% 이상으로 최고치를 기록했습니다. 외부 대관 건수가 전월 대비 18.2% 증가하며 수익이 상승 중입니다. 다목적홀은 점검 예정으로 가동률이 33%로 낮습니다.</div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">월별 이용 현황 추이</div>
        <div class="ct-sub">최근 12개월 내부 이용 + 외부 대관</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>내부 이용</span>
          <span class="lei"><span class="lsq" style="background:#60a5fa"></span>외부 대관</span>
        </div>
        <div class="ch" style="height:200px"><canvas id="c00_trend" aria-label="월별 이용 추이 라인 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">공간 유형별 가동률</div>
        <div class="ct-sub">이달 기준</div>
        <div class="ch" style="height:220px"><canvas id="c00_util" aria-label="유형별 가동률 수평 바 차트"></canvas></div>
      </div>
    </div>
    <div class="row3">
      <div class="card-sm">
        <div class="ct">공간 상태</div>
        <div class="ch" style="height:130px"><canvas id="c00_status" aria-label="공간 상태 도넛 차트"></canvas></div>
        <div class="leg" style="justify-content:center;margin-top:6px;">
          <span class="lei"><span class="lsq" style="background:#10b981"></span>운영 15</span>
          <span class="lei"><span class="lsq" style="background:#f59e0b"></span>점검 2</span>
          <span class="lei"><span class="lsq" style="background:#ef4444"></span>휴관 1</span>
        </div>
      </div>
      <div class="card-sm">
        <div class="ct">이달 최고 가동률</div>
        <div style="margin-top:4px;">
          <div class="rank-item"><span class="rank-num rank-1">1</span><span class="rank-name">소회의실 A</span><span class="rank-bar-wrap"><div>91%</div><div class="pbar"><div class="pbfil" style="width:91%;background:#1e3a5f"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-2">2</span><span class="rank-name">소회의실 B</span><span class="rank-bar-wrap"><div>88%</div><div class="pbar"><div class="pbfil" style="width:88%;background:#1e3a5f"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-3">3</span><span class="rank-name">세미나실 1</span><span class="rank-bar-wrap"><div>82%</div><div class="pbar"><div class="pbfil" style="width:82%;background:#3b82f6"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-n">4</span><span class="rank-name">대강당</span><span class="rank-bar-wrap"><div>78%</div><div class="pbar"><div class="pbfil" style="width:78%;background:#3b82f6"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-n">5</span><span class="rank-name">세미나실 2</span><span class="rank-bar-wrap"><div>71%</div><div class="pbar"><div class="pbfil" style="width:71%;background:#10b981"></div></div></span></div>
        </div>
      </div>
      <div class="card-sm">
        <div class="ct">이달 최저 가동률</div>
        <div style="margin-top:4px;">
          <div class="rank-item"><span class="rank-num" style="background:#fee2e2;color:#991b1b">1</span><span class="rank-name">기타 시설 B</span><span class="rank-bar-wrap"><div>28%</div><div class="pbar"><div class="pbfil" style="width:28%;background:#ef4444"></div></div></span></div>
          <div class="rank-item"><span class="rank-num" style="background:#fef3c7;color:#92400e">2</span><span class="rank-name">다목적홀</span><span class="rank-bar-wrap"><div>33%</div><div class="pbar"><div class="pbfil" style="width:33%;background:#f59e0b"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-n">3</span><span class="rank-name">소공연장</span><span class="rank-bar-wrap"><div>42%</div><div class="pbar"><div class="pbfil" style="width:42%;background:#f59e0b"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-n">4</span><span class="rank-name">체육관</span><span class="rank-bar-wrap"><div>45%</div><div class="pbar"><div class="pbfil" style="width:45%;background:#94a3b8"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-n">5</span><span class="rank-name">국제회의실</span><span class="rank-bar-wrap"><div>58%</div><div class="pbar"><div class="pbfil" style="width:58%;background:#94a3b8"></div></div></span></div>
        </div>
      </div>
    </div>
  </div>
  </div>

  <!-- 0-1 추이분석 -->
  <div class="pane" id="p01">
  <div class="content">
    <div class="row2">
      <div class="card">
        <div class="ct">월별 내부 이용 vs 외부 대관</div>
        <div class="ct-sub">최근 12개월</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>내부 이용</span>
          <span class="lei"><span class="lsq" style="background:#60a5fa"></span>외부 대관</span>
        </div>
        <div class="ch" style="height:220px"><canvas id="c01_a" aria-label="내부 이용 vs 외부 대관 라인 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">분기별 누적 이용 현황</div>
        <div class="ct-sub">내부 + 외부 누적</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>내부</span>
          <span class="lei"><span class="lsq" style="background:#60a5fa"></span>외부</span>
        </div>
        <div class="ch" style="height:220px"><canvas id="c01_b" aria-label="분기별 누적 이용 스택 바 차트"></canvas></div>
      </div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">평균 가동률 월별 추이</div>
        <div class="ct-sub">12개월 평균 가동률 변화</div>
        <div class="ch" style="height:200px"><canvas id="c01_c" aria-label="가동률 추이 라인 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">전년 동월 비교</div>
        <div class="ct-sub">2024 vs 2025 월별 이용 건수</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#cbd5e1;border-radius:0"></span>2024년</span>
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>2025년</span>
        </div>
        <div class="ch" style="height:200px"><canvas id="c01_d" aria-label="전년 동월 비교 바 차트"></canvas></div>
      </div>
    </div>
  </div>
  </div>

  <!-- 0-2 공간별분석 -->
  <div class="pane" id="p02">
  <div class="content">
    <div class="card" style="margin-bottom:14px;">
      <div class="ct">공간별 이용 현황 상세</div>
      <div class="ct-sub">이달 기준 / 가동률 기준 정렬</div>
      <div class="ch" style="height:280px"><canvas id="c02_a" aria-label="공간별 가동률 수평 바 차트"></canvas></div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">시간대 × 요일별 이용 밀도</div>
        <div class="ct-sub">전체 공간 합산 (이달)</div>
        <div style="margin-bottom:6px;display:flex;gap:8px;align-items:center;flex-wrap:wrap;">
          <span style="font-size:10px;color:#94a3b8;">낮음</span>
          <div style="display:flex;gap:2px;">
            <div style="width:12px;height:12px;border-radius:2px;background:#f1f5f9;"></div>
            <div style="width:12px;height:12px;border-radius:2px;background:#dbeafe;"></div>
            <div style="width:12px;height:12px;border-radius:2px;background:#93c5fd;"></div>
            <div style="width:12px;height:12px;border-radius:2px;background:#3b82f6;"></div>
            <div style="width:12px;height:12px;border-radius:2px;background:#1d4ed8;"></div>
            <div style="width:12px;height:12px;border-radius:2px;background:#1e3a5f;"></div>
          </div>
          <span style="font-size:10px;color:#94a3b8;">높음</span>
        </div>
        <div id="hmap0" style="overflow-x:auto;"></div>
      </div>
      <div class="card">
        <div class="ct">공간 유형별 분포</div>
        <div class="ct-sub">총 18개 공간</div>
        <div class="ch" style="height:200px"><canvas id="c02_b" aria-label="공간 유형 도넛 차트"></canvas></div>
        <div class="leg" style="justify-content:center;margin-top:8px;flex-direction:column;gap:5px;">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>세미나/강의실 8개 (44%)</span>
          <span class="lei"><span class="lsq" style="background:#3b82f6"></span>회의실 4개 (22%)</span>
          <span class="lei"><span class="lsq" style="background:#10b981"></span>공연/대강당 2개 (11%)</span>
          <span class="lei"><span class="lsq" style="background:#f59e0b"></span>체육시설 2개 (11%)</span>
          <span class="lei"><span class="lsq" style="background:#8b5cf6"></span>기타 2개 (11%)</span>
        </div>
      </div>
    </div>
  </div>
  </div>

  <!-- 0-3 대관분석 -->
  <div class="pane" id="p03">
  <div class="content">
    <div class="kpi-row">
      <div class="kpi"><div class="kpi-l">이달 대관 신청</div><div class="kpi-v">47</div><div class="kpi-d up">▲ 5건</div></div>
      <div class="kpi"><div class="kpi-l">승인률</div><div class="kpi-v">80.9%</div><div class="kpi-d nt">38건 승인</div></div>
      <div class="kpi"><div class="kpi-l">연간 누적 수익</div><div class="kpi-v" style="font-size:16px;">₩58.2M</div><div class="kpi-d up">▲ 11.4%</div></div>
      <div class="kpi"><div class="kpi-l">이달 수익</div><div class="kpi-v" style="font-size:16px;">₩12.9M</div><div class="kpi-d up">▲ 8.7%</div></div>
    </div>
    <div class="row13">
      <div class="card">
        <div class="ct">신청 상태 분포</div>
        <div class="ch" style="height:160px"><canvas id="c03_a" aria-label="신청 상태 도넛 차트"></canvas></div>
        <div class="leg" style="justify-content:center;margin-top:8px;flex-direction:column;gap:5px;">
          <span class="lei"><span class="lsq" style="background:#10b981"></span>승인 38건 (80.9%)</span>
          <span class="lei"><span class="lsq" style="background:#f59e0b"></span>대기 7건 (14.9%)</span>
          <span class="lei"><span class="lsq" style="background:#ef4444"></span>반려 2건 (4.3%)</span>
        </div>
      </div>
      <div class="card">
        <div class="ct">월별 대관 신청 및 승인 추이</div>
        <div class="ct-sub">최근 12개월</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>신청</span>
          <span class="lei"><span class="lsq" style="background:#10b981"></span>승인</span>
          <span class="lei"><span class="lsq" style="background:#ef4444"></span>반려</span>
        </div>
        <div class="ch" style="height:180px"><canvas id="c03_b" aria-label="월별 대관 추이 바 차트"></canvas></div>
      </div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">공간별 대관 수익</div>
        <div class="ct-sub">이달 기준</div>
        <div class="ch" style="height:200px"><canvas id="c03_c" aria-label="공간별 수익 바 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">월별 대관 수익 추이 (만원)</div>
        <div class="ct-sub">최근 12개월</div>
        <div class="ch" style="height:200px"><canvas id="c03_d" aria-label="수익 추이 라인 차트"></canvas></div>
      </div>
    </div>
  </div>
  </div>

  <!-- 0-4 비교분석 -->
  <div class="pane" id="p04">
  <div class="content">
    <div class="card" style="margin-bottom:14px;">
      <div class="ct">분석 축 선택</div>
      <div class="ct-sub">비교하고 싶은 기준을 선택하세요</div>
      <div class="cmp-axis">
        <button class="cmp-btn on" onclick="setCmpAxis(this,'space')">공간 비교</button>
        <button class="cmp-btn" onclick="setCmpAxis(this,'type')">유형 비교</button>
        <button class="cmp-btn" onclick="setCmpAxis(this,'period')">기간 비교</button>
        <button class="cmp-btn" onclick="setCmpAxis(this,'inner-outer')">내부 vs 외부</button>
      </div>
      <div class="ch" style="height:260px"><canvas id="c04_a" aria-label="비교 분석 차트"></canvas></div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">내부 이용 vs 외부 대관 비율</div>
        <div class="ct-sub">월별 구성 비율</div>
        <div class="ch" style="height:190px"><canvas id="c04_b" aria-label="내외부 비율 누적 바 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">공간 유형별 가동률 비교</div>
        <div class="ct-sub">전월 vs 이달</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#cbd5e1"></span>전월</span>
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>이달</span>
        </div>
        <div class="ch" style="height:190px"><canvas id="c04_c" aria-label="전월 vs 이달 가동률 비교"></canvas></div>
      </div>
    </div>
  </div>
  </div>
</div>

<!-- ======== ROLE 1: 대관 관리자 ======== -->
<div class="view" id="v1">
  <div class="snav" id="sn1">
    <button class="stab on" onclick="st(1,0)">개요</button>
    <button class="stab" onclick="st(1,1)">추이 분석</button>
    <button class="stab" onclick="st(1,2)">공간별 대관</button>
    <button class="stab" onclick="st(1,3)">단체 분석</button>
    <button class="stab" onclick="st(1,4)">수익 분석</button>
  </div>

  <!-- 1-0 개요 -->
  <div class="pane on" id="p10">
  <div class="content">
    <div class="kpi-row">
      <div class="kpi"><div class="kpi-l">이달 신청 건수</div><div class="kpi-v">47</div><div class="kpi-d up">▲ 5건</div></div>
      <div class="kpi"><div class="kpi-l">승인 대기</div><div class="kpi-v wa">7</div><div class="kpi-d wa">검토 필요</div></div>
      <div class="kpi"><div class="kpi-l">승인률</div><div class="kpi-v">80.9%</div><div class="kpi-d up">▲ 2.1%p</div></div>
      <div class="kpi"><div class="kpi-l">이달 수익</div><div class="kpi-v" style="font-size:16px;">₩12.9M</div><div class="kpi-d up">▲ 8.7%</div></div>
      <div class="kpi"><div class="kpi-l">연간 누적 수익</div><div class="kpi-v" style="font-size:16px;">₩58.2M</div><div class="kpi-d up">▲ 11.4%</div></div>
    </div>
    <div class="insight">
      <div class="insight-title">대관 인사이트</div>
      <div class="insight-text">전주시민체육회, 전북도청 등 공공기관의 반복 이용이 증가하고 있습니다. 국제회의실의 기업 교육 목적 대관이 가장 수익성이 높으며, 주중 화·목요일 오전 시간대 대관 선호도가 집중됩니다.</div>
    </div>
    <div class="row13">
      <div class="card">
        <div class="ct">이달 신청 상태</div>
        <div class="ch" style="height:160px"><canvas id="c10_a" aria-label="신청 상태 도넛 차트"></canvas></div>
        <div class="leg" style="justify-content:center;margin-top:8px;flex-direction:column;gap:5px;">
          <span class="lei"><span class="lsq" style="background:#10b981"></span>승인 38건</span>
          <span class="lei"><span class="lsq" style="background:#f59e0b"></span>대기 7건</span>
          <span class="lei"><span class="lsq" style="background:#ef4444"></span>반려 2건</span>
        </div>
      </div>
      <div class="card">
        <div class="ct">월별 대관 현황</div>
        <div class="ct-sub">최근 12개월 신청 추이</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>신청</span>
          <span class="lei"><span class="lsq" style="background:#10b981"></span>승인</span>
        </div>
        <div class="ch" style="height:190px"><canvas id="c10_b" aria-label="월별 대관 라인 차트"></canvas></div>
      </div>
    </div>
    <div class="row3">
      <div class="card-sm">
        <div class="ct">이용 목적별</div>
        <div style="margin-top:6px;">
          <div class="stat-row"><span class="stat-name">교육 / 연수</span><span class="stat-val">38건</span></div>
          <div class="stat-row"><span class="stat-name">회의 / 세미나</span><span class="stat-val">31건</span></div>
          <div class="stat-row"><span class="stat-name">행사 / 발표</span><span class="stat-val">22건</span></div>
          <div class="stat-row"><span class="stat-name">체육행사</span><span class="stat-val">18건</span></div>
          <div class="stat-row"><span class="stat-name">기타</span><span class="stat-val">29건</span></div>
        </div>
      </div>
      <div class="card-sm">
        <div class="ct">단체 유형별</div>
        <div style="margin-top:6px;">
          <div class="stat-row"><span class="stat-name"><span class="bdg b-wt">기업</span></span><span class="stat-val">35%</span></div>
          <div class="stat-row"><span class="stat-name"><span class="bdg b-ok">비영리</span></span><span class="stat-val">28%</span></div>
          <div class="stat-row"><span class="stat-name"><span class="bdg b-if">공공기관</span></span><span class="stat-val">27%</span></div>
          <div class="stat-row"><span class="stat-name">기타</span><span class="stat-val">10%</span></div>
        </div>
      </div>
      <div class="card-sm">
        <div class="ct">시간대 선호</div>
        <div style="margin-top:6px;">
          <div class="stat-row"><span class="stat-name">09:00 ~ 12:00</span><span class="stat-val">42%</span></div>
          <div class="stat-row"><span class="stat-name">13:00 ~ 17:00</span><span class="stat-val">38%</span></div>
          <div class="stat-row"><span class="stat-name">종일 (08~18)</span><span class="stat-val">14%</span></div>
          <div class="stat-row"><span class="stat-name">17:00 이후</span><span class="stat-val">6%</span></div>
        </div>
      </div>
    </div>
  </div>
  </div>

  <!-- 1-1 추이분석 -->
  <div class="pane" id="p11">
  <div class="content">
    <div class="row2">
      <div class="card">
        <div class="ct">월별 신청 / 승인 / 반려 추이</div>
        <div class="ct-sub">최근 12개월</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>신청</span>
          <span class="lei"><span class="lsq" style="background:#10b981"></span>승인</span>
          <span class="lei"><span class="lsq" style="background:#ef4444"></span>반려</span>
        </div>
        <div class="ch" style="height:220px"><canvas id="c11_a" aria-label="신청 승인 반려 추이 바 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">월별 승인률 추이</div>
        <div class="ct-sub">최근 12개월 (%)</div>
        <div class="ch" style="height:220px"><canvas id="c11_b" aria-label="승인률 추이 라인 차트"></canvas></div>
      </div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">요일별 신청 분포</div>
        <div class="ct-sub">이달 요일별 신청 건수</div>
        <div class="ch" style="height:190px"><canvas id="c11_c" aria-label="요일별 신청 분포 바 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">처리 소요일 분포</div>
        <div class="ct-sub">신청 접수 → 결과 통보 (영업일)</div>
        <div class="ch" style="height:190px"><canvas id="c11_d" aria-label="처리 소요일 분포 바 차트"></canvas></div>
      </div>
    </div>
  </div>
  </div>

  <!-- 1-2 공간별대관 -->
  <div class="pane" id="p12">
  <div class="content">
    <div class="card" style="margin-bottom:14px;">
      <div class="ct">공간별 대관 건수 비교</div>
      <div class="ct-sub">이달 기준</div>
      <div class="ch" style="height:220px"><canvas id="c12_a" aria-label="공간별 대관 건수 바 차트"></canvas></div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">공간별 대관 승인률</div>
        <div class="ct-sub">이달 공간별 승인률 (%)</div>
        <div class="ch" style="height:200px"><canvas id="c12_b" aria-label="공간별 승인률 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">공간별 월별 추이</div>
        <div class="ct-sub">주요 3개 공간 비교</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>국제회의실</span>
          <span class="lei"><span class="lsq" style="background:#3b82f6"></span>대강당</span>
          <span class="lei"><span class="lsq" style="background:#10b981"></span>세미나실1</span>
        </div>
        <div class="ch" style="height:190px"><canvas id="c12_c" aria-label="공간별 월별 대관 추이 라인 차트"></canvas></div>
      </div>
    </div>
  </div>
  </div>

  <!-- 1-3 단체분석 -->
  <div class="pane" id="p13">
  <div class="content">
    <div class="row2">
      <div class="card">
        <div class="ct">단체 유형별 비중</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>기업</span>
          <span class="lei"><span class="lsq" style="background:#3b82f6"></span>비영리</span>
          <span class="lei"><span class="lsq" style="background:#10b981"></span>공공기관</span>
          <span class="lei"><span class="lsq" style="background:#f59e0b"></span>기타</span>
        </div>
        <div class="ch" style="height:200px"><canvas id="c13_a" aria-label="단체 유형 도넛 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">이용 목적별 분류</div>
        <div class="ch" style="height:200px"><canvas id="c13_b" aria-label="목적별 바 차트"></canvas></div>
      </div>
    </div>
    <div class="card" style="margin-bottom:14px;">
      <div class="ct">연간 이용 상위 단체</div>
      <div class="ct-sub">반복 이용 기준 / 연간</div>
      <div style="margin-top:6px;">
        <div class="rank-item"><span class="rank-num rank-1">1</span><span class="rank-name">전북도청</span><span style="font-size:11px;color:#94a3b8;width:60px;">공공기관</span><span class="rank-bar-wrap"><div>18회</div><div class="pbar"><div class="pbfil" style="width:100%;background:#1e3a5f"></div></div></span><span style="font-size:12px;font-weight:600;color:#1a2b42;margin-left:10px;">₩6,300,000</span></div>
        <div class="rank-item"><span class="rank-num rank-2">2</span><span class="rank-name">한국교육연구소</span><span style="font-size:11px;color:#94a3b8;width:60px;">비영리</span><span class="rank-bar-wrap"><div>14회</div><div class="pbar"><div class="pbfil" style="width:78%;background:#3b82f6"></div></div></span><span style="font-size:12px;font-weight:600;color:#1a2b42;margin-left:10px;">₩4,900,000</span></div>
        <div class="rank-item"><span class="rank-num rank-3">3</span><span class="rank-name">서울문화재단</span><span style="font-size:11px;color:#94a3b8;width:60px;">비영리</span><span class="rank-bar-wrap"><div>12회</div><div class="pbar"><div class="pbfil" style="width:67%;background:#10b981"></div></div></span><span style="font-size:12px;font-weight:600;color:#1a2b42;margin-left:10px;">₩8,400,000</span></div>
        <div class="rank-item"><span class="rank-num rank-n">4</span><span class="rank-name">SK하이닉스 인재원</span><span style="font-size:11px;color:#94a3b8;width:60px;">기업</span><span class="rank-bar-wrap"><div>10회</div><div class="pbar"><div class="pbfil" style="width:56%;background:#f59e0b"></div></div></span><span style="font-size:12px;font-weight:600;color:#1a2b42;margin-left:10px;">₩3,500,000</span></div>
        <div class="rank-item"><span class="rank-num rank-n">5</span><span class="rank-name">전주시민체육회</span><span style="font-size:11px;color:#94a3b8;width:60px;">공공기관</span><span class="rank-bar-wrap"><div>9회</div><div class="pbar"><div class="pbfil" style="width:50%;background:#8b5cf6"></div></div></span><span style="font-size:12px;font-weight:600;color:#1a2b42;margin-left:10px;">₩1,800,000</span></div>
      </div>
    </div>
  </div>
  </div>

  <!-- 1-4 수익분석 -->
  <div class="pane" id="p14">
  <div class="content">
    <div class="kpi-row">
      <div class="kpi"><div class="kpi-l">이달 수익</div><div class="kpi-v" style="font-size:16px;">₩12.9M</div><div class="kpi-d up">▲ 8.7%</div></div>
      <div class="kpi"><div class="kpi-l">연간 누적</div><div class="kpi-v" style="font-size:16px;">₩58.2M</div><div class="kpi-d up">▲ 11.4%</div></div>
      <div class="kpi"><div class="kpi-l">평균 이용료</div><div class="kpi-v" style="font-size:16px;">₩274K</div><div class="kpi-d up">▲ 3.2%</div></div>
      <div class="kpi"><div class="kpi-l">최고 단건</div><div class="kpi-v" style="font-size:16px;">₩800K</div><div class="kpi-d nt">대강당 행사</div></div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">월별 대관 수익 추이</div>
        <div class="ct-sub">최근 12개월 (만원)</div>
        <div class="ch" style="height:220px"><canvas id="c14_a" aria-label="월별 수익 라인 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">공간별 수익 비중</div>
        <div class="ct-sub">이달 기준</div>
        <div class="ch" style="height:220px"><canvas id="c14_b" aria-label="공간별 수익 도넛 차트"></canvas></div>
      </div>
    </div>
    <div class="card">
      <div class="ct">단체 유형별 월별 수익</div>
      <div class="ct-sub">최근 6개월 유형별 수익 구성</div>
      <div class="leg">
        <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>기업</span>
        <span class="lei"><span class="lsq" style="background:#3b82f6"></span>비영리</span>
        <span class="lei"><span class="lsq" style="background:#10b981"></span>공공기관</span>
        <span class="lei"><span class="lsq" style="background:#f59e0b"></span>기타</span>
      </div>
      <div class="ch" style="height:200px"><canvas id="c14_c" aria-label="유형별 월별 수익 스택 바 차트"></canvas></div>
    </div>
  </div>
  </div>
</div>

<!-- ======== ROLE 2: 일반 공간 관리자 ======== -->
<div class="view" id="v2">
  <div class="snav" id="sn2">
    <button class="stab on" onclick="st(2,0)">개요</button>
    <button class="stab" onclick="st(2,1)">추이 분석</button>
    <button class="stab" onclick="st(2,2)">시간대 분석</button>
    <button class="stab" onclick="st(2,3)">이용자 분석</button>
    <button class="stab" onclick="st(2,4)">공간 비교</button>
  </div>

  <!-- 2-0 개요 -->
  <div class="pane on" id="p20">
  <div class="content">
    <div class="kpi-row">
      <div class="kpi"><div class="kpi-l">담당 공간</div><div class="kpi-v">3</div><div class="kpi-d nt">세미나실 1·2·3</div></div>
      <div class="kpi"><div class="kpi-l">이달 총 이용</div><div class="kpi-v">89</div><div class="kpi-d up">▲ 7건</div></div>
      <div class="kpi"><div class="kpi-l">평균 가동률</div><div class="kpi-v">72.7%</div><div class="kpi-d up">▲ 2.4%p</div></div>
      <div class="kpi"><div class="kpi-l">총 이용 인원</div><div class="kpi-v">1,620</div><div class="kpi-d up">▲ 5.8%</div></div>
      <div class="kpi"><div class="kpi-l">외부 대관</div><div class="kpi-v">24</div><div class="kpi-d up">▲ 4건</div></div>
    </div>
    <div class="insight">
      <div class="insight-title">담당 공간 인사이트</div>
      <div class="insight-text">세미나실 1의 가동률이 82%로 가장 높고, 화·목요일 오전 10~12시 시간대 집중도가 높습니다. 세미나실 3은 소규모 모임 위주로 이용되며, 5월 28일 냉방기 점검에 유의가 필요합니다.</div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">담당 공간 가동률 추이</div>
        <div class="ct-sub">최근 6개월</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>세미나실 1</span>
          <span class="lei"><span class="lsq" style="background:#3b82f6"></span>세미나실 2</span>
          <span class="lei"><span class="lsq" style="background:#10b981"></span>세미나실 3</span>
        </div>
        <div class="ch" style="height:200px"><canvas id="c20_a" aria-label="세미나실별 가동률 라인 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">이용 목적별 분포</div>
        <div class="ct-sub">이달 기준</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>교육 45%</span>
          <span class="lei"><span class="lsq" style="background:#3b82f6"></span>세미나 28%</span>
          <span class="lei"><span class="lsq" style="background:#10b981"></span>행사 18%</span>
          <span class="lei"><span class="lsq" style="background:#f59e0b"></span>기타 9%</span>
        </div>
        <div class="ch" style="height:200px"><canvas id="c20_b" aria-label="이용 목적별 도넛 차트"></canvas></div>
      </div>
    </div>
    <div class="row3">
      <div class="card-sm">
        <div class="ct">세미나실 1</div>
        <div style="font-size:24px;font-weight:700;color:#1e3a5f;margin:6px 0;">82%</div>
        <div class="pbar"><div class="pbfil" style="width:82%;background:#1e3a5f"></div></div>
        <div style="margin-top:8px;font-size:11px;color:#64748b;">이달 34건 / 총 1,240명</div>
      </div>
      <div class="card-sm">
        <div class="ct">세미나실 2</div>
        <div style="font-size:24px;font-weight:700;color:#3b82f6;margin:6px 0;">71%</div>
        <div class="pbar"><div class="pbfil" style="width:71%;background:#3b82f6"></div></div>
        <div style="margin-top:8px;font-size:11px;color:#64748b;">이달 29건 / 총 980명</div>
      </div>
      <div class="card-sm">
        <div class="ct">세미나실 3</div>
        <div style="font-size:24px;font-weight:700;color:#10b981;margin:6px 0;">65%</div>
        <div class="pbar"><div class="pbfil" style="width:65%;background:#10b981"></div></div>
        <div style="margin-top:8px;font-size:11px;color:#64748b;">이달 26건 / 총 400명</div>
      </div>
    </div>
  </div>
  </div>

  <!-- 2-1 추이분석 -->
  <div class="pane" id="p21">
  <div class="content">
    <div class="card" style="margin-bottom:14px;">
      <div class="ct">월별 가동률 추이 (12개월)</div>
      <div class="ct-sub">세미나실 1·2·3 개별 추이</div>
      <div class="leg">
        <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>세미나실 1</span>
        <span class="lei"><span class="lsq" style="background:#3b82f6"></span>세미나실 2</span>
        <span class="lei"><span class="lsq" style="background:#10b981"></span>세미나실 3</span>
      </div>
      <div class="ch" style="height:220px"><canvas id="c21_a" aria-label="세미나실별 12개월 가동률 추이 라인 차트"></canvas></div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">분기별 이용 건수 비교</div>
        <div class="ch" style="height:200px"><canvas id="c21_b" aria-label="분기별 이용 건수 바 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">내부 이용 vs 외부 대관 추이</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>내부</span>
          <span class="lei"><span class="lsq" style="background:#60a5fa"></span>외부 대관</span>
        </div>
        <div class="ch" style="height:200px"><canvas id="c21_c" aria-label="내외부 이용 추이 라인 차트"></canvas></div>
      </div>
    </div>
  </div>
  </div>

  <!-- 2-2 시간대분석 -->
  <div class="pane" id="p22">
  <div class="content">
    <div class="row2">
      <div class="card">
        <div class="ct">시간대 × 요일별 이용 밀도 (세미나실 전체)</div>
        <div class="ct-sub">이달 기준 / 숫자 = 이용 건수</div>
        <div style="margin-bottom:8px;display:flex;gap:6px;align-items:center;">
          <span style="font-size:10px;color:#94a3b8;">낮음</span>
          <div style="display:flex;gap:2px;">
            <div style="width:10px;height:10px;border-radius:2px;background:#f1f5f9;"></div>
            <div style="width:10px;height:10px;border-radius:2px;background:#dbeafe;"></div>
            <div style="width:10px;height:10px;border-radius:2px;background:#93c5fd;"></div>
            <div style="width:10px;height:10px;border-radius:2px;background:#3b82f6;"></div>
            <div style="width:10px;height:10px;border-radius:2px;background:#1d4ed8;"></div>
            <div style="width:10px;height:10px;border-radius:2px;background:#1e3a5f;"></div>
          </div>
          <span style="font-size:10px;color:#94a3b8;">높음</span>
        </div>
        <div id="hmap2" style="overflow-x:auto;"></div>
      </div>
      <div class="card">
        <div class="ct">시간대별 이용 건수</div>
        <div class="ct-sub">이달 시간대별 합산</div>
        <div class="ch" style="height:280px"><canvas id="c22_a" aria-label="시간대별 이용 건수 바 차트"></canvas></div>
      </div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">요일별 이용 패턴</div>
        <div class="ch" style="height:190px"><canvas id="c22_b" aria-label="요일별 이용 바 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">이용 시간 길이 분포</div>
        <div class="ct-sub">회당 이용 시간 (시간)</div>
        <div class="ch" style="height:190px"><canvas id="c22_c" aria-label="이용 시간 길이 분포 바 차트"></canvas></div>
      </div>
    </div>
  </div>
  </div>

  <!-- 2-3 이용자분석 -->
  <div class="pane" id="p23">
  <div class="content">
    <div class="row2">
      <div class="card">
        <div class="ct">이용자 유형별 현황</div>
        <div class="ct-sub">이달 기준</div>
        <div class="ch" style="height:210px"><canvas id="c23_a" aria-label="이용자 유형별 바 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">이용자 유형별 비중</div>
        <div class="ch" style="height:210px"><canvas id="c23_b" aria-label="이용자 유형 도넛 차트"></canvas></div>
      </div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">이용자 유형별 공간 선호</div>
        <div class="ct-sub">공간 × 이용자 유형</div>
        <div class="leg">
          <span class="lei"><span class="lsq" style="background:#1e3a5f"></span>학부생</span>
          <span class="lei"><span class="lsq" style="background:#3b82f6"></span>대학원생</span>
          <span class="lei"><span class="lsq" style="background:#10b981"></span>교직원</span>
          <span class="lei"><span class="lsq" style="background:#f59e0b"></span>외부</span>
        </div>
        <div class="ch" style="height:190px"><canvas id="c23_c" aria-label="유형별 공간 선호 그룹 바 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">소속 단위별 이용</div>
        <div class="ct-sub">이달 학내 부서 기준</div>
        <div style="margin-top:6px;">
          <div class="rank-item"><span class="rank-num rank-1">1</span><span class="rank-name">공과대학</span><span class="rank-bar-wrap"><div>22건</div><div class="pbar"><div class="pbfil" style="width:100%;background:#1e3a5f"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-2">2</span><span class="rank-name">사회과학대학</span><span class="rank-bar-wrap"><div>17건</div><div class="pbar"><div class="pbfil" style="width:77%;background:#3b82f6"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-3">3</span><span class="rank-name">경영학과</span><span class="rank-bar-wrap"><div>13건</div><div class="pbar"><div class="pbfil" style="width:59%;background:#10b981"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-n">4</span><span class="rank-name">학생처</span><span class="rank-bar-wrap"><div>10건</div><div class="pbar"><div class="pbfil" style="width:45%;background:#8b5cf6"></div></div></span></div>
          <div class="rank-item"><span class="rank-num rank-n">5</span><span class="rank-name">대학원 연구실</span><span class="rank-bar-wrap"><div>8건</div><div class="pbar"><div class="pbfil" style="width:36%;background:#f59e0b"></div></div></span></div>
        </div>
      </div>
    </div>
  </div>
  </div>

  <!-- 2-4 공간비교 -->
  <div class="pane" id="p24">
  <div class="content">
    <div class="card" style="margin-bottom:14px;">
      <div class="ct">세미나실 1·2·3 종합 비교</div>
      <div class="ct-sub">주요 지표 레이더 비교</div>
      <div class="leg">
        <span class="lei"><span class="lsq" style="background:rgba(30,58,95,.7)"></span>세미나실 1</span>
        <span class="lei"><span class="lsq" style="background:rgba(59,130,246,.7)"></span>세미나실 2</span>
        <span class="lei"><span class="lsq" style="background:rgba(16,185,129,.7)"></span>세미나실 3</span>
      </div>
      <div class="ch" style="height:280px"><canvas id="c24_a" aria-label="세미나실 레이더 차트"></canvas></div>
    </div>
    <div class="row2">
      <div class="card">
        <div class="ct">월별 이용 건수 비교</div>
        <div class="ch" style="height:190px"><canvas id="c24_b" aria-label="세미나실별 월별 이용 건수 비교 바 차트"></canvas></div>
      </div>
      <div class="card">
        <div class="ct">외부 대관 비중 비교</div>
        <div class="ct-sub">내부 vs 외부 구성</div>
        <div class="ch" style="height:190px"><canvas id="c24_c" aria-label="내외부 대관 비중 스택 바 차트"></canvas></div>
      </div>
    </div>
  </div>
  </div>
</div>

<script src="https://cdnjs.cloudflare.com/ajax/libs/Chart.js/4.4.1/chart.umd.js"></script>
<script>
const inited={};
const MON12=['6월','7월','8월','9월','10월','11월','12월','1월','2월','3월','4월','5월'];
const MON6=['12월','1월','2월','3월','4월','5월'];
const QTR=['2024 Q1','2024 Q2','2024 Q3','2024 Q4','2025 Q1'];

const DEF_OPT={responsive:true,maintainAspectRatio:false,plugins:{legend:{display:false}},scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10}},grid:{color:'rgba(0,0,0,.05)'}}}};
const NO_SCALE={responsive:true,maintainAspectRatio:false,plugins:{legend:{display:false}}};

function mk(id,cfg){if(inited[id])return;const e=document.getElementById(id);if(!e)return;new Chart(e,cfg);inited[id]=true;}

function getHeatColor(v,max){
  const t=v/max;
  if(t<0.05)return'#f8fafc';if(t<0.2)return'#dbeafe';if(t<0.4)return'#93c5fd';if(t<0.6)return'#3b82f6';if(t<0.8)return'#1d4ed8';return'#1e3a5f';
}
function renderHmap(id,data){
  const el=document.getElementById(id);if(!el||el.dataset.r)return;el.dataset.r='1';
  const days=['월','화','수','목','금','토'];
  const hours=['08시','09시','10시','11시','12시','13시','14시','15시','16시','17시','18시','19시'];
  const max=Math.max(...data.flat());
  let h='<div style="display:grid;grid-template-columns:34px repeat(6,1fr);gap:2px;">';
  h+='<div></div>';days.forEach(d=>h+=`<div style="text-align:center;font-size:10px;color:#94a3b8;padding:2px;">${d}</div>`);
  data.forEach((row,hi)=>{
    h+=`<div style="font-size:9.5px;color:#94a3b8;display:flex;align-items:center;padding-right:4px;">${hours[hi]}</div>`;
    row.forEach(v=>{
      const bg=getHeatColor(v,max);const tc=v/max>0.5?'#fff':'#1e3a5f';
      h+=`<div style="background:${bg};border-radius:3px;padding:5px 2px;text-align:center;font-size:9px;color:${tc}">${v||''}</div>`;
    });
  });
  h+='</div>';el.innerHTML=h;
}

const HMAP_ALL=[[1,3,1,0,0,0],[4,7,5,4,2,0],[11,15,13,10,8,2],[14,17,15,13,11,3],[7,9,8,7,6,2],[5,8,7,6,5,1],[13,16,14,12,10,3],[15,17,16,14,12,3],[12,14,13,11,9,2],[8,10,9,7,6,1],[3,4,3,2,2,0],[1,2,2,1,1,0]];
const HMAP_SEMI=[[0,1,0,0,0,0],[2,4,3,2,1,0],[6,8,7,5,4,1],[7,9,8,7,6,2],[3,4,4,3,3,1],[2,3,3,3,2,0],[6,8,7,6,5,1],[7,9,8,7,6,1],[5,7,6,5,4,1],[3,5,4,3,2,0],[1,2,1,1,0,0],[0,1,1,0,0,0]];

function initCharts(r,t){
  /* ROLE 0 */
  if(r===0&&t===0){
    mk('c00_trend',{type:'line',data:{labels:MON12,datasets:[
      {label:'내부',data:[185,192,178,165,188,210,225,240,264,290,312,342],borderColor:'#1e3a5f',backgroundColor:'rgba(30,58,95,.1)',tension:.4,fill:true,pointRadius:2,pointBackgroundColor:'#1e3a5f'},
      {label:'외부',data:[38,40,35,32,42,48,52,58,65,70,75,78],borderColor:'#60a5fa',backgroundColor:'rgba(96,165,250,.1)',tension:.4,fill:true,pointRadius:2,pointBackgroundColor:'#60a5fa',borderDash:[5,3]}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c00_util',{type:'bar',data:{labels:['회의실','세미나실','대강당','체육시설','기타'],datasets:[{data:[89.5,77.3,78.2,45.1,37.8],backgroundColor:['#1e3a5f','#3b82f6','#10b981','#f59e0b','#8b5cf6'],borderRadius:4}]},options:{...DEF_OPT,indexAxis:'y',scales:{x:{ticks:{font:{size:10},callback:v=>v+'%'},max:100,grid:{color:'rgba(0,0,0,.05)'}},y:{ticks:{font:{size:10}},grid:{display:false}}}}});
    mk('c00_status',{type:'doughnut',data:{labels:['운영 중','점검예정','휴관 중'],datasets:[{data:[15,2,1],backgroundColor:['#10b981','#f59e0b','#ef4444'],borderWidth:0}]},options:{...NO_SCALE,cutout:'65%'}});
  }
  if(r===0&&t===1){
    mk('c01_a',{type:'line',data:{labels:MON12,datasets:[
      {label:'내부',data:[185,192,178,165,188,210,225,240,264,290,312,342],borderColor:'#1e3a5f',backgroundColor:'rgba(30,58,95,.08)',tension:.4,fill:true,pointRadius:3,pointBackgroundColor:'#1e3a5f'},
      {label:'외부',data:[38,40,35,32,42,48,52,58,65,70,75,78],borderColor:'#60a5fa',backgroundColor:'rgba(96,165,250,.08)',tension:.4,fill:true,pointRadius:3,pointBackgroundColor:'#60a5fa',borderDash:[5,3]}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c01_b',{type:'bar',data:{labels:QTR,datasets:[
      {label:'내부',data:[520,568,642,710,789],backgroundColor:'#1e3a5f',borderRadius:4,stack:'s'},
      {label:'외부',data:[105,128,145,165,198],backgroundColor:'#60a5fa',borderRadius:4,stack:'s'}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{stacked:true,ticks:{font:{size:10}},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c01_c',{type:'line',data:{labels:MON12,datasets:[{label:'가동률',data:[58,61,55,52,60,64,67,70,68,71,69,67],borderColor:'#1e3a5f',backgroundColor:'rgba(30,58,95,.1)',tension:.4,fill:true,pointRadius:3,pointBackgroundColor:'#1e3a5f'}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{min:40,max:85,ticks:{font:{size:10},callback:v=>v+'%'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c01_d',{type:'bar',data:{labels:MON12,datasets:[
      {label:'2024',data:[180,188,172,160,182,198,210,225,242,268,280,308],backgroundColor:'#cbd5e1',borderRadius:4},
      {label:'2025',data:[185,192,178,165,188,210,225,240,264,290,312,342],backgroundColor:'#1e3a5f',borderRadius:4}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:9}},grid:{display:false}},y:{ticks:{font:{size:10}},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  if(r===0&&t===2){
    mk('c02_a',{type:'bar',data:{labels:['소회의실A','소회의실B','세미나실1','대강당','국제회의실','세미나실2','세미나실3','체육관','소공연장','다목적홀'],datasets:[{data:[91,88,82,78,71,65,58,45,42,33],backgroundColor:['#1e3a5f','#1e3a5f','#1e3a5f','#3b82f6','#3b82f6','#3b82f6','#3b82f6','#f59e0b','#f59e0b','#ef4444'],borderRadius:4}]},options:{...DEF_OPT,indexAxis:'y',scales:{x:{ticks:{font:{size:10},callback:v=>v+'%'},max:100,grid:{color:'rgba(0,0,0,.05)'}},y:{ticks:{font:{size:9.5}},grid:{display:false}}}}});
    renderHmap('hmap0',HMAP_ALL);
    mk('c02_b',{type:'doughnut',data:{labels:['세미나/강의실','회의실','공연/대강당','체육시설','기타'],datasets:[{data:[8,4,2,2,2],backgroundColor:['#1e3a5f','#3b82f6','#10b981','#f59e0b','#8b5cf6'],borderWidth:0}]},options:{...NO_SCALE,cutout:'60%'}});
  }
  if(r===0&&t===3){
    mk('c03_a',{type:'doughnut',data:{labels:['승인','대기','반려'],datasets:[{data:[38,7,2],backgroundColor:['#10b981','#f59e0b','#ef4444'],borderWidth:0}]},options:{...NO_SCALE,cutout:'65%'}});
    mk('c03_b',{type:'bar',data:{labels:MON12,datasets:[
      {label:'신청',data:[34,36,30,32,38,42,44,46,40,42,45,47],backgroundColor:'rgba(30,58,95,.7)',borderRadius:3},
      {label:'승인',data:[28,30,25,27,32,36,38,40,34,36,38,38],backgroundColor:'rgba(16,185,129,.7)',borderRadius:3},
      {label:'반려',data:[4,3,3,3,4,3,3,3,3,3,3,2],backgroundColor:'rgba(239,68,68,.7)',borderRadius:3}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:9.5}},grid:{display:false}},y:{ticks:{font:{size:10}},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c03_c',{type:'bar',data:{labels:['대강당','국제회의실','세미나실1','체육관','소회의실A','기타'],datasets:[{data:[420,385,210,160,110,90],backgroundColor:['#1e3a5f','#1e3a5f','#3b82f6','#3b82f6','#10b981','#8b5cf6'],borderRadius:4}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'만'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c03_d',{type:'line',data:{labels:MON12,datasets:[{label:'수익',data:[880,920,810,850,980,1020,1100,1150,1050,1100,1150,1285],borderColor:'#3b82f6',backgroundColor:'rgba(59,130,246,.1)',tension:.4,fill:true,pointRadius:3,pointBackgroundColor:'#3b82f6'}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:9.5}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'만'},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  if(r===0&&t===4){
    mk('c04_a',{type:'bar',data:{labels:['소회의실A','소회의실B','세미나실1','대강당','국제회의실','세미나실2','체육관'],datasets:[
      {label:'전월',data:[87,85,80,72,68,65,42],backgroundColor:'#cbd5e1',borderRadius:4},
      {label:'이달',data:[91,88,82,78,71,71,45],backgroundColor:'#1e3a5f',borderRadius:4}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'%'},max:100,grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c04_b',{type:'bar',data:{labels:MON6,datasets:[
      {label:'내부',data:[72,75,68,78,80,77],backgroundColor:'#1e3a5f',borderRadius:3,stack:'s'},
      {label:'외부',data:[28,25,32,22,20,23],backgroundColor:'#60a5fa',borderRadius:3,stack:'s'}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{stacked:true,max:100,ticks:{font:{size:10},callback:v=>v+'%'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c04_c',{type:'bar',data:{labels:['회의실','세미나실','대강당','체육시설','기타'],datasets:[
      {label:'전월',data:[86,74,75,43,36],backgroundColor:'#cbd5e1',borderRadius:4},
      {label:'이달',data:[89.5,77.3,78.2,45.1,37.8],backgroundColor:'#1e3a5f',borderRadius:4}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'%'},max:100,grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  /* ROLE 1 */
  if(r===1&&t===0){
    mk('c10_a',{type:'doughnut',data:{labels:['승인','대기','반려'],datasets:[{data:[38,7,2],backgroundColor:['#10b981','#f59e0b','#ef4444'],borderWidth:0}]},options:{...NO_SCALE,cutout:'65%'}});
    mk('c10_b',{type:'line',data:{labels:MON12,datasets:[
      {label:'신청',data:[34,36,30,32,38,42,44,46,40,42,45,47],borderColor:'#1e3a5f',backgroundColor:'rgba(30,58,95,.1)',tension:.4,fill:true,pointRadius:3,pointBackgroundColor:'#1e3a5f'},
      {label:'승인',data:[28,30,25,27,32,36,38,40,34,36,38,38],borderColor:'#10b981',tension:.4,pointRadius:3,pointBackgroundColor:'#10b981',borderDash:[5,3]}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:9.5}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  if(r===1&&t===1){
    mk('c11_a',{type:'bar',data:{labels:MON12,datasets:[
      {label:'신청',data:[34,36,30,32,38,42,44,46,40,42,45,47],backgroundColor:'rgba(30,58,95,.7)',borderRadius:3},
      {label:'승인',data:[28,30,25,27,32,36,38,40,34,36,38,38],backgroundColor:'rgba(16,185,129,.7)',borderRadius:3},
      {label:'반려',data:[4,3,3,3,4,3,3,3,3,3,3,2],backgroundColor:'rgba(239,68,68,.7)',borderRadius:3}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:9.5}},grid:{display:false}},y:{ticks:{font:{size:10}},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c11_b',{type:'line',data:{labels:MON12,datasets:[{label:'승인률',data:[82,83,83,84,84,86,86,87,85,86,84,81],borderColor:'#10b981',backgroundColor:'rgba(16,185,129,.1)',tension:.4,fill:true,pointRadius:3,pointBackgroundColor:'#10b981'}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:9.5}},grid:{display:false}},y:{min:70,max:95,ticks:{font:{size:10},callback:v=>v+'%'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c11_c',{type:'bar',data:{labels:['월','화','수','목','금','토'],datasets:[{data:[6,11,8,12,7,3],backgroundColor:['#94a3b8','#1e3a5f','#94a3b8','#1e3a5f','#94a3b8','#cbd5e1'],borderRadius:4}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c11_d',{type:'bar',data:{labels:['당일','1일','2일','3일','4일','5일 이상'],datasets:[{data:[2,8,14,12,6,5],backgroundColor:['#10b981','#3b82f6','#1e3a5f','#f59e0b','#f59e0b','#ef4444'],borderRadius:4}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  if(r===1&&t===2){
    mk('c12_a',{type:'bar',data:{labels:['소회의실A','국제회의실','세미나실1','체육관','대강당','소회의실B','세미나실2'],datasets:[{data:[13,11,9,8,6,11,5],backgroundColor:['#1e3a5f','#1e3a5f','#3b82f6','#3b82f6','#10b981','#1e3a5f','#3b82f6'],borderRadius:4}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c12_b',{type:'bar',data:{labels:['소회의실A','국제회의실','대강당','세미나실1','체육관','소회의실B'],datasets:[{data:[92,88,83,89,75,90],backgroundColor:['#1e3a5f','#3b82f6','#3b82f6','#1e3a5f','#f59e0b','#1e3a5f'],borderRadius:4}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:9.5}},grid:{display:false}},y:{max:100,ticks:{font:{size:10},callback:v=>v+'%'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c12_c',{type:'line',data:{labels:MON6,datasets:[
      {label:'국제회의실',data:[8,9,10,10,11,11],borderColor:'#1e3a5f',tension:.4,pointRadius:3,pointBackgroundColor:'#1e3a5f'},
      {label:'대강당',data:[4,5,4,5,6,6],borderColor:'#3b82f6',tension:.4,pointRadius:3,pointBackgroundColor:'#3b82f6',borderDash:[5,3]},
      {label:'세미나실1',data:[6,7,7,8,8,9],borderColor:'#10b981',tension:.4,pointRadius:3,pointBackgroundColor:'#10b981',borderDash:[3,3]}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  if(r===1&&t===3){
    mk('c13_a',{type:'doughnut',data:{labels:['기업','비영리','공공기관','기타'],datasets:[{data:[35,28,27,10],backgroundColor:['#1e3a5f','#3b82f6','#10b981','#f59e0b'],borderWidth:0}]},options:{...NO_SCALE,cutout:'60%'}});
    mk('c13_b',{type:'bar',data:{labels:['교육/연수','회의/세미나','행사/발표','체육행사','시상식','기타'],datasets:[{data:[38,31,22,18,12,17],backgroundColor:'#1e3a5f',borderRadius:4}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:9.5}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  if(r===1&&t===4){
    mk('c14_a',{type:'line',data:{labels:MON12,datasets:[{label:'수익',data:[880,920,810,850,980,1020,1100,1150,1050,1100,1150,1285],borderColor:'#1e3a5f',backgroundColor:'rgba(30,58,95,.1)',tension:.4,fill:true,pointRadius:3,pointBackgroundColor:'#1e3a5f'}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:9.5}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'만'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c14_b',{type:'doughnut',data:{labels:['대강당','국제회의실','세미나실1','체육관','소회의실A','기타'],datasets:[{data:[420,385,210,160,110,90],backgroundColor:['#1e3a5f','#3b82f6','#10b981','#f59e0b','#8b5cf6','#94a3b8'],borderWidth:0}]},options:{...NO_SCALE,cutout:'55%'}});
    mk('c14_c',{type:'bar',data:{labels:MON6,datasets:[
      {label:'기업',data:[420,410,380,450,490,510],backgroundColor:'#1e3a5f',borderRadius:3,stack:'s'},
      {label:'비영리',data:[280,310,290,320,340,360],backgroundColor:'#3b82f6',borderRadius:3,stack:'s'},
      {label:'공공기관',data:[250,260,240,280,270,310],backgroundColor:'#10b981',borderRadius:3,stack:'s'},
      {label:'기타',data:[80,90,85,90,95,105],backgroundColor:'#f59e0b',borderRadius:3,stack:'s'}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{stacked:true,ticks:{font:{size:10},callback:v=>v+'만'},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  /* ROLE 2 */
  if(r===2&&t===0){
    mk('c20_a',{type:'line',data:{labels:MON6,datasets:[
      {label:'세미나실1',data:[80,82,76,81,79,82],borderColor:'#1e3a5f',tension:.4,pointRadius:4,pointBackgroundColor:'#1e3a5f'},
      {label:'세미나실2',data:[69,71,65,70,68,71],borderColor:'#3b82f6',tension:.4,pointRadius:4,pointBackgroundColor:'#3b82f6',borderDash:[5,3]},
      {label:'세미나실3',data:[62,64,58,63,62,65],borderColor:'#10b981',tension:.4,pointRadius:4,pointBackgroundColor:'#10b981',borderDash:[3,3]}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{min:45,max:95,ticks:{font:{size:10},callback:v=>v+'%'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c20_b',{type:'doughnut',data:{labels:['교육/강의','세미나/워크샵','행사/발표','기타'],datasets:[{data:[45,28,18,9],backgroundColor:['#1e3a5f','#3b82f6','#10b981','#f59e0b'],borderWidth:0}]},options:{...NO_SCALE,cutout:'62%'}});
  }
  if(r===2&&t===1){
    mk('c21_a',{type:'line',data:{labels:MON12,datasets:[
      {label:'세미나실1',data:[77,79,73,78,80,80,78,82,76,81,79,82],borderColor:'#1e3a5f',tension:.4,pointRadius:2.5,pointBackgroundColor:'#1e3a5f'},
      {label:'세미나실2',data:[68,70,64,68,71,70,68,71,65,70,68,71],borderColor:'#3b82f6',tension:.4,pointRadius:2.5,pointBackgroundColor:'#3b82f6',borderDash:[5,3]},
      {label:'세미나실3',data:[60,62,57,61,64,62,60,63,58,63,62,65],borderColor:'#10b981',tension:.4,pointRadius:2.5,pointBackgroundColor:'#10b981',borderDash:[3,3]}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:9.5}},grid:{display:false}},y:{min:45,max:95,ticks:{font:{size:10},callback:v=>v+'%'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c21_b',{type:'bar',data:{labels:['2024 Q3','2024 Q4','2025 Q1','2025 Q2(현재)'],datasets:[
      {label:'세미나실1',data:[82,88,96,34],backgroundColor:'#1e3a5f',borderRadius:4},
      {label:'세미나실2',data:[72,78,84,29],backgroundColor:'#3b82f6',borderRadius:4},
      {label:'세미나실3',data:[64,70,76,26],backgroundColor:'#10b981',borderRadius:4}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c21_c',{type:'line',data:{labels:MON6,datasets:[
      {label:'내부',data:[55,58,53,57,55,65],borderColor:'#1e3a5f',backgroundColor:'rgba(30,58,95,.1)',tension:.4,fill:true,pointRadius:3,pointBackgroundColor:'#1e3a5f'},
      {label:'외부',data:[14,16,14,16,17,24],borderColor:'#60a5fa',backgroundColor:'rgba(96,165,250,.1)',tension:.4,fill:true,pointRadius:3,pointBackgroundColor:'#60a5fa',borderDash:[5,3]}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  if(r===2&&t===2){
    renderHmap('hmap2',HMAP_SEMI);
    mk('c22_a',{type:'bar',data:{labels:['08시','09시','10시','11시','12시','13시','14시','15시','16시','17시','18시','19시'],datasets:[{data:[1,12,31,33,14,13,27,30,23,13,4,2],backgroundColor:['#f1f5f9','#dbeafe','#1e3a5f','#1e3a5f','#93c5fd','#93c5fd','#1e3a5f','#1e3a5f','#3b82f6','#93c5fd','#dbeafe','#f1f5f9'],borderRadius:3}]},options:{...DEF_OPT,indexAxis:'y',scales:{x:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}},y:{ticks:{font:{size:10}},grid:{display:false}}}}});
    mk('c22_b',{type:'bar',data:{labels:['월','화','수','목','금','토'],datasets:[{data:[15,21,14,19,17,3],backgroundColor:['#3b82f6','#1e3a5f','#3b82f6','#1e3a5f','#3b82f6','#cbd5e1'],borderRadius:4}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c22_c',{type:'bar',data:{labels:['1시간','2시간','3시간','4시간','5시간','6시간','종일'],datasets:[{data:[8,22,28,16,8,5,2],backgroundColor:'#1e3a5f',borderRadius:4}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  if(r===2&&t===3){
    mk('c23_a',{type:'bar',data:{labels:['학부생','대학원생','교직원','외부 참가자'],datasets:[{data:[32,18,14,25],backgroundColor:['#1e3a5f','#3b82f6','#10b981','#8b5cf6'],borderRadius:4}]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c23_b',{type:'doughnut',data:{labels:['학부생','대학원생','교직원','외부'],datasets:[{data:[36,20,16,28],backgroundColor:['#1e3a5f','#3b82f6','#10b981','#8b5cf6'],borderWidth:0}]},options:{...NO_SCALE,cutout:'62%'}});
    mk('c23_c',{type:'bar',data:{labels:['세미나실1','세미나실2','세미나실3'],datasets:[
      {label:'학부생',data:[14,10,8],backgroundColor:'#1e3a5f',borderRadius:3},
      {label:'대학원생',data:[8,5,5],backgroundColor:'#3b82f6',borderRadius:3},
      {label:'교직원',data:[6,4,4],backgroundColor:'#10b981',borderRadius:3},
      {label:'외부',data:[6,10,9],backgroundColor:'#f59e0b',borderRadius:3}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
  if(r===2&&t===4){
    mk('c24_a',{type:'radar',data:{labels:['가동률','이용 건수','이용 인원','외부 대관','만족도','운영 안정성'],datasets:[
      {label:'세미나실1',data:[82,85,88,75,90,85],borderColor:'#1e3a5f',backgroundColor:'rgba(30,58,95,.15)',pointBackgroundColor:'#1e3a5f',pointRadius:4},
      {label:'세미나실2',data:[71,72,68,85,82,80],borderColor:'#3b82f6',backgroundColor:'rgba(59,130,246,.15)',pointBackgroundColor:'#3b82f6',pointRadius:4,borderDash:[5,3]},
      {label:'세미나실3',data:[65,65,45,88,78,88],borderColor:'#10b981',backgroundColor:'rgba(16,185,129,.15)',pointBackgroundColor:'#10b981',pointRadius:4,borderDash:[3,3]}
    ]},options:{responsive:true,maintainAspectRatio:false,plugins:{legend:{display:false}},scales:{r:{ticks:{font:{size:9},callback:v=>v},pointLabels:{font:{size:10.5}},grid:{color:'rgba(0,0,0,.08)'},angleLines:{color:'rgba(0,0,0,.08)'}}}}});
    mk('c24_b',{type:'bar',data:{labels:MON6,datasets:[
      {label:'세미나실1',data:[32,34,30,33,31,34],backgroundColor:'#1e3a5f',borderRadius:3},
      {label:'세미나실2',data:[28,30,26,28,27,29],backgroundColor:'#3b82f6',borderRadius:3},
      {label:'세미나실3',data:[24,26,22,24,24,26],backgroundColor:'#10b981',borderRadius:3}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{ticks:{font:{size:10},callback:v=>v+'건'},grid:{color:'rgba(0,0,0,.05)'}}}}});
    mk('c24_c',{type:'bar',data:{labels:['세미나실1','세미나실2','세미나실3'],datasets:[
      {label:'내부',data:[77,66,75],backgroundColor:'#1e3a5f',borderRadius:3,stack:'s'},
      {label:'외부',data:[23,34,25],backgroundColor:'#60a5fa',borderRadius:3,stack:'s'}
    ]},options:{...DEF_OPT,scales:{x:{ticks:{font:{size:10}},grid:{display:false}},y:{stacked:true,max:100,ticks:{font:{size:10},callback:v=>v+'%'},grid:{color:'rgba(0,0,0,.05)'}}}}});
  }
}

function sr(i){
  document.querySelectorAll('.rtab').forEach((b,j)=>b.classList.toggle('on',j===i));
  document.querySelectorAll('.view').forEach((v,j)=>v.classList.toggle('on',j===i));
  document.querySelectorAll(`#sn${i} .stab`).forEach((b,j)=>b.classList.toggle('on',j===0));
  document.querySelectorAll(`#v${i} .pane`).forEach((p,j)=>p.classList.toggle('on',j===0));
  initCharts(i,0);
}
function st(r,t){
  document.querySelectorAll(`#sn${r} .stab`).forEach((b,j)=>b.classList.toggle('on',j===t));
  document.querySelectorAll(`#v${r} .pane`).forEach((p,j)=>p.classList.toggle('on',j===t));
  initCharts(r,t);
}
function setPeriod(p,btn){
  document.querySelectorAll('.pbtn').forEach(b=>b.classList.remove('on'));
  btn.classList.add('on');
  const ms=document.getElementById('sel-month');
  if(p==='year'){ms.style.display='none';}else{ms.style.display='';}
}
function setCmpAxis(btn){
  document.querySelectorAll('.cmp-btn').forEach(b=>b.classList.remove('on'));
  btn.classList.add('on');
}
setTimeout(()=>initCharts(0,0),200);
</script>
</body>
</html>
