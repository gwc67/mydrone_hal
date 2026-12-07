#ifndef __MESC_H
#define __MESC_H

#include "stddef.h"
#include "stdint.h"



struct edge_detector {
	uint8_t last_state;   // 记忆上一次的状态
	uint8_t changed_flag; // 状态发生变化标志
} ;

// 2. 初始化函数
static inline void edge_init(struct edge_detector *e, uint8_t init_state) {
    	e->last_state = init_state;
	e->changed_flag = 0;
}

// 3. 核心更新函数（每次循环调用，传入当前状态）
static inline void edge_update(struct edge_detector *e, uint8_t current_state) {

    	e->changed_flag = (current_state ^ e->last_state) != 0;
    	e->last_state = current_state;
}

static inline uint8_t edge_has_changed(struct edge_detector *e) {
	return e->changed_flag;
}


#define DEFINE_DMA_BUF_STATIC(_type, _name, _size) \
    __attribute__((section(".dma_buf"), aligned(32))) static _type _name[_size]

    
#define BYTE0(dwTemp) (*((char *)(&dwTemp)))
#define BYTE1(dwTemp) (*((char *)(&dwTemp) + 1))
#define BYTE2(dwTemp) (*((char *)(&dwTemp) + 2))
#define BYTE3(dwTemp) (*((char *)(&dwTemp) + 3))


#define unlikely(x) (__builtin_expect((bool)!!(x), false) != 0L)
#define ARG_UNUSED(x) (void)(x)

#define IS_NAN(x)   ((x) != (x))
#define IS_INF(x)   (!IS_NAN(x) && IS_NAN(x - x))

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

#define CHECKIF(expr) \
	if (expr)

#define CONTAINER_OF_VALIDATE(ptr, type, field)

#define CONTAINER_OF(ptr, type, field)                                                             \
({                                                                                         \
		CONTAINER_OF_VALIDATE(ptr, type, field)                                            \
		((type *)(((char *)(ptr)) - offsetof(type, field)));                               \
})


/* 正确版本：统计相等值的个数 */
#define SAME(a, b, c) \
    ((a) == (b) && (b) == (c)) ? 3 : \
    ((a) == (b) || (b) == (c) || (a) == (c)) ? 2 : 0


#define ZERO_OR_COMPILE_ERROR(cond) ((int)sizeof(char[1 - (2 * !(cond))]) - 1)

#define IS_ARRAY(array)                                                                            \
	ZERO_OR_COMPILE_ERROR(                                                                     \
		!__builtin_types_compatible_p(__typeof__(array), __typeof__(&(array)[0])))
#define ARRAY_SIZE(array) ((size_t)(IS_ARRAY(array) + (sizeof(array) / sizeof((array)[0]))))
    
