#pragma once

#include "DrawingDoc.h"

class CDrawingView : public CView
{
protected:
    CDrawingView();
    DECLARE_DYNCREATE(CDrawingView)

public:
    virtual void OnDraw(CDC* pDC);
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    virtual ~CDrawingView();

    CDrawingDoc* GetDocument() const;

#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

    DECLARE_MESSAGE_MAP()

protected:
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);

private:
    BOOL m_bDragging;
    CPoint m_ptStart;
    CSquare m_draggingSquare;
};

#ifndef _DEBUG
inline CDrawingDoc* CDrawingView::GetDocument() const
{
    return reinterpret_cast<CDrawingDoc*>(m_pDocument);
}
#endif
