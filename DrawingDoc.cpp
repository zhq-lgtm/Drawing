#include "pch.h"
#include "DrawingDoc.h"

IMPLEMENT_DYNCREATE(CDrawingDoc, CDocument)

BEGIN_MESSAGE_MAP(CDrawingDoc, CDocument)
END_MESSAGE_MAP()

CDrawingDoc::CDrawingDoc()
{
}

CDrawingDoc::~CDrawingDoc()
{
    DeleteAll();
}

void CDrawingDoc::DeleteAll()
{
    POSITION pos = m_shapes.GetHeadPosition();
    while (pos != NULL)
    {
        CSquare* pSquare = m_shapes.GetNext(pos);
        delete pSquare;
    }
    m_shapes.RemoveAll();
}

BOOL CDrawingDoc::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;

    DeleteAll();
    return TRUE;
}

void CDrawingDoc::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
        int count = static_cast<int>(m_shapes.GetCount());
        ar << count;

        POSITION pos = m_shapes.GetHeadPosition();
        while (pos != NULL)
        {
            CSquare* pSquare = m_shapes.GetNext(pos);
            pSquare->Serialize(ar);
        }
    }
    else
    {
        DeleteAll();

        int count = 0;
        ar >> count;

        for (int i = 0; i < count; ++i)
        {
            CSquare* pSquare = new CSquare;
            pSquare->Serialize(ar);
            m_shapes.AddTail(pSquare);
        }
    }
}

void CDrawingDoc::AddShape(CSquare* pSquare)
{
    if (pSquare == NULL)
        return;

    m_shapes.AddTail(pSquare);
    SetModifiedFlag(TRUE);
}

void CDrawingDoc::RemoveAll()
{
    DeleteAll();
    SetModifiedFlag(TRUE);
}

CSquare* CDrawingDoc::HitTest(CPoint point)
{
    POSITION pos = m_shapes.GetTailPosition();
    while (pos != NULL)
    {
        CSquare* pSquare = m_shapes.GetPrev(pos);
        if (pSquare != NULL && pSquare->IsMatched(point))
            return pSquare;
    }
    return NULL;
}

#ifdef _DEBUG
void CDrawingDoc::AssertValid() const
{
    CDocument::AssertValid();
}

void CDrawingDoc::Dump(CDumpContext& dc) const
{
    CDocument::Dump(dc);
}
#endif
