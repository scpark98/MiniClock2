// AddAlarmDlg.cpp: 구현 파일
//

#include "pch.h"
#include "MiniClock2.h"
#include "afxdialogex.h"
#include "AddAlarmDlg.h"

#include "Common/Functions.h"		//20261203 by claude. IsNatural / get_char_count.


// CAddAlarmDlg 대화 상자

IMPLEMENT_DYNAMIC(CAddAlarmDlg, CDialogEx)

CAddAlarmDlg::CAddAlarmDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_ADD_ALARM, pParent)
{

}

CAddAlarmDlg::~CAddAlarmDlg()
{
}

void CAddAlarmDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_NAME, m_edit_name);
	DDX_Control(pDX, IDC_EDIT_MINUTES, m_edit_minutes);
	DDX_Control(pDX, IDC_CHECK_ADD_FAVORITE, m_check_add_favorite);
	DDX_Control(pDX, IDC_CHECK_FLOATING, m_check_floating);
	DDX_Control(pDX, IDC_EDIT_DAYS, m_edit_days);
	DDX_Control(pDX, IDC_SPIN_DAYS, m_spin_days);
}


BEGIN_MESSAGE_MAP(CAddAlarmDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CAddAlarmDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CAddAlarmDlg::OnBnClickedCancel)
	ON_EN_CHANGE(IDC_EDIT_MINUTES, &CAddAlarmDlg::OnEnChangeEditMinutes)
END_MESSAGE_MAP()


// CAddAlarmDlg 메시지 처리기

BOOL CAddAlarmDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_days = 0;
	m_edit_days.SetWindowText(_T("0"));
	m_spin_days.SetRange(0, 31);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CAddAlarmDlg::PreTranslateMessage(MSG* pMsg)
{
	// 이 다이얼로그와 자식 컨트롤의 메시지만 처리 — 부모 체인 간섭 차단

	return CDialogEx::PreTranslateMessage(pMsg);
}

void CAddAlarmDlg::OnBnClickedOk()
{
	m_edit_name.GetWindowText(m_name);
	m_edit_minutes.GetWindowText(m_duration);
	m_add_favorite = m_check_add_favorite.GetCheck();
	m_as_floating = m_check_floating.GetCheck();

	//20261203 by claude. days 입력이 꺼져 있다 = duration 이 시각 형식이 아니다 = days 가 쓰이지 않는다.
	//꺼지기 전에 입력돼 남아 있던 값이 m_days 로 넘어가지 않게 0 으로 고정한다.
	m_days = 0;

	if (m_edit_days.IsWindowEnabled())
	{
		CString str;
		m_edit_days.GetWindowText(str);
		m_days = _ttoi(str);
	}

	CDialogEx::OnOK();
}

//20261203 by claude. CTimeListDlg::add() 가 "시각" 으로 해석하는 두 형식과 같은 조건이다.
//한쪽만 바뀌면 입력창의 활성 상태와 실제 등록 동작이 어긋난다.
bool CAddAlarmDlg::is_absolute_time_format(const CString& duration)
{
	//"0123" 처럼 숫자 4자리는 분이 아니라 hh:mm 으로 본다.
	if (duration.GetLength() == 4 && IsNatural(duration))
		return true;

	//"1:23" 처럼 ':' 가 있으면 시각.
	return (get_char_count(duration, ':') >= 1);
}

void CAddAlarmDlg::update_days_enable()
{
	CString duration;
	m_edit_minutes.GetWindowText(duration);

	BOOL enable = is_absolute_time_format(duration);

	m_edit_days.EnableWindow(enable);
	m_spin_days.EnableWindow(enable);
}

void CAddAlarmDlg::OnEnChangeEditMinutes()
{
	update_days_enable();
}

void CAddAlarmDlg::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CDialogEx::OnCancel();
}
