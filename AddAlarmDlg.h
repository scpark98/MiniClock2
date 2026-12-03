#pragma once
#include "afxdialogex.h"


// CAddAlarmDlg 대화 상자

class CAddAlarmDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAddAlarmDlg)

public:
	CAddAlarmDlg(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CAddAlarmDlg();

	CString		m_name;
	CString		m_duration;
	int			m_days;
	bool		m_add_favorite;
	bool		m_as_floating;

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ADD_ALARM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_edit_name;
	CEdit m_edit_minutes;
	CButton m_check_add_favorite;
	CButton m_check_floating;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	CEdit m_edit_days;
	CSpinButtonCtrl m_spin_days;
	afx_msg void OnEnChangeEditMinutes();

	//20261203 by claude. duration 이 시각 형식(hh:mm / hhmm)인지 판정한다.
	//**판정 기준이 CTimeListDlg::add() 의 파싱과 같아야 한다** — 어긋나면 days 가 켜져 있는데
	//등록 시 무시되거나, 꺼져 있는데 실제로는 적용되는 불일치가 생긴다.
	static bool		is_absolute_time_format(const CString& duration);

	//위 판정으로 days 입력(m_edit_days / m_spin_days)의 활성 상태를 맞춘다.
	//days 는 시각 형식에서만 의미가 있으므로 상대 시간 입력 중에는 꺼둔다.
	void			update_days_enable();
};
