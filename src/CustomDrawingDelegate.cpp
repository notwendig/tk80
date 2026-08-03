//Pat Honeycutt
//pathoneycutt.com
//pat.honeycutt@gmail.com
//11/28/10
//You are free to use any code you see for whatever purpose you want

#include "CustomDrawingDelegate.h"

#include <QDebug>

#include <QListView>
#include <QPainter>
#include <QLineEdit>
#include <QTextStream>

#include "mymemory.h"

QWidget * CustomDrawingDelegate::createEditor(QWidget * parent,
				const QStyleOptionViewItem & option,
				const QModelIndex & index) const
{
	if (M_HEX >= index.column() && index.column() < M_SPARE1 )
	{
		QString mask("HH");
		QLineEdit *editor = new QLineEdit(parent);
		editor->setInputMask(mask);
		return editor;
	}

	return QItemDelegate::createEditor(parent, option, index);
}
//void 	CustomDrawingDelegate::paint ( QPainter * painter, const QStyleOptionViewItem & option, const QModelIndex & index ) const;
void CustomDrawingDelegate::setEditorData(QWidget * editor,
				const QModelIndex & index) const
{
	QString txt(index.model()->data(index).toString());
	QLineEdit *lineeditor = static_cast<QLineEdit*>(editor);
	lineeditor->setText(txt);
}
void CustomDrawingDelegate::setModelData(QWidget * editor,
				QAbstractItemModel * model, const QModelIndex & index) const
{
	QLineEdit *lineeditor = static_cast<QLineEdit*>(editor);
	QString value(lineeditor->text());
	model->setData(index, QVariant(value));
}
//QSize 	CustomDrawingDelegate::sizeHint ( const QStyleOptionViewItem & option, const QModelIndex & index ) const;
//void 	CustomDrawingDelegate::updateEditorGeometry ( QWidget * editor, const QStyleOptionViewItem & option, const QModelIndex & index ) const;

void CustomDrawingDelegate::paint(QPainter * painter,
				const QStyleOptionViewItem & option,
				const QModelIndex & index) const
{
	if (index.isValid() && index.column() >= M_HEX && index.column() < M_SPARE1)
	{
		//painter->fillRect(option.rect, option.palette.highlight());
		QItemDelegate::drawBackground(painter, option, index);//draw bagground first
		QString value = index.model()->data(index, Qt::DisplayRole).toString();
		QRectF rectF = painter->boundingRect ( option.rect , Qt::AlignHCenter|Qt::AlignVCenter, value );
		painter->drawText(rectF, value );
		//painter->drawText(option.rect, value);
	}
//		if(index.model()->hasChildren(index) && index.column() < 2 )
//		{ //GroupProxyRecord
//			QItemDelegate::drawBackground(painter , option , index);//draw bagground first
//			QModelIndex idx = index;
//			if(index.column() == 1)
//			{ //redirect to column 0
//				idx = index.sibling(index.row() , 0);
//			}
//			QStyleOptionViewItem opt;
//			//QSize s =
//							sizeHint(opt , idx);
//			QString value = idx.data().toString();
//			QRectF rectF = painter->boundingRect ( opt.rect , Qt::AlignLeft, value );
//			painter->drawText(rectF, value );
//
//		}
	else
	{
		QItemDelegate::paint(painter, option, index);
	}
}

Qt::ItemFlags CustomItemModel::flags(const QModelIndex & index) const
{
	Qt::ItemFlags res =
					index.column() == M_ADDR ? Qt::NoItemFlags | Qt::ItemIsEnabled /* ADDR */
					:
					index.column() == M_SPARE0 || index.column() == M_SPARE1 ? Qt::NoItemFlags /* spare */
					:
					index.column() < M_SPARE1 ?
									Qt::NoItemFlags | Qt::ItemIsSelectable
													| Qt::ItemIsEditable
													| Qt::ItemIsEnabled /* hex */
													:
									Qt::NoItemFlags | Qt::ItemIsEnabled; /* ASCII */

	if (!m_mem->isWriteable())
		res &= ~Qt::ItemIsEditable;

	return res;
}

QVariant CustomItemModel::data(const QModelIndex & index, int role) const
{
	QString tmp;
	if (index.isValid())
		switch (index.column())
		{
		case M_ADDR:	// ADDR
			if (Qt::DisplayRole == role)
			{
                tmp =QString("%1").arg((ushort)(m_mem->getStart() + index.row() * 16),4,16,QChar('0'));
				return QVariant(tmp);
			}
			break;
		case M_SPARE0: // spare
		case M_SPARE1:
			break;
		case M_ASCII: // ASCII
			if (Qt::DisplayRole == role)
			{
				QString text;
				unsigned short base = index.row() * 16;
				for (int i = base; i < base + 16; i++)
				{
					unsigned char m = m_mem->read(i);
                    text += QChar(isprint(m) ? m : '.');
				}
				return QVariant(text);
			}
			break;
		default: // HEX

			if (Qt::DisplayRole == role || Qt::EditRole == role)
			{
				QString tmp;
				unsigned short base = index.row() * 16;
                tmp=QString("%1").arg(m_mem->read(base + index.column() - 2),2,16,QChar('0'));
				return QVariant(tmp);
			}
			break;
		}

	if (Qt::BackgroundRole == role)
	{
		static const QBrush brush[3] =
		{
			QBrush(QColor(106, 197, 106)),
			QBrush(QColor(220, 160, 160)),
			QBrush(QColor(114, 181, 206)) };
		return QVariant(brush[m_mem->getType()]);
	}

	return QStandardItemModel::data(index, role);
}

bool CustomItemModel::setData(const QModelIndex & index, const QVariant & value,
				int role)
{
	if (index.isValid() && value.isValid() && role == Qt::EditRole
					&& M_HEX <= index.column() && index.column() < M_SPARE1)
	{
		unsigned char b;
		unsigned offset = index.row() * 16 + index.column() - M_HEX;
		QString str(value.toString().toUpper());

		b = ((str[0].cell() > '9' ? str[0].cell() - 'A' + 10
		  : str[0].cell() - '0') << 4) | ((str[1].cell() > '9' ? str[1].cell() - 'A' + 10
		  :	str[1].cell() - '0') & 0x0F);

		m_mem->wr(m_mem->getStart() + offset, b);
		return true;
	}
	return QStandardItemModel::setData(index, value, role);
}

