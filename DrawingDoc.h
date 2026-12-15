#pragma once

#include "Shape.h"

class CDrawingDoc : public CDocument
{
protected:
    CDrawingDoc();
    DECLARE_DYNCREATE(CDrawingDoc)

public:
    virtual BOOL OnNewDocument();
    virtual void Serialize(CArchive& ar);
    virtual ~CDrawingDoc();

    void AddShape(CSquare* pSquare);
    void RemoveAll();
    CSquare* HitTest(CPoint point);
    CList<CSquare*, CSquare*>& GetShapes() { return m_shapes; }

#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

    DECLARE_MESSAGE_MAP()

protected:
    void DeleteAll();

protected:
    CList<CSquare*, CSquare*> m_shapes;
};