#define	EPERM 1			/* Not owner */
#define	ENOENT 2		/* No such file or directory */
#define	ESRCH 3			/* No such process */
#define	EINTR 4			/* Interrupted system call */
#define	EIO 5			/* I/O error */
#define	ENXIO 6			/* No such device or address */
#define	E2BIG 7			/* Arg list too long */
#define	ENOEXEC 8		/* Exec format error */
#define	EBADF 9			/* Bad file number */
#define	ECHILD 10		/* No children */
#define	EAGAIN 11		/* No more processes */
#define	ENOMEM 12		/* Not enough space */
#define	EACCES 13		/* Permission denied */
#define	EFAULT 14		/* Bad address */
#define	ENOTBLK 15	        /* Block device required */
#define	EBUSY 16		/* Device or resource busy */
#define	EEXIST 17		/* File exists */
#define	EXDEV 18		/* Cross-device link */
#define	ENODEV 19		/* No such device */
#define	ENOTDIR 20		/* Not a directory */
#define	EISDIR 21		/* Is a directory */
#define	EINVAL 22		/* Invalid argument */
#define	ENFILE 23		/* Too many open files in system */
#define	EMFILE 24		/* File descriptor value too large */
#define	ENOTTY 25		/* Not a character device */
#define	ETXTBSY 26		/* Text file busy */
#define	EFBIG 27		/* File too large */
#define	ENOSPC 28		/* No space left on device */
#define	ESPIPE 29		/* Illegal seek */
#define	EROFS 30		/* Read-only file system */
#define	EMLINK 31		/* Too many links */
#define	EPIPE 32		/* Broken pipe */
#define	EDOM 33			/* Mathematics argument out of domain of function */
#define	ERANGE 34		/* Result too large */
#define	ENOMSG 35		/* No message of desired type */
#define	EIDRM 36		/* Identifier removed */
#define	ECHRNG 37       	/* Channel number out of range */
#define	EL2NSYNC 38             /* Level 2 not synchronized */
#define	EL3HLT 39	        /* Level 3 halted */
#define	EL3RST 40       	/* Level 3 reset */
#define	ELNRNG 41	        /* Link number out of range */
#define	EUNATCH 42	        /* Protocol driver not attached */
#define	ENOCSI 43	        /* No CSI structure available */
#define	EL2HLT 44	        /* Level 2 halted */
#define	EDEADLK 45		/* Deadlock */
#define	ENOLCK 46		/* No lock */
#define EBADE 50		/* Invalid exchange */
#define EBADR 51		/* Invalid request descriptor */
#define EXFULL 52		/* Exchange full */
#define ENOANO 53		/* No anode */
#define EBADRQC 54		/* Invalid request code */
#define EBADSLT 55		/* Invalid slot */
#define EDEADLOCK 56		/* File locking deadlock error */
#define EBFONT 57		/* Bad font file fmt */
#define ENOSTR 60		/* Not a stream */
#define ENODATA 61		/* No data (for no delay io) */
#define ETIME 62		/* Stream ioctl timeout */
#define ENOSR 63		/* No stream resources */
#define ENONET 64		/* Machine is not on the network */
#define ENOPKG 65		/* Package not installed */
#define EREMOTE 66		/* The object is remote */
#define ENOLINK 67		/* Virtual circuit is gone */
#define EADV 68			/* Advertise error */
#define ESRMNT 69		/* Srmount error */
#define	ECOMM 70		/* Communication error on send */
#define EPROTO 71		/* Protocol error */
#define	EMULTIHOP 74		/* Multihop attempted */
#define	ELBIN 75		/* Inode is remote (not really error) */
#define	EDOTDOT 76		/* Cross mount point (not really error) */
#define EBADMSG 77		/* Bad message */
#define EFTYPE 79		/* Inappropriate file type or format */
#define ENOTUNIQ 80		/* Given log. name not unique */
#define EBADFD 81		/* File descriptor in bad state */
#define EREMCHG 82		/* Remote address changed */
#define ELIBACC 83		/* Can't access a needed shared lib */
#define ELIBBAD 84		/* Accessing a corrupted shared lib */
#define ELIBSCN 85		/* .lib section in a.out corrupted */
#define ELIBMAX 86		/* Attempting to link in too many libs */
#define ELIBEXEC 87		/* Attempting to exec a shared library */
#define ENOSYS 88		/* Function not implemented */
#define ENOTEMPTY 90		/* Directory not empty */
#define ENAMETOOLONG 91		/* File or path name too long */
#define ELOOP 92		/* Too many symbolic links */
#define EOPNOTSUPP 95		/* Operation not supported on socket */
#define EPFNOSUPPORT 96 	/* Protocol family not supported */
#define ECONNRESET 104  	/* Connection reset by peer */
#define ENOBUFS 105		/* No buffer space available */
#define EAFNOSUPPORT 106	/* Address family not supported by protocol family */
#define EPROTOTYPE 107		/* Protocol wrong type for socket */
#define ENOTSOCK 108		/* Socket operation on non-socket */
#define ENOPROTOOPT 109		/* Protocol not available */
#define ESHUTDOWN 110		/* Can't send after socket shutdown */
#define ECONNREFUSED 111	/* Connection refused */
#define EADDRINUSE 112		/* Address already in use */
#define ECONNABORTED 113	/* Software caused connection abort */
#define ENETUNREACH 114		/* Network is unreachable */
#define ENETDOWN 115		/* Network interface is not configured */
#define ETIMEDOUT 116		/* Connection timed out */
#define EHOSTDOWN 117		/* Host is down */
#define EHOSTUNREACH 118	/* Host is unreachable */
#define EINPROGRESS 119		/* Connection already in progress */
#define EALREADY 120		/* Socket already connected */
#define EDESTADDRREQ 121	/* Destination address required */
#define EMSGSIZE 122		/* Message too long */
#define EPROTONOSUPPORT 123	/* Unknown protocol */
#define ESOCKTNOSUPPORT 124	/* Socket type not supported */
#define EADDRNOTAVAIL 125	/* Address not available */
#define ENETRESET 126   	/* Connection aborted by network */
#define EISCONN 127		/* Socket is already connected */
#define ENOTCONN 128		/* Socket is not connected */
#define ETOOMANYREFS 129        /* Too many references: cannot splice */
#define EPROCLIM 130            /* Too many processes */
#define EUSERS 131              /* Too many users */
#define EDQUOT 132      	/* Reserved */
#define ESTALE 133      	/* Reserved */
#define ENOTSUP 134     	/* Not supported */
#define ENOMEDIUM 135   	/* No medium found */
#define EILSEQ 138		/* Illegal byte sequence */
#define EOVERFLOW 139		/* Value too large for defined data type */
#define ECANCELED 140		/* Operation canceled */
#define ENOTRECOVERABLE 141	/* State not recoverable */
#define EOWNERDEAD 142		/* Previous owner died */
#define ESTRPIPE 143		/* Streams pipe error */
#define EHWPOISON 144           /* Memory page has hardware error */
#define EISNAM 145              /* Is a named type file */
#define EKEYEXPIRED 146         /* Key has expired */
#define EKEYREJECTED 147        /* Key was rejected by service */
#define EKEYREVOKED 148         /* Key has been revoked */
#define EWOULDBLOCK EAGAIN	/* Operation would block */

#define __ELASTERROR 2000       /* */




#endif
