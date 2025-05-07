	location /gitweb-disabled-list.html {
		# We'll reach here if the user tried to view "/gitweb/"
		# without CGI parameters - asking for the entire project list.
		# Gitweb is EXTREMELY inefficient in scanning all the repositories,
		# and this times out (and 'wastes' a FastCGI child).
		# Instead, show a start page.
	}
	location = /gitweb/static { return 302 $request_uri/; }
	location /gitweb/static/ {
	       # Serve static files directly from /usr/share/gitweb/static
	       root /usr/share/ ;
	       expires 30d;
	}
	location = /gitweb { return 302 $scheme://$host$request_uri/; }
	location /gitweb/ {
		limit_req zone=one burst=15;
		gzip off;
		if ( $args = "" ) {
			# We will reach here if the user tried to view "/gitweb/"
			# without CGI parameters - asking for the entire project list.
			# Gitweb is EXTREMELY inefficient in scanning all the repositories,
			# and this times out (and 'wastes' a FastCGI child).
			#
			# If there are no CGI parameteres, rewrite to a static page.
			# (see below for the matching "location").
			rewrite ^.* /gitweb-disabled-list.html last;
		}
		fastcgi_param GITWEB_CONFIG /etc/gitweb.conf;
		fastcgi_param SCRIPT_FILENAME /usr/share/gitweb/gitweb.cgi;
		include fastcgi_params;
		fastcgi_pass unix:/run/fcgiwrap.socket;
	}
