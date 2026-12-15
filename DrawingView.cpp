#include "pch.h"
#include "DrawingView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CDrawingView, CView)

BEGIN_MESSAGE_MAP(CDrawingView, CView)
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

CDrawingView::CDrawingView()
    : m_bDragging(FALSE)
{
}

CDrawingView::~CDrawingView()
{
}

BOOL CDrawingView::PreCreateWindow(CREATESTRUCT& cs)
{
    return CView::PreCreateWindow(cs);
}

void CDrawingView::OnDraw(CDC* pDC)
{
    CDrawingDoc* pDoc = GetDocument();
    ASSERT_VALID(pDoc);
    if (pDoc == NULL)
        return;

    CList<CSquare*, CSquare*>& shapes = pDoc->GetShapes();

    POSITION pos = shapes.GetHeadPosition();
    while (pos != NULL)
    {
        CSquare* pSquare = shapes.GetNext(pos);
        if (pSquare != NULL)
            pSquare->Draw(pDC);
    }

    if (m_bDragging)
        m_draggingSquare.Draw(pDC);
}

void CDrawingView::OnLButtonDown(UINT nFlags, CPoint point)
{
    m_bDragging = TRUE;
    m_ptStart = point;
    m_draggingSquare.SetCenter(point.x, point.y);
    m_draggingSquare.SetSize(0);

    SetCapture();
    CView::OnLButtonDown(nFlags, point);
}

void CDrawingView::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_bDragging)
    {
        int cx = (m_ptStart.x + point.x) / 2;
        int cy = (m_ptStart.y + point.y) / 2;
        int side = max(abs(point.x - m_ptStart.x), abs(point.y - m_ptStart.y));

        m_draggingSquare.SetCenter(cx, cy);
        m_draggingSquare.SetSize(side);
        Invalidate(FALSE);
    }

    CView::OnMouseMove(nFlags, point);
}

void CDrawingView::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_bDragging)
    {
        m_bDragging = FALSE;
        ReleaseCapture();

        int cx = (m_ptStart.x + point.x) / 2;
        int cy = (m_ptStart.y + point.y) / 2;
        int side = max(abs(point.x - m_ptStart.x), abs(point.y - m_ptStart.y));

        CSquare* pSquare = new CSquare(cx, cy);
        pSquare->SetSize(side);

        CDrawingDoc* pDoc = GetDocument();
        if (pDoc != NULL)
            pDoc->AddShape(pSquare);
        else
            delete pSquare;

        Invalidate(FALSE);
    }

    CView::OnLButtonUp(nFlags, point);
}

#ifdef _DEBUG
void CDrawingView::AssertValid() const
{
    CView::AssertValid();
}

void CDrawingView::Dump(CDumpContext& dc) const
{
    CView::Dump(dc);
}

CDrawingDoc* CDrawingView::GetDocument() const
{
    ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CDrawingDoc)));
    return reinterpret_cast<CDrawingDoc*>(m_pDocument);
}
#endif
