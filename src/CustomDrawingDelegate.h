//Pat Honeycutt
//pathoneycutt.com
//pat.honeycutt@gmail.com
//11/28/10
//You are free to use any code you see for whatever purpose you want

#ifndef CUSTOMDRAWINGDELEGATE_H
#define CUSTOMDRAWINGDELEGATE_H

#include <QAbstractItemDelegate>
#include <QStandardItemModel>

#include <QVariant>
#include <QTableView>
#include <QItemDelegate>
#include <QTimer>

class MyMemory;

class CustomDrawingDelegate : public QItemDelegate
{
	Q_OBJECT
public:
	CustomDrawingDelegate(QObject * parent)
	:QItemDelegate(parent)
	{

	}
	virtual ~CustomDrawingDelegate()
	{

	}

	QWidget * 	createEditor ( QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index ) const;

	void 	paint ( QPainter * painter, const QStyleOptionViewItem & option, const QModelIndex & index ) const;
	void 	setEditorData ( QWidget * editor, const QModelIndex & index ) const;
	void 	setModelData ( QWidget * editor, QAbstractItemModel * model, const QModelIndex & index ) const;
	//QSize 	sizeHint ( const QStyleOptionViewItem & option, const QModelIndex & index ) const;
	//void 	updateEditorGeometry ( QWidget * editor, const QStyleOptionViewItem & option, const QModelIndex & index ) const;


protected:
private:

};

class CustomItemModel : public  QStandardItemModel
{
	Q_OBJECT
public:

	CustomItemModel(int rows, int columns, QObject * parent = 0)
	:QStandardItemModel(rows, columns, parent)
	,m_mem((MyMemory*)parent)
	 {}

	virtual ~CustomItemModel()
	{}

	Qt::ItemFlags flags ( const QModelIndex & index ) const;
	QVariant data ( const QModelIndex & index, int role = Qt::DisplayRole ) const;
	bool setData ( const QModelIndex & index, const QVariant & value, int role = Qt::EditRole );
private:
	MyMemory *m_mem;
};

#endif // CUSTOMDRAWINGDELEGATE_H
