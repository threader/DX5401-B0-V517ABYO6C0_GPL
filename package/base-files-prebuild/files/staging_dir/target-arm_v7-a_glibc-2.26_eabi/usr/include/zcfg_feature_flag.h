
/* Device.X_ZYXEL_FEATRUE_FLAG.Flag */
#define EOGRE_TUNNEL									(1 << 0)
#define ZYCFGFILTER_RESTORE_WITHOUT_CHANGE_ACS_INFO		(1 << 1)
#define HIDE_WLANGUESTAP_TAP							(1 << 2)
#define CUSTOMIZATION_LOGO_ZAP							(1 << 3)
#define WIZARD_CCWAN									(1 << 4)
#define SET_MAC_TO_PPP_password							(1 << 5)
#define CUSTOMIZATION_GUI_ABWW_Y                        (1 << 6)
#define CUSTOMIZATION_LOGO_DIGI							(1 << 7)
#define REBOOT_SCHEDULE									(1 << 8)	// depend on CONFIG_ZYXEL_REBOOT_SCHEDULE
#define CUSTOMIZATION_LOGO_CAT							(1 << 9)	// temporary solution. will add new param to specify logo filename for each customer.
#define WIFI_PMF_SET_MANUALLY							(1 << 10)	// WiFi PMF can be set manually instead of automatically enable by security mode
#define CUSTOMIZATION_GUI_DIGIROMANIA					(1 << 11)
#define SSID_MAC_CHANGE_TO_SMALL						(1 << 12)   // modify default SSID MAC to lowercase letters
#define CUSTOMIZATION_LOGO_NT							(1 << 13)	// customization change for CAT page 
#define CUSTOMIZATION_WIFI_COUNTRYCODE_BR_LIST			(1 << 14)	// customize WiFi CountryCode List for Brazil.
#define PERIODIC_ONLINE_UPGRADE							(1 << 15)
#define HIDE_SYS_LOG_BY_GROUP							(1 << 16)
#define SYNC_PPP_NAME_AND_PASSWORD						(1 << 17)
#define CUSTOMIZATION_HYP_R_PT_C						(1 << 18)
#define LAN_AS_ETHWAN                       (1 << 19) //Reladted to HIDE_ETH_WAN_TAB. Since some projects need to enable LAN_AS_ETHWAN but don't need to show "Backup WAN" tab on the GUI. Add a new feature flag for backend conditional statement
#define AUTO_SWITCH_ACS_REDUNDANT_WAN					(1 << 20)
#define STATIC_ROUTE_TO_ACS_MGMT_WAN					(1 << 21)	//This flag will depend on AUTO_SWITCH_ACS_REDUNDANT_WAN.
#ifdef ZY_DISABLE_WIFI_HW_BTN
/* Device.X_ZYXEL_FEATRUE_FLAG.DisableWifiHWButton */
#define DISABLE_WIFI_BTN	(1  <<  0)
#define DISABLE_WPS_BTN		(1  <<  1)
#endif

enum {
  IPIFACE_DSCPMARK_V4 = 1,                  // enable IP.Interface default IPv4 DSCP 
  IPIFACE_DSCPMARK_V4_QOS_1ST = 1 << 1    // bit enabled, utilize QoS DSCPMark first while there's QoS DSCPMark configured
                                           // bit disabled, utilize IP.Interface DSCPMark instead, even through there's QoS DSCPMark configured 
  //IPIFACE_DSCPMARK_V4_DSCP_2_802_1P 
  //IPIFACE_DSCPMARK_V6,
  //IPIFACE_DSCPMARK_V6_QOS_1ST,
  //IPIFACE_DSCPMARK_V6_DSCP_2_802_1P 
};

