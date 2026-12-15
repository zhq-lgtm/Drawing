#pragma once

#include <afxwin.h>

class CShape : public CObject
{
public:
    enum ElementType { SQUARE };

protected:
    ElementType Type;
    int OrgX;
    int OrgY;
    COLORREF BorderColor;
    int BorderType;
    int BorderWidth;
    COLORREF FillColor;
    int FillType;

public:
    CShape();
    CShape(int x, int y);
    virtual ~CShape() {}

    virtual void Draw(CDC* pDC) = 0;
    virtual void Serialize(CArchive& ar) = 0;
    virtual BOOL IsMatched(CPoint pnt) = 0;

    DECLARE_DYNAMIC(CShape)
};

class CSquare : public CShape
{
public:
    CSquare();
    CSquare(int x, int y);
    virtual ~CSquare() {}

    virtual void Draw(CDC* pDC) override;
    virtual void Serialize(CArchive& ar) override;
    virtual BOOL IsMatched(CPoint pnt) override;

    int GetSize() const { return m_nSize; }
    void SetSize(int n) { m_nSize = n; }
    void SetCenter(int x, int y) { OrgX = x; OrgY = y; }

    DECLARE_SERIAL(CSquare)

protected:
    int m_nSize;
};
