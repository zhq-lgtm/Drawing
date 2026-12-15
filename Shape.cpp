#include "pch.h"
#include "Shape.h"

IMPLEMENT_DYNAMIC(CShape, CObject)
IMPLEMENT_SERIAL(CSquare, CShape, 1)

CShape::CShape()
    : Type(SQUARE)
    , OrgX(0)
    , OrgY(0)
    , BorderColor(RGB(0, 0, 0))
    , BorderType(PS_SOLID)
    , BorderWidth(1)
    , FillColor(RGB(255, 255, 255))
    , FillType(-1)
{
}

CShape::CShape(int x, int y)
    : Type(SQUARE)
    , OrgX(x)
    , OrgY(y)
    , BorderColor(RGB(0, 0, 0))
    , BorderType(PS_SOLID)
    , BorderWidth(1)
    , FillColor(RGB(255, 255, 255))
    , FillType(-1)
{
}

CSquare::CSquare()
    : m_nSize(50)
{
}

CSquare::CSquare(int x, int y)
    : CShape(x, y)
    , m_nSize(50)
{
}

void CSquare::Draw(CDC* pDC)
{
    CPen pen(BorderType, BorderWidth, BorderColor);
    CBrush brush(FillColor);
    CPen* pOldPen = pDC->SelectObject(&pen);
    CBrush* pOldBrush = pDC->SelectObject(&brush);

    int half = m_nSize / 2;
    pDC->Rectangle(OrgX - half, OrgY - half, OrgX + half, OrgY + half);

    pDC->SelectObject(pOldPen);
    pDC->SelectObject(pOldBrush);
}

void CSquare::Serialize(CArchive& ar)
{
    int nType = static_cast<int>(Type);

    if (ar.IsStoring())
    {
        ar << nType << OrgX << OrgY << BorderColor << BorderType
            << BorderWidth << FillColor << FillType << m_nSize;
    }
    else
    {
        ar >> nType >> OrgX >> OrgY >> BorderColor >> BorderType
            >> BorderWidth >> FillColor >> FillType >> m_nSize;
        Type = static_cast<ElementType>(nType);
    }
}

BOOL CSquare::IsMatched(CPoint pnt)
{
    int half = m_nSize / 2;
    return pnt.x >= OrgX - half && pnt.x <= OrgX + half &&
        pnt.y >= OrgY - half && pnt.y <= OrgY + half;
}
