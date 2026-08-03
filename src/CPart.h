/*
 * CPart.h
 *
 *  Created on: Jun 20, 2014
 *      Author: juergen
 */

#ifndef CPART_H_
#define CPART_H_

#include <QAbstractButton>

class CPart: public QAbstractButton
{
public:
	CPart( unsigned int id, const QRect& region, QWidget * parent);
	virtual ~CPart();
};

#endif /* CPART_H_ */
