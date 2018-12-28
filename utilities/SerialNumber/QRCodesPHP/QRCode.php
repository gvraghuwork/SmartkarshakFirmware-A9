<?php 
include('QRLibrary/qrlib.php');

//	header('Content-Type: text/event-stream');
	// recommended to prevent caching of event data.
	//header('Cache-Control: no-cache'); 

  //  <a href="http://www.website.com/page.html">Click here</a><p>
	$CommandFolder = 'Commands\\';
	function send_message($message) {
  //  $d = array('message' => $message , 'progress' => $progress);
      
    //echo "id: $id" . PHP_EOL;
   // echo "data: " . json_encode($d) . PHP_EOL;
   echo $message;
    echo PHP_EOL;
      
    ob_flush();
    flush();
	} 
	
	send_message("Please Wait while processing your request...\n");

    // outputs image directly into browser, as PNG stream 
	$post = $_POST['qrText'];
	//echo $post;
	$jsonArray = json_decode($post,true);
//	echo json_encode($jsonArray[0]);
//	echo json_encode($jsonArray[1]);
	$JsonObjCnt = count($jsonArray);
	$Dir = 'QRImages/';
	$LoaderDir = 'LoaderFiles/';
	$ConfigDir = 'ConfigFiles/';
	//for($cnttemp = 0;$cnttemp<$JsonObjCnt;$cnttemp++)
	//{
	//	echo json_encode($jsonArray[$cnttemp]);
	//	QRcode::png(json_encode($jsonArray[$cnttemp]));
	//}
	$path1 = 'C:/xampp/htdocs/';
//	echo $filename;
//	QRcode::png(json_encode($jsonArray[0]),$Dir.$filename,QR_ECLEVEL_H,10,5,true);
    //QRcode::png($post);
	//echo "Please Wait....";

	exec('mkdir ConfigFiles');
	exec('mkdir QRImages');
	
	for($totalcnt=0;$totalcnt<$JsonObjCnt;)
	{
		$imgPage = imagecreate(6300,9000);
		$pagebackground = imagecolorallocate( $imgPage, 255, 255, 255 );
		imagefill($imgPage,0,0,$pagebackground);
		for($pagecnt=0;$pagecnt<14;)
		{
			for($linecnt = 0;$linecnt<2;$linecnt++)
			{
				$imgcnt = $totalcnt+$pagecnt+$linecnt;
				if($imgcnt >= $JsonObjCnt)
					break;
				$filename = $Dir.$jsonArray[$imgcnt]['SerialNum'].'.png';
				QRcode::png(json_encode($jsonArray[$imgcnt]),$filename,QR_ECLEVEL_H,10,5,false);
				$imageRaw = imagecreatefrompng($filename);
				$imageNoText = imagecreate(900,900);
				$imagebgcolor = imagecolorallocate($imageNoText,255,255,255);
				imagefill($imageNoText,0,0,$imagebgcolor);
				imagecopyresized($imageNoText,$imageRaw,0,0,0,0,900,900,910,910);
				$imageText = imagecreatetruecolor(900,1050);
				$imageTxtBgColor=imagecolorallocate($imageText,255,255,255);
				imagefill($imageText,0,0,$imageTxtBgColor);
				imagecopy($imageText,$imageNoText,0,0,0,0,900,900);
				$text_color = imagecolorallocate( $imageText, 0, 0, 0 );
				imagettftext($imageText,85,0,100,970,$text_color,'impact.ttf',$jsonArray[$imgcnt]['SerialNum']);
			//	imagepng($imageText,$filename);	
				imagecopy($imgPage,$imageText,($linecnt*2700)+600,(($pagecnt/2*1050)+900),0,0,900,1050);
				imagecopy($imgPage,$imageText,($linecnt*2700)+1500,(($pagecnt/2*1050)+900),0,0,900,1050);
				imagecopy($imgPage,$imageText,($linecnt*2700)+2400,(($pagecnt/2*1050)+900),0,0,900,1050);
				imagedestroy($imageRaw);
				imagedestroy($imageNoText);
				imagedestroy($imageText);
				unlink($filename);
				$configfile = $ConfigDir.$jsonArray[$imgcnt]['SerialNum'].'.cfg';
				file_put_contents($configfile,json_encode($jsonArray[$imgcnt]));
				$GenLoader = $CommandFolder.'LoaderGen.exe '.$configfile;
				exec($GenLoader);
			//	echo $path1;
			//	$MoveLoader = 'move '.$path1.$configfile.$jsonArray[$imgcnt]['SerialNum'].'.lod '.$path1.$LoaderDir;		
			//	echo $MoveLoader;
			//	exec($MoveLoader);		
			//	echo			'.';
				// send to browser
				//send_message(<br>);
				echo "<br>";
				send_message("\nRunning file ".$jsonArray[$imgcnt]['SerialNum']);
			}
			$pagecnt = $pagecnt+2;
			if(($totalcnt+$pagecnt) >= $JsonObjCnt)
				break;
		}
		
		$totalcnt = $totalcnt+14;
		imagepng($imgPage,$Dir.'page'.intval($totalcnt/14).'.png');
		imagedestroy($imgPage);
	}
	exec('delete QRfiles.zip');
	$compress = $CommandFolder.'zip.exe -r QRfiles.zip configfiles qrimages';
//	$compressQr = 'c:\progra~1\winrar\rar.exe a QRfiles.rar qrimages';
	exec($compress);
//	exec($compressQr);	

	echo('done.');

	//$file = 'QRfiles.rar';
/*
if (file_exists($file)) {
    header('Content-Description: File Transfer');
    header('Content-Type: application/octet-stream');
    header('Content-Disposition: attachment; filename="'.basename($file).'"');
    header('Expires: 0');
    header('Cache-Control: must-revalidate');
    header('Pragma: public');
    header('Content-Length: ' . filesize($file));
    readfile($file);
//	exec('delete QRfiles.rar');
	exec('rmdir /S /Q QRImages');
	exec('rmdir /S /Q ConfigFiles');
    exit;
	}
*/	
	exec('rmdir /S /Q QRImages');
	exec('rmdir /S /Q ConfigFiles');
	$URL="QRCodeResult.html";
	echo "<script type='text/javascript'>document.location.href='{$URL}';</script>";
	echo '<meta http-equiv="refresh" content="0;url=' . $URL . '">';
	
?>


