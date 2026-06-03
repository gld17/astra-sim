// Keeps ns-3 log enum keys usable after headers such as <syslog.h> define LOG_* macros.
#ifdef NS3_LOG_COMPAT_UNDEF_SYSLOG

#undef LOG_EMERG
#undef LOG_ALERT
#undef LOG_CRIT
#undef LOG_ERR
#undef LOG_WARNING
#undef LOG_NOTICE
#undef LOG_INFO
#undef LOG_DEBUG

#else

// The previous LOG_* macro values are intentionally not restored here because
// this header is only used around ns-3 includes that need the names undefined.

#endif
