#ifndef RETAIL_SUBMAR_LOADS_H
#define RETAIL_SUBMAR_LOADS_H

// value = (s16)work->field and value = (u16)work->field
#define gte_lh(value, work, field) ((value) = (s16)(work)->field)
#define gte_lhu(value, work, field) ((value) = (u16)(work)->field)

#endif
