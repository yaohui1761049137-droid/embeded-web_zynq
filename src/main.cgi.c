/*
 * main.cgi - Main control page (requires valid session)
 */
#include "common.h"

int main() {
    char *token = get_cookie("boa_token");

    if (!token || !session_check(token)) {
        cgi_redirect("/index.html");
        return 0;
    }

    cgi_header("text/html; charset=utf-8");

    printf("<!DOCTYPE html>\n");
    printf("<html lang=\"zh-CN\">\n");
    printf("<head>\n");
    printf("<meta charset=\"utf-8\">\n");
    printf("<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n");
    printf("<title>Control Panel - Zynq</title>\n");
    printf("<link rel=\"preconnect\" href=\"https://fonts.googleapis.com\">\n");
    printf("<link rel=\"preconnect\" href=\"https://fonts.gstatic.com\" crossorigin>\n");
    printf("<link href=\"https://fonts.googleapis.com/css2?family=Playfair+Display:ital,wght@0,400;0,600;1,400&family=DM+Sans:wght@400;500;700&display=swap\" rel=\"stylesheet\">\n");
    printf("<link rel=\"stylesheet\" href=\"/style.css\">\n");
    printf("</head>\n");
    printf("<body>\n");
    printf("<div class=\"app-layout\">\n");

    /* Top navigation bar */
    printf("<nav class=\"top-nav\">\n");
    printf("<div class=\"nav-brand\">Zynq Web Control</div>\n");
    printf("<div class=\"nav-links\">\n");
    printf("<a data-tab=\"status\" onclick=\"switchTab('status')\" class=\"active\">服务器状态查看</a>\n");
    printf("<a data-tab=\"network\" onclick=\"switchTab('network')\">网络参数配置</a>\n");
    printf("<a data-tab=\"ntp\" onclick=\"switchTab('ntp')\">NTP及PTP时间服务配置</a>\n");
    printf("<a data-tab=\"monitor\" onclick=\"switchTab('monitor')\">服务监控及报警</a>\n");
    printf("<a data-tab=\"timesync\" onclick=\"switchTab('timesync')\">时间服务校验设置</a>\n");
    printf("<a data-tab=\"redundancy\" onclick=\"switchTab('redundancy')\">主备协同配置</a>\n");
    printf("</div>\n");
    printf("<div class=\"nav-right\"><a href=\"/cgi-bin/logout.cgi\" class=\"logout-link\">退出</a></div>\n");
    printf("</nav>\n");

    /* Main content area */
    printf("<div class=\"main-content\">\n");

    /* Tab 1: 服务器状态查看 (default) */
    printf("<div id=\"tab-status\" class=\"tab-content active\">\n");
    printf("<h2>服务器状态查看</h2>\n");
    printf("<p class=\"tab-status\">● System Ready</p>\n");
    printf("<div class=\"send-section\">\n");
    printf("<h3>串口调试</h3>\n");
    printf("<button id=\"sendBtn\" onclick=\"sendCommand()\">Send Data via Serial</button>\n");
    printf("<div id=\"result\"></div>\n");
    printf("</div>\n");
    printf("</div>\n");

    /* Tab 2: 网络参数配置 */
    printf("<div id=\"tab-network\" class=\"tab-content\">\n");
    printf("<h2>网络参数配置</h2>\n");
    printf("<p class=\"placeholder-text\">开发中...</p>\n");
    printf("</div>\n");

    /* Tab 3: NTP及PTP时间服务配置 */
    printf("<div id=\"tab-ntp\" class=\"tab-content\">\n");
    printf("<h2>NTP及PTP时间服务配置</h2>\n");
    printf("<p class=\"placeholder-text\">开发中...</p>\n");
    printf("</div>\n");

    /* Tab 4: 服务监控及报警 */
    printf("<div id=\"tab-monitor\" class=\"tab-content\">\n");
    printf("<h2>服务监控及报警</h2>\n");
    printf("<p class=\"placeholder-text\">开发中...</p>\n");
    printf("</div>\n");

    /* Tab 5: 时间服务校验设置 */
    printf("<div id=\"tab-timesync\" class=\"tab-content\">\n");
    printf("<h2>时间服务校验设置</h2>\n");
    printf("<p class=\"placeholder-text\">开发中...</p>\n");
    printf("</div>\n");

    /* Tab 6: 主备协同配置 */
    printf("<div id=\"tab-redundancy\" class=\"tab-content\">\n");
    printf("<h2>主备协同配置</h2>\n");
    printf("<p class=\"placeholder-text\">开发中...</p>\n");
    printf("</div>\n");

    printf("</div>\n");  /* end main-content */
    printf("</div>\n");  /* end app-layout */

    /* JavaScript */
    printf("<script>\n");

    /* Tab switching */
    printf("function switchTab(tab){\n");
    printf("var links=document.querySelectorAll('.nav-links a');\n");
    printf("var panels=document.querySelectorAll('.tab-content');\n");
    printf("for(var i=0;i<links.length;i++)links[i].classList.remove('active');\n");
    printf("for(var i=0;i<panels.length;i++)panels[i].classList.remove('active');\n");
    printf("document.querySelector('.nav-links a[data-tab=\"'+tab+'\"]').classList.add('active');\n");
    printf("document.getElementById('tab-'+tab).classList.add('active');\n");
    printf("}\n");

    /* Serial send */
    printf("function sendCommand(){\n");
    printf("var btn=document.getElementById('sendBtn');\n");
    printf("var res=document.getElementById('result');\n");
    printf("btn.disabled=true;\n");
    printf("btn.textContent='Sending...';\n");
    printf("res.innerHTML='<p class=\"info\">Sending via serial port...</p>';\n");
    printf("var xhr=new XMLHttpRequest();\n");
    printf("xhr.open('POST','/cgi-bin/action.cgi',true);\n");
    printf("xhr.setRequestHeader('Content-Type','application/x-www-form-urlencoded');\n");
    printf("xhr.onload=function(){\n");
    printf("if(xhr.status==200){\n");
    printf("try{var r=JSON.parse(xhr.responseText);\n");
    printf("if(r.status=='ok')res.innerHTML='<p class=\"success\">'+r.message+'</p>';\n");
    printf("else res.innerHTML='<p class=\"error\">Error: '+r.message+'</p>';\n");
    printf("}catch(e){res.innerHTML='<p class=\"error\">Parse error</p>';}\n");
    printf("}else{res.innerHTML='<p class=\"error\">HTTP '+xhr.status+'</p>';}\n");
    printf("btn.disabled=false;\n");
    printf("btn.textContent='Send Data via Serial';\n");
    printf("};\n");
    printf("xhr.onerror=function(){\n");
    printf("res.innerHTML='<p class=\"error\">Network error</p>';\n");
    printf("btn.disabled=false;\n");
    printf("btn.textContent='Send Data via Serial';\n");
    printf("};\n");
    printf("xhr.send('action=send');\n");
    printf("}\n");
    printf("</script>\n");

    printf("</body>\n");
    printf("</html>\n");
    return 0;
}
