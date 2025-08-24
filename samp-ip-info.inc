/*
	samp-ip-info.inc - samp ip info!
	Created by Katzu on 24-Aug-2025.
*/

#if defined _samp_ip_info
	#endinput
#endif
#define _samp_ip_info

#include <a_http>

forward OnPlayerIPInfo(playerid, city[], country[]);

stock IPInfo_Extract(const json[], const key[], dest[], len)
{
    new search[64];
    format(search, sizeof search, "\"%s\":\"", key);

    new start = strfind(json, search, true);
    if (start == -1) return 0;

    start += strlen(search);
    new end = strfind(json[start], "\"", true);
    if (end == -1) return 0;

    strmid(dest, json, start, start + end, len);
    return 1;
}

stock GetIPInfo(playerid, const ip[])
{
    new url[128];
    format(url, sizeof url, "http://ip-api.com/json/%s", ip);
    HTTP(playerid, HTTP_GET, url, "", "IPInfo_OnHTTPResponse");
    return 1;
}

forward IPInfo_OnHTTPResponse(index, response_code, data[]);
public IPInfo_OnHTTPResponse(index, response_code, data[])
{
    if (response_code != 200) return 0;
    if (!IsPlayerConnected(index)) return 0;
    
    new city[64], country[64];
    IPInfo_Extract(data, "city", city, sizeof city);
    IPInfo_Extract(data, "country", country, sizeof country);

    CallLocalFunction("OnPlayerIPInfo", "dss", index, city, country);
    return 1;
}